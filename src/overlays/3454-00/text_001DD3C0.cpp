#include "sdk/main/libc_guess_0013A4C0.h"
#include "include_asm.h"
#include "overlays/3454-00/text_001DD3C0.h"
#include "overlays/3454-00/character_stats.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1070-00/character_cheat.h"
#include "main/input.h"
#include "main/resident_data.h"
#include "main/object.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/sound.h"
#include "overlays/3454-00/battle_data.h"
#include "ee.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/text_001ED3E0.h"
#include "overlays/lib/vector.h"
#include "main/main.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/3454-00/battle_random.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/archive.h"
#include "main/heap.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/boot/tracks.h"
#include "main/release_queue.h"
#include "main/dma_queue.h"
#include "main/packet.h"
#include "overlays/3454-00/battle_actor_inlines.h"
#include "overlays/3454-00/battle_packets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/dma_callbacks_inlines.h"
#include "gs.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/panel.h"
#include "overlays/3454-00/battle_sprites.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_trophies.h"
#include "overlays/3454-00/text_001FD660.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/3454-00/battle_tutorial.h"
#include "vu0.h"
#include "overlays/lib/system_settings.h"
#include "overlays/3454-00/text_0020D730.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/vector_curve.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/3454-00/battle_vu0.h"

typedef struct WordSetterOwnertext_001DD3C0
{
    u8 unk00[0x70];
    u32 unk70;
} WordSetterOwnertext_001DD3C0;

typedef struct WordGetterOwnertext_001DD3C0
{
    u8 unk00[0xD58];
    u32 unkd58;
} WordGetterOwnertext_001DD3C0;

/** Partial receiver with three aligned quadword slots and a ready byte at 0x50. */
typedef struct QuadwordSetterOwnertext_001DD3C0
{
    u8 unk00[0x20];
    unsigned __int128 slots[3];
    u8 ready;
} QuadwordSetterOwnertext_001DD3C0;

typedef struct BattleChecksumState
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
} BattleChecksumState;

typedef struct BattleCheckedWordState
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
} BattleCheckedWordState;

/**
 * @brief Report zero; the base class's answer.
 * @param object Object.
 * @return Always zero.
 */
s32 func_001DD400(void* object)
{
    return 0;
}

class Battle1DD410Object
{
public:
    virtual void func_slot08(s32 value0);
};

/**
 * @brief Delete an object through its virtual destructor.
 * @param self Object, or null.
 */
void func_001DD410(Battle1DD410Object* self)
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

extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

/**
 * @brief Destroy an object, detaching it from its owner.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001DD440(Battle1DD440Object* self, s16 value)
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

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_001DD4C0(void* object)
{
}

/**
 * @brief Turn a pad's vibration on or off.
 * @param value Unused.
 * @param value2 Pad port.
 * @param value3 Whether it may vibrate.
 */
void func_001DD4D0(s32 value, s32 value2, s32 value3)
{
    resident_pad_set_vibration_enabled((struct ResidentInputSystem*)g_input_system, value2, value3);
}

/**
 * @brief Fade one of a pad's motors from one strength to another.
 * @param self Battle pads.
 * @param index Pad.
 * @param part Motor.
 * @param first Strength to start at, limited to 0 to 255.
 * @param second Strength to end at, limited to 0 to 255.
 * @param third Duration.
 * @return The pad's new vibration number.
 */
u32 func_001DD4F0(BattlePads* self, s32 index, s32 part, s32 first, s32 second, s32 third)
{
    BattlePad* pad = &self->pads[index];
    BattlePadMotor* motor = &pad->motors[part];

    if (first > 0xFF)
    {
        first = 0xFF;
    }
    else if (first < 0)
    {
        first = 0;
    }

    if (second > 0xFF)
    {
        second = 0xFF;
    }
    else if (second < 0)
    {
        second = 0;
    }

    motor->level = first;
    motor->start_level = first;
    motor->end_level = second;
    motor->elapsed = 0;
    motor->duration = third;
    return pad->vibration_id = (pad->vibration_id + 1) & 0x7FFFFFFF;
}

u8 func_00464E40(FieldRuntime* runtime);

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

/** @brief Advance both pads' motors; they stop while the battle is paused. */
void BattlePads::update()
{
    BattlePad* pad = pads;
    s32 step = (s16)(s32)D_1B6468->unk58;
    bool stopped = false;
    u8 flags = D_1B6468->unk68->unk02;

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

extern u8 D_15BC50[];

/**
 * @brief Stop both pads' vibration, then destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001DD800(Battle1DD800Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BC50;

        for (s32 i = 0; i < 2; i++)
        {
            resident_pad_set_vibration((struct ResidentInputSystem*)g_input_system, i, 0, 0);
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

        if (value > 0)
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
 * @brief Construct the object.
 * @param self Storage.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001DD8D0(Battle1DD8D0Object* self)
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
    u8 unk00[0x3C78];
    u32 unk3c78;
};

struct Battle1DDA10Object2
{
    u8 unk00[0x60];
};

extern s32 D_1B65F0;

void func_0011DE00(s32 value0, s32 value1, s32 value2);

struct Battle1DF530Object;

s32 func_001DF530(Battle1DF530Object* self, u32 value, s32 value2);

float func_00121FE0(s32 value0);

extern Battle1DDA10Object* D_1B6650;

void func_0012F868(void* object0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7);

void func_0012FB90(void* object0, s32 value1);

void func_00139928(s32 value0);

void func_001DDA10(void* self)
{
    Battle1DDA10Object2 data;
    func_0011DE00(D_1B65F0, 0, 0);
    s32 result = func_001DF530((Battle1DF530Object*)self, 0x40000, 0x80);
    func_00121FE0(0);

    if (result != 0)
    {
        if (D_1B6650 != 0)
        {
            memset((void*)result, 0, 0x40000);
            s32 state = (D_1B6650->unk3c78 >> 5) + 1;

            for (s32 i = 0; i < state; i++)
            {
                s32 state2 = (i * 0x10000) >> 6;

                if (i * 0x10000 < 0)
                {
                    s32 state3 = i * 0x10000;
                    state3 += 0x3F;
                    state2 = state3 >> 6;
                }

                func_0012F868(&data, (s16)state2, 4, 1, 0, 0, 0x100, 0x100);
                func_00121FE0(0);
                func_0012FB90(&data, result);
                func_0011DE00(D_1B65F0, 0, 0);
            }
        }

        func_00139928(result);
    }
}

class Battle1DDB40Object2;
struct Battle1DDB40Object4;
class Battle1DDB40Object20;
class Battle1DDB40Object6;
class Battle1DDB40Object7;
class Battle1DDB40Object8;
struct Battle1DDB40Object9;
struct Battle1DDB40Object11;
class Battle1DDB40Object13;
class Battle1DDB40Object15;
class Battle1DDB40Object16;
class Battle1DDB40Object17;
class Battle1DDB40Object18;
class Battle1DDB40Object19;
class Battle1DDB40Object21;
struct Battle1DDB40Object32;
struct Battle1DDB40Object33;
class Battle1DDB40Object24;
class Battle1DDB40Object25;
class Battle1DDB40Object27;
class Battle1DDB40Object28;
class Battle1DDB40Object29;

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
    void* unkb4;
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
    Battle1DDB40Object9* unk10;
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

struct Battle1DDB40Object9
{
    s32 unk00;
    s32 unk04;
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

extern s32 D_1B65F8;

void func_001106B0(s32 value0, s32 value1);

s32 func_004D65C0(void* object0);

void func_004D6660(void* object0);

void func_003779B0(void* object0);

void func_00100B40(void* object0);

extern s32 D_1B65F4;

void func_0011ECD0(s32 value0);

s32 func_0010D8E0();

s32 func_00101290(s32 value0);

s32 func_00101440(s32 value0, s32 value1);

void func_003F4DE0(void* object0);

extern s32 D_1B6628;

void func_004DAFE0(void* object0, void* object1, u8 value2, u8 value3, u8 value4, s32 value5, u32 value6);

void func_00244340(void* object0, s16 value1);

extern void* D_1B663C;

void func_00251450(void* object0);

struct Battle1DDA10Object;

s32 func_00100C80(s32 value0);

s32 func_00100AC0(u32 value0, s32 value1);

s32 func_004E0E60(void* object0);

void func_004E09B0(void* object0, s32 value1);

void func_004E0BC0(s32 value0, s32 value1, s32 value2, float value3, float value4);

void func_004DF890(void* object0, s16 value1, s16 value2, s16 value3, s16 value4, s16 value5);

void func_004E03C0(void* object0, s16 value1, s16 value2, s16 value3);

void func_004DF6E0(void* object0, u8 value1, u8 value2, u8 value3, u8 value4);

void func_004DCEA0(void* object0, u8 value1, u8 value2);

void func_004DCFA0(void* object0);

extern s32 D_1B6684;

void func_00113A10(s32 value0);

void func_001DDA10(void* object0);

extern BootTrackPool<BootPooledFloatTrack>* g_float_track_pool;

void func_00212730(BootTrackPool<BootPooledFloatTrack>* pool);

extern BootTrackPool<BootPooledVectorTrack>* g_vector_track_pool;

void func_00212D60(BootTrackPool<BootPooledVectorTrack>* pool);

extern BootTrackPool<BootPooledSlerpQuaternionTrack>* g_slerp_quaternion_track_pool;

void func_00213300(BootTrackPool<BootPooledSlerpQuaternionTrack>* pool);

extern BootTrackPool<BootPooledFloatCurveTrack>* g_float_curve_track_pool;

void func_002138B0(BootTrackPool<BootPooledFloatCurveTrack>* pool);

extern BootTrackPool<BootPooledVectorCurveTrack>* g_vector_curve_track_pool;

void func_00213E60(BootTrackPool<BootPooledVectorCurveTrack>* pool);

extern BootTrackPool<BootPooledFloatQuaternionTrack>* g_float_quaternion_track_pool;

void func_00214360(BootTrackPool<BootPooledFloatQuaternionTrack>* pool);

extern BootTrackPool<BootPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;

void func_00214860(BootTrackPool<BootPooledQuaternionCurveTrack>* pool);

extern BootTrackPool<BootPooledQuaternionTrack>* g_quaternion_track_pool;

void func_00214D80(BootTrackPool<BootPooledQuaternionTrack>* pool);

extern s32 D_1B65A8;
extern s32 D_1B659C;

struct Battle1DF580Object6;

s32 func_001DF580(Battle1DF580Object6* self, u8 value);

void func_00100BE0(void* object0);

void func_003F5E00(void* object0);

extern s32 D_1B61B4;
extern s32 D_1B65AC;
extern s32 D_1B651C;
extern s32 D_1B654C;
extern s32 D_1B6548;
extern s8 D_1B65A0;

void func_001010D0(s32 value0, s32 value1, s32 value2);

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

void func_001DDB40(Battle1DDB40Object30* self)
{
    Battle1DDB40Object31 data;
    func_001106B0((s32)(*(Battle1DDB40Object**)&D_1B65F8), 0);
    Battle1DDB40Object2* target2 = self->unk7c;

    if (target2 != 0)
    {
        func_004D65C0(target2);
        self->unk7c->func_slot10();
        self->unk7c = 0;
    }

    Battle1DDB40Object4* target22 = ((Battle1DDB40Object3*)D_1B6468)->unk68;
    ((LibRenderer*)g_renderer)->set_next_list(0);
    self->unk70->func_slot30(0);
    func_004D6660(g_update_list);
    Battle1DDB40Object6* target11 = self->unkd8;

    if (target11 != 0)
    {
        func_004D65C0(target11);
        self->unkd8->func_slot10();
        self->unkd8 = 0;
    }

    Battle1DDB40Object7* target12 = self->unk108;

    if (target12 != 0)
    {
        func_004D65C0(target12);
        self->unk108->func_slot10();
        self->unk108 = 0;
    }

    Battle1DDB40Object8* target13 = self->unkf8;

    if (target13 != 0)
    {
        func_004D65C0(target13);
        self->unkf8->func_slot10();
        self->unkf8 = 0;
    }

    void* value114 = (void*)self->unk114;

    if (value114 != 0)
    {
        func_003779B0(value114);
        func_00100B40(value114);
    }

    self->unk114 = 0;

    for (s32 i = 0; i < 2; i++)
    {
        func_0011ECD0(D_1B65F4);
    }

    bool state4 = 1;

    if (((Battle1DDB40Object3*)D_1B6468)->unk2c_bits.bit2 != 0 || ((Battle1DDB40Object3*)D_1B6468)->unk2c_bits.bit7 != 0)
    {
        // TODO: the volatile read is only there to make the pointer load again; I haven't found the original reason.
        Battle1DDB40Object9* target23 = (*(Battle1DDB40Object3* volatile*)&((Battle1DDB40Object3*)D_1B6468))->unk10;
        memcpy((void*)(target23->unk00 + (target23->unk04 ^ 0x4E92)), (void*)self->unk10c, 0x18);
        func_00100B40(self->unk10c);
        self->unk10c = 0;
        func_003F4DE0((void*)(func_00101440(func_00101290(func_0010D8E0()), 6) + 4));
        state4 = 0;
    }

    for (s32 k = 0; k < 3; k++)
    {
        g_field_runtime->remove_display_object((LibTransformOwner*)(Battle1DDB40Object11Base20*)self->unkc8[k]);
        Battle1DDB40Object11* target18 = self->unkc8[k];

        if (target18 != 0)
        {
            ((Battle1DDB40Object12*)target18->unk20)->func_slot10();
            self->unkc8[k] = 0;
        }
    }

    func_00100B40(self->unkd4);
    self->unkd4 = 0;

    delete g_field_runtime;

    g_field_runtime = (FieldRuntime*)0;
    Battle1DDB40Object13* target14 = self->unkb8;

    if (target14 != 0)
    {
        func_004D65C0(target14);
        self->unkb8->func_slot10();
        self->unkb8 = 0;
    }

    resident_input_attach_display((ResidentInputSystem*)D_1B65F0, (void*)self->unk14, 0);
    func_004DAFE0((*(Battle1DDB40Object14**)&D_1B6628), 0, 0, 0, 0, 2, 0xFFFFFF);
    ((LibRenderer*)g_renderer)->blur_pass->enabled = 0;
    ((LibRenderer*)g_renderer)->glow_pass->enabled = 0;
    func_004D65C0(self->unk78->unk40);
    Battle1DDB40Object15* target21 = self->unk78;

    if (target21 != 0)
    {
        func_004D65C0(target21);
        self->unk78->func_slot10();
        self->unk78 = 0;
    }

    (*(Battle1DDB40Object14**)&D_1B6628)->unk90 = 0;
    Battle1DDB40Object16* target15 = self->unke8;

    if (target15 != 0)
    {
        target15->func_slot08(1);
    }

    self->unke8 = 0;
    Battle1DDB40Object17* target16 = self->unkc0;

    if (target16 != 0)
    {
        target16->func_slot08(1);
    }

    self->unkc0 = 0;
    Battle1DDB40Object18* target17 = self->unke4;

    if (target17 != 0)
    {
        target17->func_slot08(1);
    }

    self->unke4 = 0;
    func_00100B40(target22->unk114);
    target22->unk114 = 0;
    func_00100B40(target22->unk98);
    target22->unk98 = 0;
    func_00100B40(target22->unk8c);
    target22->unk8c = 0;
    func_00100B40(target22->unk90);
    target22->unk90 = 0;
    func_00100B40(target22->unk94);
    target22->unk94 = 0;
    func_00100B40(target22->unk80);
    target22->unk80 = 0;
    func_00244340(self->unkb4, 1);
    self->unkb4 = 0;

    if ((s32)D_1B663C != 0x70000000)
    {
        func_00100B40(D_1B663C);
    }

    D_1B663C = 0;
    Battle1DDB40Object19* target3 = self->unk74;

    if (target3 != 0)
    {
        func_004D65C0(target3);
        self->unk74->func_slot10();
        self->unk74 = 0;
    }

    Battle1DDB40Object20* target4 = self->unk70;

    if (target4 != 0)
    {
        target4->func_slot08(1);
    }

    self->unk70 = 0;
    Battle1DDB40Object21* target5 = self->unk6c;

    if (target5 != 0)
    {
        target5->func_slot08(1);
    }

    self->unk6c = 0;
    func_00251450(self->unkfc);

    for (s32 j = 0; j < 2; j++)
    {
        func_0011ECD0(D_1B65F4);
    }

    if (((Battle1DDB40Object22*)D_1B6650) != 0)
    {
        ((Battle1DDB40Object22*)D_1B6650)->func_slot08(1);
    }

    ((Battle1DDB40Object22*)D_1B6650) = 0;
    s32 result = func_00100C80(0);
    Battle1DDB40Object22* target19 = (Battle1DDB40Object22*)func_00100AC0(0x3F10, 0);

    if (target19 != 0)
    {
        target19 = (Battle1DDB40Object22*)func_004E0E60(target19);
    }

    ((Battle1DDB40Object22*)D_1B6650) = target19;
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

    func_00100C80(result);
    D_1B6684 = 0;
    s32 valueb0 = self->unkb0;

    if (valueb0 != 0)
    {
        func_00113A10(valueb0);
    }

    Battle1DDB40Object23* target24 = (Battle1DDB40Object23*)func_00101440(func_00101290(func_0010D8E0()), 5);
    void* value8b8 = (void*)target24->unk8b8;

    if (value8b8 != 0)
    {
        func_00100B40(value8b8);
        target24->unk8b8 = 0;
    }

    s32 value88 = target22->unk88;

    if (value88 != 0)
    {
        func_00139928(value88);
        target22->unk88 = 0;
    }

    func_001DDA10(self);

    Battle1DDB40Object36* first = ((Battle1DDB40Object3*)D_1B6468)->unk08->unk00;
    Battle1DDB40Object37* second = ((Battle1DDB40Object3*)D_1B6468)->unk0c->unk00;

    for (s32 m = 0; m < 3; m++)
    {
        s32 value1c = self->unk1c[m];

        if (value1c != 0 && self->unk28[m] != 0)
        {
            if (state4)
            {
                memcpy((void*)first, (void*)value1c, 0xC4);
                memcpy((void*)second, (void*)self->unk28[m], 0x114);
            }

            func_00100B40((void*)self->unk1c[m]);
            self->unk1c[m] = 0;
            func_00100B40((void*)self->unk28[m]);
            self->unk28[m] = 0;
        }

        first++;
        second++;
    }

    for (s32 n = 0; n < 8; n++)
    {
        func_00100B40((void*)self->unk34[n]);
        self->unk34[n] = 0;
    }

    Battle1DDB40Object24* target6 = self->unkfc;

    if (target6 != 0)
    {
        func_004D65C0(target6);
        self->unkfc->func_slot10();
        self->unkfc = 0;
    }

    Battle1DDB40Object25* target7 = self->unk64;

    if (target7 != 0)
    {
        func_004D65C0(target7);
        self->unk64->func_slot10();
        self->unk64 = 0;
    }

    func_00212730(g_float_track_pool);
    func_00212D60(g_vector_track_pool);
    func_00213300(g_slerp_quaternion_track_pool);
    func_002138B0(g_float_curve_track_pool);
    func_00213E60(g_vector_curve_track_pool);
    func_00214360(g_float_quaternion_track_pool);
    func_00214860(g_quaternion_curve_track_pool);
    func_00214D80(g_quaternion_track_pool);
    u8 state2 = target22->unk07 & 7;

    if (((Battle1DDB40Object3*)D_1B6468)->unk2c_bits.bit6 != 0 && state2 == 2)
    {
        state2 = 1;
    }

    Battle1DDB40Object26* target = (Battle1DDB40Object26*)&data;
    data.unk00 = target22->unke0;
    data.unk04 = target22->unke4;
    data.unk08 = target22->unke8;
    data.unk0c = target22->unkec;
    func_00100B40(((Battle1DDB40Object3*)D_1B6468));
    ((Battle1DDB40Object3*)D_1B6468) = 0;
    func_00100B40(self->unk5c);
    self->unk5c = 0;
    func_00121FE0(0);

    for (s32 q = 0; q < 10; q++)
    {
        func_0011ECD0(D_1B65F4);
    }

    reset_queue(((LibRenderer*)g_renderer));
    func_00121FE0(0);
    Battle1DDB40Object27* target8 = self->unk60;

    if (target8 != 0)
    {
        func_004D65C0(target8);
        self->unk60->func_slot10();
        self->unk60 = 0;
    }

    if (((Battle1DDB40Object22*)D_1B6650) != 0)
    {
        ((Battle1DDB40Object22*)D_1B6650)->func_slot08(1);
    }

    ((Battle1DDB40Object22*)D_1B6650) = 0;
    D_1B65A8 = 0;
    D_1B659C = 0;
    func_00100C80(0);
    Battle1DDB40Object22* target20 = (Battle1DDB40Object22*)func_00100AC0(0x3F10, 0);

    if (target20 != 0)
    {
        target20 = (Battle1DDB40Object22*)func_004E0E60(target20);
    }

    ((Battle1DDB40Object22*)D_1B6650) = target20;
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

    Battle1DDB40Object28* target9 = self->unke0;

    if (target9 != 0)
    {
        target9->func_slot08(1);
    }

    self->unke0 = 0;

    for (s32 state3 = 0; state3 < 4; state3++)
    {
        s32 state = target->unk00[state3];

        if (state != 0)
        {
            func_00139928(state);
        }
    }

    s32 result2 = func_001DF580((Battle1DF580Object6*)self, state2);

    for (s32 p = 0; p < 3; p++)
    {
        func_0011ECD0(D_1B65F4);
    }

    Battle1DDB40Object29* target10 = self->unkc4;

    if (target10 != 0)
    {
        target10->func_slot08(1);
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

    D_1B61B4 = 0;
    D_1B65AC = 0;
    D_1B651C = 0;
    D_1B654C = 0;
    D_1B6548 = 0;
    (*(Battle1DDB40Object**)&D_1B65F8)->unk34c = self->unk1d4;
    ((LibRenderer*)g_renderer)->unk40ce = 1;
    ((LibRenderer*)g_renderer)->unk40cc = 0;
    D_1B65A0 = 0;

    if (((Battle1DDB40Object22*)D_1B6650) != 0)
    {
        ((Battle1DDB40Object22*)D_1B6650)->func_slot08(1);
    }

    ((Battle1DDB40Object22*)D_1B6650) = 0;
    func_001010D0(func_0010D8E0(), result2, 1);
}

struct Battle1DE5F0Object
{
    u8 unk00[0x10];
    s32 unk10;
};

extern u8 D_15BE00[];

void func_004D7590(void* object0, s16 value1);

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001DE5F0(Battle1DE5F0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk10 = (s32)D_15BE00;
        func_004D7590(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma inline_depth(6)
FieldActorCommandList::~FieldActorCommandList()
{
}
#pragma pop

/** Store the word at receiver offset 0x70. */
void func_001DE6B0(void* object, u32 value)
{
    WordSetterOwnertext_001DD3C0* receiver = (WordSetterOwnertext_001DD3C0*)object;
    receiver->unk70 = value;
}

struct Battle1DE6C0Object6;
struct Battle1DE6C0Object7;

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
    Battle1DE6C0Object6* unk68;

    Battle1DE6C0Object6* get_unk68() const
    {
        return unk68;
    }

};

struct Battle1DE6C0Object6
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
    u8 unk03;
    u8 unk04[0xA0];
    float unka4;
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
    Battle1DE6C0Object7* unk78;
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

struct Battle1DE6C0Object7
{
    u8 unk00[0x40];
    s32 unk40;
};

struct Battle1DE6C0Object2
{
    u8 unk00[0x90];
    s32 unk90;
};

void func_0010EA70(s32 value0, s32 value1, float value2, float value3);

extern void* D_1B65DC;

void func_004DD830(void* object0, s32 value1, void* object2);

void func_004D8AC0();

void func_004DCFF0(void* object0, s32 value1);

s32 func_0011DF00(s32 value0);

extern float D_1B6688;
extern float D_1B6690;

void func_001DE6C0(Battle1DE6C0Object5* self)
{
    s32 value3;
    float value1d0;
    float scale5;
    float scale2;
    float scale4;
    float scale6;
    float scale3;
    s32 value90;
    s32 value4;
    float scale7;
    float scale;

    do
    {
        value3 = ((Battle1DE6C0Object*)D_1B6468)->get_unk68()->unk03;
        ((Battle1DE6C0Object*)D_1B6468)->unk68->unk02 = value3;
        value1d0 = self->unk1d0;

        if (value3 & 0x2B)
        {
            self->unk1e4_bits.bit2 = 1;

            if (((Battle1DE6C0Object*)D_1B6468)->unk2c_bits.bit7 != 0)
            {
                scale5 = 1200.0f;
                scale2 = 300.0f;
            }
            else
            {
                scale5 = 220.0f;
                scale2 = 100.0f;
            }

            scale4 = value1d0;
            scale4 -= scale2 * ((Battle1DE6C0Object*)D_1B6468)->unk58;

            if (scale4 <= scale5)
            {
                scale4 = scale5;
            }
        }
        else
        {
            self->unk1e4_bits.bit2 = 0;

            if (((Battle1DE6C0Object*)D_1B6468)->unk2c_bits.bit7 != 0)
            {
                scale6 = 6500.0f;
                scale3 = 900.0f;
            }
            else
            {
                scale6 = 2000.0f;
                scale3 = 400.0f;
            }

            scale4 = value1d0 + scale3 * ((Battle1DE6C0Object*)D_1B6468)->unk58;

            if (!(scale4 < scale6))
            {
                scale4 = scale6;
            }
        }

        if (scale4 != self->unk1d0)
        {
            func_0010EA70(D_1B65F8, self->unk78->unk40, 515.0f, scale4);
            self->unk1d0 = scale4;
        }

        s32 count = self->unk04;
        func_004DD830(self->unk14, count, D_1B65DC);
        self->unk04++;
        func_004D8AC0();
        ((LibRenderer*)g_renderer)->begin_frame();
        value90 = (*(Battle1DE6C0Object2**)&D_1B6628)->unk90;

        if (value90 != 0)
        {
            vu0_multiply_matrix_output_first(self->unk120, (void*)(value90 + 0x300), (void*)(value90 + 0x2C0));
            ee_transpose_matrix(self->unk120, self->unk120);
        }

        g_update_list->update_nodes();
        func_00121FE0(0);
        func_0011ECD0(D_1B65F4);
        value4 = self->unk04;
        func_004DCFF0(self->unk14, value4);
        *(s32*)0x10000000 = 0;
        scale7 = func_0011DF00(D_1B65F0);

        if (!(scale7 <= 4.0f))
        {
            scale7 = 4.0f;
        }

        ((Battle1DE6C0Object*)D_1B6468)->unk58 = scale7;
        scale7 *= ((Battle1DE6C0Object*)D_1B6468)->unk68->unka4;
        scale = scale7;
        ((Battle1DE6C0Object*)D_1B6468)->unk54 = scale;
        D_1B6688 = scale;
        D_1B6690 = scale / 60.0f;
        g_field_runtime->rate = scale;
    } while (((Battle1DE6C0Object*)D_1B6468)->unk68->unk01 != 10);
}

struct Battle1DEA00Object5;
struct Battle1DEA00Object14;
struct Battle1DEA00Object11;

struct Battle1DEA00Object12
{
    u8 unk00[0x8];
    s32 unk08;
    u8 unk0c[0x8];
    void* unk14;
    u8 unk18[0x44];
    s32 unk5c;
    u8 unk60[0x18];
    Battle1DEA00Object11* unk78;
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

struct Battle1DEA00Object11
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0x30];
    s32 unk40;
};

extern s32 D_1B648C;
extern s8 D_1B6518;

void func_001F2530();

extern u8 D_50CE00[];
extern u8 D_10000[];

void func_001F25D0(s32 value0);

s32 func_0010CAA0(s32 value0);

s32 func_00100B00(u32 value0, s32 value1);

void* func_001DD8D0(Battle1DD8D0Object* self);

s32 func_00220C10(void* object0);

s32 func_00465F20(s32 value0, u16 value1, u16 value2, float value3, float value4, float value5);

void func_004D66B0(void* object0, s32 value1);

void func_00220A60(void* object0, void* object1);

void func_001DD4D0(s32 value0, s32 value1, s32 value2);

extern s32 D_1B6624;

s32 func_0024F580(void* object0, void* object1);

void func_0010DB10(s32 value0, s32 value1);

struct Battle1E0E20Object3;

void* func_001E0E20(Battle1E0E20Object3* self, s32 value);

void func_0026A760();

void func_0026CCA0();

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
 * @brief Clear the battle object and several of the overlay's globals, then set it up.
 * @param self Battle object.
 */
void func_001DEA00(Battle1DEA00Object12* self)
{
    s32 order[8];
    func_00121FE0(0);
    func_00100C80(0);
    D_1B648C = 0;
    D_1B65A8 = 0;
    D_1B659C = 0;
    D_1B6518 = 0;
    D_1B6684 = 0;
    memset((void*)self, 0, 0x1F0);
    func_0011ECD0(D_1B65F4);
    func_001F2530();
    s32 size = (s32)D_10000 + 0x1000;
    s32 end = (s32)D_50CE00 + size;
    self->unk08 = 0x2000000 - ((s32)end + 0x1000);
    D_1B6690 = 1.0f / 60.0f;
    D_1B6688 = 1.0f;
    self->unk1d4 = (*(Battle1DEA00Object**)&D_1B65F8)->unk34c;
    (*(Battle1DEA00Object**)&D_1B65F8)->unk34c = 0.707f;
    self->unk14 = (void*)(*(s32*)&D_1B6650);
    resident_input_attach_display((ResidentInputSystem*)D_1B65F0, (void*)self->unk14, 1);
    func_001F25D0(0x6000);
Battle1DEA00Object3* target7;
s32 k;
s32* entries;
entries = order;
k = 0;
order[7] = 7;
order[6] = 6;
order[5] = 5;
order[4] = 4;
order[3] = 3;
order[2] = 2;
order[1] = 1;
order[0] = 0;

    for (; k < 0x4A; k++)
    {
        s32 index;

        if (k & 1)
        {
            index = func_0010CAA0(8);
        }
        else
        {
            index = battle_random() & 7;
        }

        swap(order[2], order[index]);
    }

    s32 result = func_00100B00(func_0010CAA0(0x20) * 0x10 + 0x528, 0);
    target7 = (Battle1DEA00Object3*)(result + func_0010CAA0(0x40) * 0x10);
    memset((void*)target7, 0, 280);
    func_00121FE0(0);
    self->unk5c = result;

    for (s32 i = 0; i < 8; i++)
    {
        switch (entries[i])
        {
            case 0:
                void* result4 = (void*)func_00100AC0(0x9C, 0);

                if (result4 != 0)
                {
                    result4 = func_001DD8D0((Battle1DD8D0Object*)result4);
                }

                self->unkf8 = (s32)result4;
                break;
            case 1:
                Battle1DEA00Object4* target3 = (Battle1DEA00Object4*)func_00100AC0(120, 0);

                if (target3 != 0)
                {
                    target3 = (Battle1DEA00Object4*)func_00220C10(target3);
                }

                ((Battle1DEA00Object4*)D_1B6468) = target3;
                break;
            case 2:
                Battle1DEA00Object5* target = new (0) Battle1DEA00Object5;

                self->unkd4 = target;
                break;
            case 3:
                u16 width;
                u16 height;

                if (*(u8*)((u8*)func_0010D8E0() + 0x15C84) != 0)
                {
                    width = 0x100;
                    height = 0x60;
                }
                else
                {
                    width = 0;
                    height = 0;
                }

                Battle1DEA00Object6* target4 = (Battle1DEA00Object6*)func_00100AC0(0x604, 0);

                if (target4 != 0)
                {
                    target4 = (Battle1DEA00Object6*)func_00465F20((s32)target4, width, height, 640.0f, 448.0f, 1.8f);
                }

                g_field_runtime = (FieldRuntime*)target4;
                break;
            case 5:
                self->unkdc = func_00100B00((((i + resident_next_random_word()) & 0xF) + 0x2000) * 4, 0);
                break;
            case 6:
                func_004D66B0(g_update_list, 0x2EE0);
                break;
        }
    }

    func_00121FE0(0);
    func_00220A60(((Battle1DEA00Object4*)D_1B6468), self);
    ((Battle1DEA00Object4*)D_1B6468)->unk68 = target7;
    g_field_runtime->character_names = (FieldCharacterNames*)self->unkd4;
    g_field_runtime->rate = D_1B6688;
    g_update_list->append_node((void*)self->unkf8, -1);

    if (((Battle1DEA00Object4*)D_1B6468)->unk04->unk24_bits.bit5 != 0)
    {
        func_001DD4D0(self->unkf8, 0, 1);
        func_001DD4D0(self->unkf8, 1, 1);
    }
    else
    {
        func_001DD4D0(self->unkf8, 0, 0);
        func_001DD4D0(self->unkf8, 1, 0);
    }

    if (*(u8*)((u8*)func_00101440(func_00101290(func_0010D8E0()), 1) + 0x18C) != 0)
    {
        target7->unk08_bits.bit0 = 1;
    }
    else
    {
        target7->unk08_bits.bit0 = 0;
    }

    target7->unka8 = 50.0f;
    target7->unka4 = 1.0f;
    target7->unk01 = 0;
    target7->unk07_bits.bit0 = 3;
    func_004DAFE0((*(Battle1DEA00Object8**)&D_1B6628), 0, 0, 0, 0, 2, 0xFFFFFF);
    ((LibRenderer*)g_renderer)->manager = (LibDisplayManager*)(*(Battle1DEA00Object8**)&D_1B6628);
    ((LibRenderer*)g_renderer)->light_list = (LibLightList*)(*(Battle1DEA00Object10**)&D_1B6624);
    (*(Battle1DEA00Object10**)&D_1B6624)->unk360 = (*(Battle1DEA00Object8**)&D_1B6628);
    func_001F25D0(0x6000);
    Battle1DEA00Object11* target5 = (Battle1DEA00Object11*)func_00100AC0(0x240, 0);

    if (target5 != 0)
    {
        target5 = (Battle1DEA00Object11*)func_0024F580(target5, self->unk14);
    }

    self->unk78 = target5;
    Battle1DEA00Object11* target2 = self->unk78;
    target2->unk0f |= 4;
    g_update_list->append_node(self->unk78, -1);
    (*(Battle1DEA00Object8**)&D_1B6628)->func_slot24(self->unk78->unk40, -1);
    (*(Battle1DEA00Object8**)&D_1B6628)->unk90 = self->unk78->unk40;
    func_0010EA70((s32)(*(Battle1DEA00Object**)&D_1B65F8), self->unk78->unk40, 515.0f, 2000.0f);
    self->unk1d8 = 0x7FFF;
    self->unk1dc = self->unk1d8;
    func_0010DB10((s32)(*(Battle1DEA00Object**)&D_1B65F8), self->unk1d8);
    func_001F25D0(0x6000);
    void* result2 = (void*)func_00100AC0(0x44, 0);

    if (result2 != 0)
    {
        result2 = func_001E0E20((Battle1E0E20Object3*)result2, (s32)self);
    }

    func_00121FE0(0);
    g_update_list->append_node(result2, -1);
    func_0026A760();
    func_0026CCA0();
    *(s32*)0x10000010 = 0x83;
    *(s32*)0x10000000 = 0;
}

void func_001DEA00(Battle1DEA00Object12* self);

void func_001DE6C0(Battle1DE6C0Object5* self);

void func_001DDB40(Battle1DDB40Object30* self);

/**
 * @brief Set the battle object up again: clear it, then run the two setup steps after that.
 * @param self Battle object.
 */
void func_001DF060(void* self)
{
    func_001DEA00((Battle1DEA00Object12*)self);
    func_001DE6C0((Battle1DE6C0Object5*)self);
    func_001DDB40((Battle1DDB40Object30*)self);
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

s32 func_00139700(s32 value0, s32 value1);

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

s32 func_001DF0A0(Battle1DF0A0Object2* self, u32 value, s32 value2, Battle1DF0A0Object* object)
{
    u32* blocks = (u32*)object;
    u32 smallest = (self->unk08 >> 0xD) + 0x7F & ~0x7F;

    if (value < smallest)
    {
        value = smallest;
    }

    value += value2 * func_0010CAA0(4);
    s32 address = self->unk08;
    s32 step = address >> 1;

    while (step > 0x80)
    {
        s32 block = func_00139700(0x100, address);

        if (block != 0)
        {
            func_00139928(block);
            address += step;
        }
        else
        {
            address -= step;
            step >>= 1;
        }
    }

    address -= value + 0x4000;

    if (address < 0)
    {
        return 0;
    }

    s32 reserve = func_00139700(value2, address);
    func_00121FE0(0);

    if (reserve == 0)
    {
        return 0;
    }

    s32 count;
    s32 limit = block_limit(self, value);
    u32* next = blocks;
    count = 0;

    if (0 < limit)
    {
        do
        {
            *next = func_00139700(value2, value);

            if (*next == 0)
            {
                break;
            }

            count++;
            next++;
        } while (count < limit);
    }

    if (count == 0)
    {
        func_00139928(reserve);
        return 0;
    }

    func_00121FE0(0);
    s32 best = 0;
    u32 highest = 0;
    u32* entry = blocks;

    for (s32 j = 0; j < count; j++, entry++)
    {
        if (highest < *entry)
        {
            highest = *entry;
            best = j;
        }
    }

    s32 result = blocks[best];
    blocks[best] = reserve;

    for (s32 i = 0; i < count; i++, blocks++)
    {
        func_00139928(*blocks);
    }

    func_00121FE0(0);
    func_001F25D0(0x6000);
    return result;
}

struct Battle1DF2F0Object
{
    u8 unk00[0x8];
    u32 unk08;
    u8 unk0c[0xD0];
    void* unkdc;
};

struct Battle1DF2F0Object2
{
    u8 unk00[0x800];
};

s32 func_001DF0A0(Battle1DF0A0Object2* self, u32 value, s32 value2, Battle1DF0A0Object* object);

/**
 * @brief Allocate a block with func_001DF0A0, using a table on the stack when the size is large.
 * @param self Object that holds the heap size and a block table.
 * @param value Size in bytes.
 * @param value2 Alignment.
 * @return The block, or zero.
 */
s32 func_001DF2F0(Battle1DF2F0Object* self, u32 value, s32 value2)
{
    Battle1DF2F0Object2 data;

    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < value)
    {
        return func_001DF0A0((Battle1DF0A0Object2*)self, value, value2, (Battle1DF0A0Object*)&data);
    }

    return func_001DF0A0((Battle1DF0A0Object2*)self, value, value2, (Battle1DF0A0Object*)self->unkdc);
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
 * @param self Object that holds the heap size.
 * @param value Size in bytes, raised to a minimum.
 * @param value2 Alignment.
 * @param object Table for the trial blocks.
 * @return The block, or zero.
 */
s32 func_001DF340(Battle1DF340Object2* self, u32 value, s32 value2, Battle1DF340Object* object)
{
    u32 state9 = value;
    u32* self2 = (u32*)object;
    s32 state4;
    func_001F25D0(0x6000);
    u32 state6 = (self->unk08 >> 0xD) + 0x7F & ~0x7F;

    if (state9 < state6)
    {
        state9 = state6;
    }

    u32 state5 = state9;
    state5 += value2 * (battle_random() & 3);
    s32 state3 = ((self->unk08 >> 9) + 0x7F & ~0x7F) < state5 ? 0x200 : 0x2000;

    u32* next = self2;
    state4 = 0;

    if (0 < state3)
    {

        do
        {
            *next = (s32)memalign(value2, state5);

            if (*next == 0)
            {
                break;
            }

            state4++;
            next++;
        } while (state4 < state3);
    }

    if (state4 == 0)
    {
        return 0;
    }

    FlushCache(0);
    s32 state2 = 0;
    u32 state8 = -1;

    u32* entry = self2;

    for (s32 j = 0; j < state4; j++, entry++)
    {
        if (*entry < state8)
        {
            state8 = *entry;
            state2 = j;
        }
    }

    s32 state = self2[state2];

    for (s32 i = 0; i < state4; i++)
    {
        if (i != state2)
        {
            free((void*)(self2[i]));
        }
    }

    FlushCache(0);
    func_001F25D0(0x6000);
    return state;
}

struct Battle1DF530Object
{
    u8 unk00[0x8];
    u32 unk08;
    u8 unk0c[0xD0];
    void* unkdc;
};

struct Battle1DF530Object2
{
    u8 unk00[0x800];
};

s32 func_001DF340(Battle1DF340Object2* self, u32 value, s32 value2, Battle1DF340Object* object);

/**
 * @brief Allocate a block at the lowest address, using a table on the stack when the size is large.
 * @param self Object that holds the heap size and a block table.
 * @param value Size in bytes.
 * @param value2 Alignment.
 * @return The block, or zero.
 */
s32 func_001DF530(Battle1DF530Object* self, u32 value, s32 value2)
{
    Battle1DF530Object2 data;

    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < value)
    {
        return func_001DF340((Battle1DF340Object2*)self, value, value2, (Battle1DF340Object*)&data);
    }

    return func_001DF340((Battle1DF340Object2*)self, value, value2, (Battle1DF340Object*)self->unkdc);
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

struct Battle1DF2F0Object;

s32 func_001DF2F0(Battle1DF2F0Object* self, u32 value, s32 value2);

s32 func_001DF580(Battle1DF580Object6* self, u8 value)
{
    s32 copies[9];
    s32 count = self->count;
    Battle1DF580Entry* entry = self->entries;
    func_001F2530();

    for (s32 i = 0; i < count; i++, entry++)
    {
        copies[i] = func_001DF530((Battle1DF530Object*)self, entry->size, 0x80);

        if (copies[i] != 0)
        {
            memcpy((void*)copies[i], (void*)entry->data, entry->size);
        }
    }

    entry = self->entries;

    for (s32 k = 0; k < count; k++, entry++)
    {
        if (copies[k] != 0)
        {
            func_00139928((s32)entry->data);
        }
    }

    s32 m;
    Battle1DF580Object4* list;
    void* data;
    entry = self->entries;
    list = (Battle1DF580Object4*)func_00101440(func_00101290(func_0010D8E0()), 6);
    entry++;

    for (m = 1; m < count; m++, entry++)
    {
        if (copies[m] != 0)
        {
            func_001F2530();
            data = (void*)func_001DF2F0((Battle1DF2F0Object*)self, entry->size, 0x80);
            memcpy((void*)data, (void*)copies[m], entry->size);
        }
        else
        {
            data = entry->data;
        }

        u8 kind = entry->kind;
        u8 flag = entry->flags;
        list->slots[list->count].data = data;
        list->slots[list->count].flag = flag;
        list->slots[list->count].kind = kind;
        list->count++;
    }

    for (s32 j = 1; j < count; j++)
    {
        if (copies[j] != 0)
        {
            func_00139928(copies[j]);
        }
    }

    list->unk17e4 = value;
    return copies[0];
}

struct Battle1DF7C0Object;
struct Battle1DF7C0Object3;

struct Battle1DF7C0Object5
{
    u8 unk00[0x2C];
    Battle1DF7C0Object* unk2c;
};

struct Battle1DF7C0Object
{
    u8 unk00[0xD8];
    s32 unkd8;
};

struct Battle1DF7C0Object2
{
    u8 unk00[0x68];
    Battle1DF7C0Object3* unk68;
};

struct Battle1DF7C0Object3
{
    u8 unk00[0x98];
    s32 unk98;
    u8 unk9c[0x64];
    s32 unk100;
};

s32 func_0011DF70(s32 value0);

extern u8 D_3DC300[];

s32 func_004654A0(void* object0, void* object1);

struct Battle1F3440Object;

void* func_001F3440(Battle1F3440Object* self);

struct Battle1EE070Object8;

struct Battle1EE070Object9;

void* func_001EE070(Battle1EE070Object8* self, Battle1EE070Object9* object);

void func_001DF7C0(Battle1DF7C0Object5* self)
{
    s32 state;
    Battle1DF7C0Object* target = self->unk2c;
    void* result2 = 0;

    if (*(s32*)0x10000000 & 1)
    {
        result2 = (void*)func_00100B00(30, 0);
    }
    else if (func_0011DF70(D_1B65F0) & 1)
    {
        result2 = (void*)func_00100B00(0xC3, 0);
    }
    else if (state & 1)
    {
        result2 = (void*)func_00100B00(0x76, 0);
    }

    Battle1DF7C0Object3* target2 = ((Battle1DF7C0Object2*)D_1B6468)->unk68;
    target2->unk100 = func_004654A0(g_field_runtime, D_3DC300);
    void* result3 = (void*)func_00100AC0(0x40, 0);

    if (result3 != 0)
    {
        result3 = (void*)func_001F3440((Battle1F3440Object*)result3);
    }

    target->unkd8 = (s32)result3;
    g_update_list->append_node((void*)target->unkd8, -1);
    Battle1DF7C0Object3* target3 = ((Battle1DF7C0Object2*)D_1B6468)->unk68;
    s32 result = func_0011DF70(D_1B65F0);
    target3->unk98 = func_00100B00(((result + resident_next_random_word()) & 0x7F) << 5, 0);
    void* result4 = (void*)func_00100AC0(0x4E0, 0);

    if (result4 != 0)
    {
        result4 = (void*)func_001EE070((Battle1EE070Object8*)result4, (Battle1EE070Object9*)target);
    }

    g_update_list->append_node(result4, -1);
    func_00100B40(result2);
}

struct Battle1DF930Object;
class Battle1DF930Object11;
struct Battle1DF930Object18;

struct Battle1DF930Object13
{
    u8 unk00[0x2C];
    Battle1DF930Object* unk2c;
    u8 unk30[0x8];
    Battle1DF930Object11* unk38;
    u8 unk3c[0x3];
    u8 unk3f;
    u8 unk40;
};

struct Battle1DF930Object
{
    u8 unk00[0xB0];
    Battle1DF930Object11* unkb0;
    u8 unkb4[0x2C];
    Battle1DF930Object11* unke0;
};

struct Battle1DF930Object10
{
    u8 unk00[0x68];
    Battle1DF930Object18* unk68;
};

class Battle1DF930Object11
{
public:
    u8 unk00[0x54];

    virtual void func_slot08(s32 value0);
};

struct Battle1DF930Object18
{
    u8 unk00[0x88];
    s32 unk88;
    u8 unk8c[0x54];
    s32 unke0[4];
};

extern u8 D_3DC490[8][4];

void func_001138B0(Battle1DF930Object11* heap, s32 value1, u32 size);

void func_00113AB0(Battle1DF930Object11* heap, s32 value1, u32 size);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Get how much memory a heap needs, with its header and the space to align it.
 * @param offset Extra bytes in front of it.
 * @param size Size of the heap.
 * @return The number of bytes.
 */
static inline s32 get_block_size(s32 offset, s32 size)
{
    return (s32)((u8*)(size + 0x830 + offset) + 0x80);
}

/**
 * @brief Get the address of the 0x20 bytes in front of the aligned data that follows a header.
 * @param address Address of the header.
 * @return The address.
 */
static inline s32 get_header(s32 address)
{
    return (((s32)((u8*)address + 0x20) + 0xF) & ~0xF) - 0x20;
}

void func_001DF930(Battle1DF930Object13* self)
{
    Battle1DF930Object* target = self->unk2c;
    func_001F2530();
    func_001F25D0(0x6000);
    bool loaded = false;

    for (u32 i = 0; i < 8; i++)
    {
        s32 buffers[4];
        s32 headers[4];
        s32 sizes[4];

        for (s32 c = 3; c >= 0; c--)
        {
            buffers[c] = 0;
            headers[c] = 0;
        }

        bool failed = false;

        for (s32 j = 0; j < 4; j++)
        {
            s32 kind = D_3DC490[i][j];

            if (kind == 0)
            {
                break;
            }

            sizes[j] = kind << 20;

            if (j == 0)
            {
                sizes[j] += 0x140000;

                if (self->unk3f != 0)
                {
                    sizes[j] += 0x120000;
                }
            }

            s32 size;

            if (func_0010CAA0(2) != 0)
            {
                size = get_block_size(((func_0011DF70(D_1B65F0) + resident_next_random_word()) & 0x7F) << 6, sizes[j]);
            }
            else
            {
                size = get_block_size(((*(s32*)0x10000000 + battle_random()) & 0x7F) << 6, sizes[j]);
            }

            s32 buffer = func_001DF530((Battle1DF530Object*)target, size, 0x80);

            if (buffer != 0)
            {
                buffers[j] = buffer;
                headers[j] = buffer + (func_0010CAA0(0x40) << 5);
            }
            else
            {
                failed = true;
                break;
            }
        }

        if (!failed)
        {
            bool first = true;

            for (s32 k = 3; k >= 0; k--)
            {
                if (buffers[k] != 0)
                {
                    if (first)
                    {
                        func_001138B0(self->unk38, get_header(headers[k]), sizes[k]);
                        first = false;
                    }
                    else
                    {
                        func_00113AB0(self->unk38, get_header(headers[k]), sizes[k]);
                    }

                    ((Battle1DF930Object10*)D_1B6468)->unk68->unke0[k] = buffers[k];
                }
            }

            func_00100C80((s32)self->unk38);
            (*(Battle1DF930Object11**)&D_1B65A8) = self->unk38;
            loaded = true;
            (*(Battle1DF930Object11**)&D_1B659C) = self->unk38;
            target->unke0 = self->unk38;
            break;
        }

        for (s32 m = 0; m < 4; m++)
        {
            if (buffers[m] != 0)
            {
                func_00139928(buffers[m]);
                buffers[m] = 0;
            }
        }
    }

    if (!loaded)
    {
        if (self->unk38 != 0)
        {
            self->unk38->func_slot08(1);
        }

        self->unk38 = 0;
        (*(Battle1DF930Object11**)&D_1B65A8) = 0;
        (*(Battle1DF930Object11**)&D_1B659C) = 0;
    }

    target->unkb0 = *(Battle1DF930Object11**)(func_00101440(func_00101290(func_0010D8E0()), 5) + 0x8B4);
    Battle1DF930Object11* heap = target->unkb0;
    s32 size;

    if (self->unk40 != 0)
    {
        size = 0x60000;
    }
    else if (self->unk3f != 0)
    {
        size = 0xA8000;
    }
    else
    {
        size = 0x180000;
    }

    s32 buffer = func_001DF530((Battle1DF530Object*)target, get_block_size((func_0010CAA0(0x80)) << 6, size + 0x50000), 0x80);

    if (buffer != 0)
    {
        func_00113AB0(heap, get_header(buffer + (func_0010CAA0(0x40) << 5)), size + 0x50000);
        (*(Battle1DF930Object11**)&D_1B6684) = heap;
    }
    else
    {
        if (self->unk38 != 0)
        {
            (*(Battle1DF930Object11**)&D_1B6684) = self->unk38;
        }
        else
        {
            (*(Battle1DF930Object11**)&D_1B6684) = 0;
        }

        target->unkb0 = 0;
    }

    ((Battle1DF930Object10*)D_1B6468)->unk68->unk88 = buffer;
    func_001F2530();
}
#pragma pop

struct Battle1DFDF0Object2;

struct Battle1DFDF0Object
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
    u8 unk20[0xC];
    Battle1DFDF0Object2* unk2c;
    u8 unk30[0x8];
    s32 unk38;
    u8 unk3c;
};

struct Battle1DFDF0Object2
{
    u8 unk00[0xC];
    u32 unk0c;
};

extern s32 D_1B65E4;

s32 func_0011C8C0(s32 value0, s32 value1);

s32 func_001135B0(s32 value0, s32 value1);

// TODO: These are methods of LibBattleSetup, but its u8 arguments do not match the calls here.
s32 func_003F4AD0(void* object0, s32 value1);

void func_003F4BC0(void* object0, s32 value1, u32 value2, s32 value3);

u8 func_001DFDF0(Battle1DFDF0Object* self)
{
    bool state;
    Battle1DFDF0Object2* target;
    void* state2;
    u32 state6;
    bool state3;
    s32 state5;
    void* result2;
    s32 state4;
    s32 result;

    if (self->unk38 == 0 || self->unk3c != 0)
    {
        self->unk18 = 0;
        self->unk1c = 0;
        return 1;
    }

    target = self->unk2c;
    state2 = (void*)(func_00101440(func_00101290(func_0010D8E0()), 6) + 4);
    state = 0;
    func_001F2530();

    switch (self->unk18)
    {
        case 0:
            self->unk1c = 1;
            self->unk18++;
        case 1:
            state6 = 0;
            state3 = 1;

            do
            {
                state5 = self->unk1c;

                if (state5 < 0x1A)
                {
                    while (1)
                    {
                        result2 = (void*)(s32)((LibBattleSetup*)state2)->get_file_buffer(state5);

                        if (result2 != 0)
                        {
                            if (state5 == 0x19)
                            {
                                state4 = 0x9C000;
                            }
                            else
                            {
                                s32 id = ((LibBattleSetup*)state2)->get_file_key(state5);
                                state4 = func_0011C8C0(D_1B65E4, id);
                            }

                            if (target->unk0c + state4 > 0x6C0000)
                            {
                                state = 1;
                            }
                            else
                            {
                                state6 += state4;

                                if (!state3)
                                {
                                    if (state6 <= 0x100000)
                                    {
                                        goto block_21;
                                    }

                                    goto block_25;
                                }

                            block_21:
                                result = func_001135B0(self->unk38, state4 + 0x80);
                                func_00121FE0(0);

                                if (result != 0)
                                {
                                    memcpy((void*)((result + 0x7F) & ~0x7F), (void*)result2, state4);
                                    func_003F4BC0(state2, state5, result, 1);
                                    func_00100B40(result2);
                                    state3 = 0;
                                    target->unk0c += state4;
                                }

                                self->unk1c = state5 + 1;
                                goto block_24;
                            }

                            break;
                        }

                    block_24:
                        state5++;

                        if (state5 >= 0x1A)
                        {
                            goto block_25;
                        }
                    }

                    break;
                }

            block_25:

                if (state5 >= 0x1A)
                {
                    state = 1;
                    break;
                }
            } while (state6 <= 0x100000);

            break;
    }

    if (state)
    {
        self->unk3c = 1;
        self->unk18 = 0;
        self->unk1c = 0;
    }

    func_001F2530();
    return state;
}

struct Battle1E0050Object4;
struct Battle1E0050Object3;

struct Battle1E0050Object2
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
    u8 unk20[0x4];
    s32 unk24;
    s32 unk28;
    Battle1E0050Object3* unk2c;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x5];
    u8 unk3d;
    u8 unk3e;
    s8 unk3f;
    s8 unk40;
};

struct Battle1E0050Object
{
    u8 unk00[0x790];
    Battle1E0050Object4* unk790;
};

struct Battle1E0050Object4
{
    u8 unk00[0xD0];
    s32 unkd0;
};

struct Battle1E0050Object3
{
    u8 unk00[0x54];
    s32 unk54[1];
};

void func_003F4BF0(void* object0);

bool func_001E0050(Battle1E0050Object2* self)
{
    Battle1E0050Object3* target2;
    Battle1E0050Object* target;
    bool state;
    s32 value18;
    s32 valued0;
    u32 state6;
    bool state5;
    s32 j;
    void* result;
    u32 state2;
    s32 result2;
    s32 i;
    u32 state7;
    bool state3;
    s32 k;
    s32 result3;
    u32 state4;
    s32 result4;
    s32 value30;
    target2 = self->unk2c;
    target = (Battle1E0050Object*)(func_00101440(func_00101290(func_0010D8E0()), 6) + 4);
    state = 0;
    func_001F2530();
    value18 = self->unk18;

    switch (value18)
    {
        case 0:
            func_003F4BF0(target);
            valued0 = target->unk790->unkd0;

            if (func_0011C8C0(D_1B65E4, ((LibBattleSetup*)target)->get_file_key(2)) >= 0x139000 || valued0 == 0x56)
            {
                if (valued0 == 0x162)
                {
                    self->unk40 = 1;
                }

                self->unk3f = 1;
            }

            self->unk18++;
        case 1:
            state6 = 0;
            state5 = 1;

            do
            {
                for (j = self->unk1c; j < 0x1A; j++)
                {
                    result = (void*)(s32)((LibBattleSetup*)target)->get_file_buffer(j);

                    if (result != 0)
                    {
                        if (j == 0x19)
                        {
                            state2 = 0x9C000;
                        }
                        else
                        {
                            result4 = ((LibBattleSetup*)target)->get_file_key(j);
                                state2 = func_0011C8C0(D_1B65E4, result4);
                        }

                        state6 += state2;

                        if (state5 || state6 <= 0x100000)
                        {
                            func_001F2530();
                            result2 = func_001DF530((Battle1DF530Object*)target2, state2, 0x80);
                            memcpy((void*)result2, (void*)result, state2);
                            func_003F4BC0(target, j, result2, 1);
                            func_00100B40(result);

                            if (j == 0)
                            {
                                self->unk3d = 1;
                                self->unk24 = ((LibBattleSetup*)target)->get_file_key(j);
                            }
                            else if (j == 0x18)
                            {
                                self->unk3e = 1;
                                self->unk28 = ((LibBattleSetup*)target)->get_file_key(j);
                            }

                            state5 = 0;
                            self->unk1c = j + 1;
                            goto block_28;
                        }

                        break;
                    }

                block_28:
                    ;
                }

                if (j >= 0x1A)
                {
                    self->unk18++;
                    break;
                }
            } while (state6 <= 0x100000);

            break;
        case 2:
            self->unk18 = value18 + 1;
        case 3:
            if (self->unk3d != 0)
            {
                self->unk30 = func_001DF2F0((Battle1DF2F0Object*)target2, func_0011C8C0(D_1B65E4, self->unk24), 0x80);
            }

            if (self->unk3e != 0)
            {
                self->unk34 = func_001DF2F0((Battle1DF2F0Object*)target2, func_0011C8C0(D_1B65E4, self->unk28), 0x80);
            }

            for (i = 0; i < 2; i++)
            {
                target2->unk54[i] = func_001DF2F0((Battle1DF2F0Object*)target2, 0x21000, 0x80);
            }

            self->unk1c = 0x19;
            self->unk18++;
            break;
        case 4:
            state7 = 0;
            state3 = 1;

            do
            {
                for (k = self->unk1c; k >= 0; k--)
                {
                    result3 = (s32)((LibBattleSetup*)target)->get_file_buffer(k);

                    if (result3 != 0)
                    {
                        if (k == 0x19)
                        {
                            state4 = 0x9C000;
                        }
                        else
                        {
                            result4 = ((LibBattleSetup*)target)->get_file_key(k);
                            state4 = func_0011C8C0(D_1B65E4, result4);
                        }

                        state7 += state4;

                        if (state3 || state7 <= 0x100000)
                        {
                            if (self->unk3d != 0 && k == 0)
                            {
                                value30 = self->unk30;
                            }
                            else if (self->unk3e != 0 && k == 0x18)
                            {
                                value30 = self->unk34;
                            }
                            else
                            {
                                value30 = func_001DF2F0((Battle1DF2F0Object*)target2, state4, 0x80);
                            }

                            memcpy((void*)value30, (void*)result3, state4);
                            func_003F4BC0(target, k, value30, 1);
                            func_00139928(result3);
                            state3 = 0;
                            self->unk1c = k - 1;
                            goto block_64;
                        }

                        break;
                    }

                block_64:
                    ;
                }

                if (k <= -1)
                {
                    self->unk18 = 0;
                    state = 1;
                    self->unk1c = 0;
                    break;
                }
            } while (state7 <= 0x100000);

            break;
    }

    func_001F2530();
    return state;
}

struct Battle1E0520Object;
struct Battle1E0520Object3;
struct Battle1E0520Object18;
class Battle1E0520Object9;
struct Battle1E0520Object10;
struct Battle1E0520Object12;
struct Battle1E0520Object13;
struct Battle1E0520Object14;

struct Battle1E0520Object16
{
    u8 unk00[0x2C];
    Battle1E0520Object* unk2c;
    u8 unk30[0x8];
    s32 unk38;
};

struct Battle1E0520Object
{
    u8 unk00[0x60];
    Battle1E0520Object12* unk60;
    s32 unk64;
    s32 unk68;
    s32 unk6c;
    Battle1E0520Object9* unk70;
    Battle1E0520Object10* unk74;
    u8 unk78[0x4];
    Battle1E0520Object14* unk7c;
    u8 unk80[0x34];
    s32 unkb4;
    s32 unkb8;
    u8 unkbc[0xC];
    LibContainer* unkc8[19];
    Battle1E0520Object13* unk114;
};

struct Battle1E0520Object2
{
    u8 unk00[0x18];
    Battle1E0520Object18* unk18;
    u8 unk1c[0x4C];
    Battle1E0520Object3* unk68;
};

struct Battle1E0520Object3
{
    u8 unk00[0x56];
    s16 unk56;
    s16 unk58;
    u16 unk5a;
    s16 unk5c;
    s16 unk5e;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 unk66[0x26];
    s32 unk8c;
    s32 unk90;
    s32 unk94;
};

struct Battle1E0520Object18
{
    u8 unk00[0x78];
    void* unk78;
};

struct Battle1E0520Object5
{
    u8 unk00[0x12E0];
    u16 unk12e0;
    u8 unk12e2[0x298A];
    s16 unk3c6c;
    s16 unk3c6e;
};

struct Battle1E0520Object17
{
    s32 unk00;
    s32 unk04;
    float unk08;
    float unk0c;
};

class Battle1E0520Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0);

    u8 unk04[0x274];
    float unk278;
    u8 unk27c[0x14];
    float unk290;
    float unk294;
    float unk298;
    float unk29c;
    float unk2a0;
    float unk2a4;
    float unk2a8;
    float unk2ac;
    u8 unk2b0[0x118];
    s32 unk3c8;
    s32 unk3cc;
    u8 unk3d0[0x1];
    s8 unk3d1;
};

struct Battle1E0520Object8
{
    u8 unk00[0x382];
    s8 unk382;
};

class Battle1E0520Object9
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

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30(s32 value0);
};

struct Battle1E0520Object10
{
    u8 unk00[0x14];
    Battle1E0520Object9* unk14;
};

struct Battle1E0520Object12
{
    u8 unk00[0xF];
    u8 unk0f;
};

struct Battle1E0520Object14
{
    u8 unk00[0xF];
    u8 unk0f;
};

void func_002446A0(void* object0, void* object1, void* value2);

extern Battle1E0520Object7* D_1B6654;

void func_0045F5E0();

s32 func_00273500(void* object0);

s32 func_00272100(void* object0);

s32 func_002650C0(void* object0);

s32 func_00257F40(void* object0);

s32 func_002591A0(void* object0, void* value1);

s32 func_00244460(void* object0);

s32 func_00262A60(void* object0);

s32 func_00264F40(void* object0, s32 value1);

s32 func_002594B0(void* object0);

s32 func_00113E40(void* object0);

extern s32 D_3DC480[];
extern s8 D_1B646C[8];
extern u8 D_1B6090[8];

void func_004C6510(float value0, float value1, float value2, void* object3, s32 value4, s32 value5, s32 value6);

// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
struct Battle1E0520Object13
{
    s32 unk00;
    s32 unk04;
    s32 unk08;

    Battle1E0520Object13()
    {
        unk00 = 0;
        unk08 = 0;
        unk04 = 0;
    }

    ~Battle1E0520Object13();
};

/**
 * @brief Set an object's two bounding corners.
 * @param object Object.
 * @param left Smallest X.
 * @param top Smallest Y.
 * @param near Smallest Z.
 * @param right Largest X.
 * @param bottom Largest Y.
 * @param far Largest Z.
 */
static inline void set_bounds(Battle1E0520Object7* object, float left, float top, float near, float right, float bottom, float far)
{
    object->unk290 = left;
    object->unk294 = top;
    object->unk298 = near;
    object->unk29c = 1.0f;
    object->unk2a0 = right;
    object->unk2a4 = bottom;
    object->unk2a8 = far;
    object->unk2ac = 1.0f;
}

/**
 * @brief Set an object's two colours.
 * @param object Object.
 * @param first First colour.
 * @param second Second colour.
 */
static inline void set_colors(Battle1E0520Object7* object, s32 first, s32 second)
{
    object->unk3c8 = first;
    object->unk3cc = second;
}

void func_001E0520(Battle1E0520Object16* self)
{
    Battle1E0520Object17 data;
    Battle1E0520Object* target10 = self->unk2c;
    Battle1E0520Object3* target9 = ((Battle1E0520Object2*)D_1B6468)->unk68;
    func_001F2530();
    func_001F25D0(0x6000);
    func_002446A0(((Battle1E0520Object2*)D_1B6468)->unk18->unk78, ((LibRenderer*)g_renderer), ((Battle1E0520Object5*)D_1B6650));
    target9->unk56 = 0xC00;
    target9->unk58 = 0x3FF0;
    target9->unk5e = 0x1000;
    target9->unk60 = 0x3FEC;
    target9->unk62 = 0x1400;
    target9->unk64 = 0x3FEC;

    if (*(u8*)((u8*)func_0010D8E0() + 0x15C84) != 0)
    {
        target9->unk5a = g_field_runtime->unk5fc;
    }
    else
    {
        target9->unk5a = ((((Battle1E0520Object5*)D_1B6650)->unk12e0 & 0x1FF) << 0xB) / 64;
    }

    target9->unk5c = 0x3FDC;
    s32 width = ((Battle1E0520Object5*)D_1B6650)->unk3c6c / 2;
    s32 height = ((Battle1E0520Object5*)D_1B6650)->unk3c6e / 2;
    data.unk08 = -320.0f;
    data.unk00 = 0;
    data.unk0c = 1.0f;
    data.unk04 = 0;
    D_1B6654->func_slot20((s32)&data);
    set_bounds(D_1B6654, 0x800 - width, 0x800 - height, 100.0f, width + 0x800, height + 0x800, 1800.0f);
    set_colors(D_1B6654, 0xFFEE6B, 0xFFFFFF);
    D_1B6654->unk278 = 1.3333334f * (1.0714285f * ((Battle1E0520Object5*)D_1B6650)->unk3c6e) / ((Battle1E0520Object5*)D_1B6650)->unk3c6c;
    D_1B6654->unk3d1 = 1;
    D_1B65A0 = 0;
    ((LibRenderer*)g_renderer)->unk40ce = 0;
    ((LibRenderer*)g_renderer)->unk40cc = 1;
    ((LibRenderer*)g_renderer)->unk40d2 = 2;
    (*(Battle1E0520Object8**)&D_1B6624)->unk382 = 0;
    func_0045F5E0();
    func_001F25D0(0x6000);
    Battle1E0520Object9* target6 = (Battle1E0520Object9*)func_00100AC0(0x13C, 0);

    if (target6 != 0)
    {
        target6 = (Battle1E0520Object9*)func_00273500(target6);
    }

    target10->unk70 = target6;
    Battle1E0520Object10* target7 = (Battle1E0520Object10*)func_00100AC0(0x1C, 0);

    if (target7 != 0)
    {
        target7 = (Battle1E0520Object10*)func_00272100(target7);
    }

    target10->unk74 = target7;
    void* result2 = (void*)func_00100AC0(0x7C, 0);

    if (result2 != 0)
    {
        result2 = (void*)func_002650C0(result2);
    }

    target10->unk6c = (s32)result2;
    func_00121FE0(0);
    ((LibRenderer*)g_renderer)->set_next_list(target10->unk70);
    target10->unk70->func_slot30(target10->unk6c);
    target10->unk74->unk14 = target10->unk70;
    g_update_list->append_node(target10->unk74, -1);
    Battle1E0520Object12* target8 = (Battle1E0520Object12*)func_00100AC0(0x860, 0);

    if (target8 != 0)
    {
        target8 = (Battle1E0520Object12*)func_00257F40(target8);
    }

    target10->unk60 = target8;
    g_update_list->append_node(target10->unk60, -1);
    Battle1E0520Object12* target3 = target10->unk60;
    target3->unk0f |= 4;
    void* result3 = (void*)func_00100AC0(0x64C, 0);

    if (result3 != 0)
    {
        result3 = (void*)func_002591A0(result3, target10->unk60);
    }

    target10->unk64 = (s32)result3;
    g_update_list->append_node((void*)target10->unk64, -1);
    target9->unk8c = func_00100AC0(8, 0);
    target9->unk90 = func_00100AC0(8, 0);
    target9->unk94 = func_00100AC0(8, 0);
    void* result4 = (void*)func_00100AC0(0x94, 0);

    if (result4 != 0)
    {
        result4 = (void*)func_00244460(result4);
    }

    target10->unkb4 = (s32)result4;
    void* result5 = (void*)func_00100AC0(0x134, 0);

    if (result5 != 0)
    {
        result5 = (void*)func_00262A60(result5);
    }

    target10->unkb8 = (s32)result5;
    g_update_list->append_node((void*)target10->unkb8, -1);
    void* result6 = (void*)func_00100AC0(0xF4, 0);

    if (result6 != 0)
    {
        result6 = (void*)func_00264F40(result6, target10->unk64);
    }

    target10->unk68 = (s32)result6;
    g_update_list->append_node((void*)target10->unk68, -1);
    Battle1E0520Object13* target = new (0) Battle1E0520Object13;

    target10->unk114 = target;
    Battle1E0520Object14* target5 = (Battle1E0520Object14*)func_00100AC0(0x30, 0);

    if (target5 != 0)
    {
        target5 = (Battle1E0520Object14*)func_002594B0(target5);
    }

    target10->unk7c = target5;
    g_update_list->append_node(target10->unk7c, -1);
    Battle1E0520Object14* target4 = target10->unk7c;
    target4->unk0f |= 4;
    void* result = (void*)func_00100AC0(0x58, 0);

    if (result != 0)
    {
        result = (void*)func_00113E40(result);
    }

    self->unk38 = (s32)result;
    func_00121FE0(0);

    for (s32 i = 0; i < 3; i++)
    {
        LibContainer* target2 = new (0) LibContainer;

        func_00121FE0(0);
        s32 state = D_3DC480[i];
        func_004C6510(320.0f, 224.0f, (float)(u32)state, target2, D_1B646C[i], D_1B6090[i], state);
        lib_queue_display_object(g_field_runtime, target2);
        target10->unkc8[i] = target2;
    }

    func_001F2530();
}
#pragma pop

struct Battle1E0B30Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
    s32 unk90;
};

extern u8 D_174610[];
extern u8 D_174684[];
extern u8 D_15BD30[];
extern u8 D_178A90[];
extern u8 D_15BCE0[];
extern u8 D_15BCB0[];

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001E0B30(Battle1E0B30Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_174610;
        self->unk90 = (s32)D_174684;

        if (self != 0)
        {
            self->unk00 = (s32)D_15BD30;

            if (self != 0)
            {
                self->unk00 = (s32)D_178A90;
                s32 value8c = self->unk8c;
                s32 state = ~value8c;
                s32 state2 = g_active_layer_mask;
                self->unk8c = value8c & state;
                g_active_layer_mask &= state;

                if (state2 != g_active_layer_mask)
                {
                    g_layer_mask_changed = 1;
                }

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BCE0;

                    if (self != 0)
                    {
                        self->unk00 = (s32)D_15BCB0;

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
                    }
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Destroy the list receiver. */
LibListReceiver::~LibListReceiver()
{
}

/**
 * @brief Store a vector and mark it as set.
 * @param object Object that receives it.
 * @param value Vector.
 */
void func_001E0CB0(void* object, const unsigned __int128* value)
{
    QuadwordSetterOwnertext_001DD3C0* receiver = (QuadwordSetterOwnertext_001DD3C0*)object;
    receiver->ready = 1;
    receiver->slots[0] = *value;
}

struct Battle1E0CD0Object2;
struct Battle1E0CD0Object3;

class Battle1E0CD0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
};

struct Battle1E0CD0Object
{
    u8 unk00[0x798];
    Battle1E0CD0Object2* unk798;
};

struct Battle1E0CD0Object2
{
    u8 unk00[0xA4];
    Battle1E0CD0Object3* unka4;
    u8 unka8[0x40];
    float unke8;
};

struct Battle1E0CD0Object3
{
    u8 unk00[0x2B8];
    float unk2b8;
};

void func_001E0520(Battle1E0520Object16* self);

bool func_001E0050(Battle1E0050Object2* self);

void func_001DF930(Battle1DF930Object13* self);

u8 func_001DFDF0(Battle1DFDF0Object* self);

void func_001DF7C0(Battle1DF7C0Object5* self);

/**
 * @brief Run the setup one step per frame, then remove the object.
 * @param self Object.
 */
void func_001E0CD0(Battle1E0CD0Object4* self)
{
    if (self->unk14 > 0)
    {
        Battle1E0CD0Object* target = (Battle1E0CD0Object*)resident_find_entry((void*)(resident_get_entry_table((struct ResidentSystem*)resident_get_system())), 6);

        if (D_1B6468->unk68->unk02 & 8)
        {
            Battle1E0CD0Object2* target4 = target->unk798;
            target4->unke8 = 0.0f;
            Battle1E0CD0Object3* target5 = target4->unka4;

            if (target5 != 0)
            {
                target5->unk2b8 = 0.0f;
            }

            return;
        }

        Battle1E0CD0Object2* target2 = target->unk798;
        float value58 = D_1B6468->unk58;
        target2->unke8 = value58;
        Battle1E0CD0Object3* target3 = target2->unka4;

        if (target3 != 0)
        {
            target3->unk2b8 = value58;
        }
    }

    switch (self->unk14)
    {
        case 0:
            func_001E0520((Battle1E0520Object16*)self);
            self->unk14++;
            break;
        case 1:
            if (func_001E0050((Battle1E0050Object2*)self))
            {
                self->unk14++;
            }

            break;
        case 2:
            func_001DF930((Battle1DF930Object13*)self);
            func_001DFDF0((Battle1DFDF0Object*)self);
            self->unk14++;
            break;
        default:
            if (func_001DFDF0((Battle1DFDF0Object*)self))
            {
                func_001DF7C0((Battle1DF7C0Object5*)self);
                lib_object_detach_owner(self);
                self->func_slot10();
            }

            break;
    }
}

struct Battle1E0E20Object2;

struct Battle1E0E20Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24[0x8];
    s32 unk2c;
    u8 unk30[0x8];
    s32 unk38;
    s8 unk3c;
    s8 unk3d;
    s8 unk3e;
    s8 unk3f;
    s8 unk40;
};

struct Battle1E0E20Object
{
    u8 unk00[0xA4];
    Battle1E0E20Object2* unka4;
    u8 unka8[0x38];
    s32 unke0;
};

struct Battle1E0E20Object2
{
    u8 unk00[0x2BC];
    s32 unk2bc;
};

extern u8 D_15BE90[];

/**
 * @brief Construct the object.
 * @param self Storage.
 * @param value First setting.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001E0E20(Battle1E0E20Object3* self, s32 value)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BE90;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk3d = 0;
    self->unk3e = 0;
    self->unk3f = 0;
    self->unk40 = 0;
    self->unk2c = value;
    self->unk38 = 0;
    self->unk3c = 0;
    Battle1E0E20Object* target = (Battle1E0E20Object*)*(s32*)((u8*)resident_find_entry((void*)(resident_get_entry_table((struct ResidentSystem*)resident_get_system())), 6) + 0x798);
    target->unke0 = 0x3E8;
    Battle1E0E20Object2* target2 = target->unka4;

    if (target2 != 0)
    {
        target2->unk2bc = 0x3E8;
    }

    return self;
}

struct Battle1E0EF0Object3;

struct Battle1E0EF0Object2Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1E0EF0Object2
{
    u8 unk00[0x4A];
    union
    {
        u8 unk4a;
        Battle1E0EF0Object2Bits4a unk4a_bits;
    };
    u8 unk4b[0x85];
    Battle1E0EF0Object3* unkd0;
    u8 unkd4[0x3FC];
    s32 unk4d0;
    void* unk4d4;
    s32 unk4d8;
    s32 unk4dc;
};

struct Battle1E0EF0Object3
{
    u8 unk00[0x64];
    void* unk64;
};

struct Battle1E0EF0Object
{
    u8 unk00[0x110];
    u8 unk110;
};

struct Battle258B00Object2;

s32 func_00258B00(Battle258B00Object2* self, s32 value);

s32 func_00258A30(void* object0, s32 value1);

/**
 * @brief Upload the loaded sound file and free its buffer when the upload is done.
 * @param self Object.
 */
void func_001E0EF0(Battle1E0EF0Object2* self)
{
    switch (self->unk4dc)
    {
        case 0:
            if (func_00258B00((Battle258B00Object2*)self->unkd0->unk64, self->unk4d8) != 0)
            {
                return;
            }

            self->unk4d0 = func_00258A30(self->unkd0->unk64, self->unk4d8);
            self->unk4dc++;
            return;
        case 1:
            if (resident_sound_upload_file((ResidentSound*)g_sound, (void*)self->unk4d0, 7, 0) != 0)
            {
                self->unk4dc++;
                return;
            }

            break;
        case 2:
            Battle1E0EF0Object* target = (Battle1E0EF0Object*)g_sound;
            resident_sound_update((ResidentSound*)target, 0);

            if (target->unk110 == 0)
            {
                operator delete((void*)self->unk4d4);
                self->unk4d4 = 0;
                self->unk4a_bits.bit1 = 1;
                self->unk4dc++;
                D_1B6468->unk2d_bits.bit2 = 1;
            }

            break;
    }
}

struct Battle1E1020Object4;
struct Battle1E1020Object2;

struct Battle1E1020Object
{
    u8 unk00[0x18];
    Battle1E1020Object4* unk18;
};

struct Battle1E1020Object4
{
    u8 unk00[0xE0];
    s32 unke0;
};

struct Battle1E1020Object3Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1E1020Object3
{
    u8 unk00[0x4A];
    union
    {
        u8 unk4a;
        Battle1E1020Object3Bits4a unk4a_bits;
    };
    u8 unk4b[0x85];
    Battle1E1020Object2* unkd0;
    u8 unkd4[0x400];
    s32 unk4d4;
    s32 unk4d8;
};

struct Battle1E1020Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x54];
    s32 unk64;
};

struct Battle2584D0Object3;

s32 func_002584D0(Battle2584D0Object3* value, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9);

void func_001E1020(Battle1E1020Object3* self)
{
    s32 state3;
    s32 state2;
    u32 state;
    s32 valuee0;
    state3 = 0;
    valuee0 = ((Battle1E1020Object*)D_1B6468)->unk18->unke0;
    state2 = 0xD80;
    state2 += func_0010CAA0(5);

    if (valuee0 != 0)
    {
        state = func_0011C8C0(D_1B65E4, state2) + 0x80;

        if (self->unkd0->unk0c + state < 0x6C0000)
        {
            s32 result = func_001135B0(valuee0, state);

            if (result != 0)
            {
                func_00121FE0(0);
                self->unk4d4 = result;
                Battle1E1020Object2* target = self->unkd0;
                state3 = (result + 0x7F) & ~0x7F;
                target->unk0c += state;
            }
        }
    }

    if (state3 == 0)
    {
        func_001F2530();
                state3 = func_001DF2F0((Battle1DF2F0Object*)self->unkd0, func_0011C8C0(D_1B65E4, state2), 0x80);
        self->unk4d4 = state3;
    }

    if (state3 != 0)
    {
        self->unk4d8 = func_002584D0((Battle2584D0Object3*)self->unkd0->unk64, state2, state3, 0, 0, 0, 0, 1, 1);
        self->unk4a_bits.bit0 = 1;
    }
}

struct Battle1E1180Object5;
struct Battle1E1180Object6;
struct Battle1E1180Object2;
struct Battle1E1180Object3;

struct Battle1E1180Object
{
    u8 unk00[0x58];
    float unk58;

    float get_unk58() const
    {
        return unk58;
    }

    u8 unk5c[0xC];
    Battle1E1180Object5* unk68;
};

struct Battle1E1180Object5
{
    u8 unk00[0x2];
    u8 unk02;
};

struct Battle1E1180Object4
{
    u8 unk00[0x4C];
    s16 unk4c;
    u8 unk4e[0x42];
    float unk90;
    float unk94;
    u8 unk98[0x30];
    s32 unkc8;
    u8 unkcc[0x4];
    Battle1E1180Object6* unkd0;
    u8 unkd4[0x1A0];
    s32 unk274[1];
    Battle1E1180Object3* unk278[1];
};

struct Battle1E1180Object6
{
    u8 unk00[0x78];
    Battle1E1180Object2* unk78;
};

struct Battle1E1180Object2
{
    u8 unk00[0x50];
    float unk50;
    u8 unk54[0x1B3];
    s8 unk207;
    u8 unk208[0x1];
    s8 unk209;
};

struct Battle1E1180Object3Bits540
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle1E1180Object3
{
    u8 unk00[0x540];
    union
    {
        u8 unk540;
        Battle1E1180Object3Bits540 unk540_bits;
    };
};

struct Battle249620Object;

void func_00249620(Battle249620Object* self, s32 value);

void func_002492C0(void* object0, s32 value1, s32 value2);

void func_001E1180(Battle1E1180Object4* self)
{
    if (!(((Battle1E1180Object*)D_1B6468)->unk68->unk02 & 8))
    {
        Battle1E1180Object2* target = self->unkd0->unk78;
        s32 value274 = self->unk274[self->unkc8];

        switch (self->unk4c)
        {
            case 0:
                target->unk50 = 0.018f;
                func_00249620((Battle249620Object*)target, value274);
                func_002492C0(target, 8, 1);
                target->unk207 = 7;
                self->unk4c++;
                break;
            case 1:
                float scale2 = target->unk50;

                if (scale2 < 1.0f)
                {
                    scale2 += 0.04f;

                    if (!(scale2 <= 1.0f))
                    {
                        scale2 = 1.0f;
                    }

                    target->unk50 = scale2;
                }

                float scale = self->unk90 + ((Battle1E1180Object*)D_1B6468)->get_unk58();
                self->unk90 = scale;

                if (!(scale < self->unk94) && !(scale2 < 1.0f))
                {
Battle1E1180Object3* next;

                if (self->unkc8 > 1 || (next = self->unk278[self->unkc8]) == 0)
                {
                    target->unk209 = 1;
                    self->unk4c++;
                    return;
                }

                if (next->unk540_bits.bit2 != 0)
                {
                    self->unk90 = 0.0f;
                    self->unkc8++;
                    self->unk4c = 0;
                }
            }

                break;
        }
    }
}

struct Battle1E1320Object;
struct Battle1E1320Object3;

struct Battle1E1320Object2
{
    u8 unk00[0xD0];
    Battle1E1320Object3* unkd0;
    u8 unkd4[0x4];
    void* unkd8;
    u8 unkdc[0x130];
    Battle1E1320Object* unk20c[1];
};

struct Battle1E1320Object
{
    u8 unk00;
};

struct Battle1E1320Object3
{
    u8 unk00[0xC];
    s32 unk0c;

    void release(u32 size)
    {
        size -= 0x80;
        unk0c = unk0c - size;
    }
};

extern u8 D_3DC2C0[];

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/** Resident allocation header containing its two ownership markers. */
struct Battle1E1320Header
{
    u8 unk00[6];
    u16 marker;
    u8 unk08[0x14];
    s32 tag;
};

/**
 * @brief Free the first loaded file that the setup owns and that has the expected tag.
 * @param self Object.
 */
void func_001E1320(Battle1E1320Object2* self)
{
    for (u32 i = 0; i < 0x18; i++)
    {
        s32 state = D_3DC2C0[i];
        s32 result = ((LibBattleSetup*)self->unkd8)->get_file_buffer(state);

        if (!!((LibBattleSetup*)self->unkd8)->file_buffer_owned(state) && result != 0)
        {
            Battle1E1320Object* target = self->unk20c[state];
            Battle1E1320Header* header = (Battle1E1320Header*)((u8*)target - 0x20);

            if (header->tag == 0x4D655279 && header->marker == 0x4058)
            {
                self->unkd0->release(resident_get_resource_size((ResidentArchive*)g_resource_archive, ((LibBattleSetup*)self->unkd8)->get_file_key(state)));
                operator delete(self->unk20c[state]);
                self->unk20c[state] = 0;
                ((LibBattleSetup*)self->unkd8)->set_file_buffer(state, 0, ((LibBattleSetup*)self->unkd8)->file_buffer_owned(state));
                return;
            }
        }
    }
}
#pragma pop

struct Battle1E1450Object6;

struct Battle1E1450Object
{
    u8 unk00[0x10];
    void* unk10;
    u8 unk14[0x54];
    Battle1E1450Object6* unk68;
};

struct Battle1E1450Object6Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1E1450Object6Bits9
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1E1450Object6
{
    u8 unk00[0x8];
    union
    {
        u8 unk08;
        Battle1E1450Object6Bits8 unk08_bits;
    };
    union
    {
        u8 unk09;
        Battle1E1450Object6Bits9 unk09_bits;
    };
};

struct Battle1E1450Object2
{
    s32 unk00;
};

struct Battle1E1450Object3
{
    s32 unk00;
};

struct Battle1E1450Object7
{
    u8 unk00[0x1];
};

struct Battle1E1450Object5
{
    Battle1E1450Object7 unk00[16];
};

s32 func_003F5D40(void* object0);

s32 func_003F5CC0(void* object0);

s32 func_003F5C40(void* object0);

void func_003F5C80(void* object0, u32 value1);

struct Battle242A20Object;

void* func_00242A20(Battle242A20Object* self);

void func_00242570(void* object0, s32 value1);

void func_001E1450(void* self)
{
    Battle1E1450Object5 data;
    void* value10 = ((Battle1E1450Object*)D_1B6468)->unk10;

    if (func_003F5D40(((Battle1E1450Object*)D_1B6468)->unk10) >= 0x1900 && ((Battle1E1450Object*)D_1B6468)->unk68->unk08_bits.bit5 != 0)
    {
        s32 result = func_003F5CC0(value10);
        s32 state6 = 0;

        if (result == 5)
        {
            state6 = 3;
        }

        if (result == 10)
        {
            state6 = 2;
        }

        if (result == 0xF)
        {
            state6 = 1;
        }

        if (state6 > 0)
        {
            s32 state3 = func_003F5C40(value10);
            memset(&data, 0, 0x10);
            s32 state5 = 0;
            s32 state2 = 0;
            Battle1E1450Object2* target = (Battle1E1450Object2*)&data;

            do
            {
                if (!(state3 & 1))
                {
                    state5++;
                    target->unk00 = 1 << state2;
                    target++;
                }

                state2++;
                state3 = (u32)state3 >> 1;
            } while (state2 < 4);

            if (state6 == state5)
            {
                if (state5 >= 2)
                {
                    s32 state4 = 0;

                    do
                    {
                        Battle1E1450Object3* target2 = (Battle1E1450Object3*)(func_0010CAA0(state5) * 4);
                        target2 = (Battle1E1450Object3*)&data.unk00[(s32)target2];
                        state4++;
                        s32 state = target2->unk00;
                        target2->unk00 = *(s32*)((u8*)&data);
                        *(s32*)((u8*)&data) = state;
                    } while (state4 < 0x19);
                }

                func_003F5C80(value10, *(s32*)((u8*)&data) | func_003F5C40(value10));
            }
        }

        void* result2 = (void*)func_00100AC0(0x1A0, 0);

        if (result2 != 0)
        {
            result2 = (void*)func_00242A20((Battle242A20Object*)result2);
        }

        if (result2 != 0)
        {
            func_00242570(result2, 0);
            ((LibRenderer*)g_renderer)->insert_node_after(g_renderer, result2, -1);
        }

        return;
    }

    ((Battle1E1450Object*)D_1B6468)->unk68->unk09_bits.bit0 = 1;
}

struct Battle1E1630Object
{
    u16 unk00;
    u16 unk02;
    u8 unk04;
    u8 unk05[0x3];
    u16 unk08[6];
};

struct Battle1E1630Object4Bits540
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1E1630Pair
{
    u8 unk00;
    u8 unk01;
    s16 unk02;
};

struct Battle1E1630Object3
{
    u8 unk00;
    u8 unk01;
    u16 unk02;
    u16 unk04;
    Battle1E1630Pair unk06[6];
};

struct Battle1E1630Object4
{
    u8 unk00[0x540];
    union
    {
        u8 unk540;
        Battle1E1630Object4Bits540 unk540_bits;
    };
    u8 unk541[0x7D7];
    Battle1E1630Object3 unkd18[1];
};

/**
 * @brief Read a table of packed records, splitting each id into its kind and number.
 * @param self Unused.
 * @param data Table, or null.
 * @param object2 Receives the records.
 */
void func_001E1630(void* self, u8* data, Battle1E1630Object4* object2)
{
    if (data == 0 || object2 == 0)
    {
        return;
    }

    s32 count = *(s32*)data;
    data += 4;
    bool state = 0;

    for (s32 i = 0; i < count; i++)
    {
        Battle1E1630Object3 entry;
        memset((void*)&entry, 0, sizeof(entry));
        Battle1E1630Object* record = (Battle1E1630Object*)data;
        u16 value00 = record->unk00;
        entry.unk00 = value00 >> 0xC;
        entry.unk04 = value00 & 0xFFF;
        Battle1E1630Pair* pair = entry.unk06;
        entry.unk02 = record->unk02;
        entry.unk01 = record->unk04;
        u16* ids = record->unk08;

        data += 0x14;

        for (s32 j = 0; j < 6; j++, ids++, pair++)
        {
            u8 kind = *ids >> 0xC;

            if (kind == 2)
            {
                state = 1;
            }

            pair->unk00 = *data++;
            pair->unk01 = kind;
            pair->unk02 = *ids & 0xFFF;
        }

        object2->unkd18[i] = entry;
        data += 2;
    }

    object2->unk540_bits.bit7 = state;
}

struct Battle1E17F0Object2
{
    s32 unk00;
    u8 unk04[1];
};

struct Battle1E17F0Object
{
    u8 unk00[0xE];
    u8 unk0e;
    u8 unk0f[0x71];
};

struct Battle1E17F0Object3
{
    u8 unk00[0x58A];
    s16 unk58a;
    u8 unk58c[0x66C];
    Battle1E17F0Object* unkbf8[1];
};

/**
 * @brief Enter up to 36 records into an actor's table by their index.
 * @param self Unused.
 * @param object Record table, or null.
 * @param object2 Actor, or null.
 */
void func_001E17F0(void* self, Battle1E17F0Object2* object, Battle1E17F0Object3* object2)
{
    if (object == 0 || object2 == 0)
    {
        return;
    }

    s32 state = object->unk00;
    Battle1E17F0Object* target = (Battle1E17F0Object*)object->unk04;

    if (state > 0x24)
    {
        state = 0x24;
    }

    object2->unk58a = state;

    for (s32 i = 0; i < state; i++)
    {
        if (target != 0)
        {
            object2->unkbf8[target->unk0e] = target;
            target++;
        }
    }
}

struct Battle1E1870Object11;
struct Battle1E1870Object14;
struct Battle1E1870Object7;
struct Battle1E1870Object17;

struct Battle1E1870Object2Bits8
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1E1870Object2
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05;
    u8 unk06[0x2];
    union
    {
        u8 unk08;
        Battle1E1870Object2Bits8 unk08_bits;
    };
    u8 unk09[0x3];
    s16 unk0c;
    u8 unk0e[0x6E];
    s32 unk7c;
};

struct Battle1E1870Object9Bits49
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 3;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1E1870Object9
{
    u8 unk00[0x49];
    union
    {
        u8 unk49;
        Battle1E1870Object9Bits49 unk49_bits;
    };
    u8 unk4a[0x8];
    s16 unk52;
    u8 unk54[0x30];
    s16 unk84[38];
    Battle1E1870Object14* unkd0;
    u8 unkd4[0x14];
    Battle1E1870Object11* unke8;
    u8 unkec[0x344];
    FieldVec4A unk430[8];
    float unk4b0[8];
};

struct Battle1E1870Object11
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02[0xA];
    u16 unk0c[8];
    u8 unk1c[8][2];
};

struct Battle1E1870Object3
{
    u8 unk00[0x10310];
    u8 unk10310;
};

struct Battle1E1870Object14
{
    u8 unk00[0x34];
    Battle1E1870Object7* unk34[15];
    void* unk70;
    u8 unk74[0x4];
    Battle1E1870Object17* unk78;
};

struct Battle1E1870Object7
{
    s16 unk00;
};

struct Battle1E1870Object8Bits540
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1E1870Object8Bits546
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1E1870Object8
{
    u8 unk00[0x540];
    union
    {
        u8 unk540;
        Battle1E1870Object8Bits540 unk540_bits;
    };
    u8 unk541[0x5];
    union
    {
        u8 unk546;
        Battle1E1870Object8Bits546 unk546_bits;
    };
    u8 unk547[0x171];
    float unk6b8;
    u8 unk6bc[0x4C8];
    Battle1E1870Object7* unkb84;
    u8 unkb88[0x386];
    u8 unkf0e;
    u8 unkf0f[0x5];
    s8 unkf14;
};

struct Battle1E1870Object17
{
    u8 unk00[0x14C];
    Battle1E1870Object8* unk14c;

    /**
     * @brief Set the unit when there is one.
     * @param unit The unit.
     */
    void set_unit(Battle1E1870Object8* unit)
    {
        if (unit != 0)
        {
            unk14c = unit;
        }
    }
};

struct Battle1E1870Object10
{
    s16 unk00;
    s16 unk02;
};

struct Battle1E5920Object;
extern Battle1E5920Object* D_1B64F8;

struct Battle273350Object2;
struct Battle273350Object3;

s32 func_00273350(Battle273350Object2* self, Battle273350Object3* object, s32 value);

float func_0010C8E0();

extern Battle1E1870Object10 D_3DC2A0[];

/**
 * @brief Create a unit for an entry.
 * @param self Battle units.
 * @param id Unit type.
 * @param entry Entry the unit belongs to; its type is set.
 * @return The new unit.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline Battle1E1870Object8* create_unit(Battle1E1870Object9* self, s32 id, Battle1E1870Object7* entry)
{
    void* spare = (void*)func_00100B00(func_0010CAA0(120) + 20, 0);
    s32 type = (u16)id;
    type = (u16)type;
    Battle1E1870Object8* unit = (Battle1E1870Object8*)func_001F34C0(self, type);
    unit->unkb84 = entry;
    func_00100B40(spare);
    entry->unk00 = type;
    return unit;
}

void func_001E1870(Battle1E1870Object9* self)
{
    u8 flags[8];
    bool mixed = false;

    if (D_1B6468->unk68->unk05 == 2)
    {
        if ((u32)(resident_next_random_word() & 0xFFFF) < 18000)
        {
            flags[0] = 1;
            flags[1] = 0;
            mixed = true;

            for (s32 j = 2; j < 8; j++)
            {
                if ((u32)(resident_next_random_word() & 0xFFFF) < 32700)
                {
                    flags[j] = 1;
                }
                else
                {
                    flags[j] = 0;
                }
            }
        }
        else
        {
            for (s32 j = 7; j >= 0; j--)
            {
                flags[j] = 1;
            }
        }
    }
    else
    {
        for (s32 j = 7; j >= 0; j--)
        {
            flags[j] = 0;
        }
    }

    Battle1E1870Object11* info = self->unke8;
    u8 kind = info->unk01;
    func_001F25D0(0x6000);
    void* block = (void*)func_00100B00(battle_random() % 90 + 10, 0);
    s32 count = 0;
    bool special = false;
    // TODO: The two steps through one variable are a guess, they are needed for its stack slot
    Battle1E1870Object2* battle = (Battle1E1870Object2*)D_1B6468;
    battle = (Battle1E1870Object2*)((BattleData*)battle)->unk68;

    if (battle->unk0c == 0x100 && ((Battle1E1870Object3*)D_1B64F8)->unk10310 <= 0)
    {
        special = true;
    }

    void* group = self->unkd0->unk70;
    bool found = false;

    const u16* ids = info->unk0c;
    const u8 (*positions)[2] = info->unk1c;

    for (s32 i = 0; i < 8; i++, positions++)
    {
        u16 id = ids[i];

        if (id == 0)
        {
            continue;
        }

        Battle1E1870Object7* entry = self->unkd0->unk34[count];
        bool boosted = false;
        bool leader = false;
        bool target = false;

        if (id & 0x8000)
        {
            leader = found = true;
        }

        if (id & 0x4000)
        {
            target = true;
        }

        id = (u16)id & 0xFFF;
        s32 k;

        for (k = 0; k < 4; k++)
        {
            if (self->unk84[k] == id)
            {
                break;
            }
        }

        if (k > 3)
        {
            continue;
        }

        Battle1E1870Object8* unit = create_unit(self, id, entry);

        if (D_1B6468->unk68->unk04 == 0x36)
        {
            s32 bits = D_1B6468->unk68->unk7c;

            if (bits & 0x100 && ((id & 0xFFFF) == 0x256 || (id & 0xFFFF) == 0x257 || (id & 0xFFFF) == 0x272 || (id & 0xFFFF) == 0x273))
            {
                boosted = true;
            }
            else if (bits & 0x200 && ((id & 0xFFFF) == 0x258 || (id & 0xFFFF) == 0x259 || (id & 0xFFFF) == 0x274 || (id & 0xFFFF) == 0x275))
            {
                boosted = true;
            }
            else if (bits & 0x400 && ((id & 0xFFFF) == 0x252 || (id & 0xFFFF) == 0x253 || (id & 0xFFFF) == 0x26E || (id & 0xFFFF) == 0x26F))
            {
                boosted = true;
            }
            else if (bits & 0x800 && ((id & 0xFFFF) == 0x254 || (id & 0xFFFF) == 0x255 || (id & 0xFFFF) == 0x270 || (id & 0xFFFF) == 0x271))
            {
                boosted = true;
            }
        }

        self->unk430[count].x = (*positions)[0] * 40;
        self->unk430[count].y = 0.0f;
        self->unk430[count].z = (*positions)[1] * 40;
        self->unk4b0[count] = 1.5707964f;

        if (leader)
        {
            unit->unk540_bits.bit6 = 1;
        }

        if (target)
        {
            self->unkd0->unk78->set_unit(unit);
            self->unk49_bits.bit6 = 1;
        }

        unit->unkf0e = kind;

        if (special)
        {
            if (unit->unk6b8 < 743991.7f)
            {
                unit->unk6b8 = 743991.7f;
            }
        }

        if (boosted)
        {
            if (unit->unk6b8 < 741237.1f)
            {
                unit->unk6b8 = 741237.1f;
            }

            unit->unk546_bits.bit0 = 1;
        }

        func_00273350((Battle273350Object2*)group, (Battle273350Object3*)unit, 1);

        if (flags[count] != 0)
        {
            unit->unkf14 = 1;
        }

        count++;
    }

    if (found)
    {
        if (battle->unk0c != 0x100)
        {
            battle->unk08_bits.bit3 = 1;
        }

        battle->unk08_bits.bit2 = 1;
    }

    func_00100B40(block);

    if (count <= 1)
    {
        if (mixed)
        {
            mixed = false;
        }

        u8& mode = D_1B6468->unk68->unk05;

        if (mode == 3)
        {
            mode = 1;
        }
    }

    switch (D_1B6468->unk68->unk05)
    {
        case 1:
        {
            float left = 3.4028235e38f;
            float right = -3.4028235e38f;

            for (s32 j = 0; j < count; j++)
            {
                float x = self->unk430[j].x;

                if (x < left)
                {
                    left = x;
                }

                if (x > right)
                {
                    right = x;
                }
            }

            float width = right - left;

            for (s32 j = 0; j < count; j++)
            {
                self->unk430[j].x = 3000.0f + (left - (self->unk430[j].x - left - width));
                self->unk4b0[j] = 4.712389f;
            }

            break;
        }
        case 2:
            self->unk49_bits.bit2 = mixed;

            for (s32 j = 0; j < count; j++)
            {
                self->unk430[j].x += 1500.0f;

                if (!mixed || flags[j] != 0)
                {
                    float height = 1500.0f * func_0010C8E0();
                    self->unk430[j].y -= 1200.0f + height;
                }
            }

            break;
        case 3:
            for (s32 j = 0; j < count; j++)
            {
                self->unk430[j].x = D_3DC2A0[j].unk00;
                self->unk430[j].z = D_3DC2A0[j].unk02;

                if (j & 1)
                {
                    self->unk4b0[j] = 4.712389f;
                }
            }

            break;
    }

    self->unk52 = count;
}
#pragma pop

struct Battle1E2240Object;
struct Battle1E2240Object4;
struct Battle1E2240Object5;

struct Battle1E2240Object3
{
    u8 unk00[0x7C];
    u16 unk7c;
    u16 unk7e;
    u16 unk80;
    u16 unk82;
    s16 unk84[16];
    s32 unka4;
    u8 unka8[0x30];
    Battle1E2240Object4* unkd8;
    u8 unkdc[0xC];
    Battle1E2240Object* unke8;
};

struct Battle1E2240Object
{
    u32 unk00;
    u8 unk04[0x4];
    u16 unk08;
    u16 unk0a;
    u16 unk0c;
    u16 unk0e;
};

struct Battle1E2240Object4
{
    u8 unk00[0x790];
    Battle1E2240Object5* unk790;
};

struct Battle1E2240Object5
{
    u8 unk00[0xD4];
    s32 unkd4;
};

struct Battle1E2240Object2
{
    u16 unk00;
};

void func_001E2240(Battle1E2240Object3* self, Battle1E2240Object* object)
{
    self->unk7c = object->unk08;
    self->unk7e = object->unk0a;
    self->unk80 = object->unk0c;
    self->unk82 = object->unk0e;
    u32 state5 = object->unk00;
    u32 state6 = 0;
    object = (Battle1E2240Object*)((u8*)object + 4);

    while (state6 < state5)
    {
        if (*(u8*)&object->unk00 == self->unkd8->unk790->unkd4)
        {
            break;
        }

        state6++;
        object = (Battle1E2240Object*)((u8*)object + 0x2C);
    }

    self->unke8 = object;
    Battle1E2240Object2* target = (Battle1E2240Object2*)&object->unk0c;
    s32 state3 = 0;

    do
    {
        s32 state4 = target->unk00;
        s32 state = state4 & 0xFFF;

        if (state4 != 0)
        {
            s32 state2 = 0;
            Battle1E2240Object3* target2 = self;

            do
            {
                if (*(s16*)((u8*)target2 + 0x84) == state)
                {
                    break;
                }

                state2++;
                target2 = (Battle1E2240Object3*)((u8*)target2 + 2);
            } while (state2 < 4);

            if (state2 >= 4)
            {
                *(s16*)((u8*)self + self->unka4 * 2 + 0x84) = state;
                self->unka4++;
            }
        }

        state3++;
        target++;
    } while (state3 < 8);
}

struct Battle1E2330Object6;

struct Battle1E2330Object3
{
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    u32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    u8 unk28[0xC];
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58;
    s32 unk5c;
    s32 unk60;
    u8 unk64[0xC];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7a;
    s16 unk7c;
    s16 unk7e;
    s16 unk80;
    u8 unk82[0x2];
    s32 unk84;
    s32 unk88;
    s32 unk8c;
    s32 unk90;
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    s32 unka0;
    s32 unka4;
    s32 unka8;
    s32 unkac;
    s32 unkb0;
};

struct Battle1E2330Object4
{
    u8 unk00[0xD0];
    Battle1E2330Object6* unkd0;
};

struct Battle1E2330Object6
{
    u8 unk00[0x34];
    Battle1E2330Object3* unk34[1];
};

void* operator new[](u32 size, s32 value);

s16 func_001E5910(void* object, s16 value);

s16 func_001E5900(void* object, s16 value);

struct LibCharacterRecord;

s32 func_001E5890(LibCharacterRecord* record, s32 flags);

void func_001E57F0(void* object0, s32 value1);

void func_001E5750(void* object0, s32 value1);

void func_001E56B0(void* object0, s32 value1);

float func_001E5480(void* object0, s32 value1);

void func_001E5130(void* object0, s32 value1);

void func_001E4FF0(void* object0, s32 value1);

float func_001E4DC0(void* object0, s32 value1);

void func_001E4980(void* object0, s32 value1);

void func_001E4850(void* object0, s32 value1);

void func_001E47E0(void* object0, float value1);

void func_001E4700(void* object0, float value1);

struct Battle1E46A0Object;

float func_001E46A0(Battle1E46A0Object* self, float amount);

void func_001E45A0(void* object0, s32 value1);

void func_001E4390(void* object0, s32 value1);

void func_001E42B0(void* object0, s32 value1);

void func_001E4190(void* object0, s32 value1);

void func_001E40A0(void* object0, s32 value1);

void func_001E3E20(void* object0, s32 value1);

void func_001E3D20(void* object0, s32 value1);

void func_001E3C50(void* object0, s32 value1);

void func_001E39D0(void* object0, s32 value1);

void func_001E38D0(void* object0, s32 value1);

void func_001E3800(void* object0, s32 value1);

void func_001E3600(void* object0, s32 value1);

void func_001E3500(void* object0, s32 value1);

void func_001E3430(void* object0, s32 value1);

void func_001E3230(void* object0, s32 value1);

void func_001E3150(void* object0, s32 value1);

void func_001E3090(void* object0, s32 value1);

void func_001E2E70(void* object0, s32 value1);

void func_001E2D90(void* object0, s32 value1);

void func_001E2CD0(void* object0, s32 value1);

void func_001E2AB0(void* object0, s32 value1);

void func_001E2A00(void* object0, s32 value1);

void func_001E2850(void* object0, s32 value1);

void func_001E27A0(void* object0, s32 value1);

void func_001E2330(Battle1E2330Object4* self)
{
    s32 order[8];
    void* result;
    s32 i;
    s32 k;
    Battle1E2330Object3* target2;
    s32* entries;
    k = 0;
    order[7] = 7;
    entries = order;
    order[0] = 0;
    order[6] = 6;
    order[5] = 5;
    order[4] = 4;
    order[3] = 3;
    order[2] = 2;
    order[1] = 1;

    for (; k < 0x37; k++)
    {
        s32 index = resident_random_below(8);
        s32 first = order[0];
        order[0] = order[index];
        order[index] = first;
    }

    result = operator new[](resident_random_below(50) + 20, 0);

    for (i = 0; i < 8; i++)
    {
        target2 = (Battle1E2330Object3*)operator new(0xC4, 0);
        memset((void*)target2, 0, 0xC4);
        target2->unka8 = resident_next_random_word();
        s32 valuea8 = target2->unka8;
        target2->unk84 = valuea8 ^ (target2->unk04 ^ (target2->unk06 + valuea8));
        target2->unk88 = target2->unka8 ^ (target2->unk0c ^ (target2->unk08 + target2->unka8));
        target2->unk8c = target2->unka8 ^ (target2->unk18 ^ (target2->unk10 + target2->unk14));
        target2->unk90 = target2->unka8 ^ (target2->unk24 ^ (target2->unk1c + target2->unk20));
        target2->unk94 = target2->unka8 ^ (target2->unk3c ^ (target2->unk34 + target2->unk38));
        target2->unk98 = target2->unka8 ^ (target2->unk48 ^ (target2->unk40 + target2->unk44));
        target2->unk9c = target2->unka8 ^ (target2->unk54 ^ (target2->unk4c + target2->unk50));
        target2->unka0 = target2->unka8 ^ (target2->unk60 ^ (target2->unk58 + target2->unk5c));
        target2->unka4 = target2->unka8 ^ (target2->unk74 ^ (target2->unk70 + target2->unk72));
        target2->unkb0 = target2->unka8 ^ (target2->unk7a ^ (target2->unk76 + target2->unk78));
        target2->unkac = target2->unka8 ^ (target2->unk80 ^ (target2->unk7c + target2->unk7e));
        func_001E5910(target2, 0);
        func_001E5900(target2, 0);
        func_001E5890((LibCharacterRecord*)target2, 0);
        func_001E57F0(target2, 0);
        func_001E5750(target2, 0);
        func_001E56B0(target2, 0);
        func_001E5480(target2, 0);
        func_001E5130(target2, 0);
        func_001E4FF0(target2, 0);
        func_001E4DC0(target2, 0);
        func_001E4980(target2, 0);
        func_001E4850(target2, 0);
        func_001E47E0(target2, 0.0f);
        func_001E4700(target2, 0.0f);
        func_001E46A0((Battle1E46A0Object*)target2, 0.0f);
        func_001E45A0(target2, 0);
        func_001E4390(target2, 0);
        func_001E42B0(target2, 0);
        func_001E4190(target2, 0);
        func_001E40A0(target2, 0);
        func_001E3E20(target2, 0);
        func_001E3D20(target2, 0);
        func_001E3C50(target2, 0);
        func_001E39D0(target2, 0);
        func_001E38D0(target2, 0);
        func_001E3800(target2, 0);
        func_001E3600(target2, 0);
        func_001E3500(target2, 0);
        func_001E3430(target2, 0);
        func_001E3230(target2, 0);
        func_001E3150(target2, 0);
        func_001E3090(target2, 0);
        func_001E2E70(target2, 0);
        func_001E2D90(target2, 0);
        func_001E2CD0(target2, 0);
        func_001E2AB0(target2, 0);
        func_001E2A00(target2, 0);
        func_001E2850(target2, 0);
        func_001E27A0(target2, 0);
        target2->unk00 = 0;
        target2->unk02 = 1;
        self->unkd0->unk34[entries[i]] = target2;
    }

    FlushCache(0);
    operator delete(result);
}

/**
 * @brief Store the base critical rate, limited to zero through 255.
 * @param record Character record.
 * @param rate Base critical rate.
 * @return Stored base rate, or zero for an invalid checksum.
 */
s32 lib_character_set_base_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum != (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    rate = limit_value(rate, 0, 255);
    record->encoded_base_critical_rate = rate ^ 0x7E93;
    record->critical_rate_checksum = critical_rate_checksum(record);
    return rate;
}

/**
 * @brief Store the effective critical rate, limited to zero through 255, and lower the critical rate to it.
 * @param record Character record.
 * @param rate Effective critical rate.
 * @return Stored effective rate, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum != (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    rate = limit_value(rate, 0, 255);
    record->encoded_effective_critical_rate = rate ^ 0x7E93;
    record->critical_rate_checksum = critical_rate_checksum(record);

    if (rate < character_critical_rate(record))
    {
        set_character_critical_rate(record, rate);
    }

    return rate;
}

/**
 * @brief Store the critical rate, limited to zero through 255 and the effective rate.
 * @param record Character record.
 * @param rate Critical rate to store.
 * @return Stored rate, or zero for an invalid checksum.
 */
s32 lib_character_set_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum != (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    rate = limit_value(rate, 0, 255);

    if (rate > (record->encoded_effective_critical_rate ^ 0x7E93))
    {
        rate = record->encoded_effective_critical_rate ^ 0x7E93;
    }

    record->encoded_critical_rate = rate ^ 0x7E93;
    record->critical_rate_checksum = critical_rate_checksum(record);
    return rate;
}

/**
 * @brief Store the knockback resistance through its limit function.
 * @param record Character record.
 * @param resistance Knockback resistance to store.
 * @return Stored resistance, or zero for an invalid checksum.
 */
static inline s32 lower_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum != (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        return 0;
    }

    resistance = record->lib_character_limit_knockback_resistance(resistance);

    if (resistance > (record->encoded_effective_knockback_resistance ^ 0x7E93))
    {
        resistance = record->encoded_effective_knockback_resistance ^ 0x7E93;
    }

    record->encoded_knockback_resistance = resistance ^ 0x7E93;
    record->knockback_resistance_checksum = knockback_resistance_checksum(record);
    return resistance;
}

/**
 * @brief Store the effective knockback resistance, limited by type to 255, and lower the resistance to it.
 * @param record Character record.
 * @param resistance Effective knockback resistance.
 * @return Stored effective resistance, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum != (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        return 0;
    }

    resistance = limit_by_type(record, resistance, 255, 255);
    record->encoded_effective_knockback_resistance = resistance ^ 0x7E93;
    record->knockback_resistance_checksum = knockback_resistance_checksum(record);

    if (resistance < character_knockback_resistance(record))
    {
        lower_knockback_resistance(record, resistance);
    }

    return resistance;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Limit the knockback resistance by type to 255.
 * @param resistance Knockback resistance to limit.
 * @return Limited resistance.
 */
s32 LibCharacterRecord::lib_character_limit_knockback_resistance(s32 resistance) const
{
    return limit_by_type(this, resistance, 255, 255);
}
#pragma pop

/**
 * @brief Store the base knockback resistance, limited by type to 255.
 * @param record Character record.
 * @param resistance Base knockback resistance.
 * @return Stored base resistance, or zero for an invalid checksum.
 */
s32 lib_character_set_base_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum != (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        return 0;
    }

    resistance = limit_by_type(record, resistance, 255, 255);
    record->encoded_base_knockback_resistance = resistance ^ 0x7E93;
    record->knockback_resistance_checksum = knockback_resistance_checksum(record);
    return resistance;
}

/**
 * @brief Store the knockback resistance, limited by type to 255 and to the effective resistance.
 * @param record Character record.
 * @param resistance Knockback resistance to store.
 * @return Stored resistance, or zero for an invalid checksum.
 */
s32 lib_character_set_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum != (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        return 0;
    }

    resistance = limit_by_type(record, resistance, 255, 255);

    if (resistance > (record->encoded_effective_knockback_resistance ^ 0x7E93))
    {
        resistance = record->encoded_effective_knockback_resistance ^ 0x7E93;
    }

    record->encoded_knockback_resistance = resistance ^ 0x7E93;
    record->knockback_resistance_checksum = knockback_resistance_checksum(record);
    return resistance;
}

/**
 * @brief Store the knockback power through its limit function.
 * @param record Character record.
 * @param power Knockback power to store.
 * @return Stored power, or zero for an invalid checksum.
 */
static inline s32 lower_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum != (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        return 0;
    }

    power = record->lib_character_limit_knockback_power(power);

    if (power > (record->encoded_effective_knockback_power ^ 0x7E93))
    {
        power = record->encoded_effective_knockback_power ^ 0x7E93;
    }

    record->encoded_knockback_power = power ^ 0x7E93;
    record->knockback_power_checksum = knockback_power_checksum(record);
    return power;
}

/**
 * @brief Store the effective knockback power, limited by type to 255, and lower the power to it.
 * @param record Character record.
 * @param power Effective knockback power.
 * @return Stored effective power, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum != (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        return 0;
    }

    power = limit_by_type(record, power, 255, 255);
    record->encoded_effective_knockback_power = power ^ 0x7E93;
    record->knockback_power_checksum = knockback_power_checksum(record);

    if (power < character_knockback_power(record))
    {
        lower_knockback_power(record, power);
    }

    return power;
}

/**
 * @brief Limit the knockback power by type to 255.
 * @param power Knockback power to limit.
 * @return Limited power.
 */
s32 LibCharacterRecord::lib_character_limit_knockback_power(s32 power) const
{
    return limit_by_type(this, power, 255, 255);
}

/**
 * @brief Store the base knockback power, limited by type to 255.
 * @param record Character record.
 * @param power Base knockback power.
 * @return Stored base power, or zero for an invalid checksum.
 */
s32 lib_character_set_base_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum != (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        return 0;
    }

    power = limit_by_type(record, power, 255, 255);
    record->encoded_base_knockback_power = power ^ 0x7E93;
    record->knockback_power_checksum = knockback_power_checksum(record);
    return power;
}

/**
 * @brief Store the knockback power, limited by type to 255 and to the effective power.
 * @param record Character record.
 * @param power Knockback power to store.
 * @return Stored power, or zero for an invalid checksum.
 */
s32 lib_character_set_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum != (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        return 0;
    }

    power = limit_by_type(record, power, 255, 255);

    if (power > (record->encoded_effective_knockback_power ^ 0x7E93))
    {
        power = record->encoded_effective_knockback_power ^ 0x7E93;
    }

    record->encoded_knockback_power = power ^ 0x7E93;
    record->knockback_power_checksum = knockback_power_checksum(record);
    return power;
}

/**
 * @brief Store the effective intelligence, limited by type to 9999, and lower the intelligence to it.
 * @param record Character record.
 * @param intelligence Effective intelligence.
 * @return Stored effective intelligence, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);
    record->encoded_effective_intelligence = intelligence ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);

    if (intelligence < character_intelligence(record))
    {
        set_character_intelligence(record, intelligence);
    }

    return intelligence;
}

/**
 * @brief Store the base intelligence, limited by type to 9999.
 * @param record Character record.
 * @param intelligence Base intelligence.
 * @return Stored base intelligence, or zero for an invalid checksum.
 */
s32 lib_character_set_base_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);
    record->encoded_base_intelligence = intelligence ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return intelligence;
}

/**
 * @brief Store intelligence, limited by type to 9999 and to the effective intelligence.
 * @param record Character record.
 * @param intelligence Intelligence to store.
 * @return Stored intelligence, or zero for an invalid checksum.
 */
s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);

    if (intelligence > (record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
    {
        intelligence = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_intelligence = intelligence ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return intelligence;
}

/**
 * @brief Store the effective HIT, limited by type to 9999, and lower the HIT to it.
 * @param record Character record.
 * @param hit Effective HIT.
 * @return Stored effective HIT, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);
    record->encoded_effective_hit = hit ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);

    if (hit < character_hit(record))
    {
        set_character_hit(record, hit);
    }

    return hit;
}

/**
 * @brief Store the base HIT, limited by type to 9999.
 * @param record Character record.
 * @param hit Base HIT.
 * @return Stored base HIT, or zero for an invalid checksum.
 */
s32 lib_character_set_base_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);
    record->encoded_base_hit = hit ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return hit;
}

/**
 * @brief Store HIT, limited by type to 9999 and to the effective HIT.
 * @param record Character record.
 * @param hit HIT to store.
 * @return Stored HIT, or zero for an invalid checksum.
 */
s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);

    if (hit > (record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
    {
        hit = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_hit = hit ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return hit;
}

/**
 * @brief Store the effective agility, limited by type to 9999.
 *
 * It then compares the new value with the effective agility it just stored, so
 * the recursive step never runs.
 * @param record Character record.
 * @param agility Effective agility.
 * @return Stored effective agility, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);
    record->encoded_effective_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);

    if (agility < character_effective_agility(record))
    {
        set_effective_agility_again(record, agility);
    }

    return agility;
}

/**
 * @brief Read a character's effective agility.
 * @param object Character record.
 * @return The value, or zero when its checksum is wrong.
 */
s32 lib_character_get_effective_agility(const void* object)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)object;
    u32 check = state->unka8 ^ (state->unk54 ^ (state->unk4c + state->unk50));

    if (state->unk9c != check)
    {
        return 0;
    }

    return state->unk50 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_001E3BE0(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Store the base agility, limited by type to 9999.
 * @param record Character record.
 * @param agility Base agility.
 * @return Stored base agility, or zero for an invalid checksum.
 */
s32 lib_character_set_base_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);
    record->encoded_base_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);
    return agility;
}

/**
 * @brief Store agility, limited by type to 9999 and to the effective agility.
 * @param record Character record.
 * @param agility Agility to store.
 * @return Stored agility, or zero for an invalid checksum.
 */
s32 lib_character_set_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);

    if (agility > (record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD))
    {
        agility = record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);
    return agility;
}

/**
 * @brief Store defense through its limit function.
 * @param record Character record.
 * @param defense Defense to store.
 * @return Stored defense, or zero for an invalid checksum.
 */
static inline s32 lower_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = lib_character_limit_defense(record, defense);

    if (defense > (record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
    {
        defense = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Store the effective defense, limited by type to 9999 or 99999, and lower the defense to it.
 * @param record Character record.
 * @param defense Effective defense.
 * @return Stored effective defense, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
    record->encoded_effective_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);

    if (defense < character_defense(record))
    {
        lower_defense(record, defense);
    }

    return defense;
}
#pragma pop

/**
 * @brief Limit defense by type to 9999 or 99999.
 * @param record Character record.
 * @param defense Defense to limit.
 * @return Limited defense.
 */
s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense)
{
    return limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
}

/**
 * @brief Store the base defense, limited by type to 9999 or 99999.
 * @param record Character record.
 * @param defense Base defense.
 * @return Stored base defense, or zero for an invalid checksum.
 */
s32 lib_character_set_base_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
    record->encoded_base_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

/**
 * @brief Store defense, limited by type to 9999 or 99999 and to the effective defense.
 * @param record Character record.
 * @param defense Defense to store.
 * @return Stored defense, or zero for an invalid checksum.
 */
s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);

    if (defense > (record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
    {
        defense = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

/**
 * @brief Store the base attack, limited by type to 9999 or 99999.
 * @param record Character record.
 * @param attack Base attack.
 * @return Stored base attack, or zero for an invalid checksum.
 */
s32 lib_character_set_base_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);
    record->encoded_base_attack = attack ^ LIB_CHARACTER_XOR_WORD;
    record->attack_checksum = attack_checksum(record);
    return attack;
}

/**
 * @brief Store the effective attack, limited by type to 9999 or 99999, and lower the attack to it.
 * @param record Character record.
 * @param attack Effective attack.
 * @return Stored effective attack, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);
    record->encoded_effective_attack = attack ^ LIB_CHARACTER_XOR_WORD;
    record->attack_checksum = attack_checksum(record);

    if (attack < character_attack(record))
    {
        set_character_attack(record, attack);
    }

    return attack;
}

/**
 * @brief Store attack, limited by type to 9999 or 99999 and to the effective attack.
 * @param record Character record.
 * @param attack Attack to store.
 * @return Stored attack, or zero for an invalid checksum.
 */
s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);

    if (attack > (record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
    {
        attack = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_attack = attack ^ LIB_CHARACTER_XOR_WORD;
    record->attack_checksum = attack_checksum(record);
    return attack;
}

struct Battle1E46A0Object
{
    u8 unk00[0x28];
    float unk28;
};

/**
 * @brief Set the amount, limited to 0 to 100 and stored in sixteenths.
 * @param self Object.
 * @param amount New amount.
 * @return The limited amount.
 */
float func_001E46A0(Battle1E46A0Object* self, float amount)
{
    amount *= 16.0f;
    amount = ee_max(amount, 0.0f);
    amount = ee_min(amount, 1600.0f);
    amount *= 0.0625f;
    self->unk28 = 16.0f * amount;
    return amount;
}

/**
 * @brief Store the maximum fury and lower the current fury to it.
 * @param max_fury Displayed maximum fury.
 * @return Stored maximum fury.
 */
float LibCharacterRecord::lib_character_set_max_fury(float max_fury)
{
    max_fury = clamp_fury(max_fury);
    scaled_max_fury = 16.0f * max_fury;

    if (!(character_fury(this) <= max_fury))
    {
        set_character_fury(this, max_fury);
    }

    return max_fury;
}

/**
 * @brief Store fury, limited to zero through the maximum.
 * @param fury Displayed fury.
 * @return Stored fury.
 */
float LibCharacterRecord::lib_character_set_fury(float fury)
{
    return set_character_fury(this, fury);
}

/**
 * @brief Store the base MP, limited by type to 99999 or 99999999.
 * @param base_mp Base MP.
 * @return Stored base MP, or zero (setting the down flag) for an invalid checksum.
 */
s32 LibCharacterRecord::func_00406C60(s32 base_mp)
{
    if (mp_checksum != (checksum_salt ^ (encoded_mp ^ (encoded_base_mp + encoded_max_mp))))
    {
        add_character_flags(this, 1);
        return 0;
    }

    base_mp = limit_by_type(this, base_mp, 99999, 99999999);
    encoded_base_mp = base_mp ^ LIB_CHARACTER_XOR_WORD;
    mp_checksum = checksum_salt ^ (encoded_mp ^ (encoded_base_mp + encoded_max_mp));
    return base_mp;
}

/**
 * @brief Store the maximum MP, limited by type, and lower the MP to it.
 * @param max_mp Maximum MP.
 * @return Stored maximum MP, or zero (setting the down flag) for an invalid checksum.
 */
s32 LibCharacterRecord::lib_character_set_max_mp(s32 max_mp)
{
    if (mp_checksum != (checksum_salt ^ (encoded_mp ^ (encoded_base_mp + encoded_max_mp))))
    {
        add_character_flags(this, 1);
        return 0;
    }

    max_mp = limit_by_type(this, max_mp, 99999, 99999999);
    encoded_max_mp = max_mp ^ LIB_CHARACTER_XOR_WORD;
    mp_checksum = checksum_salt ^ (encoded_mp ^ (encoded_base_mp + encoded_max_mp));

    if (max_mp < character_mp(this))
    {
        lower_mp(this, max_mp);
    }

    return max_mp;
}

/**
 * @brief Keep only the given flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to keep.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_mask_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ LIB_CHARACTER_XOR_WORD) & bits) ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 func_001E4CC0(const LibCharacterRecord* record, s32 mp)
{
    return limit_by_type(record, mp, 99999, 99999999);
}

/**
 * @brief Set flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to set.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_add_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ LIB_CHARACTER_XOR_WORD) | bits) ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store MP, limited by type and to the maximum MP, and update the down flag.
 *
 * Flag bit 0 is set when MP or HP is zero and cleared once both are above it.
 * @param record Character record.
 * @param mp MP to store.
 * @return Stored MP, or zero for an invalid checksum.
 */
s32 lib_character_set_mp(LibCharacterRecord* record, s32 mp)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    mp = limit_by_type(record, mp, 99999, 99999999);

    if (mp > decoded_max_mp(record))
    {
        mp = decoded_max_mp(record);
    }

    if (mp == 0)
    {
        add_character_flags(record, 1);
    }

    if (mp != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_mp = mp ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
    return mp;
}

/**
 * @brief Store the base HP, limited by type to 99999 or 99999999.
 * @param base_hp Base HP.
 * @return Stored base HP, or zero (setting the down flag) for an invalid checksum.
 */
s32 LibCharacterRecord::func_00407050(s32 base_hp)
{
    if (hp_checksum != (checksum_salt ^ (encoded_hp ^ (encoded_base_hp + encoded_max_hp))))
    {
        add_character_flags(this, 1);
        return 0;
    }

    base_hp = limit_by_type(this, base_hp, 99999, 99999999);

    if (base_hp < 0)
    {
        base_hp = 0;
    }

    encoded_base_hp = base_hp ^ LIB_CHARACTER_XOR_WORD;
    hp_checksum = checksum_salt ^ (encoded_hp ^ (encoded_base_hp + encoded_max_hp));
    return base_hp;
}

/**
 * @brief Store the maximum HP, limited by type and at least zero, and lower the HP to it.
 * @param max_hp Maximum HP.
 * @return Stored maximum HP, or zero (setting the down flag) for an invalid checksum.
 */
s32 LibCharacterRecord::lib_character_set_max_hp(s32 max_hp)
{
    if (hp_checksum != (checksum_salt ^ (encoded_hp ^ (encoded_base_hp + encoded_max_hp))))
    {
        add_character_flags(this, 1);
        return 0;
    }

    max_hp = limit_by_type(this, max_hp, 99999, 99999999);

    if (max_hp < 0)
    {
        max_hp = 0;
    }

    encoded_max_hp = max_hp ^ LIB_CHARACTER_XOR_WORD;
    hp_checksum = checksum_salt ^ (encoded_hp ^ (encoded_base_hp + encoded_max_hp));

    if (max_hp < character_hp(this))
    {
        lower_hp(this, max_hp);
    }

    return max_hp;
}

/**
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 func_001E5400(const LibCharacterRecord* record, s32 mp)
{
    return limit_by_type(record, mp, 99999, 99999999);
}

/**
 * @brief Store HP, limited by type and to the maximum HP, and update the down flag.
 *
 * Flag bit 0 is set when HP or MP is zero and cleared once both are above it.
 * @param record Character record.
 * @param hp HP to store.
 * @return Stored HP, or zero for an invalid checksum.
 */
s32 lib_character_set_hp(LibCharacterRecord* record, s32 hp)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    hp = limit_by_type(record, hp, 99999, 99999999);

    if (hp > decoded_max_hp(record))
    {
        hp = decoded_max_hp(record);
    }

    if (hp == 0)
    {
        add_character_flags(record, 1);
    }

    if (hp != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_hp = hp ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
    return hp;
}

/**
 * @brief Store the experience, limited to zero through 999999999.
 * @param record Character record.
 * @param experience Experience to store.
 * @return Stored experience, or zero for an invalid checksum.
 */
s32 lib_character_set_experience(LibCharacterRecord* record, s32 experience)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 0;
    }

    experience = limit_value(experience, 0, 999999999);
    record->encoded_experience = experience ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = flags_experience_checksum(record);
    return experience;
}

/**
 * @brief Store the base level, limited to zero through 255.
 * @param record Character record.
 * @param level Base level.
 * @return Stored base level, or one for an invalid checksum.
 */
s32 lib_character_set_base_level(LibCharacterRecord* record, s32 level)
{
    if (record->level_checksum != (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        return 1;
    }

    level = limit_value(level, 0, 255);
    record->encoded_base_level = level ^ 0x7E93;
    record->level_checksum = level_checksum(record);
    return level;
}

/**
 * @brief Store the level, limited to zero through 255.
 * @param record Character record.
 * @param level Level to store.
 * @return Stored level, or one for an invalid checksum.
 */
s32 lib_character_set_level(LibCharacterRecord* record, s32 level)
{
    if (record->level_checksum != (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        return 1;
    }

    level = limit_value(level, 0, 255);
    record->encoded_level = level ^ 0x7E93;
    record->level_checksum = level_checksum(record);
    return level;
}

/**
 * @brief Store the flags after validating the flags/experience checksum.
 * @param record Character record.
 * @param flags Flags to store.
 * @return Stored flags, or five for an invalid checksum.
 */
s32 func_001E5890(LibCharacterRecord* record, s32 flags)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    record->encoded_flags = flags ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = flags_experience_checksum(record);
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Set the second field.
 * @param object Object.
 * @param value New value.
 * @return The new value.
 */
s16 func_001E5900(void* object, s16 value)
{
    s16* fields = (s16*)object;
    fields[1] = value;
    return fields[1];
}

/**
 * @brief Set the first field.
 * @param object Object.
 * @param value New value.
 * @return The new value.
 */
s16 func_001E5910(void* object, s16 value)
{
    s16* fields = (s16*)object;
    fields[0] = value;
    return fields[0];
}

struct Battle1E5920Object10;
struct Battle1E5920Object8;
struct Battle1E5920Object9;

struct Battle1E5920Object
{
    u8 unk00[0x11722];
    u16 unk11722;
};

struct Battle1E5920Object3
{
    u8 unk00[0x8];
    Battle1E5920Object8* unk08;
    Battle1E5920Object9* unk0c;
};

struct Battle1E5920Object5
{
    u8 unk00[0xD0];
    Battle1E5920Object10* unkd0;
};

struct Battle1E5920Object10
{
    u8 unk00[0x1C];
    s32 unk1c[3];
    s32 unk28[1];
};

struct Battle1E5920Object11
{
    u8 unk00[0xC4];
};

struct Battle1E5920Object8
{
    Battle1E5920Object11 unk00[1];
};

struct Battle1E5920Object12
{
    u8 unk00[0x114];
};

struct Battle1E5920Object9
{
    Battle1E5920Object12 unk00[1];
};

s32 func_001012D0(s32 value0);

void func_001E5920(Battle1E5920Object5* self)
{
    s32 order[3];
    s32 kinds[2];
    Battle1E5920Object8* target;
    Battle1E5920Object9* target2;
    u16 value11722 = D_1B64F8->unk11722;
    void* state4 = (void*)func_00100B00(((value11722 & 0xFFFF) + func_0011DF70(func_001012D0(func_0010D8E0()))) % 0x52u + 0x10, 0);
    s32* entries = order;
    s32 k = 0;
    target = ((Battle1E5920Object3*)D_1B6468)->unk08;
    target2 = ((Battle1E5920Object3*)D_1B6468)->unk0c;
    order[2] = 2;
    order[1] = 1;
    order[0] = 0;

    for (; k < 30; k++)
    {
        s32 index = func_0010CAA0(3);
        s32 first = order[0];
        order[0] = order[index];
        order[index] = first;
    }

    for (s32 j = 0; j < 3; j++)
    {
        s32 state2 = entries[j];

        if ((u32)(resident_next_random_word() & 0xFFFF) >= 0x7FEE)
        {
            kinds[0] = 0;
            kinds[1] = 1;
        }
        else
        {
            kinds[0] = 1;
            kinds[1] = 0;
        }

        if ((u32)(resident_next_random_word() & 0xFFF) <= 0x5BA && state4 != 0)
        {
            func_00100B40(state4);
            state4 = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            if (kinds[i] == 0)
            {
                self->unkd0->unk1c[state2] = func_00100AC0(0xC4, 0);
                memcpy((void*)self->unkd0->unk1c[state2], &target->unk00[state2], 0xC4);
            }
            else
            {
                self->unkd0->unk28[state2] = func_00100AC0(0x114, 0);
                memcpy((void*)self->unkd0->unk28[state2], &target2->unk00[state2], 0x114);
            }
        }
    }

    if (state4 != 0)
    {
        func_00100B40(state4);
    }
}

struct Battle1E5B90ObjectBits541
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle1E5B90ObjectBits543
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1E5B90Object
{
    u8 unk00[0x520];
    float unk520;
    u8 unk524[0x1D];
    union
    {
        u8 unk541;
        Battle1E5B90ObjectBits541 unk541_bits;
    };
    u8 unk542[0x1];
    union
    {
        u8 unk543;
        Battle1E5B90ObjectBits543 unk543_bits;
    };
    u8 unk544[0x10];
    u8 unk554;
    u8 unk555;
    u8 unk556;
    u8 unk557;
    u8 unk558[0x2];
    u8 unk55a;
    u8 unk55b;
    u8 unk55c[0x8];
    u8 unk564;
    u8 unk565;
    u8 unk566[0x1];
    u8 unk567;
    u8 unk568[0x1];
    u8 unk569;
    u8 unk56a;
    u8 unk56b;
    u8 unk56c[0x8];
    u8 unk574[4];
    u8 unk578[0x4];
    u8 unk57c;
    u8 unk57d[0x15];
    u16 unk592;
    u8 unk594[0x24];
    s32 unk5b8;
    u8 unk5bc[0xA8];
    float unk664;
    u8 unk668[0x28];
    float unk690;
    float unk694;
    float unk698;
    u8 unk69c[0x8];
    float unk6a4;
    float unk6a8;
    u8 unk6ac[0x44];
    float unk6f0;
    u8 unk6f4[0x6C];
    float unk760;
    u8 unk764[0x4];
    float unk768;
    u8 unk76c[0x418];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x140];
    s32 unkcc8;
    u8 unkccc[0x48];
    s32 unkd14;
    u8 unkd18[0x1E0];
    s32 unkef8[2];
    u8 unkf00[0x2];
    u8 unkf02[0x2];
    s32 unkf04;
    u8 unkf08[0x4];
    u8 unkf0c;
    u8 unkf0d;
    u8 unkf0e[0x2];
    u8 unkf10;
    u8 unkf11[0x2];
    u8 unkf13;
    u8 unkf14[0x2052];
    s16 unk2f66;
    s16 unk2f68;
    s16 unk2f6a;
    s16 unk2f6c;
    s16 unk2f6e;
    s16 unk2f70;
    s16 unk2f72;
    s16 unk2f74;
    u8 unk2f76[0x2];
    float unk2f78;
    s16 unk2f7c;
    s16 unk2f7e;
    s16 unk2f80;
};

struct Battle1E5B90Settings
{
    u8 unk00[0x26];
    u8 unk26[2];
    u8 unk28;
    u8 unk29[0x7B];
    u16 unka4;
    u16 unka6;
};

extern u8 D_3DC210[];
extern u16 D_3DC220[];

struct Battle28EC90Object2;

void func_0028EC90(Battle28EC90Object2* self);

u16 func_00457470(u16 value0, const void* object1, s32 value2);

/**
 * @brief Set a character's base critical rate if its checksum is right.
 * @param record Character record.
 * @param value New rate, kept between 0 and 255.
 */
static inline void raise_base_critical_rate(LibCharacterRecord* record, s32 value)
{
    if (record->critical_rate_checksum == (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        value = limit_value(value, 0, 255);
        record->encoded_base_critical_rate = value ^ 0x7E93;
        record->critical_rate_checksum = critical_rate_checksum(record);
    }
}

/**
 * @brief Set a character's base intelligence if its checksum is right.
 * @param record Character record.
 * @param value New value, kept within the type's limit.
 */
static inline void raise_base_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit)));
    }
}

/**
 * @brief Set a character's base level if its checksum is right.
 * @param record Character record.
 * @param level New level, kept between 0 and 255.
 */
static inline void store_character_base_level(LibCharacterRecord* record, s32 level)
{
    if (record->level_checksum == (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        level = limit_value(level, 0, 255);
        record->encoded_base_level = level ^ 0x7E93;
        record->level_checksum = level_checksum(record);
    }
}

/**
 * @brief Set a character's level if its checksum is right.
 * @param record Character record.
 * @param level New level, kept between 0 and 255.
 */
static inline void store_character_level(LibCharacterRecord* record, s32 level)
{
    if (record->level_checksum == (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        level = limit_value(level, 0, 255);
        record->encoded_level = level ^ 0x7E93;
        record->level_checksum = level_checksum(record);
    }
}

/**
 * @brief Read the difficulty from the saved settings.
 * @param world Battle data.
 * @return The difficulty, or zero when the checksum is wrong.
 */
static inline u8 read_difficulty(const BattleData* world)
{
    const Battle1E5B90Settings* settings = (const Battle1E5B90Settings*)world->unk04;

    if (settings->unka4 != (func_00457470(settings->unka6, settings->unk26, (s32)&settings->unka4 - (s32)settings->unk26) & 0xFFFF))
    {
        return 0;
    }

    return settings->unk28;
}

void func_001E5B90(void* self, Battle1E5B90Object* object, const u8* source, s16 mode)
{
    LibCharacterRecord* record = object->unkb84;
    const u8* data = source;
    object->unk541_bits.bit4 = 1;
    object->unk698 = *(const u16*)data;
    data += 2;
    object->unk57c = *data++;

    if (*data != 0)
    {
        object->unk543_bits.bit6 = 0;
    }
    else
    {
        object->unk543_bits.bit6 = 1;
    }

    data++;
    float radius = 2.0f * *data;

    if (radius < 15.0f)
    {
        radius = 15.0f;
    }

    object->unk520 = 9.0f + radius;
    data++;
    object->unk554 = *data++;
    float low_angle = *data++;
    float high_angle = *data++;

    if (low_angle <= 0.0f && high_angle <= 0.0f)
    {
        object->unk541_bits.bit2 = 0;
    }
    else
    {
        object->unk690 = 1.5707964f - 0.017453292f * low_angle;
        object->unk694 = 1.5707964f - 0.017453292f * high_angle;
        object->unk541_bits.bit2 = 1;
    }

    object->unk760 = 2.0f * *data++;
    float range = *data;
    range *= 8.0f;

    if (range < 8.0f)
    {
        range = 8.0f;
    }

    object->unk6f0 = range;
    data++;
    object->unk592 = *(const u16*)data;
    data += 2;

    if (mode == 0)
    {
        s32 id = record->character_id;
        object->unk56a = D_3DC210[id];
        object->unk569 = D_3DC210[id];
        object->unk55b = id;
        return;
    }

    store_character_flags(record, 0);
    object->unk5b8 = (u8)*(const s32*)data;
    data += 4;
    s32 value;
    value = *data;
    store_base_knockback_resistance(record, value);
    raise_effective_knockback_resistance(record, value);
    raise_knockback_resistance(record, value);
    data++;
    value = *data;
    raise_base_critical_rate(record, value);
    raise_effective_critical_rate(record, value);
    raise_critical_rate(record, value);
    data++;
    object->unk541_bits.bit4 = *data++;
    object->unkf0d = *data++;
    value = *(const s32*)data;
    object->unkd14 = value ^ (object->unkcc8 & 0x83410F5C);
    data += 4;
    value = *(const s32*)data;
    set_character_experience(record, value);
    data += 4;
    value = *(const s32*)data;
    raise_base_hp(record, value);
    raise_max_hp(record, value);
    lower_hp(record, value);
    data += 4;

    for (s32 i = 0; i < 2; i++)
    {
        s32 code = *(const s32*)data;
        object->unkef8[i] = code ^ (object->unkf04 ^ 0x4CC45916);
        data += 4;
    }

    value = *(const s32*)data;
    raise_base_mp(record, value);
    raise_max_mp(record, value);
    lower_mp(record, value);
    data += 4;
    value = *data;
    store_base_knockback_power(record, value);
    raise_effective_knockback_power(record, value);
    raise_knockback_power(record, value);
    data++;
    float scale = *data;
    store_character_unk28(record, scale);
    store_character_max_fury(record, scale);
    set_character_fury(record, scale);
    data++;
    value = *(const u16*)data;
    raise_base_attack(record, value);
    raise_effective_attack(record, value);
    raise_attack(record, value);
    data += 2;
    value = *(const u16*)data;
    raise_base_defense(record, value);
    raise_effective_defense(record, value);
    raise_defense(record, value);
    data += 2;
    value = *(const u16*)data;
    raise_base_agility(record, value);
    raise_effective_agility(record, value);
    raise_agility(record, value);
    data += 2;
    value = *(const u16*)data;
    raise_base_hit(record, value);
    raise_effective_hit(record, value);
    raise_hit(record, value);
    data += 2;
    value = *(const u16*)data;
    raise_base_intelligence(record, value);
    raise_effective_intelligence(record, value);
    raise_intelligence(record, value);
    data += 2;
    object->unkf13 = *data++;
    object->unkf0c = *data++;
    scale = *data / 128.0f;

    if (read_difficulty(D_1B6468) == 3)
    {
        scale *= 1.4f;
    }

    if (scale < 0.5f)
    {
        scale = 0.5f;
    }

    if (!(scale <= 1.5f))
    {
        scale = 1.5f;
    }

    object->unk664 = scale;
    data++;
    object->unk564 = *data++;
    object->unk555 = *data++;
    object->unk556 = *data++;

    for (s32 i = 0; i < 2; i++)
    {
        u8 code = *data;
        object->unkf00[i] = code ^ (object->unkf10 & 0x3D);
        data++;
    }

    object->unk55b = *data++;
    object->unk565 = *data++;

    for (s32 i = 0; i < 4; i++)
    {
        object->unk574[i] = *data++;
    }

    object->unk6a4 = 2.0f * *data++;
    object->unk557 = *data++;
    object->unk567 = *data++;
    object->unk6a8 = 2.0f * *data++;
    object->unk569 = object->unk56a = *data++;
    object->unk56b = *data++;
    object->unk55a = *data++;
    data++;
    value = *(const u16*)data;
    store_character_base_level(record, value);
    store_character_level(record, value);
    data += 2;
    object->unk2f78 = *(const u16*)data;
    data += 2;
    object->unk2f68 = *data++;
    object->unk2f6a = *data++;
    object->unk2f66 = *data++;
    object->unk2f6c = *data++;
    object->unk2f6e = *data++;
    object->unk2f70 = *data++;
    object->unk2f74 = *data++;
    object->unk2f72 = *data++;
    object->unk2f7c = *data++;
    object->unk2f7e = *data++;
    object->unk2f80 = *data++;
    func_0028EC90((Battle28EC90Object2*)object);

    s32 id = record->character_id;

    for (u32 i = 0; i < 58; i++)
    {
        if (id == D_3DC220[i])
        {
            object->unk768 = 1.2f;
            break;
        }
    }
}

/**
 * @brief Decode intelligence after validating the HIT checksum.
 * @return Intelligence, or zero for an invalid checksum.
 */
s32 LibCharacterRecord::lib_character_get_intelligence() const
{
    u32 check = checksum_salt ^ (encoded_hit ^ (encoded_base_hit + encoded_effective_hit));

    if (hit_checksum != check)
    {
        return 0;
    }

    return encoded_intelligence ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_001E7AB0(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Read the checked value at unk60.
 * @param object Character record.
 * @return The value, or zero when its checksum is wrong.
 */
s32 func_001E7B20(const void* object)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)object;
    u32 check = state->unka8 ^ (state->unk60 ^ (state->unk58 + state->unk5c));

    if (state->unka0 != check)
    {
        return 0;
    }

    return state->unk60 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_001E7B60(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Read the checked value at unk48.
 * @param object Character record.
 * @return The value, or zero when its checksum is wrong.
 */
s32 func_001E7BD0(const void* object)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)object;
    u32 check = state->unka8 ^ (state->unk48 ^ (state->unk40 + state->unk44));

    if (state->unk98 != check)
    {
        return 0;
    }

    return state->unk48 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Read the checked value at unk3c.
 * @param object Character record.
 * @return The value, or zero when its checksum is wrong.
 */
s32 func_001E7C10(const void* object)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)object;
    u32 check = state->unka8 ^ (state->unk3c ^ (state->unk34 + state->unk38));

    if (state->unk94 != check)
    {
        return 0;
    }

    return state->unk3c ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit attack by type to 9999 or 99999.
 * @param record Character record.
 * @param attack Attack to limit.
 * @return Limited attack.
 */
s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack)
{
    return limit_by_type(record, attack, 9999, 99999);
}

/** Validate the checksum for the record fields beginning at 0x70. */
s32 func_001E7CD0(const void* object)
{
    const BattleChecksumState* state = (const BattleChecksumState*)object;

    if (state->checksumA4 != (state->checksumA8 ^ (state->unk74 ^ (state->unk70 + state->unk72))))
    {
        return 0;
    }

    return state->unk74 ^ 0x7E93;
}

/**
 * @brief Decode current MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current MP, or zero for an invalid checksum.
 */
u32 lib_character_get_mp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_mp;
    u32 salt = record->encoded_max_mp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_mp;
    u32 checksum = record->mp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode current HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current HP, or zero for an invalid checksum.
 */
u32 lib_character_get_hp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_hp;
    u32 salt = record->encoded_max_hp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_hp;
    u32 checksum = record->hp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/** Validate the checksum for the record fields beginning at 0x7C. */
s32 func_001E7E50(const void* object)
{
    const BattleChecksumState* state = (const BattleChecksumState*)object;

    if (state->checksumAC != (state->checksumA8 ^ (state->unk80 ^ (state->unk7C + state->unk7E))))
    {
        return 0;
    }

    return state->unk80 ^ 0x7E93;
}

/**
 * @brief Limit the critical rate to zero through 255.
 * @param rate Critical rate to limit.
 * @return Limited critical rate.
 */
s32 LibCharacterRecord::lib_character_limit_critical_rate(s32 rate) const
{
    return limit_value(rate, 0, 255);
}

/** Validate the checksum for the record fields beginning at 0x76. */
s32 func_001E7EC0(const void* object)
{
    const BattleChecksumState* state = (const BattleChecksumState*)object;

    if (state->checksumB0 != (state->checksumA8 ^ (state->unk7A ^ (state->unk76 + state->unk78))))
    {
        return 0;
    }

    return state->unk7A ^ 0x7E93;
}

struct Battle1E7F00Object18;
struct Battle1E7F00Object15;
class Battle1E7F00Object6;
struct Battle1E7F00Object23;
struct Battle1E7F00Object25;
struct Battle1E7F00Object22;
struct Battle1E7F00Object16
{
    s32 unk00;
    s32 unk04;
};

struct Battle1E7F00Object7
{
    u8 unk00[0x6];
    u16 unk06;
    Battle1E7F00Object16 unk08[1];
};

struct Battle1E7F00Object12
{
    u8 unk00[0x1C];
    s32 unk1c;
    u8 unk20[0x34];
    s16 unk54;
    u8 unk56[0x10];
    s16 unk66[19];
    float unk8c;
    u8 unk90[0x10];
    s32 unka0;
    u8 unka4[0x4];
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    u8 unkb8[0x18];
    Battle1E7F00Object18* unkd0;
    u8 unkd4[0x8];
    s32 unkdc;
    u8 unke0[0x2C];
    Battle1E7F00Object7* unk10c[30];
    s32 unk184[30];
    u8 unk1fc[0x204];
    FieldVec4A unk400[3];
    FieldVec4A unk430[8];
    float unk4b0[1];
};

struct Battle1E7F00Object18
{
    u8 unk00[0x6C];
    Battle1E7F00Object22* unk6c;
    Battle1E7F00Object15* unk70;
    u8 unk74[0x4];
    Battle1E7F00Object23* unk78;
};

struct Battle1E7F00Object15
{
    u8 unk00[0x78];
    Battle1E7F00Object6* unk78[11];
    Battle1E7F00Object7* unka4[11];
    s32 unkd0[1];
};

struct Battle1E7F00Object6Bits544
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1E7F00Object6Bits545
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1E7F00Reader
{
    Battle1E7F00Object7* data;
    s32 count;

    void set(Battle1E7F00Object7* value)
    {
        data = value;
        count = value->unk06;
    }
};

class Battle1E7F00Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x180];
    u8 unk1f0[832];
    s8 unk530;
    u8 unk531[0x2];
    u8 unk533;
    u8 unk534[0x10];
    union
    {
        u8 unk544;
        Battle1E7F00Object6Bits544 unk544_bits;
    };
    union
    {
        u8 unk545;
        Battle1E7F00Object6Bits545 unk545_bits;
    };
    u8 unk546[0xD];
    s8 unk553;
    u8 unk554[0x4];
    u8 unk558;
    u8 unk559[0x13F];
    float unk698;
    u8 unk69c[0xC];
    float unk6a8;
    u8 unk6ac[0x614];
    Battle1E7F00Reader unkcc0;
    u8 unkcc8[0x8C];
    s32 unkd54;
    u8 unkd58[0x4];
    Battle1E7F00Object7* unkd5c[6];
    s32 unkd74[6];
    s32 unkd8c[6];
    Battle1E7F00Reader unkda4[6];
    u8 unkdd4[0x140];
    u8 unkf14;
    u8 unkf15[0x1F93];
    u8 unk2ea8;
    s8 unk2ea9;
    s8 unk2eaa;
};

struct Battle1E7F00Object23
{
    u8 unk00[0x40];
    Battle1E7F00Object25* unk40;
};

struct Battle1E7F00Object25
{
    u8 unk00[0x534];
    u8 unk534;
};

struct Battle1E7F00Object22
{
    u8 unk00[0x78];
    void* unk78;
};

struct Battle1E5B90Object;

void func_001E5B90(void* self, Battle1E5B90Object* object, const u8* source, s16 mode);

struct Battle1EE5A0Actor;

void func_001EE5A0(void* self, Battle1EE5A0Actor* actor);

void func_00270F90(void* object0, void* object1, s32 value2);

u8 func_00270B40(void* object0, void* object1, void* object2, void* object3, void* object4, void* object5, s32 value6, s32 value7, s32 value8);

void func_00270410(void* object0, s32 value1);

extern s16 D_1B6088[4];

void func_002A24F0(void* object0, float value1, float value2);

u8 func_00265660(void* object0, void* object1, void* object2);

void func_0026FE50(void* object0, void* object1, s32 value2);

void func_001E17F0(void* self, Battle1E17F0Object2* object, Battle1E17F0Object3* object2);

u8 func_0028FDF0(BattleActor* self, void* object);

void func_001E1630(void* self, u8* data, Battle1E1630Object4* object2);

u8 func_002AEAA0(void* object0, s32 value1);

u8 func_002AE820(void* object0, s32 value1, s32 value2, u8 value3, s32 value4);

void func_00120000(s32 value0, s32 value1, s32 value2);

struct Battle28A6E0Object;

void func_0028A6E0(Battle28A6E0Object* self);

void func_002AB440(void* object0);

void func_0029FB00(void* object0);

float func_002AEF70(void* object0, float value1);

void func_002A2070(void* object0);

void func_002A2190(void* object0);

void func_00270440(void* object0, u32 value1);

void func_002AA3F0(void* object0, void* object1, s32 value2, s32 value3, s32 value4, s32 value5, float value6);

/**
 * @brief Find an entry in a table of offsets.
 * @param data Table, or null.
 * @param count Number of entries.
 * @param index Entry.
 * @return The entry, or null.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline void* find_entry(Battle1E7F00Object7* data, s32 count, s32 index)
{
    if (data == 0)
    {
        return 0;
    }

    if (index < 0 || index >= count)
    {
        return 0;
    }

    // TODO: the two casts keep the pointer apart from the index; I haven't worked out what the original did.
    Battle1E7F00Object7* table = (Battle1E7F00Object7*)(s32)data;
    table = (Battle1E7F00Object7*)(u32)table;
    s32 offset = table->unk08[index].unk00;

    if (offset == 0)
    {
        return 0;
    }

    return (u8*)data + offset;
}

/**
 * @brief Get the type of an entry in a table.
 * @param data Table, or null.
 * @param count Number of entries.
 * @param index Entry.
 * @return The type, or -1.
 */
static inline s32 entry_type(Battle1E7F00Object7* data, s32 count, s32 index)
{
    if (data == 0)
    {
        return -1;
    }

    if (index < 0 || index >= count)
    {
        return -1;
    }

    return ((Battle1E7F00Object16*)data)[index + 1].unk04;
}

/**
 * @brief Compute the checksum of the five status skill levels.
 * @param levels Encoded levels.
 * @return The checksum.
 */
static inline u32 levels_checksum(const u8* levels)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 5; entry++)
    {
        checksum ^= levels[entry];
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Read a status skill level.
 * @param equipment Character's equipment.
 * @param index Skill.
 * @return The level, or zero when the checksum is wrong.
 */
static inline s32 reduced_level(LibCharacterEquipment* equipment, s32 index)
{
    const u8* levels = equipment->encoded_status_skill_levels;
    return equipment->status_skill_levels_checksum != levels_checksum(levels) ? 0 : levels[index] ^ 0x77;
}

/**
 * @brief Read a status skill level.
 * @param equipment Character's equipment.
 * @param index Skill.
 * @return The level, or zero when the checksum is wrong.
 */
static inline s32 status_skill_level(LibCharacterEquipment* equipment, s32 index)
{
    const u8* levels = equipment->encoded_status_skill_levels;

    if (equipment->status_skill_levels_checksum != levels_checksum(levels))
    {
        return 0;
    }

    return levels[index] ^ 0x77;
}

/**
 * @brief Give a character an animation and remember its handle.
 * @param character Character.
 * @param index Animation slot.
 * @param animation Animation data.
 * @param handle Handle of the loaded data.
 */
static inline void set_animation(Battle1E7F00Object6* character, s32 index, Battle1E7F00Object7* animation, s32 handle)
{
    character = (Battle1E7F00Object6*)(u32)character;
    character->unkda4[index].set(animation);
    character->unkd5c[index] = animation;
    character->unkd74[index] = handle;
}

void func_001E7F00(Battle1E7F00Object12* self, Battle1E7F00Object7* object, s32 handle, s16 kind, s32 index, s32 value4, s32 sound, s32 relocate)
{
    s32 j;
    s32 entry_count = object->unk06;
    Battle1E7F00Object15* group = self->unkd0->unk70;
    Battle1E7F00Object6* character = group->unk78[kind == 0 ? index : index + self->unk54];
    func_001E5B90(self, (Battle1E5B90Object*)character, (const u8*)find_entry(object, entry_count, 0), kind);

    if (kind == 1)
    {
        if (self->unk8c < character->unk698)
        {
            self->unk8c = character->unk698;
        }

        func_001EE5A0(self, (Battle1EE5A0Actor*)character);
    }

    func_00270F90(character, find_entry(object, entry_count, 1), 1);
    func_00270B40(character, D_1B6468->unk18->unk14, g_update_list, ((void*)D_1B6624), ((void*)D_1B6628), g_renderer, 1, 2, 0);
    func_00270410(character, self->unkd0->unk78->unk40->unk534);

    if (kind == 0)
    {
        character->unk60 = self->unk400[self->unk66[index]];
        func_002A24F0(character, 0.017453292f * (D_1B6468->unk2c_bits.bit7 ? D_1B6088[self->unka0] : 270.0f), 0.0f);
    }
    else
    {
        float z = self->unkac - self->unkb4 / 10000.0f * self->unk430[index].z;
        float x = self->unka8 + self->unkb0 / 10000.0f * self->unk430[index].x;
        FieldVec4A* position = &self->unk430[index];
        position->x = x;
        position->z = z;
        position->w = 1.0f;
        character->unk60 = self->unk430[index];
        func_002A24F0(character, self->unk4b0[index], 0.0f);

        if (character->unkf14 != 0)
        {
            character->unk530 = 0;
            character->unk544_bits.bit7 = 1;
            character->unk545_bits.bit0 = 1;
        }
        else if (character->unk6a8 > 0.0f)
        {
            void* map = self->unkd0->unk6c->unk78;
            float height = 0.0f;
            func_00265660(map, &self->unk430[index], &height);
            self->unk430[index].y = height - character->unk6a8;
            character->unk60 = self->unk430[index];
            character->unk533 = 1;
        }
    }

    s32 motions = (s32)find_entry(object, entry_count, 2);
    s32 memory = 0;

    if (relocate != 0)
    {
        s32 size = (s32)find_entry(object, entry_count, 3) - motions;
        memory = func_00100B00(size + 0x100, 0);
        func_00121FE0(0);
        s32 source = motions;
        motions = (memory + 0x7F) & ~0x7F;
        memcpy((void*)motions, (void*)source, size + 0x48);
    }

    if (kind == 0)
    {
        s32 size = (s32)find_entry(object, entry_count, 3) - motions;
        s32 copy = func_00100B00(size + 0x80, 0);
        func_00121FE0(0);
        memcpy((void*)copy, (void*)motions, size + 0x28);
        character->unkd54 = copy;
    }

    func_0026FE50(character, (void*)motions, memory);
    Battle1E7F00Object7* animations[6];
    s32 handles[6];

    for (s32 i = 5; i >= 0; i--)
    {
        animations[i] = 0;
        handles[i] = 0;
    }

    if (kind == 0)
    {
        for (s32 i = 0; i < 6; i++)
        {
            s32 id = character->unkd8c[i];

            if (id > 0)
            {
                Battle1E7F00Object7* animation = self->unk10c[i + (self->unk1c * 7 + 4)];

                if (animation != 0)
                {
                    animations[i] = animation;
                    handles[i] = self->unk184[i + (self->unk1c * 7 + 4)];
                }
                else
                {
                    for (j = 0; j < 6; j++)
                    {
                        if (id == character->unkd8c[j])
                        {
                            animations[i] = animations[j];
                            handles[i] = handles[j];
                            break;
                        }
                    }
                }
            }
        }
    }

    s32 effects = 0;

    for (s32 i = 0; i < entry_count; i++)
    {
        s32 type = entry_type(object, entry_count, i) & 0xFF00;

        if (type == 0x2100)
        {
            effects++;
        }

        if (type == 0x8000)
        {
            func_001E17F0(self, (Battle1E17F0Object2*)find_entry(object, entry_count, i), (Battle1E17F0Object3*)character);
        }

        if (type == 0x8100 && kind != 0 && func_0028FDF0((BattleActor*)character, 0) == 1)
        {
            func_001E1630(self, (u8*)find_entry(object, entry_count, i), (Battle1E1630Object4*)character);
        }
    }

    if (kind == 0 && func_0028FDF0((BattleActor*)character, 0) == 0)
    {
        for (s32 i = 0; i < 6; i++)
        {
            if (animations[i] != 0)
            {
                Battle1E7F00Object7* data = animations[i];
                s32 count = data->unk06;

                for (s32 j = 0; j < count; j++)
                {
                    if ((entry_type(data, count, j) & 0xFF00) == 0x2100)
                    {
                        effects++;
                    }
                }
            }
        }
    }

    s32 slot = 0;
    func_002AEAA0(character, effects);

    for (s32 i = 0; i < entry_count; i++)
    {
        s32 type = entry_type(object, entry_count, i);

        if ((type & 0xFF00) == 0x2100)
        {
            func_002AE820(character, (s32)find_entry(object, entry_count, i), slot, type, 1);
            slot++;
        }
    }

    if (kind == 0)
    {
        for (s32 i = 0; i < 6; i++)
        {
            if (animations[i] != 0)
            {
                set_animation(character, i, animations[i], handles[i]);
                s32 count;
                s32 j;
                Battle1E7F00Object7* data = animations[i];
                count = data->unk06;

                for (j = 0; j < count; j++)
                {
                    s32 type = entry_type(data, count, j);

                    if ((type & 0xFF00) == 0x2100)
                    {
                        u8 number = (u8)type;
                        number += (u8)(i * 8);
                        func_002AE820(character, (s32)find_entry(data, count, j), slot, number, 1);
                        slot++;
                    }

                    if ((type & 0xFF00) == 0x7400)
                    {
                        func_00120000(self->unkdc, sound, (s32)find_entry(data, count, j));
                    }
                }
            }
        }

        group->unka4[character->unk558] = object;
        group->unkd0[character->unk558] = handle;
    }
    else
    {
        character->unkcc0.set(object);
    }

    if (kind == 0)
    {
        LibCharacterEquipment* equipment = (LibCharacterEquipment*)character->func_slotA0();
        character->unk2ea8 = equipment->battle_strategy;
        character->unk2ea9 = reduced_level(equipment, 2);
        character->unk2eaa = status_skill_level(equipment, 3);
        func_0028A6E0((Battle28A6E0Object*)character);
        character->func_slotD4();
    }

    func_002AB440(character);
    func_0029FB00(character);

    if (character->unk533 != 0 && character->unk6a8 > 0.0f)
    {
        character->func_slot20(0x1A, 0.0f, 1, 0);
    }
    else
    {
        character->func_slot20(0, 0.0f, 1, 0);
    }

    func_002AEF70(character->unk1f0, (float)(u32)(battle_random() % 90));
    func_002A2070(character);
    func_002A2190(character);
    func_00270440(character, 0);
    character->unk544_bits.bit5 = 1;
    FieldVec4A position;
    func_002AA3F0(character, &position, 1, 1, 0, 1, 60.0f);
    character->unk60 = position;

    if (D_1B6468->unk2c_bits.bit7)
    {
        self->unka0++;

        if (D_1B6468->unk2d_bits.bit3 >= self->unka0)
        {
            if (self->unka0 == 1)
            {
                character->unk553 = 0;
            }
            else if (self->unka0 == 2)
            {
                character->unk553 = 1;
            }
        }
        else
        {
            character->unk553 = 2;
        }

        character->func_slot80();
    }
}
#pragma pop

/** Return the word at receiver offset 0xD58. */
u32 func_001E8DD0(const void* object)
{
    const WordGetterOwnertext_001DD3C0* receiver = (const WordGetterOwnertext_001DD3C0*)object;
    return receiver->unkd58;
}

struct Battle1E8DE0Object2;
struct Battle1E8DE0Object11;
struct Battle1E8DE0Object4;
struct Battle1E8DE0Object12;
class Battle1E8DE0Object5;
struct Battle1E8DE0Object10;

struct Battle1E8DE0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1E8DE0Object
{
    u8 unk00[0x4];
    Battle1E8DE0Object4* unk04;
    u8 unk08[0x10];
    Battle1E8DE0Object10* unk18;
    u8 unk1c[0x10];
    union
    {
        u8 unk2c;
        Battle1E8DE0ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    Battle1E8DE0Object2* unk68;
};

struct Battle1E8DE0Object2
{
    s8 unk00;
    u8 unk01[0x3];
    u8 unk04;
    u8 unk05[0xEB];
    s32 unkf0;
};

struct Battle1E8DE0Object3
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
    u8 unkd8[0x148];
};

struct Battle1E8DE0Object8Bits49
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1E8DE0Object8
{
    u8 unk00[0x49];
    union
    {
        u8 unk49;
        Battle1E8DE0Object8Bits49 unk49_bits;
    };
    u8 unk4a[0xA];
    s16 unk54;
    u8 unk56[0x4];
    s16 unk5a[6];
    s16 unk66[53];
    Battle1E8DE0Object11* unkd0;
    u8 unkd4[0x4];
    s32 unkd8;
    u8 unkdc[0x198];
    Battle1E8DE0Object5* unk274[1];
};

struct Battle1E8DE0Object11
{
    u8 unk00[0x18];
    s32 unk18;
    Battle1E8DE0Object12* unk1c[3];
    s32 unk28[17];
    void* unk6c;
    s32 unk70;
    u8 unk74[0x18];
    s32 unk8c;
};

struct Battle1E8DE0Object4
{
    u8 unk00;
    u8 unk01[0x20];
    s8 unk21;
};

struct Battle1E8DE0Object12
{
    s16 unk00;
};

struct Battle1E8DE0Object5Bits540
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

class Battle1E8DE0Object5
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

    u8 unk04[0x53C];
    union
    {
        u8 unk540;
        Battle1E8DE0Object5Bits540 unk540_bits;
    };
    u8 unk541[0x43];
    s16 unk584;
    u8 unk586[0x5FE];
    Battle1E8DE0Object12* unkb84;
};

struct Battle1E8DE0Object9
{
    s16 unk00[1];
    s16 unk02;
    s16 unk04;
    u8 unk06[0x2];
};

struct Battle1E8DE0Object10
{
    u8 unk00[0x110];
    s32 unk110;
};

s32 func_00268B10(void* object0);

s32 func_002689C0(void* object0);

s32 func_00266080(void* object0);

void func_00265080(void* object0, void* value1);

s32 func_00220570(void* object0);

void* func_001F5EF0(void* self, s32 kind);

void func_00277AB0(void* object0, void* object1);

s32 func_00408EA0(void* object0, s32 value1, s32 value2, void* object3, void* object4, void* object5, void* object6, s32 value7);

s32 func_00221920(void* object0);

s32 func_0023DAE0(s32 value0);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

void func_001E8DE0(Battle1E8DE0Object8* value)
{
    Battle1E8DE0Object9 data;
    Battle1E8DE0Object5* target2;
    void* result;
    void* result2;
    void* value70;
    void* valued8;
    s32 state;
    s32 state2;
    s32 state3;
    bool state4;
    Battle1E8DE0Object4* target;
    Battle1E8DE0Object3* target4;
    Battle1E8DE0Object2* target5 = ((Battle1E8DE0Object*)D_1B6468)->unk68;
    result = (void*)func_00100B00((battle_random() & 0xFF) + 8, 0);

    s32 stage = target5->unk04;

    switch (stage)
    {
        case 0:
        {
            void* memory = (void*)func_00100AC0(0x200, 0);

            if (memory != 0)
            {
                memory = (void*)func_00268B10(memory);
            }

            target4 = (Battle1E8DE0Object3*)memory;
            break;
        }
        case 0x36:
        {
            void* memory = (void*)func_00100AC0(0x220, 0);

            if (memory != 0)
            {
                memory = (void*)func_002689C0(memory);
            }

            target4 = (Battle1E8DE0Object3*)memory;
            break;
        }
        case 2:
        case 4:
        case 5:
        case 6:
        case 0xD:
        case 0xF:
        case 0x2A:
            BattleClass15F060* target3 = new (0) BattleClass15F060(stage);

            target4 = (Battle1E8DE0Object3*)target3;
            break;
        default:
        {
            void* memory = (void*)func_00100AC0(0x200, 0);

            if (memory != 0)
            {
                memory = (void*)func_00266080(memory);
            }

            target4 = (Battle1E8DE0Object3*)memory;
            break;
        }
    }

    func_00265080(value->unkd0->unk6c, target4);

    if ((u32)(resident_next_random_word() & 0x1FFFF) >= 0xD8A2)
    {
        void* result6 = (void*)func_00100AC0(0x110, 0);

        if (result6 != 0)
        {
            result6 = (void*)func_00220570(result6);
        }

        value->unkd0->unk18 = (s32)result6;
    }

    result2 = (void*)func_00100B00((resident_next_random_word() & 0xFF) + 0x10, 0);
    value70 = (void*)value->unkd0->unk70;
    valued8 = (void*)value->unkd8;
    state4 = 0;
    value->unk54 = 0;
    Battle1E8DE0Object4* target7 = ((Battle1E8DE0Object*)D_1B6468)->unk04;
    target = target7;
    target7 = (Battle1E8DE0Object4*)((u8*)target7 + 0x21);
    state = target7->unk00;

    for (s32 i = 0; i < 3; i++)
    {
        s16 state6 = value->unkd0->unk1c[i]->unk00;
        void* result4 = 0;

        if (state6 != 0)
        {
            if ((u32)(func_0011DF70(func_001012D0(func_0010D8E0())) & 0xF) >= 8)
            {
                result4 = (void*)func_00100B00(battle_random() % 130 + 0x40, 0);
            }

            target2 = (Battle1E8DE0Object5*)func_001F5EF0(value, state6);
            func_00100B40(result4);
            target2->unkb84 = value->unkd0->unk1c[i];
            func_00277AB0(target2, (void*)value->unkd0->unk28[i]);
            func_00273350((Battle273350Object2*)value70, (Battle273350Object3*)target2, 0);
            s32 state7 = 0;

            for (s32 j = 0; j < 7; j++)
            {
                if (((LibBattleSetup*)valued8)->get_file_key(j + 3 + i * 7) != -1)
                {
                    state7++;
                }
            }

            s16 value54 = value->unk54;

            if (value54 == 0)
            {
                state2 = state6;
            }

            if (state == state6)
            {
                state3 = (s16)value54;
                state4 = 1;
            }

            for (s32 k = 0; k < 0x20; k++)
            {
                if (func_00408EA0((void*)target2->func_slotA0(), target2->unkb84->unk00, k, 0, 0, 0, 0, 0) != 0)
                {
                    target2->unk540_bits.bit7 = 1;
                    break;
                }
            }

            target2->unk584 = i;
            value->unk66[value->unk54] = i;
            value->unk274[value->unk54] = target2;
            value->unk5a[i] = state7;
            value->unk54++;
            *(s16*)((u8*)&data + i * 2) = state6;
        }
        else
        {
            *(s16*)((u8*)&data + i * 2) = -(i + 1);
            value->unk5a[i] = 0;
        }
    }

    if ((*(s16*)((u8*)&data) == data.unk02 || *(s16*)((u8*)&data) == data.unk04 || data.unk02 == data.unk04) && ((Battle1E8DE0Object*)D_1B6468)->unk2c_bits.bit7 == 0)
    {
        value->unk49_bits.bit5 = 1;

        while (1)
        {
        }
    }

    if (!state4)
    {
        target->unk21 = state2;
        state3 = 0;
    }

    ((Battle1E8DE0Object*)D_1B6468)->unk68->unk00 = state3;
    func_00100B40(result);

    if (value->unkd0->unk18 == 0)
    {
        void* result7 = (void*)func_00100AC0(0x110, 0);

        if (result7 != 0)
        {
            result7 = (void*)func_00220570(result7);
        }

        value->unkd0->unk18 = (s32)result7;
    }

    void* result8 = (void*)func_00100AC0(0x24, 0);

    if (result8 != 0)
    {
        result8 = (void*)func_00221920(result8);
    }

    value->unkd0->unk8c = (s32)result8;
    func_00100B40(result2);
    void* result3 = (void*)func_00100B00(func_0010CAA0(0x40) + 0x10, 0);
    Battle1E8DE0Object2* target6 = ((Battle1E8DE0Object*)D_1B6468)->unk68;
    s32 result9 = func_00100AC0(0x114, 0);

    if (result9 != 0)
    {
        result9 = func_0023DAE0(result9);
    }

    target6->unkf0 = result9;
    g_update_list->append_node((void*)target6->unkf0, -1);
    func_00100B40(result3);
    BattleClass15C110* result5 = new (0) BattleClass15C110;

    ((LibRenderer*)g_renderer)->append_node(result5, -1);
    ((Battle1E8DE0Object*)D_1B6468)->unk18->unk110 = (s32)result5;
    func_00121FE0(0);
}
#pragma pop

/**
 * @brief Report zero; the base class's answer.
 * @param object Object.
 * @return Always zero.
 */
s32 func_001E9500(void* object)
{
    return 0;
}

struct Battle1E9510Object7;
struct Battle1E9510Object8;
struct Battle1E9510Object2;
struct Battle1E9510Object6
{
    u8 unk00[0x2];
};

struct Battle1E9510Object5
{
    Battle1E9510Object6 unk00[12];
    s32 unk18;
    s32 unk1c;
    u8 unk20[0x34];
    s16 unk54;
    s16 unk56;
    u8 unk58[0x2];
    s16 unk5a[3];
    s16 unk60[56];
    Battle1E9510Object7* unkd0;
    u8 unkd4[0x8];
    s32 unkdc;
};

struct Battle1E9510Object
{
    u8 unk00[0x10C];
    void* unk10c;
    u8 unk110[0x74];
    s32 unk184;
};

struct Battle1E9510Object7
{
    u8 unk00[0x1C];
    Battle1E9510Object8* unk1c[21];
    Battle1E9510Object2* unk70;
};

struct Battle1E9510Object8
{
    s16 unk00;
};

struct Battle1E9510Object2
{
    u8 unk00[0x78];
    BattleActor* unk78;
};

struct Battle1E9510Object4
{
    u8 unk00[0x5A];
    s16 unk5a;
};

void func_001E7F00(Battle1E7F00Object12* self, Battle1E7F00Object7* object, s32 handle, s16 kind, s32 index, s32 value4, s32 sound, s32 relocate);

struct BattleActor;

void func_001E9510(Battle1E9510Object5* self)
{
    s32 value1c = self->unk1c;

    if (self->unk5a[value1c] - 1 < self->unk60[value1c])
    {
        Battle1E9510Object* target4 = (Battle1E9510Object*)(value1c * 7);
        target4 = (Battle1E9510Object*)((u8*)target4 + 3);
        target4 = (Battle1E9510Object*)((s32)target4 * 4);
        target4 = (Battle1E9510Object*)((s32)target4 + (s32)self);
        func_001E7F00((Battle1E7F00Object12*)self, (Battle1E7F00Object7*)target4->unk10c, target4->unk184, 0, self->unk56, self->unkd0->unk1c[value1c]->unk00, value1c, 0);
        self->unk56++;

        if (self->unk56 >= self->unk54)
        {
            if (D_1B6468->unk2c_bits.bit7 == 0)
            {
                Battle1E9510Object2* target3 = self->unkd0->unk70;
                s32 state2 = 0;

                do
                {
                    BattleActor* target = target3->unk78;

                    if (target != 0 && func_0028FDF0(target, 0) == 0)
                    {
                        target->func_slot80();
                    }

                    state2++;
                    target3 = (Battle1E9510Object2*)((u8*)target3 + 4);
                } while (state2 < 0xB);
            }

            D_1B6468->unk68->unk01 = 2;
            resident_sound_bank_set_upload((ResidentSoundBankSet*)self->unkdc);
            self->unk18++;
            self->unk1c = 0;
            return;
        }

        s32 state = value1c + 1;

        if (state < 3)
        {
            Battle1E9510Object4* target2 = (Battle1E9510Object4*)&self->unk00[state];

            do
            {
                if (target2->unk5a > 0)
                {
                    self->unk1c = state;
                    return;
                }

                state++;
                target2 = (Battle1E9510Object4*)((u8*)target2 + 2);
            } while (state < 3);
        }
    }
}

struct Battle1E96B0Object18;
struct Battle1E96B0Object17;
struct Battle1E96B0Object14;
struct Battle1E96B0Object19;
struct Battle1E96B0Object3;
class Battle1E96B0Object4;
struct Battle1E96B0Object16;

struct Battle1E96B0Object8Bits48
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1E96B0Object8Bits49
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle1E96B0Object8
{
    u8 unk00[0x18];
    s32 unk18;
    s32 unk1c;
    u8 unk20[0x28];
    union
    {
        u8 unk48;
        Battle1E96B0Object8Bits48 unk48_bits;
    };
    union
    {
        u8 unk49;
        Battle1E96B0Object8Bits49 unk49_bits;
    };
    u8 unk4a[0x4];
    s16 unk4e;
    u8 unk50[0x2];
    s16 unk52;
    s16 unk54;
    u8 unk56[0x2];
    s16 unk58;
    s16 unk5a[17];
    s16 unk7c[14];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    u8 unkb8[0x18];
    Battle1E96B0Object14* unkd0;
    u8 unkd4[0xA0];
    s32 unk174[34];
    Battle1E96B0Object4* unk1fc[129];
    FieldVec4A unk400[3];
};

struct Battle1E96B0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1E96B0ObjectBits2d
{
    u8 bit0 : 3;
    u8 bit3 : 2;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle1E96B0Object
{
    u8 unk00[0x4];
    Battle1E96B0Object16* unk04;
    u8 unk08[0x10];
    Battle1E96B0Object17* unk18;
    u8 unk1c[0x10];
    union
    {
        u8 unk2c;
        Battle1E96B0ObjectBits2c unk2c_bits;
    };
    union
    {
        u8 unk2d;
        Battle1E96B0ObjectBits2d unk2d_bits;
    };
    u8 unk2e[0x3A];
    Battle1E96B0Object18* unk68;
};

struct Battle1E96B0Object18Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1E96B0Object18
{
    u8 unk00[0x4];
    u8 unk04;
    u8 unk05;
    u8 unk06[0x2];
    union
    {
        u8 unk08;
        Battle1E96B0Object18Bits8 unk08_bits;
    };
    u8 unk09[0x4B];
    u16 unk54;
    u8 unk56[0x10];
    u16 unk66;
};

struct Battle1E96B0Object17Bits1e4
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1E96B0Object17
{
    u8 unk00[0x1E4];
    union
    {
        u8 unk1e4;
        Battle1E96B0Object17Bits1e4 unk1e4_bits;
    };
};

struct Battle1E96B0Object14
{
    u8 unk00[0x34];
    Battle1E96B0Object19* unk34[15];
    Battle1E96B0Object3* unk70;
};

struct Battle1E96B0Object19
{
    s16 unk00;
};

struct Battle1E96B0Object3
{
    u8 unk00[0x78];
    Battle1E96B0Object4* unk78[11];
};

class Battle1E96B0Object4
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0xB14];
    LibCharacterRecord* unkb84;
};

struct Battle1E96B0Object16
{
    u8 unk00[0x20];
    u8 unk20;
};

struct Battle243BA0Object;

void* func_00243BA0(Battle243BA0Object* self);

struct Battle2439A0Object2;

s32 func_002439A0(Battle2439A0Object2* self);

extern u8 D_1B607C[2][2];
extern u8 D_1B6080[4][2];

void func_00408600(s32 value0, s32 value1, float* x, float* z);

u8 func_00291010(BattleActor* self);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Move a rate into the range that the game uses.
 * @param rate Rate, a multiple of ten.
 * @return Rate from 0x27 to 0x153.
 */
static inline s32 clamp_rate(s32 rate)
{
    rate += 0x27;

    if (rate > 0x153)
    {
        rate = 0x153;
    }
    else if (rate < 0x27)
    {
        rate = 0x27;
    }

    return rate;
}

/**
 * @brief Set a point.
 * @param point Receives the coordinates.
 * @param x X coordinate.
 * @param y Y coordinate.
 * @param z Z coordinate.
 */
static inline void set_point(FieldVec4A& point, float x, float y, float z)
{
    point.y = y;
    point.x = x;
    point.z = z;
    point.w = 1.0f;
}

void func_001E96B0(Battle1E96B0Object8* self)
{
    if (self->unk48_bits.bit7 != 0)
    {
        s32 value58 = self->unk58;

        if (value58 == 0 && ((Battle1E96B0Object*)D_1B6468)->unk68->unk05 != 0 && self->unk49_bits.bit2 == 0)
        {
            void* result = (void*)func_00100AC0(0x120, 0);

            if (result != 0)
            {
                result = (void*)(s32)func_00243BA0((Battle243BA0Object*)result);
            }

            if (result != 0 && func_002439A0((Battle2439A0Object2*)result) != 0)
            {
                ((LibRenderer*)g_renderer)->append_node(result, -1);
            }

            ((Battle1E96B0Object*)D_1B6468)->unk18->unk1e4_bits.bit3 = 1;
        }

        s16 state = self->unkd0->unk34[value58]->unk00;

        for (s32 i = 0; i < 4; i++)
        {
            if (self->unk7c[i] == state && state != 0)
            {
                void* value174 = (void*)self->unk174[i];
                func_001E7F00((Battle1E7F00Object12*)self, (Battle1E7F00Object7*)value174, (s32)value174, 1, value58, (s16)state, -1, 1);
                break;
            }
        }

        value58++;

        if (value58 >= self->unk52)
        {
            self->unk98 = 0;
            self->unk9c = 0;

            if (((Battle1E96B0Object*)D_1B6468)->unk2c_bits.bit7 == 0)
            {
                self->unk48_bits.bit6 = 1;
            }

            Battle1E96B0Object3* group = self->unkd0->unk70;

            for (s32 k = 0; k < 11; k++)
            {
                Battle1E96B0Object4* unit = group->unk78[k];

                if (unit != 0 && func_0028FDF0((BattleActor*)unit, 0) == 1)
                {
                    unit->func_slot80();
                    self->unk9c += lib_character_level(unit->unkb84);
                }
            }

            for (s32 n = 0; n < 3; n++)
            {
                float x;
                float z;

                if (((Battle1E96B0Object*)D_1B6468)->unk2c_bits.bit7 != 0)
                {
                    const u8* position;

                    if (((Battle1E96B0Object*)D_1B6468)->unk2d_bits.bit3 + ((Battle1E96B0Object*)D_1B6468)->unk2d_bits.bit5 < 3)
                    {
                        position = D_1B607C[n];
                    }
                    else
                    {
                        position = D_1B6080[n];
                    }

                    x = position[0] * 40;
                    z = position[1] * 40;

                    if (((Battle1E96B0Object*)D_1B6468)->unk68->unk04 == 0x1F && ((Battle1E96B0Object*)D_1B6468)->unk2d_bits.bit3 + ((Battle1E96B0Object*)D_1B6468)->unk2d_bits.bit5 < 3)
                    {
                        z += 2800.0f;
                    }
                }
                else
                {
                    func_00408600(((Battle1E96B0Object*)D_1B6468)->unk04->unk20, n, &x, &z);
                }

                switch (((Battle1E96B0Object*)D_1B6468)->unk68->unk05)
                {
                    case 1:
                        x -= 4000.0f;
                        break;
                    case 2:
                    case 3:
                        x -= 3000.0f;
                        break;
                }

                float left = self->unka8 + self->unkb0 / 10000.0f * x;
                float top = self->unkac - self->unkb4 / 10000.0f * z;
                set_point(self->unk400[n], left, 0.0f, top);
            }

            s32 order[3];
            s32 count = 0;
            s32 place = 0;

            for (s32 m = 0; m < 11; m++)
            {
                Battle1E96B0Object4* unit = group->unk78[m];

                if (unit != 0 && func_0028FDF0((BattleActor*)unit, 0) == 0)
                {
                    unit->unk60 = self->unk400[place];
                    place++;
                    self->unk98 += lib_character_level(unit->unkb84);

                    if (!func_00291010((BattleActor*)unit))
                    {
                        order[count++] = m;
                    }
                }
            }

            if (self->unk54 != 0)
            {
                self->unk98 /= self->unk54;
            }

            if (self->unk52 != 0)
            {
                self->unk9c /= self->unk52;
            }

            if (count >= 2)
            {
                for (s32 p = 0; p < 18; p++)
                {
                    s32 index = func_0010CAA0(count);
                    s32 value = order[0];
                    order[0] = order[index];
                    order[index] = value;
                }

                count = 2;
            }

            s32 difference = self->unk9c - self->unk98;

            if (difference <= 0)
            {
                difference *= 250;
            }
            else if (difference < 40)
            {
                difference *= 65;
            }
            else
            {
                difference = (difference - 40) * 30 + 0xA28;
            }

            difference = difference / 25 + 100;

            if (difference < 0)
            {
                difference = 0;
            }

            if (difference > 300)
            {
                difference = 300;
            }

            s32 rate;
            Battle1E96B0Object* root = ((Battle1E96B0Object*)D_1B6468);

            if (root->unk68->unk08_bits.bit5 == 0)
            {
                difference = 0;
            }

            rate = clamp_rate(difference / 10 * 10);
            u16 mask = ((rate & 0xFF) << 8) + ((u8)resident_next_random_word() & 0xFF);
            root->unk68->unk54 = rate ^ mask;
            root->unk68->unk66 = mask;

            for (s32 q = 0; q < count; q++)
            {
                self->unk1fc[q] = group->unk78[order[q]];
            }

            self->unk4e = count;
            self->unk48_bits.bit5 = 1;

            for (s32 j = 0; j < 3; j++)
            {
                if (self->unk5a[j] > 0)
                {
                    self->unk1c = j;
                    self->unk18++;
                    return;
                }
            }

            return;
        }

        self->unk58 = value58;
    }
}
#pragma pop

struct Battle1E9F30Object;
struct Battle1E9F30Object2;
struct Battle1E9F30Object6;
class Battle1E9F30Object3;
struct Battle1E9F30Object4;

struct Battle1E9F30Object5
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x8C];
    float unka8;
    float unkac;
    float unkb0;
    float unkb4;
    u8 unkb8[0x18];
    Battle1E9F30Object* unkd0;
    u8 unkd4[0x3C];
    Battle1E9F30Object2* unk110;
    u8 unk114[0x16D];
    u8 unk281;
};

struct Battle1E9F30Object
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x54];
    Battle1E9F30Object6* unk6c;
    u8 unk70[0x74];
    s32 unke4;
    u8 unke8[0x8];
    Battle1E9F30Object4* unkf0;
};

struct Battle1E9F30Object2
{
    u8 unk00[0x6];
    u16 unk06;
    u8 unk08[0xC];
    u32 unk14;
};

struct Battle1E9F30Object6
{
    u8 unk00[0x78];
    Battle1E9F30Object3* unk78;
};

class Battle1E9F30Object3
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

    u8 unk04[0x1B0];
    float unk1b4;
    float unk1b8;
    float unk1bc;
    float unk1c0;
    u8 unk1c4[0x2C];
    s8 unk1f0;
};

struct Battle1E9F30Object4
{
    s32 unk00;
    u8 unk04[0xE4];
    s32 unke8;
    u8 unkec[0x154];
    s32 unk240;
    u8 unk244[0xC];
};

s32 func_003AF3F0(void* object0);

void func_00265BD0(void* object0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, void* object6);

void func_001E1450(void* self);

struct Battle3BD070Object2;
struct Battle3BD070Object3;

s32 func_003BD070(Battle3BD070Object2* self, Battle3BD070Object3* object);

void func_001E9F30(Battle1E9F30Object5* self)
{
    FieldVec4A vector;
    u32 state4;

    if (self->unk281 == 4)
    {
        void* result = (void*)func_00100AC0(0xC, 0);

        if (result != 0)
        {
            result = (void*)func_003AF3F0(result);
        }

        self->unkd0->unke4 = (s32)result;
        Battle1E9F30Object* target4 = self->unkd0;
        Battle1E9F30Object2* target = self->unk110;
        Battle1E9F30Object3* target2 = target4->unk6c->unk78;
        func_00265BD0(target2, (s32)target, target4->unk14, (s32)g_update_list, D_1B6624, D_1B6628, g_renderer);
        target2->func_slot40();
        target2->unk1f0 = 1;
        self->unka8 = target2->unk1b4;
        self->unkac = target2->unk1c0;
        self->unkb0 = target2->unk1b8 - target2->unk1b4;
        self->unkb4 = target2->unk1c0 - target2->unk1bc;
        func_001E1450(self);

        s32 count = target->unk06;

        if (target == 0)
        {
            state4 = -1;
        }
        else if (1 >= count)
        {
            state4 = -1;
        }
        else
        {
            state4 = target->unk14;
        }

        float scale = (float)(u32)(state4 & 0xFF);
        s32 state = (state4 >> 8) & 0xFF;
        vector.x = scale;
        float scale2 = (float)(u32)state;
        s32 state2 = (state4 >> 0x10) & 0xFF;
        vector.y = scale2;
        float scale3 = (float)(u32)state2;
        s32 state3 = (state4 >> 0x18) & 0xFF;
        vector.z = scale3;
        vector.w = (float)(u32)state3;
        Battle1E9F30Object4* target3 = (Battle1E9F30Object4*)new (0) BattleClass16FB00;

        self->unkd0->unkf0 = target3;
        func_003BD070((Battle3BD070Object2*)self->unkd0->unkf0, (Battle3BD070Object3*)&vector);
        self->unk18++;
    }
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_001EA190(void* object)
{
}

struct Battle1EA1A0Object26;
struct Battle1EA1A0Object28;
struct Battle1EA1A0Object32;
struct Battle1EA1A0Object31;
struct Battle1EA1A0Object25;
struct Battle1EA1A0Object24;
struct Battle1EA1A0Object10;
struct Battle1EA1A0Object6Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1EA1A0Object6
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x28];
    u8 unk44;
    u8 unk45;
    u8 unk46;
    u8 unk47[0x2];
    union
    {
        u8 unk49;
        Battle1EA1A0Object6Bits49 unk49_bits;
    };
    u8 unk4a[0x22];
    s16 unk6c[8];
    u8 unk7c[0x54];
    Battle1EA1A0Object26* unkd0;
    u8 unkd4[0x4];
    Battle1EA1A0Object28* unkd8;
    u8 unkdc[0x10];
    void* unkec[8];
    u8 unk10c[0x100];
    void* unk20c[24];
    s32 unk26c;
    u8 unk270[0x10];
    u8 unk280;
    u8 unk281[0x17];
    u8 unk298;
};

struct Battle1EA1A0Object26
{
    u8 unk00[0x1C];
    s16* unk1c[17];
    void* unk60;
    u8 unk64[0x4];
    void* unk68;
    u8 unk6c[0x20];
    void* unk8c;
    u8 unk90[0x84];
    void* unk114;
};

struct Battle1EA1A0Object2Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1EA1A0Object2
{
    u8 unk00[0x18];
    Battle1EA1A0Object31* unk18;
    u8 unk1c[0x10];
    union
    {
        u8 unk2c;
        Battle1EA1A0Object2Bits2c unk2c_bits;
    };
    u8 unk2d[0x2];
    u8 unk2f;
    u8 unk30[0x38];
    Battle1EA1A0Object25* unk68;
};

struct Battle1EA1A0Object3
{
    u8 unk00[0x110];
    u8 unk110;
};

struct Battle1EA1A0Object28
{
    u8 unk00[0x790];
    Battle1EA1A0Object32* unk790;
};

struct Battle1EA1A0Object32
{
    u8 unk00[0x66F];
    u8 unk66f;
};

struct Battle1EA1A0Object31
{
    u8 unk00[0xE0];
    s32 unke0;
};

struct Battle1EA1A0Object25
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u16 unk5a;
    u16 unk5c;
    u8 unk5e[0x22];
    void* unk80;
    Battle1EA1A0Object24* unk84;
    u8 unk88[0x4];
    void* unk8c;
    void* unk90;
    void* unk94;
    u8 unk98[0x6C];
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    Battle1EA1A0Object10* unk114;
};

struct Battle1EA1A0Object33
{
    s32 unk00;
    s32 unk04;
};

struct Battle1EA1A0Object24
{
    u8 unk00[0x6];
    u16 unk06;
    Battle1EA1A0Object33 unk08[1];
};

struct Battle1EA1A0Object12
{
    u8 unk00[0x8];
    s32 unk08;
    u8 unk0c[0x4];
    u8 unk10[0xC];
    s32 unk1c;
};

struct Battle1EA1A0Object27
{
    s16 unk00;
    s16 unk02;
    u8 unk04[0x4];
    s32 unk08;
    u8 unk0c[0x14];
    u64 unk20;
};

s32 func_0010EB90(s32 value0, s32 value1, s32 value2, s32 value3);

s32 func_0010F250(s32 value0, s32 value1);

s32 func_00257BE0(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

s32 func_00257B30(s32 value0, s32 value1);

s32 func_00257AD0(s32 value0, s32 value1);

extern u8 D_1B6078[2];

void func_00456D60(void* object0, void* object1);

void func_00264D20(void* object0, s32 value1, void* object2);

void func_003779E0(void* object0, void* object1);

void func_00221250(void* object0, s32 value1);

s32 func_00465520(void* object0, void* object1);

void func_001F2A80(s32 value, s32 value2, s16 value3, s32 value4, s32 value5, s16 value6, s32 value7, s16 value8, s16 value9, s32 value10, s32 value11);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
struct Battle1EA1A0Object10
{
    Battle1EA1A0Object24* unk00;
    s32 unk04;

    Battle1EA1A0Object10()
    {
        unk00 = 0;
        unk04 = 0;
    }

    ~Battle1EA1A0Object10();
};

struct Battle1EA1A0Reader
{
    Battle1EA1A0Object24* data;
    s32 count;

    void set(Battle1EA1A0Object24* value)
    {
        data = value;
        count = value->unk06;
    }

    void* find_entry(s32 index)
    {
        if (data == 0)
        {
            return 0;
        }

        if (index < 0 || index >= count)
        {
            return 0;
        }

        // TODO: the two casts keep the pointer apart from the index; I haven't worked out what the original did.
        Battle1EA1A0Object24* table = (Battle1EA1A0Object24*)(s32)data;
        table = (Battle1EA1A0Object24*)(u32)table;
    s32 offset = table->unk08[index].unk00;

        if (offset == 0)
        {
            return 0;
        }

        return (u8*)data + offset;
    }

    s32 entry_type(s32 index)
    {
        if (data == 0)
        {
            return -1;
        }

        if (index < 0 || index >= count)
        {
            return -1;
        }

        return ((Battle1EA1A0Object33*)data)[index + 1].unk04;
    }
};

/**
 * @brief Find the texture header inside an image file.
 * @param image Image file.
 * @return The header.
 */
static inline Battle1EA1A0Object27* texture_header(Battle1EA1A0Object12* image)
{
    u8* base = image->unk10;
    return (Battle1EA1A0Object27*)(base + image->unk1c);
}

/**
 * @brief Find the texture's pixels inside an image file.
 * @param image Image file.
 * @return The pixels.
 */
static inline u8* texture_pixels(Battle1EA1A0Object12* image)
{
    u8* base = image->unk10;
    return base + ((Battle1EA1A0Object27*)(base + image->unk1c))->unk08;
}

/**
 * @brief Round an address up to 128 bytes.
 * @param block Address.
 * @return The rounded address.
 */
static inline s32 align_block(s32 block)
{
    return (block + 0x7F) & ~0x7F;
}

/**
 * @brief Allocate a block from a heap, or with func_001DF2F0 when there is none.
 * @param heap Heap, or zero.
 * @param self Object whose battle object allocates.
 * @param size Size in bytes.
 * @return The block, or zero.
 */
static inline s32 allocate_block(s32 heap, Battle1EA1A0Object6* self, u32 size)
{
    if (heap != 0)
    {
        return func_001135B0(heap, size);
    }

    return func_001DF2F0((Battle1DF2F0Object*)self->unkd0, size, 0x80);
}

void func_001EA1A0(Battle1EA1A0Object6* self)
{
    if (self->unk280 == 4)
    {
        Battle1EA1A0Object28* owner = self->unkd8;
        void* reader = self->unkd0->unk60;
        Battle1EA1A0Reader sounds;
        sounds.set((Battle1EA1A0Object24*)(s32)((LibBattleSetup*)owner)->get_file_buffer(0));

        if (self->unk45 == 0)
        {
            if (!((Battle1EA1A0Object2*)D_1B6468)->unk2c_bits.bit7)
            {
                s32 sound;

                if (self->unk26c != 0 && self->unk298 == 4 && self->unk46 == 0)
                {
                    sound = (s32)((LibBattleSetup*)owner)->get_file_buffer(0x18);
                    self->unk46 = 2;
                    self->unk49_bits.bit0 = 1;
                }
                else
                {
                    sound = (s32)sounds.find_entry(6);
                }

                if (func_0010EB90((s32)((Battle1EA1A0Object3*)D_1B65F8), sound, 7, 0) != 0)
                {
                    self->unk45++;
                }
            }
            else
            {
                ((Battle1EA1A0Object2*)D_1B6468)->unk2f = self->unkd8->unk790->unk66f;
                self->unk45 = 0xFF;
            }
        }
        else if (self->unk45 == 1)
        {
            Battle1EA1A0Object3* player = ((Battle1EA1A0Object3*)D_1B65F8);
            func_0010F250((s32)player, 0);

            if (player->unk110 == 0)
            {
                ((Battle1EA1A0Object2*)D_1B6468)->unk2f = self->unkd8->unk790->unk66f;
                self->unk45++;
            }
        }

        s32 data[8];

        switch (self->unk44)
        {
            case 0:
                for (s32 i = 0; i < 8; i++)
                {
                    if ((sounds.entry_type(i) & 0xFF00) == 0x6800)
                    {
                        Battle1EA1A0Object12* entry = (Battle1EA1A0Object12*)sounds.find_entry(i);
                        s32 block = func_00100B00(entry->unk08 + 0x80, 0);
                        func_00121FE0(0);
                        self->unkec[i] = (void*)block;
                        data[i] = align_block(block);
                        self->unk6c[i] = func_00257BE0(reader, (s32)sounds.find_entry(i), data[i], 0, 0);
                    }
                }

                self->unk44++;
                break;
            case 1:
            {
                s32 done = 0;

                for (s32 i = 0; i < 8; i++)
                {
                    if ((sounds.entry_type(i) & 0xFF00) != 0x6800 || func_00257B30((s32)reader, self->unk6c[i]) == 0)
                    {
                        done++;
                    }
                }

                if (done >= 8 && self->unk45 >= 2)
                {
                    for (s32 i = 0; i < 8; i++)
                    {
                        if ((sounds.entry_type(i) & 0xFF00) == 0x6800)
                        {
                            data[i] = func_00257AD0((s32)reader, self->unk6c[i]);
                        }
                    }

                    self->unk44 = 0xFF;
                }

                break;
            }
        }

        if (self->unk44 == 0xFF)
        {
            for (s32 i = 0; i < 2; i++)
            {
                if (func_003F4AD0(owner, D_1B6078[i]) != 0 && self->unk20c[D_1B6078[i]] != 0 && (i != 1 || self->unk49 & 1))
                {
                    func_00100B40(self->unk20c[D_1B6078[i]]);
                    self->unk20c[D_1B6078[i]] = 0;
                    func_003F4BC0(owner, D_1B6078[i], 0, func_003F4AD0(owner, D_1B6078[i]));
                }
            }

            s32 heap = ((Battle1EA1A0Object2*)D_1B6468)->unk18->unke0;

            for (s32 i = 0; i < 8; i++)
            {
                switch (i)
                {
                    case 0:
                    {
                        Battle1EA1A0Object25* battle = ((Battle1EA1A0Object2*)D_1B6468)->unk68;
                        battle->unk80 = self->unkec[i];
                        battle->unk84 = (Battle1EA1A0Object24*)data[i];
                        Battle1EA1A0Reader archive;
                        archive.set((Battle1EA1A0Object24*)data[i]);
                        func_00456D60(battle->unk8c, archive.find_entry(6));
                        func_00456D60(battle->unk90, archive.find_entry(7));
                        func_00456D60(battle->unk94, archive.find_entry(0x41));
                        battle->unk114 = new (0) Battle1EA1A0Object10;
                        Battle1EA1A0Object24* models = (Battle1EA1A0Object24*)archive.find_entry(13);
                        Battle1EA1A0Object10* table = battle->unk114;
                        table->unk00 = models;
                        table->unk04 = models->unk06;
                        void* motions = self->unkd0->unk68;

                        for (s32 j = 0; j < 29; j++)
                        {
                            func_00264D20(motions, j, archive.find_entry(j + 15));
                        }

                        func_003779E0(self->unkd0->unk114, archive.find_entry(0x3F));
                        break;
                    }
                    case 1:
                    {
                        s32 result = lib_load_resource_slot(g_field_runtime, (void*)data[i]);
                        ((Battle1EA1A0Object2*)D_1B6468)->unk68->unk110 = result;
                        func_00221250(self->unkd0->unk8c, result);
                        break;
                    }
                    case 2:
                    {
                        Battle1EA1A0Object25* battle = ((Battle1EA1A0Object2*)D_1B6468)->unk68;
                        battle->unk10c = lib_load_resource_slot(g_field_runtime, (void*)data[i]);
                        break;
                    }
                    case 3:
                    {
                        Battle1EA1A0Object25* battle = ((Battle1EA1A0Object2*)D_1B6468)->unk68;
                        battle->unk108 = lib_load_resource_slot(g_field_runtime, (void*)data[i]);
                        break;
                    }
                    case 4:
                    {
                        Battle1EA1A0Object25* battle = ((Battle1EA1A0Object2*)D_1B6468)->unk68;
                        battle->unk104 = func_00465520(g_field_runtime, (void*)data[i]);
                        break;
                    }
                    case 5:
                    {
                        Battle1EA1A0Object25* battle = ((Battle1EA1A0Object2*)D_1B6468)->unk68;
                        func_001F2A80((u32)data[i], (s32)self->unkec[i], 0x2C, (u16)battle->unk56, (u16)battle->unk58, 0, 0, 0, 0, 0, 0);
                        break;
                    }
                    case 7:
                    {
                        Battle1EA1A0Reader archive;
                        archive.set((Battle1EA1A0Object24*)data[i]);
                        Battle1EA1A0Object12* source = (Battle1EA1A0Object12*)archive.find_entry(0);
                        Battle1EA1A0Object27* header;
                        Battle1EA1A0Object27* picture;
                        s32 size = (s32)texture_pixels(source) - (s32)source + 0x80;
                        s32 block;

                        if (heap != 0)
                        {
                            block = func_001135B0(heap, (u32)size + 0x4880);
                        }
                        else
                        {
                            block = func_001DF2F0((Battle1DF2F0Object*)self->unkd0, (u32)size + 0x4880, 0x80);
                        }

                        Battle1EA1A0Object12* image = (Battle1EA1A0Object12*)align_block(block);
                        func_00121FE0(0);
                        memcpy((void*)image, (void*)source, (u32)size);
                        u8* base = image->unk10;
                        header = (Battle1EA1A0Object27*)(base + image->unk1c);
                        picture = (Battle1EA1A0Object27*)(base + header->unk08);

                        for (s32 j = 0; j < 3; j++)
                        {
                            s32 number = *self->unkd0->unk1c[j];

                            if (number != 0)
                            {
                                Battle1EA1A0Object12* source2 = (Battle1EA1A0Object12*)archive.find_entry(number - 1);
                                u8* pixels2 = texture_pixels(source2);
                                s32 block2 = allocate_block(heap, self, size + 0x80);

                                s32 image2 = align_block(block2);
                                func_00121FE0(0);
                                memcpy((void*)image2, (void*)source2, (u32)size);
                                func_001F2A80(image2, block2, 0x1B, 0, (u16)(((Battle1EA1A0Object2*)D_1B6468)->unk68->unk5c + j * 0x100 / 64), 0, 0, 0, 0, 0, 0);
                                u32* in = (u32*)(pixels2 + 0x80);
                                u32* row = (u32*)((u8*)image + size) + j * 18;

                                for (s32 y = 0; y < 72; y++)
                                {
                                    for (s32 x = 0; x < 18; x++)
                                    {
                                        row[x] = *in++;
                                    }

                                    row += 64;
                                }
                            }
                        }

                        picture->unk20 = (picture->unk20 & ~(0x3FULL << 48)) | 4ULL << 48;
                        header->unk00 = 0x100;
                        header->unk02 = 0x48;
                        u16 clut = ((Battle1EA1A0Object2*)D_1B6468)->unk68->unk5c;
                        func_001F2A80((s32)image, block, 0x1B, (u16)(((Battle1EA1A0Object2*)D_1B6468)->unk68->unk5a), 0, 0, 0, 0, 0, 0, 0);
                        s32 block3;
                        s32 image3;
                        Battle1EA1A0Object12* source3;
                        s32 size3;
                        source3 = (Battle1EA1A0Object12*)archive.find_entry(10);
                        size3 = (s32)texture_pixels(source3) - (s32)source3 + 0x80;

                        if (heap != 0)
                        {
                            block3 = func_001135B0(heap, (u32)size3 + 0x80);
                        }
                        else
                        {
                            block3 = func_001DF2F0((Battle1DF2F0Object*)self->unkd0, (u32)size3 + 0x80, 0x80);
                        }

                        image3 = (block3 + 0x7F) & ~0x7F;
                        func_00121FE0(0);
                        memcpy((void*)image3, (void*)source3, (u32)size3);
                        func_001F2A80(image3, block3, 0x1B, 0, (u16)(clut + 12), 0, 0, 0, 0, 0, 0);
                        break;
                    }
                }

                if (i != 0 && i != 5 && i != 6)
                {
                    func_00100B40(self->unkec[i]);
                    self->unkec[i] = 0;
                }
            }

            self->unk18++;
        }
    }
}
#pragma pop

struct Battle1EAFE0Object2;
struct Battle1EAFE0Object11;
struct Battle1EAFE0Object12;
struct Battle1EAFE0Object8Bits48
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle1EAFE0Object8
{
    u8 unk00[0x44];
    u8 unk44;
    u8 unk45[0x3];
    union
    {
        u8 unk48;
        Battle1EAFE0Object8Bits48 unk48_bits;
    };
    u8 unk49[0x17];
    s16 unk60[14];
    s16 unk7c[4];
    s16 unk84[16];
    s32 unka4;
    u8 unka8[0x14];
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0xC];
    Battle1EAFE0Object2* unkd0;
    u8 unkd4[0x4];
    void* unkd8;
    u8 unkdc[0x30];
    s32 unk10c[30];
    s32 unk184[34];
    void* unk20c[29];
    u8 unk280[30];
    u8 unk29e[0x2];
    s32 unk2a0[26];
    s32 unk308[30];
    s32 unk380[30];
};

struct Battle1EAFE0Object2Bits1e4
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle1EAFE0Object2
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x50];
    void* unk60;
    void* unk64;
    u8 unk68[0x17C];
    union
    {
        u8 unk1e4;
        Battle1EAFE0Object2Bits1e4 unk1e4_bits;
    };

    /**
     * @brief Take a released block off the total.
     * @param size Size of the block with its header.
     */
    void release(s32 size)
    {
        size -= 0x80;
        unk0c -= size;
    }
};

struct Battle1EAFE0Object10
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle1EAFE0Object3
{
    u8 unk00[0x6];
    u16 count;
    Battle1EAFE0Object10 entries[1];
};

struct Battle1EAFE0Object5
{
    u8 unk00[0x8];
    s32 unk08;
};

struct Battle1EAFE0Object6
{
    u8 unk00[0x18];
    Battle1EAFE0Object11* unk18;
    u8 unk1c[0x4C];
    Battle1EAFE0Object12* unk68;
};

struct Battle1EAFE0Object11
{
    u8 unk00[0xE0];
    s32 unke0;
};

struct Battle1EAFE0Object12
{
    u8 unk00[0xC0];
    s32 unkc0[4];
    s32 unkd0[4];
};

struct Battle1EAFE0Header
{
    u8 unk00[6];
    u16 marker;
    u8 unk08[0x14];
    s32 tag;
};

void func_001E2240(Battle1E2240Object3* self, Battle1E2240Object* object);

void func_001E1870(Battle1E1870Object9* self);

extern u16 D_1B6070[4];

s32 func_00257B30(s32 value, s32 value2);

s32 func_00257AD0(s32 value, s32 value2);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Find an entry of an archive.
 * @param archive Archive, or null.
 * @param count Number of entries.
 * @param index Entry to find.
 * @return The entry's data, or null.
 */
static inline void* find_entry(Battle1EAFE0Object3* archive, s32 count, s32 index)
{
    if (archive == 0)
    {
        return 0;
    }

    if (index < 0 || index >= count)
    {
        return 0;
    }

    if (archive->entries[index].unk00 == 0)
    {
        return 0;
    }

    return (u8*)archive + archive->entries[index].unk00;
}

/**
 * @brief Free a slot's block.
 * @param self Object that holds the slots.
 * @param owner Object that the block belongs to.
 * @param slot Slot to free.
 * @param entry Entry that gets the result.
 */
static inline void release_slot(Battle1EAFE0Object8* self, void* owner, s32 slot, s32 entry)
{
    if (func_003F4AD0(owner, slot) != 0)
    {
        Battle1EAFE0Header* header = (Battle1EAFE0Header*)((u8*)self->unk20c[slot] - 0x20);

        if (header->tag == 0x4D655279 && header->marker == 0x4058)
        {
            self->unkd0->release(func_0011C8C0(D_1B65E4, ((LibBattleSetup*)owner)->get_file_key(slot)));
        }

        func_00100B40(self->unk20c[slot]);
        self->unk20c[slot] = 0;
        func_003F4BC0(owner, entry, 0, func_003F4AD0(owner, slot));
    }
}

void func_001EAFE0(Battle1EAFE0Object8* self)
{
    s32 loaded = 0;
    s32 idle = 0;
    s32 tries = 0;

    for (s32 m = 0; m < 30; m++)
    {
        Battle1EAFE0Object2* target = self->unkd0;
        u8& state = self->unk280[m];
        void* owner = self->unkd8;
        void* loader = target->unk64;
        void* reader = target->unk60;

        switch (state)
        {
            case 0:
                break;
            case 1:
                if (func_00258B00((Battle258B00Object2*)loader, self->unk2a0[m]) == 0)
                {
                    func_003F4BC0(owner, m, func_00258A30(loader, self->unk2a0[m]), 1);
                    self->unkc0 -= func_0011C8C0(D_1B65E4, ((LibBattleSetup*)owner)->get_file_key(m));
                    self->unkbc--;
                    state++;
                }

                break;
            case 2:
                if (m == 0 || m == 0x18)
                {
                    state = 4;
                }
                else if (m == 2)
                {
                    Battle1EAFE0Object3* archive = (Battle1EAFE0Object3*)(s32)((LibBattleSetup*)owner)->get_file_buffer(2);
                    s32 count = archive->count;
                    func_001E2240((Battle1E2240Object3*)self, (Battle1E2240Object*)(find_entry(archive, count, 0)));
                    s32 found = 0;
                    self->unk280[26] = 4;
                    self->unk280[27] = 4;
                    self->unk280[28] = 4;
                    self->unk280[29] = 4;

                    for (s32 i = 0; i < self->unka4; i++)
                    {
                        for (s32 k = 0; k < 4; k++)
                        {
                            if (self->unk7c[k] != 0 && self->unk84[i] == self->unk7c[k])
                            {
                                if (find_entry(archive, count, k + 1) != 0)
                                {
                                    found++;
                                    self->unk280[k + 26] = 2;
                                }
                                else
                                {
                                    self->unk84[i] = 0;
                                    self->unkd0->unk1e4_bits.bit0 = 1;
                                }

                                break;
                            }
                        }
                    }

                    self->unka4 = found;

                    if (found <= 0)
                    {
                        state = 4;
                        self->unk48_bits.bit7 = 1;
                        func_00100B40(self->unk20c[2]);
                        self->unk20c[2] = 0;
                        func_003F4BC0(owner, m, 0, func_003F4AD0(owner, 2));
                    }
                    else
                    {
                        func_001E1870((Battle1E1870Object9*)self);
                        state = 4;
                    }
                }
                else
                {
                    if (tries > 4)
                    {
                        continue;
                    }

                    tries++;
                    Battle1EAFE0Object5* data;

                    if (m >= 26)
                    {
                        Battle1EAFE0Object3* archive = (Battle1EAFE0Object3*)(s32)((LibBattleSetup*)owner)->get_file_buffer(2);
                        s32 count = archive->count;
                        data = (Battle1EAFE0Object5*)find_entry(archive, count, m - 25);
                    }
                    else
                    {
                        data = (Battle1EAFE0Object5*)(s32)((LibBattleSetup*)owner)->get_file_buffer(m);
                    }

                    void* spare;

                    for (s32 k = 0; k < 3; k++)
                    {
                        spare = (void*)func_001DF530((Battle1DF530Object*)((Battle1EAFE0Object6*)D_1B6468)->unk18, D_1B6070[k] << 10, 0x80);

                        if (spare != 0)
                        {
                            break;
                        }
                    }

                    s32 buffer = func_001DF530((Battle1DF530Object*)((Battle1EAFE0Object6*)D_1B6468)->unk18, data->unk08, 0x80);

                    if (spare != 0)
                    {
                        func_00100B40(spare);
                    }

                    if (buffer == 0)
                    {
                        if ((self->unk380[m] >= 3 && m > 25) || (self->unk380[m] >= 9 && m >= 3 && m <= 0x17))
                        {
                            if (((Battle1EAFE0Object6*)D_1B6468)->unk18->unke0 != 0)
                            {
                                buffer = (s32)resident_heap_allocate((void*)(((Battle1EAFE0Object6*)D_1B6468)->unk18->unke0), data->unk08 + 0x80);
                            }
                        }
                    }

                    if (buffer != 0)
                    {
                        func_00121FE0(0);
                        self->unk308[m] = func_00257BE0(reader, (s32)data, (buffer + 0x7F) & ~0x7F, 0, 1);
                        state++;

                        if (m >= 26)
                        {
                            ((Battle1EAFE0Object6*)D_1B6468)->unk68->unkc0[m - 26] = buffer;
                        }
                        else
                        {
                            self->unk184[m] = buffer;
                        }
                    }
                    else
                    {
                        self->unk380[m]++;

                        if (m <= 25 && self->unk380[m] >= 6)
                        {
                            self->unk48_bits.bit4 = 0;
                            state = 0;
                            release_slot(self, owner, m, m);
                        }
                    }
                }

                break;
            case 3:
                if (func_00257B30((s32)reader, self->unk308[m]) == 0)
                {
                    self->unk10c[m] = func_00257AD0((s32)reader, self->unk308[m]);
                    s32 slot = -1;

                    if (m >= 26)
                    {
                        s32 count = 0;

                        for (s32 k = 0; k < 4; k++)
                        {
                            if (self->unk10c[k + 26] != 0)
                            {
                                count++;
                                ((Battle1EAFE0Object6*)D_1B6468)->unk68->unkd0[k] = self->unk10c[k + 26];
                            }
                        }

                        if (count >= self->unka4)
                        {
                            slot = 2;
                            self->unk48_bits.bit7 = 1;
                        }
                    }
                    else
                    {
                        slot = m;
                    }

                    if (slot >= 0)
                    {
                        release_slot(self, owner, slot, m);

                        if (m >= 3 && m <= 0x17)
                        {
                            self->unk60[(m - 3) / 7]++;
                        }
                    }

                    state = 4;
                }

                break;
            default:
                idle++;
                break;
        }

        if (state >= 2)
        {
            loaded++;
        }
    }

    if (loaded >= 26)
    {
        self->unk48_bits.bit2 = 1;
    }

    if (idle >= 30 && self->unk44 == 0xFF)
    {
        self->unk48_bits.bit3 = 1;
    }
}
#pragma pop

struct Battle1EB870Object;

struct Battle1EB870Object2Bits48
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle1EB870Object2Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1EB870Object2
{
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x20];
    union
    {
        u8 unk48;
        Battle1EB870Object2Bits48 unk48_bits;
    };
    union
    {
        u8 unk49;
        Battle1EB870Object2Bits49 unk49_bits;
    };
    u8 unk4a;
    u8 unk4b[0x85];
    Battle1EB870Object* unkd0;
    u8 unkd4[0x4];
    s32 unkd8;
    u8 unkdc[0x130];
    s32 unk20c[2];
    s32 unk214;
    u8 unk218[0x68];
    u8 unk280[32];
    s32 unk2a0[1];
};

struct Battle1EB870Object
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x54];
    s32 unk64;
};

void func_001E1020(Battle1E1020Object3* self);

void func_001EB870(Battle1EB870Object2* self)
{
    if (D_1B6468->unk2c_bits.bit7 != 0 && !(self->unk4a & 1))
    {
        func_001E1020((Battle1E1020Object3*)self);
    }

    void* valued8 = (void*)self->unkd8;
    s32 state4 = 0;
    s32 value64;
    s32 state;
    value64 = self->unkd0->unk64;
    state = 0;

    for (s32 i = 0; i < 0x1A; i++)
    {
        if (self->unk280[i] > 0)
        {
            state4++;
        }
        else
        {
            s32 result2 = ((LibBattleSetup*)valued8)->get_file_key(i);

            if (result2 != -1)
            {
                if (((LibBattleSetup*)valued8)->get_file_buffer(i) == 0 && i != 0x19)
                {
                    if (state <= 4)
                    {
                        state++;
                        u32 state2;
                    s32 result;
                    s32 state3;
                    s32 valuee0;
                    valuee0 = D_1B6468->unk18->unke0;
                        state3 = 0;

                        if (valuee0 != 0)
                        {
                            state2 = resident_get_resource_size((ResidentArchive*)g_resource_archive, result2) + 0x80;

                            if (self->unkd0->unk0c + state2 < 0x6C0000)
                            {
                                result = (s32)resident_heap_allocate_top((ResidentHeap*)valuee0, state2);

                                if (result != 0)
                                {
                                    FlushCache(0);
                                    self->unk20c[i] = result;
                                    Battle1EB870Object* target = self->unkd0;
                                    state3 = (result + 0x7F) & ~0x7F;
                                    target->unk0c += state2;
                                }
                            }
                        }

                        if (state3 == 0)
                        {
                            func_001F2530();
                            state3 = func_001DF2F0((Battle1DF2F0Object*)self->unkd0, resident_get_resource_size((ResidentArchive*)g_resource_archive, result2), 0x80);
                            self->unk20c[i] = state3;
                        }

                        if (state3 != 0)
                        {
                            self->unk2a0[i] = func_002584D0((Battle2584D0Object3*)value64, result2, state3, 0, 0, 0, 0, 1, 1);
                            self->unk280[i] = 1;
                            state4++;
                        }
                    }
                }
                else
                {
                    if (i == 0x19)
                    {
                        self->unk280[i] = 4;
                    }
                    else
                    {
                        self->unk280[i] = 2;
                    }

                    state4++;
                }
            }
            else
            {
                self->unk280[i] = 4;

                if (D_1B6468->unk2c_bits.bit7 != 0 && i == 2)
                {
                    self->unk48_bits.bit7 = 1;
                    void* value214 = (void*)self->unk214;

                    if (value214 != 0)
                    {
                        operator delete(value214);
                        self->unk214 = 0;
                    }

                    ((LibBattleSetup*)valued8)->set_file_buffer(i, 0, ((LibBattleSetup*)valued8)->file_buffer_owned(2));
                }

                state4++;
            }
        }
    }

    if (state4 >= 0x1A)
    {
        if (self->unk24 <= 3)
        {
            self->unk49_bits.bit1 = 1;
        }

        self->unk48_bits.bit4 = 1;
    }
}

struct Battle1EBBB0Object4;

struct Battle1EBBB0Object22;
struct Battle1EBBB0Object21;
struct Battle1EBBB0Object3;
struct Battle1EBBB0Object20;
struct Battle1EBBB0Object8;
struct Battle1EBBB0Object26;
struct Battle1EBBB0Object15;
struct Battle1EBBB0Object23;
class Battle1EBBB0Object18;
struct Battle1EBBB0Object27;

struct Battle1EBBB0Object19Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1EBBB0Object19Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1EBBB0Object19
{
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x1F];
    s8 unk47;
    u8 unk48[0x1];
    union
    {
        u8 unk49;
        Battle1EBBB0Object19Bits49 unk49_bits;
    };
    union
    {
        u8 unk4a;
        Battle1EBBB0Object19Bits4a unk4a_bits;
    };
    u8 unk4b[0x49];
    float unk94;
    u8 unk98[0x34];
    s32 unkcc;
    Battle1EBBB0Object26* unkd0;
    u8 unkd4[0x4];
    Battle1EBBB0Object21* unkd8;
    s32 unkdc;
    u8 unke0[0x4];
    Battle1EBBB0Object18* unke4;
};

struct Battle1EBBB0ObjectBits2c
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 3;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1EBBB0ObjectBits2d
{
    u8 bit0 : 3;
    u8 bit3 : 2;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle1EBBB0Object
{
    Battle1EBBB0Object8* unk00;
    Battle1EBBB0Object20* unk04;
    u8 unk08[0x8];
    Battle1EBBB0Object15* unk10;
    Battle1EBBB0Object4* unk14;
    Battle1EBBB0Object27* unk18;
    u8 unk1c[0x10];
    union
    {
        u8 unk2c;
        Battle1EBBB0ObjectBits2c unk2c_bits;
    };
    union
    {
        u8 unk2d;
        Battle1EBBB0ObjectBits2d unk2d_bits;
    };
    u8 unk2e[0x3A];
    Battle1EBBB0Object22* unk68;
};

struct Battle1EBBB0Object22Bits8
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1EBBB0Object22Bits9
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1EBBB0Object22
{
    s8 unk00;
    u8 unk01[0x3];
    u8 unk04;
    u8 unk05;
    u8 unk06[0x2];
    union
    {
        u8 unk08;
        Battle1EBBB0Object22Bits8 unk08_bits;
    };
    union
    {
        u8 unk09;
        Battle1EBBB0Object22Bits9 unk09_bits;
    };
    u8 unk0a[0x2];
    s16 unk0c;
    s16 unk0e;
    s16 unk10;
    s16 unk12;
    u8 unk14[0x64];
    s32 unk78;
    s32 unk7c;
    u8 unk80[0x1C];
    s32 unk9c;
    s32 unka0;
    u8 unka4[0x18];
    float unkbc;
    u8 unkc0[0x3C];
    s32 unkfc;
};

struct Battle1EBBB0Object21
{
    u8 unk00[0x790];
    Battle1EBBB0Object3* unk790;
};

struct Battle1EBBB0Object3Bits673
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle1EBBB0Object3
{
    u8 unk00[0xD0];
    s32 unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x588];
    s16 unk668;
    s16 unk66a;
    s16 unk66c;
    u8 unk66e;
    u8 unk66f[0x2];
    u8 unk671;
    u8 unk672;
    union
    {
        u8 unk673;
        Battle1EBBB0Object3Bits673 unk673_bits;
    };
};

struct Battle1EBBB0Object24
{
    u16 unk00[15];
};

struct Battle1EBBB0Object20
{
    u8 unk00[0xD4];
    u8 unkd4;
    u8 unkd5[0xAF];
    u16 unk184;
    u8 unk186;
};

struct Battle1EBBB0Object4
{
    u8 unk00[0x4];
    u8 unk04[1];
};

struct Battle1EBBB0Object8Pad
{
    s32 unk00;
    u8 unk04[0xC];
    s32 unk10;
    u8 unk14[0x30];
};

struct Battle1EBBB0Object8
{
    u8 unk00[0x14];
    Battle1EBBB0Object8Pad unk14[2];
};

struct Battle1EBBB0Object26
{
    u8 unk00[0x1C];
    Battle1EBBB0Object23* unk1c[3];
    void* unk28[3];
    u8 unk34[0xD4];
    void* unk108;
    void* unk10c;
};

struct Battle1EBBB0Object15
{
    s32 unk00;
    s32 unk04;
};

struct Battle1EBBB0Object16
{
    u8 unk00[0x11724];
    u16 unk11724;
};

struct Battle1EBBB0Object23
{
    s16 unk00;
    u8 unk02[0x2A];
    float unk2c;
    float unk30;
};

class Battle1EBBB0Object18
{
public:
    virtual void func_slot08(Battle1EBBB0Object23* value0, void* value1);
};

struct Battle1EBBB0Object27
{
    u8 unk00[0xE0];
    void* unke0;
};

extern Battle1EBBB0Object24 D_3DC1F0;

s32 func_00112610(s32 value0, s32 value1);

void func_00408090();

void func_001E5920(Battle1E5920Object5* self);

void func_001E2330(Battle1E2330Object4* self);

void func_00120050(s32 value0);

/**
 * @brief Set the battle's time value from seconds, in sixtieths of a second.
 * @param battle Battle data.
 * @param seconds Seconds.
 */
static inline void set_time(Battle1EBBB0Object* battle, s16 seconds)

{
    battle->unk68->unkbc = 60.0f * seconds;
}

/**
 * @brief Read one bit of a flag table.
 * @param flags Table.
 * @param index Flag.
 * @return Whether it's set.
 */
static inline bool get_flag(Battle1EBBB0Object4* flags, s32 index)
{
    return (flags->unk04[index / 8] & (1 << (index % 8))) ? true : false;
}

/**
 * @brief Set one bit of a flag table to a value.
 * @param flags Table.
 * @param index Flag.
 * @param value Zero or one.
 */
static inline void set_flag(Battle1EBBB0Object4* flags, s32 index, s32 value)
{
    flags->unk04[index / 8] = (flags->unk04[index / 8] & ~(1 << (index % 8))) | (value << (index % 8));
}

/**
 * @brief Test the finished flag of a checked block.
 * @param block Block.
 * @return False when the checksum is wrong or the flag is clear.
 */
static inline bool is_finished(Battle1EBBB0Object20* block)
{
    if (block->unk184 != (func_00457470((block->unk186 * 0x25) & 0xFFFF, &block->unkd4, (u8*)&block->unk184 - &block->unkd4) & 0xFFFF))
    {
        return false;
    }

    return (block->unkd4 ^ 0xD7) != 0;
}

/**
 * @brief Read the buttons that both of a pad's button masks have set.
 * @param pads Pads.
 * @param index Pad.
 * @return Button bits.
 */
static inline s32 held_buttons(Battle1EBBB0Object8* pads, s32 index)
{
    return pads->unk14[index].unk00 & pads->unk14[index].unk10;
}

/**
 * @brief Store a value limited to its range and masked with a random key.
 * @param battle Battle data.
 * @param value Value.
 */
static inline void set_first_value(Battle1EBBB0Object* battle, s32 value)
{
    value += 0xEB2;

    if (value > 0x98A531)
    {
        value = 0x98A531;
    }
    else if (value < 0xEB2)
    {
        value = 0xEB2;
    }

    s32 key = ((u32)resident_next_random_word() & 0xFFFF) + (((u32)resident_next_random_word() % 0x18) << 16);
    battle->unk68->unk9c = value ^ key;
    battle->unk68->unkfc = key;
}

/**
 * @brief Store a value limited to its range and masked with a fixed key.
 * @param battle Battle data.
 * @param value Value.
 */
static inline void set_second_value(Battle1EBBB0Object* battle, s32 value)
{
    value += 0x22D1;

    if (value > 0x98B950)
    {
        value = 0x98B950;
    }
    else if (value < 0x22D1)
    {
        value = 0x22D1;
    }

    value ^= 0xC843D;
    battle->unk68->unka0 = value;
    battle->unk68->unk78 = value ^ 0xF3CA49;
}

static inline void set_range(Battle1EBBB0Object23* sound, float value)
{
    value *= 16.0f;
    value = ee_max(value, 0.0f);
    value = ee_min(value, 1600.0f);
    value *= 0.0625f;
    float limit = 0.0625f * sound->unk2c;

    if (value > limit)
    {
        value = limit;
    }

    sound->unk30 = 16.0f * value;
}

void func_001EBBB0(Battle1EBBB0Object19* self)
{
    Battle1EBBB0Object21* setup;
    Battle1EBBB0Object22* state;
    Battle1EBBB0Object4* flags;
    setup = self->unkd8;
    state = ((Battle1EBBB0Object*)D_1B6468)->unk68;
    state->unk04 = setup->unk790->unkd8;
    state->unk05 = setup->unk790->unk66e;
    state->unk7c = setup->unk790->unkdc;
    state->unk0c = setup->unk790->unkd0;
    state->unk12 = setup->unk790->unkd4;
    state->unk09_bits.bit3 = setup->unk790->unk673_bits.bit3;
    state->unk09_bits.bit2 = setup->unk790->unk673_bits.bit2;
    state->unk09_bits.bit4 = setup->unk790->unk673_bits.bit4;
    state->unk09_bits.bit5 = setup->unk790->unk673;
    s32 id = setup->unk790->unk668;
    Battle1EBBB0Object24 ids = D_3DC1F0;

    if (state->unk7c & 0x80)
    {
        ((Battle1EBBB0Object*)D_1B6468)->unk2c_bits.bit7 = 1;
        ((Battle1EBBB0Object*)D_1B6468)->unk2d_bits.bit3 = setup->unk790->unk671;
        ((Battle1EBBB0Object*)D_1B6468)->unk2d_bits.bit5 = setup->unk790->unk672;
        set_time(((Battle1EBBB0Object*)D_1B6468), setup->unk790->unk66c);

        s32 second = setup->unk790->unk672;

        if (setup->unk790->unk671 + second >= 3)
        {
            self->unk94 = 60.0f;
        }
        else
        {
            self->unk94 = 85.0f;
        }

        Battle1EBBB0Object20* block = ((Battle1EBBB0Object*)D_1B6468)->unk04;
        flags = ((Battle1EBBB0Object*)D_1B6468)->unk14;

        if (is_finished(block))
        {
            for (s32 i = 0; i < 2; i++)
            {
                set_flag(flags, i + 0x361, 1);
            }
        }

        s32 choices[32];
        s32 count = 0;

        for (u32 i = 0; i < 15; i++)
        {
            if (get_flag(flags, i + 0x35E))
            {
                choices[count++] = ids.unk00[i];
            }
        }

        if (count > 0)
        {
            Battle1EBBB0Object8* pads = ((Battle1EBBB0Object*)D_1B6468)->unk00;
            s32 buttons = held_buttons(pads, 0);

            if (setup->unk790->unk671 >= 2)
            {
                buttons |= held_buttons(pads, 1);
            }

            if ((buttons & 0xF00) || ((u32)resident_next_random_word() & 0xFFFF) < 0x2BB2)
            {
                id = choices[func_0010CAA0(count)];
            }
        }
    }
    else
    {
        Battle1EBBB0Object4* flags = ((Battle1EBBB0Object*)D_1B6468)->unk14;
        bool found = false;

        if (state->unk7c & 2)
        {
            if (func_00112610(D_1B65F8, -1))
            {
                for (u32 i = 0; i < 15; i++)
                {
                    if (func_00112610(D_1B65F8, ids.unk00[i]))
                    {
                        set_flag(flags, i + 0x35E, 1);
                        found = true;
                        break;
                    }
                }
            }
        }

        if (!found)
        {
            for (u32 i = 0; i < 15; i++)
            {
                if (id == ids.unk00[i])
                {
                    set_flag(flags, i + 0x35E, 1);
                    break;
                }
            }
        }

        set_flag(flags, state->unk04 + 800, 1);
        self->unk4a_bits.bit1 = 1;
    }

    state->unk0e = id;

    if (((Battle1EBBB0Object*)D_1B6468)->unk2c_bits.bit7)
    {
        state->unk08_bits.bit5 = 0;
    }
    else
    {
        if (*(s32*)((u8*)func_00101440(func_00101290(func_0010D8E0()), 5) + 0x874) == 0xF7)
        {
            state->unk08_bits.bit3 = 0;
            ((Battle1EBBB0Object*)D_1B6468)->unk2c_bits.bit6 = 1;
        }
        else if (state->unk7c & 0x40)
        {
            state->unk08_bits.bit3 = 1;
        }

        func_00408090();
        state->unk08_bits.bit5 = 1;
    }

    self->unk49_bits.bit3 = 1;

    if (setup->unk790->unk66a >= 0 || ((Battle1EBBB0Object*)D_1B6468)->unk2c_bits.bit7)
    {
        if (setup->unk790->unk66a >= 0)
        {
            state->unk10 = setup->unk790->unk66a;
            ((Battle1EBBB0Object*)D_1B6468)->unk2c_bits.bit2 = 1;
            self->unkd0->unk108 = new (0) BattleClass170B30;
            self->unk47 = 1;
            state->unk08_bits.bit5 = 1;
            self->unk49_bits.bit3 = 0;
        }

        void* copy = (void*)func_00100B00(0x18, 0);
        memcpy((void*)copy, (void*)(((Battle1EBBB0Object*)D_1B6468)->unk10->unk00 + (((Battle1EBBB0Object*)D_1B6468)->unk10->unk04 ^ 0x4E92)), 0x18);
        self->unkd0->unk10c = copy;
        func_003F5E00(((Battle1EBBB0Object*)D_1B6468)->unk10);
    }

    if (state->unk7c & 2)
    {
        self->unk49_bits.bit1 = 0;
        self->unk24 = 4;
    }

    void* memory = (void*)func_00100B00((((Battle1EBBB0Object16*)D_1B64F8)->unk11724 + 30) % 75 + 16, 0);
    func_001E5920((Battle1E5920Object5*)self);
    func_001E2330((Battle1E2330Object4*)self);
    func_00100B40(memory);

    for (s32 i = 0; i < 3; i++)
    {
        Battle1EBBB0Object23* sound = self->unkd0->unk1c[i];
        void* data = self->unkd0->unk28[i];

        if (sound != 0 && data != 0 && sound->unk00 != 0)
        {
            if (self->unke4 != 0)
            {
                self->unke4->func_slot08(sound, data);
            }

            set_range(sound, 100.0f);
        }
    }

    state->unk00 = 0;
    func_00120050(self->unkdc);
    set_first_value(((Battle1EBBB0Object*)D_1B6468), 0);
    set_second_value(((Battle1EBBB0Object*)D_1B6468), 0);

    if (((Battle1EBBB0Object*)D_1B6468)->unk18->unke0 != 0)
    {
        self->unkcc = (s32)resident_heap_allocate((void*)(((Battle1EBBB0Object*)D_1B6468)->unk18->unke0), (s32)0xE0000);
    }
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_001EC6F0(void* object)
{
}

struct Battle1EC700Object7;
struct Battle1EC700Object6;
struct Battle1EC700Object8;
struct Battle1EC700Object10;
struct Battle1EC700Object2;
struct Battle1EC700Object9;

struct Battle1EC700ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1EC700Object
{
    u8 unk00[0x2C];
    union
    {
        u8 unk2c;
        Battle1EC700ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    Battle1EC700Object6* unk68;
};

struct Battle1EC700Object4Bits48
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle1EC700Object4Bits49
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1EC700Object4
{
    u8 unk00[0x34];
    s32 unk34;
    u8 unk38[0x10];
    union
    {
        u8 unk48;
        Battle1EC700Object4Bits48 unk48_bits;
    };
    union
    {
        u8 unk49;
        Battle1EC700Object4Bits49 unk49_bits;
    };
    u8 unk4a[0x4];
    s16 unk4e;
    s16 unk50;
    u8 unk52[0x46];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x30];
    Battle1EC700Object7* unkd0;
    u8 unkd4[0xC];
    Battle1EC700Object2* unke0;
    u8 unke4[0x118];
    Battle1EC700Object8* unk1fc[2];
    s32 unk204[125];
    s32 unk3f8[1];
};

struct Battle1EC700Object7
{
    u8 unk00[0x54];
    s32 unk54[4];
    s32 unk64;
    u8 unk68[0x10];
    Battle1EC700Object9* unk78;
};

struct Battle1EC700Object5
{
    u8 unk00[1];
    s8 unk01;
    u8 unk02[0x2];
};

struct Battle1EC700Object6
{
    u8 unk00[0x5];
    u8 unk05;
};

struct Battle1EC700Object8
{
    u8 unk00[0xB84];
    Battle1EC700Object10* unkb84;
};

struct Battle1EC700Object10
{
    s16 unk00;
};

struct Battle1EC700Object2
{
    s32 unk00;
    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x8];
    float unk24;
    s32 unk28[4];
    s32 unk38[4];
    Battle1EC700Object8* unk48[12];
    s32 unk78[1];
    u8 unk7c[0x10];
};

struct Battle1EC700Object9
{
    u8 unk00[0x209];
    u8 unk209;
};

s32 func_0042F420(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4);

/**
 * @brief Queue a file when fewer than four are queued.
 * @param target Object with the queue.
 * @param file File.
 * @param data The file's data.
 * @param owner Owner to store with it.
 */
static inline void add_entry(Battle1EC700Object2* target, s32 file, s32 data, Battle1EC700Object8* owner)
{
    if (target->unk14 <= 3)
    {
        target->unk28[target->unk14] = file;
        target->unk38[target->unk14] = data;
        target->unk48[target->unk14] = owner;
        target->unk78[target->unk14] = 0;
        target->unk14++;
    }
}

static inline bool is_enabled(Battle1EC700Object4* self)
{
    if (((Battle1EC700Object*)D_1B6468)->unk68->unk05 != 0)
    {
        if (self->unk49_bits.bit2 != 0 && ((Battle1EC700Object*)D_1B6468)->unk68->unk05 == 2)
        {
            return false;
        }

        return true;
    }

    return false;
}

void func_001EC700(Battle1EC700Object4* self)
{
    Battle1EC700Object5 data;

    if (((Battle1EC700Object*)D_1B6468)->unk2c_bits.bit7 != 0)
    {
        for (s32 i = 0; i < 2; i++)
        {
            func_00100B40((void*)self->unkd0->unk54[i]);
            self->unkd0->unk54[i] = 0;
        }

        self->unk34 = 2;
        self->unk49_bits.bit4 = 1;
        return;
    }

    s32 value34 = self->unk34;
    void* value64 = (void*)self->unkd0->unk64;

    switch (value34)
    {
        case 0:
            if (self->unk48_bits.bit5 != 0)
            {
                *(u8*)((u8*)&data) = 0;
                s32 state = 0;
                data.unk01 = 0;

                for (s32 j = 0; j < self->unk4e; j++)
                {

                    s32 result = func_0042F420(self->unk1fc[j]->unkb84->unk00, self->unk98, self->unk9c, j, !!is_enabled(self));
                    s32 value54 = self->unkd0->unk54[j];

                    if (value54 != 0)
                    {
                        *(u8*)((u8*)&data + j) = 1;
                        self->unk3f8[j] = func_002584D0((Battle2584D0Object3*)value64, result, value54, 0, 0, 0, 0, 1, 1);
                        self->unk204[j] = value54;
                        state++;
                        self->unk49_bits.bit4 = 1;
                    }
                    else
                    {
                        self->unk50++;
                    }
                }

                if (state > 0)
                {
                    BattleClass15BF20* target2 = new (0) BattleClass15BF20;

                    self->unke0 = (Battle1EC700Object2*)target2;
                    g_update_list->append_node(self->unke0, -1);
                    self->unk34++;
                }
                else
                {
                    self->unk34 = 2;
                }

                for (s32 k = 0; k < 2; k++)
                {
                    if (*(u8*)((u8*)&data + k) == 0)
                    {
                        func_00100B40((void*)self->unkd0->unk54[k]);
                        self->unkd0->unk54[k] = 0;
                    }
                }
            }

            break;
        case 1:
            for (s32 m = 0; m < self->unk4e; m++)
            {
                if (self->unk204[m] != 0)
                {
                    s32 value3f8 = self->unk3f8[m];

                    if (func_00258B00((Battle258B00Object2*)value64, value3f8) == 0)
                    {
                        s32 value204 = self->unk204[m];
                        s32 result2 = func_00258A30(value64, value3f8);
                        add_entry(self->unke0, result2, value204, self->unk1fc[m]);
                        self->unk50++;
                        self->unk204[m] = 0;
                    }
                }
            }

            Battle1EC700Object9* object78 = self->unkd0->unk78;

            if (self->unk4e <= self->unk50)
            {
                if (self->unk49_bits.bit6 == 0 || object78->unk209 != 0)
                {
                    self->unke0->unk18 = 1;
                    self->unk34++;
                    return;
                }
            }

            break;
        default:
            self->unk49_bits.bit4 = 1;
            break;
    }
}

struct Battle1ECB40Object10;
struct Battle1ECB40Object;
struct Battle1ECB40Object9;
struct Battle1ECB40Object2;
struct Battle1ECB40Object11;
struct Battle1ECB40Object8Bits48
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 4;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1ECB40Object8Bits49
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1ECB40Object8
{
    u8 unk00[0x48];
    union
    {
        u8 unk48;
        Battle1ECB40Object8Bits48 unk48_bits;
    };
    union
    {
        u8 unk49;
        Battle1ECB40Object8Bits49 unk49_bits;
    };
    u8 unk4a[0xA];
    s16 unk54;
    u8 unk56[0x62];
    float unkb8;
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0xC];
    Battle1ECB40Object9* unkd0;
    Battle1ECB40Object10* unkd4;
};

struct Battle1ECB40Object10
{
    u8 unk00[0x798];
    Battle1ECB40Object* unk798;
};

struct Battle1ECB40Object
{
    u8 unk00[0xF9];
    u8 unkf9;
};

struct Battle1ECB40Object9
{
    u8 unk00[0x78];
    Battle1ECB40Object2* unk78;
};

struct Battle1ECB40Object2
{
    u8 unk00[0x1F4];
    float unk1f4;
    u8 unk1f8[0x10];
    s8 unk208;
};

struct Battle1ECB40Object3Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1ECB40Object3
{
    u8 unk00[0x2C];
    union
    {
        u8 unk2c;
        Battle1ECB40Object3Bits2c unk2c_bits;
    };
    u8 unk2d[0x2B];
    float unk58;
    u8 unk5c[0xC];
    Battle1ECB40Object11* unk68;
};

struct Battle1ECB40Object11
{
    u8 unk00[0x1];
    s8 unk01;
    u8 unk02;
    u8 unk03[0x2];
    u8 unk05;
};

extern s16 D_1B606C[2];

extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001F2740(GsGifTag* tag);

void func_003F1160(void* object0, u8 value1, float value2, float value3);

s32 func_00112400(s32 value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6);

/**
 * @brief Create an object's two draw packets.
 * @param packets Receives the packets.
 * @param quadwords Size of each packet.
 * @return False when one couldn't be allocated.
 */
static inline bool create_packets(LibPacketBuffer** packets, s32 quadwords)
{
    for (s32 i = 0; i < 2; i++, packets++)
    {
        *packets = new (0) LibPacketBuffer(quadwords);

        if (*packets == 0)
        {
            return false;
        }
    }

    FlushCache(0);
    return true;
}

/**
 * @brief Prepare the object for drawing.
 * @param object Object to prepare.
 * @return False when its packets couldn't be allocated.
 */
static inline bool start(BattleClass15BFF0* object)
{
    if (!create_packets(object->packets, 0x6C))
    {
        return false;
    }

    object->unkbe = 1;
    func_001F2740((GsGifTag*)object->unke8);
    object->unkfc = 0;
    object->unk100 = -18.0f;
    object->unk104 = 0;
    return true;
}

/**
 * @brief Get the object that the effect plays on.
 * @param self Object that holds it.
 * @return The object.
 */
static inline Battle1ECB40Object* get_target(Battle1ECB40Object8* self)
{
    return self->unkd4->unk798;
}

void func_001ECB40(Battle1ECB40Object8* self)
{
    if (self->unk48_bits.bit6 != 0 && self->unk48_bits.bit0 == 0)
    {
        s32 sound;
        BattleClass15BFF0* object;
        s32 count;
        Battle1ECB40Object* target = get_target(self);
        count = self->unk54 - 1;
        s32 variant = 0;
        float width;
        float height;

        if (target->unkf9 == 0)
        {
            if ((u16)resident_next_random_word() > 0x8000)
            {
                variant = 1;
            }

            sound = D_1B606C[variant];

            if (variant == 0)
            {
                width = 12.0f + 2.0f * count;
                height = 16.0f + 2.0f * count;
            }
            else
            {
                width = 10.0f + 1.5f * count;
                height = 16.0f + 1.5f * count;
            }
        }
        else
        {
            sound = 0;
            width = 12.0f + 3.0f * count;
            height = 16.0f + 3.0f * count;
        }

        Battle1ECB40Object2* unit = self->unkd0->unk78;
        float scale = self->unkc0 / 35000 + 20;
        scale *= 0.01f;
        scale += 0.045f * self->unkbc;

        if (scale < 0.38f)
        {
            scale = 0.38f;
        }

        if (scale > 0.8f)
        {
            scale = 0.8f;
        }

        unit->unk1f4 = scale;
        s32 kind;

        if (((Battle1ECB40Object3*)D_1B6468)->unk2c_bits.bit7 == 0)
        {
            switch (((Battle1ECB40Object3*)D_1B6468)->unk68->unk05)
            {
                case 1:
                    kind = 1;
                    break;
                case 3:
                    kind = 2;
                    break;
                case 2:
                    kind = 3;
                    break;
                default:
                    if (self->unk49_bits.bit6 != 0)
                    {
                        kind = 4;
                    }
                    else
                    {
                        kind = 0;
                    }

                    break;
            }
        }
        else
        {
            kind = 5;
            self->unk49_bits.bit7 = 1;
        }

        unit->unk208 = kind;

        if (((Battle1ECB40Object3*)D_1B6468)->unk2c_bits.bit7 != 0)
        {
            object = new (0) BattleClass15BFF0;

            if (object != 0 && start(object))
            {
                ((LibRenderer*)g_renderer)->append_node(object, -1);
            }
        }

        func_003F1160(target, sound, width, height);

        if (width > height)
        {
            self->unkb8 = width;
        }
        else
        {
            self->unkb8 = height;
        }

        self->unkb8 -= 3.0f;
        ((Battle1ECB40Object3*)D_1B6468)->unk68->unk01 = 1;
        func_00112400(D_1B65F8, 0x1B3, 0, 0, 0x7F, 0x40, 0);
        self->unk48_bits.bit0 = 1;
    }

    if (self->unk48_bits.bit0 != 0 && self->unk48_bits.bit1 == 0 && !(((Battle1ECB40Object3*)D_1B6468)->unk68->unk02 & 8))
    {
        self->unkb8 -= ((Battle1ECB40Object3*)D_1B6468)->unk58;

        if (self->unkb8 <= 0.0f)
        {
            self->unk48_bits.bit1 = 1;
        }
    }
}

struct Battle1ED0E0Object3;
struct Battle1ED0E0Object4;

struct Battle1ED0E0Object2
{
    u8 unk00[0x46];
    u8 unk46;
    u8 unk47[0x91];
    Battle1ED0E0Object3* unkd8;
    u8 unkdc[0x190];
    s32 unk26c;
    u8 unk270[0x28];
    u8 unk298;
};

struct Battle1ED0E0Object
{
    u8 unk00[0x110];
    u8 unk110;
};

struct Battle1ED0E0Object3
{
    u8 unk00[0x790];
    Battle1ED0E0Object4* unk790;
};

struct Battle1ED0E0Object4
{
    u8 unk00[0x66F];
    u8 unk66f;
};

/**
 * @brief Upload the setup's sound file and free its buffer when the upload is done.
 * @param self Object.
 */
void func_001ED0E0(Battle1ED0E0Object2* self)
{
    switch (self->unk46)
    {
        case 0:
            if (((LibBattleSetup*)self->unkd8)->get_file_key(0x18) != -1)
            {
                if (self->unk298 == 4 && resident_sound_upload_file((ResidentSound*)g_sound, (void*)(((LibBattleSetup*)self->unkd8)->get_file_buffer(0x18)), 7, 0) != 0)
                {
                    self->unk46++;
                    goto block_15;
                }
            }
            else
            {
                self->unk46 = 2;
            block_15:
                ;
            }

            break;
        case 1:
            Battle1ED0E0Object* target = (Battle1ED0E0Object*)g_sound;
            resident_sound_update((ResidentSound*)target, 0);

            if (target->unk110 == 0)
            {
                if (!!((LibBattleSetup*)self->unkd8)->file_buffer_owned(0x18))
                {
                    void* value26c = (void*)self->unk26c;

                    if (value26c != 0)
                    {
                        operator delete((void*)value26c);
                        self->unk26c = 0;
                        ((LibBattleSetup*)self->unkd8)->set_file_buffer(0x18, 0, ((LibBattleSetup*)self->unkd8)->file_buffer_owned(0x18));
                    }
                }

                D_1B6468->unk2f = self->unkd8->unk790->unk66f;
                self->unk46++;
                goto block_15;
            }

            break;
    }
}

struct Battle1ED230Object3Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1ED230Object3
{
    u8 unk00[0x24];
    s32 unk24;
    u8 unk28[0x21];
    union
    {
        u8 unk49;
        Battle1ED230Object3Bits49 unk49_bits;
    };
    u8 unk4a[0x8E];
    void* unkd8;
    u8 unkdc[0x194];
    void* unk270;
};

struct Battle1ED230Object4
{
    u8 unk00[0xE];
    s16 unk0e;
};

/**
 * @brief Read how far the music has got.
 * @param sound Sound system.
 * @param disabled Whether music is disabled.
 * @return Music position, zero before it starts, or one when music is disabled.
 */
static inline s32 music_position(ResidentSound* sound, u8 disabled)
{
    if (disabled)
    {
        return 1;
    }

    return sound->current_music >= 0 ? sound->music_progress : 0;
}

/**
 * @brief Read the sound system's byte at offset 0x452.
 * @param sound Sound system.
 * @param disabled Whether music is disabled.
 * @return The byte, or zero when music is disabled.
 */
static inline u8 music_waiting(ResidentSound* sound, u8 disabled)
{
    if (disabled)
    {
        return 0;
    }

    return sound->unk452;
}

/**
 * @brief Stop the current music, play the battle's and free the file buffer once it has started.
 * @param self Object.
 */
void func_001ED230(Battle1ED230Object3* self)
{
    switch (self->unk24)
    {
        case 0:
            if (resident_sound_is_music_playing(g_sound, -1) != 0)
            {
                self->unk24++;
            }
            else
            {
                self->unk24 += 2;
                goto play;
            }

            break;
        case 1:
            if (resident_sound_stop_music(g_sound, 0, -1) != 0)
            {
                self->unk24++;
            }

            break;
        case 2:
        play:
        {
            Battle1ED230Object4* target = (Battle1ED230Object4*)D_1B6468->unk68;
            s32 value = (s32)((LibBattleSetup*)self->unkd8)->get_file_buffer(0x19);

            if (resident_sound_play_music(g_sound, target->unk0e, 1, 0, value) != 0)
            {
                self->unk24++;
            }

            break;
        }
        case 3:
            {
                ResidentSound* sound = g_sound;
                u8 disabled = sound->music_disabled;

                if (music_position(sound, disabled) <= 0 || music_waiting(sound, disabled) != 0)
                {
                    break;
                }

                func_00100B40(self->unk270);
                self->unk270 = 0;
                func_003F4BC0(self->unkd8, 0x19, 0, func_003F4AD0(self->unkd8, 0x19));
                self->unk49_bits.bit1 = 0;
                self->unk24++;
            }

            break;
    }
}

struct Battle1F30E0Object7;

void func_001F30E0(Battle1F30E0Object7* self);

void func_4D00B0(void* object);

struct StateEntryF5E10
{
    u8 unk00[4];
    u8 unk04;
    u8 unk05[7];
};

struct StateF5E10
{
    u8 unk0000[0x3000];
    StateEntryF5E10 entries[4];
};

struct StateF5E60
{
    u8 unk0000[0x2F90];
    s32 unk2F90;
    s32 unk2F94;
    u8 unk2F98[0xC];
    s32 unk2FA4;
    u8 unk2FA8[0xC];
    s32 unk2FB4;
    u8 unk2FB8[0xC];
    s32 unk2FC4;
    s32 unk2FC8;
    u8 unk2FCC[8];
    s32 unk2FD4;
};

struct Battle1ED3E0Object5;
struct Battle1ED3E0Object13;
struct Battle1ED3E0Object2;
struct Battle1ED3E0Object3;
struct Battle1ED3E0Object9;
struct Battle1ED3E0Object4;
struct Battle1ED3E0Object6;
struct Battle1ED3E0Object12Bits48
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1ED3E0Object12Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1ED3E0Object12Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

class Battle1ED3E0Object12
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x14];
    s32 unk18;
    u8 unk1c[0x8];
    s32 unk24;
    u8 unk28[0xC];
    s32 unk34;
    u8 unk38[0xE];
    u8 unk46;
    u8 unk47;
    union
    {
        u8 unk48;
        Battle1ED3E0Object12Bits48 unk48_bits;
    };
    union
    {
        u8 unk49;
        Battle1ED3E0Object12Bits49 unk49_bits;
    };
    union
    {
        u8 unk4a;
        Battle1ED3E0Object12Bits4a unk4a_bits;
    };
    u8 unk4b[0x7];
    s16 unk52;
    s16 unk54;
    s16 unk56;
    u8 unk58[0x34];
    float unk8c;
    u8 unk90[0x34];
    s32 unkc4;
    u8 unkc8[0x4];
    void* unkcc;
    Battle1ED3E0Object5* unkd0;
    Battle1ED3E0Object13* unkd4;
    u8 unkd8[0x4];
    s32 unkdc;
    u8 unke0[0x4];
    void* unke4;
};

struct Battle1ED3E0Object5
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x48];
    s32 unk64;
    u8 unk68[0x8];
    Battle1ED3E0Object9* unk70;
    u8 unk74[0x4];
    Battle1ED3E0Object6* unk78;
    u8 unk7c[0x4];
    s32 unk80;
    void* unk84[2];
    s32 unk8c;
    u8 unk90[0xC];
    s32 unk9c;
    u8 unka0[0x20];
    s32 unkc0;
    u8 unkc4[0x24];
    s32 unke8;
};

struct Battle1ED3E0Object11
{
    u8 unk00;
    s8 unk01;
    u8 unk02;
    u8 unk03[0x2];
    u8 unk05;
    u8 unk06[0x6];
    s16 unk0c;
    u8 unk0e[0x4];
    s16 unk12;
    u8 unk14[0x60];
    s32 unk74;
    u8 unk78[0x78];
    s32 unkf0;
};

struct Battle1ED3E0Object13
{
    u8 unk00[0x798];
    Battle1ED3E0Object2* unk798;
};

struct Battle1ED3E0Object2
{
    u8 unk00[0xA4];
    Battle1ED3E0Object3* unka4;
    u8 unka8[0x40];
    float unke8;
};

struct Battle1ED3E0Object3
{
    u8 unk00[0x2B8];
    float unk2b8;
};

struct Battle1ED3E0Object9
{
    u8 unk00[0x78];
    Battle1ED3E0Object4* unk78[1];
};

struct Battle1ED3E0Object4Bits540
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1ED3E0Object4Bits544
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle1ED3E0Object4
{
    u8 unk00[0x540];
    union
    {
        u8 unk540;
        Battle1ED3E0Object4Bits540 unk540_bits;
    };
    u8 unk541[0x3];
    union
    {
        u8 unk544;
        Battle1ED3E0Object4Bits544 unk544_bits;
    };
    u8 unk545[0x63F];
    LibCharacterRecord* unkb84;
};

struct Battle1ED3E0Object6
{
    u8 unk00[0x1D4];
    float unk1d4;
    u8 unk1d8[0x31];
    u8 unk209;
};

struct Battle1EB870Object2;

void func_001EB870(Battle1EB870Object2* self);

struct Battle1EAFE0Object8;

void func_001EAFE0(Battle1EAFE0Object8* self);

struct Battle1EBBB0Object19;

void func_001EBBB0(Battle1EBBB0Object19* self);

struct Battle1E8DE0Object8;

void func_001E8DE0(Battle1E8DE0Object8* value);

struct Battle1ED230Object3;

void func_001ED230(Battle1ED230Object3* self);

struct Battle1ECB40Object8;

void func_001ECB40(Battle1ECB40Object8* self);

struct Battle1E1180Object4;

void func_001E1180(Battle1E1180Object4* self);

struct Battle1ED0E0Object2;

void func_001ED0E0(Battle1ED0E0Object2* self);

struct Battle1EC700Object4;

void func_001EC700(Battle1EC700Object4* self);

struct Battle1E0EF0Object2;

void func_001E0EF0(Battle1E0EF0Object2* self);

s32 field_hermite_vector_track_pool_init(BootTrackPool<BootPooledVectorCurveTrack>* pool, s32 count);

s32 func_00214000(BootTrackPool<BootPooledFloatQuaternionTrack>* pool, s32 count);

s32 func_002144F0(BootTrackPool<BootPooledQuaternionCurveTrack>* pool, s32 count);

s32 field_packed_track_pool_init(BootTrackPool<BootPooledQuaternionTrack>* pool, s32 count);

s32 field_hermite_track_pool_init(BootTrackPool<BootPooledFloatCurveTrack>* pool, s32 count);

s32 field_vector_track_pool_init(BootTrackPool<BootPooledVectorTrack>* pool, s32 count);

s32 func_00212F00(BootTrackPool<BootPooledSlerpQuaternionTrack>* pool, s32 count);

s32 field_scalar_track_pool_init(BootTrackPool<BootPooledFloatTrack>* pool, s32 count);

struct Battle1E1320Object2;

void func_001E1320(Battle1E1320Object2* self);

struct Battle1EA1A0Object6;

void func_001EA1A0(Battle1EA1A0Object6* self);

struct Battle1E9F30Object5;

void func_001E9F30(Battle1E9F30Object5* self);

struct Battle1E96B0Object8;

void func_001E96B0(Battle1E96B0Object8* self);

struct Battle1E9510Object5;

void func_001E9510(Battle1E9510Object5* self);

s32 func_0011F9D0(s32 value0);

void func_00249640(void* object0, void* object1);

s32 func_003A6210(void* object0);

s32 func_003BD940(void* object0);

void func_002AAB10(void* object0, float value1);

/**
 * @brief Set an object's volume and that of its voice.
 * @param target Object.
 * @param volume New volume.
 */
static inline void set_volume(Battle1ED3E0Object2* target, float volume)
{
    target->unke8 = volume;

    Battle1ED3E0Object3* voice = target->unka4;

    if (voice != 0)
    {
        voice->unk2b8 = volume;
    }
}

/**
 * @brief Keep a distance within two limits.
 * @param value Distance.
 * @param low Smallest result.
 * @param high Largest result.
 * @return The limited distance.
 */
static inline float clamp_distance(float value, float low, float high)
{
    if (value < low)
    {
        value = low;
    }
    else if (value > high)
    {
        value = high;
    }

    return value;
}

/**
 * @brief Store a character's fury, limited to the maximum.
 * @param record Character record.
 * @param fury Fury.
 */
static inline void store_fury(LibCharacterRecord* record, float fury)
{
    fury = clamp_fury(fury);
    float limit = character_max_fury(record);

    if (!(fury <= limit))
    {
        fury = limit;
    }

    record->scaled_fury = 16.0f * fury;
}

void func_001ED3E0(Battle1ED3E0Object12* self)
{
    if (self->unk48_bits.bit4 == 0 && self->unk18 >= 2 && self->unk49_bits.bit1 == 0)
    {
        func_001EB870((Battle1EB870Object2*)self);
    }

    if (self->unk48_bits.bit3 == 0 && self->unk18 >= 2)
    {
        func_001EAFE0((Battle1EAFE0Object8*)self);
    }

    switch (self->unk18)
    {
        case 0:
            func_001F25D0(0x6000);
            func_001EBBB0((Battle1EBBB0Object19*)self);
            func_001E8DE0((Battle1E8DE0Object8*)self);
            self->unk18++;
            break;

        case 1:
            {
                func_001F25D0(0x6000);
                s32 step = 0;

                do
                {
                    s32 done;

                    switch (step)
                    {
                        case 0:
                            done = (u8)field_hermite_vector_track_pool_init(g_vector_curve_track_pool, 0x73A);
                            break;

                        case 1:
                            done = (u8)func_00214000(g_float_quaternion_track_pool, 0x582);
                            break;

                        case 2:
                            done = (u8)func_002144F0(g_quaternion_curve_track_pool, 890);
                            break;

                        case 3:
                            done = (u8)field_packed_track_pool_init(g_quaternion_track_pool, 620);
                            break;

                        case 4:
                            done = (u8)field_hermite_track_pool_init(g_float_curve_track_pool, 570);
                            break;

                        case 5:
                            done = (u8)field_vector_track_pool_init(g_vector_track_pool, 490);
                            break;

                        case 6:
                            done = (u8)func_00212F00(g_slerp_quaternion_track_pool, 0x285);
                            break;

                        default:
                            done = (u8)field_scalar_track_pool_init(g_float_track_pool, 480);
                            break;
                    }

                    if (done == 0)
                    {
                        func_001E1320((Battle1E1320Object2*)self);
                    }
                    else
                    {
                        step++;
                    }
                }
                while (step < 8);

                self->unk18++;
                break;
            }

        case 2:
            func_001EA1A0((Battle1EA1A0Object6*)self);
            break;

        case 3:
            func_001E9F30((Battle1E9F30Object5*)self);
            break;

        case 4:
            func_001E96B0((Battle1E96B0Object8*)self);
            break;

        case 5:
            func_001E9510((Battle1E9510Object5*)self);
            break;

        case 6:
            {
                Battle1ED3E0Object9* list = self->unkd0->unk70;
                s32 ready = 0;

                for (s32 i = 0; i < 0xB; i++)
                {
                    Battle1ED3E0Object4* member = list->unk78[i];

                    if (member != 0 && member->unk540_bits.bit3 != 0)
                    {
                        ready++;
                    }
                }

                if (ready >= self->unk54 + self->unk52)
                {
                    self->unk18++;
                }

                break;
            }

        case 7:
            {
                Battle1ED3E0Object6* view = self->unkd0->unk78;

                if (self->unk24 >= 4 && self->unk34 >= 2 && self->unk48_bits.bit1 != 0 && view->unk209 != 0 && func_0011F9D0(self->unkdc) == 0 && self->unk46 >= 2 && self->unk4a_bits.bit1 != 0 && self->unk49_bits.bit3 != 0)
                {
                    D_1B6468->unk68->unk01 = 3;
                    Battle1ED3E0Object5* scene = self->unkd0;
                    Battle1ED3E0Object6* camera = scene->unk78;
                    func_00249640(camera, scene->unk70->unk78[D_1B6468->unk68->unk00]);
                    camera->unk1d4 = clamp_distance(500.0f + 1.8f * self->unk8c, 1000.0f, 2200.0f);
                    func_001F25D0(0x6000);
                    BattleClass15C5A0* bar = new (0) BattleClass15C5A0;

                    self->unkd0->unk80 = (s32)bar;
                    ((LibRenderer*)g_renderer)->append_node((void*)self->unkd0->unk80, -1);
                    BattleData* world = D_1B6468;
                    s32 count = 1;
                    s32 first;

                    if (world->unk2c_bits.bit7 == 0)
                    {
                        first = -1;
                    }
                    else
                    {
                        first = 0;
                        count = world->unk2d_bits.bit3;
                    }

                    for (s32 i = 0; i < count; i++)
                    {
                        BattleClass15C630* panel = new (0) BattleClass15C630(first + i);

                        self->unkd0->unk84[i] = panel;
                        ((LibRenderer*)g_renderer)->append_node(self->unkd0->unk84[i], -1);
                    }

                    BattleClass15C2C0* gauge = new (0) BattleClass15C2C0;

                    self->unkd0->unk9c = (s32)gauge;
                    ((LibRenderer*)g_renderer)->append_node((void*)self->unkd0->unk9c, -1);
                    g_update_list->append_node((void*)self->unkd0->unk8c, -1);
                    void* pool = (void*)func_00100AC0(0x10, 0);

                    if (pool != 0)
                    {
                        pool = (void*)func_003A6210(pool);
                    }

                    self->unkd0->unke8 = (s32)pool;
                    void* effects = (void*)func_00100AC0(0x10, 0);

                    if (effects != 0)
                    {
                        effects = (void*)func_003BD940(effects);
                    }

                    self->unkd0->unkc0 = (s32)effects;

                    if (self->unk49_bits.bit5 != 0)
                    {
                        while (1)
                        {
                        }
                    }

                    func_00121FE0(0);
                    self->unk18++;
                }

                break;
            }

        default:
            {
                g_update_list->insert_node_after((void*)(s32)g_update_list, (void*)self->unkd0->unk18, -1);

                if (D_1B6468->unk68->unk05 == 2 && self->unk49_bits.bit2 != 0)
                {
                    void* memory = (void*)func_00100AC0(0x120, 0);

                    if (memory != 0)
                    {
                        memory = func_00243BA0((Battle243BA0Object*)memory);
                    }

                    void* banner = memory;

                    if (banner != 0 && func_002439A0((Battle2439A0Object2*)banner) != 0)
                    {
                        ((LibRenderer*)g_renderer)->append_node(banner, -1);
                    }

                    D_1B6468->unk18->unk1e4_bits.bit3 = 1;
                }

                if (D_1B6468->unk68->unk05 == 2)
                {
                    Battle1ED3E0Object9* list = self->unkd0->unk70;

                    for (s32 i = 0; i < 0xB; i++)
                    {
                        Battle1ED3E0Object4* member = list->unk78[i];

                        if (member != 0 && func_0028FDF0((BattleActor*)member, 0) == 1)
                        {
                            member->unk544_bits.bit7 = 0;
                        }
                    }
                }

                Battle1ED3E0Object9* members = self->unkd0->unk70;

                for (s32 i = 0; i < 0xB; i++)
                {
                    Battle1ED3E0Object4* member = members->unk78[i];

                    if (member != 0)
                    {
                        if (func_0028FDF0((BattleActor*)member, 0) == 0)
                        {
                            if (D_1B6468->unk68->unk05 != 0)
                            {
                                store_fury(member->unkb84, 0.0f);
                                func_002AAB10(member, 60.0f);
                            }
                        }
                        else
                        {
                            LibCharacterRecord* record = member->unkb84;

                            if (D_1B6468->unk68->unk74 & 0x200)
                            {
                                store_fury(record, character_fury(record) - 5.0f);
                                func_002AAB10(member, 15.0f);
                            }

                            if (D_1B6468->unk68->unk74 & 0x400)
                            {
                                store_fury(record, character_fury(record) - 10.0f);
                                func_002AAB10(member, 15.0f);
                            }
                        }
                    }
                }

                BattleData* world = D_1B6468;
                Battle1ED3E0Object11* state = (Battle1ED3E0Object11*)world->unk68;
                BattleTrophies* trophies = (BattleTrophies*)state->unkf0;

                if (trophies != 0)
                {
                    func_0023B770(trophies, state->unk0c, state->unk12, func_003F5CC0(world->unk10));
                }

                func_00100B40(self->unkcc);
                func_00100B40(self->unke4);
                func_004D65C0(self);
                self->func_slot10();
                return;
            }
    }

    if (D_1B6468->unk2c_bits.bit7 != 0 && self->unk48_bits.bit6 == 0 && self->unk18 >= 5 && self->unk56 > 0 && self->unk4a_bits.bit1 != 0)
    {
        self->unk48_bits.bit6 = 1;
    }

    if (self->unk49_bits.bit1 != 0)
    {
        func_001ED230((Battle1ED230Object3*)self);
    }

    func_001ECB40((Battle1ECB40Object8*)self);

    if (D_1B6468->unk2c_bits.bit7 != 0 && self->unk49_bits.bit7 != 0)
    {
        func_001E1180((Battle1E1180Object4*)self);
    }

    if (self->unk18 >= 2)
    {
        func_001ED0E0((Battle1ED0E0Object2*)self);
        func_001EC700((Battle1EC700Object4*)self);

        if (D_1B6468->unk2c_bits.bit7 != 0 && self->unk4a & 1)
        {
            func_001E0EF0((Battle1E0EF0Object2*)self);
        }
    }

    void* loader = (void*)self->unkd0->unk64;

    switch (self->unk47)
    {
        case 0:
            break;

        case 1:
            if (self->unk49_bits.bit4 != 0)
            {
                s32 file = func_001DF2F0((Battle1DF2F0Object*)self->unkd0, func_0011C8C0(D_1B65E4, 0x11E0), 0x80);

                if (file != 0)
                {
                    self->unkc4 = func_002584D0((Battle2584D0Object3*)loader, 0x11E0, file, 0, 0, 0, 0, 1, 1);
                    self->unk47++;
                }
            }

            break;

        case 2:
            if (func_00258B00((Battle258B00Object2*)loader, self->unkc4) == 0)
            {
                D_1B6468->unk6c = func_00258A30(loader, self->unkc4);
                self->unk47++;
                self->unk49_bits.bit3 = 1;
            }

            break;
    }

    if (self->unk48_bits.bit1 == 0)
    {
        if (self->unk18 >= 2 && D_1B6468->unk68->unk02 & 8)
        {
            set_volume(self->unkd4->unk798, 0.0f);
            return;
        }
        else
        {
            set_volume(self->unkd4->unk798, D_1B6468->unk58);
        }
    }
}

struct Battle1EE070Object7;

struct Battle1EE070Object8Bits48
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1EE070Object8Bits49
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle1EE070Object8Bits4a
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle1EE070Object8
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3c;
    s32 unk40;
    s8 unk44;
    s8 unk45;
    s8 unk46;
    s8 unk47;
    union
    {
        u8 unk48;
        Battle1EE070Object8Bits48 unk48_bits;
    };
    union
    {
        u8 unk49;
        Battle1EE070Object8Bits49 unk49_bits;
    };
    union
    {
        u8 unk4a;
        Battle1EE070Object8Bits4a unk4a_bits;
    };
    u8 unk4b[0x1];
    s16 unk4c;
    s16 unk4e;
    s16 unk50;
    s16 unk52;
    u8 unk54[0x2];
    s16 unk56;
    s16 unk58;
    u8 unk5a[0x6];
    s16 unk60;
    s16 unk62;
    s16 unk64;
    s16 unk66;
    s16 unk68;
    s16 unk6a;
    u8 unk6c[0x10];
    s16 unk7c;
    s16 unk7e;
    s16 unk80;
    s16 unk82;
    s16 unk84;
    s16 unk86;
    s16 unk88;
    s16 unk8a;
    s32 unk8c;
    s32 unk90;
    u8 unk94[0xC];
    s32 unka0;
    s32 unka4;
    u8 unka8[0x14];
    s32 unkbc;
    s32 unkc0;
    u8 unkc4[0x4];
    s32 unkc8;
    s32 unkcc;
    Battle1EE070Object9* unkd0;
    s32 unkd4;
    s32 unkd8;
    s32 unkdc;
    s32 unke0;
    Battle1EE070Object7* unke4;
    s32 unke8;
    s32 unkec;
    s32 unkf0;
    s32 unkf4;
    s32 unkf8;
    s32 unkfc;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    u8 unk10c[120];
    u8 unk184[120];
    s32 unk1fc;
    s32 unk200;
    s32 unk204;
    s32 unk208;
    u8 unk20c[0x68];
    s32 unk274;
    s32 unk278;
    s32 unk27c;
    u8 unk280[256];
    u8 unk380[336];
    s32 unk4d0;
    s32 unk4d4;
    u8 unk4d8[0x4];
    s32 unk4dc;
};

struct Battle1EE070Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

struct Battle1EE070Object2
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

struct Battle1EE070Object3
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
};

struct Battle1EE070Object4
{
    s8 unk00;
    s8 unk01;
    s8 unk02;
    s8 unk03;
    s8 unk04;
    s8 unk05;
};

struct Battle1EE070Object5
{
    u8 unk00[0x8A4];
    s32 unk8a4;
};

struct Battle1EE070Object9
{
    u8 unk00[0xBC];
    s32 unkbc;
};

struct Battle1EE070Object6
{
    s32 unk00;
    u8 unk04[0x208];
};

extern u8 D_15BEB0[];
extern s32 D_1B6524;

extern u8 D_15BC80[];

struct Battle1EE070Object7
{
    s32 unk00;

    Battle1EE070Object7()
    {
        unk00 = (s32)D_15BC80;
    }

    ~Battle1EE070Object7();
};

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001EE070(Battle1EE070Object8* self, Battle1EE070Object9* object)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BEB0;
    self->unkd0 = object;
    self->unkbc = 0;
    self->unkc0 = 0;
    self->unk14 = 0;
    self->unk24 = 0;
    self->unk34 = 0;
    Battle1EE070Object* target6 = (Battle1EE070Object*)self->unk380;
    self->unk18 = 0;
    s32 state2 = 0;
    self->unk28 = 0;
    self->unk38 = 0;
    self->unk1c = 0;
    self->unk2c = 0;
    self->unk3c = 0;
    self->unk20 = 0;
    self->unk30 = 0;
    self->unk40 = 0;
    self->unk48_bits.bit0 = 0;
    self->unk48_bits.bit1 = 0;
    self->unk48_bits.bit2 = 0;
    self->unk48_bits.bit3 = 0;
    self->unk48_bits.bit4 = 0;
    self->unk48_bits.bit5 = 0;
    self->unk48_bits.bit6 = 0;
    self->unk48_bits.bit7 = 0;
    self->unk49_bits.bit0 = 0;
    self->unk49_bits.bit2 = 0;
    self->unk49_bits.bit3 = 0;
    self->unk49_bits.bit4 = 0;
    self->unk49_bits.bit6 = 0;
    self->unk49_bits.bit5 = 0;
    self->unk49_bits.bit7 = 0;
    self->unk4a_bits.bit0 = 0;
    self->unk4a_bits.bit1 = 0;
    self->unk4c = 0;
    self->unk4e = 0;
    self->unk50 = 0;
    self->unk204 = 0;
    self->unk1fc = 0;
    self->unk208 = 0;
    self->unk200 = 0;

    do
    {
        target6->unk00 = 0;
        target6->unk04 = 0;
        state2 += 6;
        target6->unk08 = 0;
        target6->unk0c = 0;
        target6->unk10 = 0;
        target6->unk14 = 0;
        target6++;
    } while (state2 < 30);

    Battle1EE070Object2* target5 = (Battle1EE070Object2*)self->unk10c;
    Battle1EE070Object3* target4 = (Battle1EE070Object3*)self->unk184;
    Battle1EE070Object4* target3 = (Battle1EE070Object4*)self->unk280;
    s32 state3 = 0;

    do
    {
        target4->unk00 = 0;
        target5->unk00 = 0;
        state3 += 6;
        target3->unk00 = 0;
        target4->unk04 = 0;
        target5->unk04 = 0;
        target3->unk01 = 0;
        target4->unk08 = 0;
        target5->unk08 = 0;
        target3->unk02 = 0;
        target4->unk0c = 0;
        target5->unk0c = 0;
        target3->unk03 = 0;
        target4->unk10 = 0;
        target5->unk10 = 0;
        target3->unk04 = 0;
        target4->unk14 = 0;
        target5->unk14 = 0;
        target4++;
        target3->unk05 = 0;
        target5++;
        target3++;
    } while (state3 < 30);

    self->unk60 = 0;
    self->unk62 = 0;
    self->unk64 = 0;
    self->unkec = 0;
    self->unkf0 = 0;
    self->unkf4 = 0;
    self->unkf8 = 0;
    self->unkfc = 0;
    self->unk100 = 0;
    self->unk104 = 0;
    self->unk108 = 0;
    self->unk84 = 0;
    self->unk7c = 0;
    self->unk86 = 0;
    self->unk7e = 0;
    self->unk88 = 0;
    self->unk80 = 0;
    self->unk8a = 0;
    self->unk82 = 0;
    self->unk52 = 0;
    self->unk44 = 0;
    self->unk45 = 0;
    self->unk46 = 0;
    self->unk47 = 0;
    self->unk56 = 0;
    self->unk58 = 0;
    self->unk8c = 0;
    self->unkd4 = resident_find_entry((void*)(resident_get_entry_table((struct ResidentSystem*)resident_get_system())), 6);
    void* state = (void*)(self->unkd4 + 4);
    self->unkd8 = (s32)state;
    Battle1EE070Object5* target2 = (Battle1EE070Object5*)resident_find_entry((void*)(resident_get_entry_table((struct ResidentSystem*)resident_get_system())), 5);
    object->unkbc = target2->unk8a4;
    self->unkdc = target2->unk8a4;
    D_1B6524 = self->unkdc;

    for (s32 j = 0; j < 0x1A; j++)
    {
        s32 result = ((LibBattleSetup*)state)->get_file_buffer(j);
        Battle1EE070Object6* target7 = (Battle1EE070Object6*)(j * 4);
        target7 = (Battle1EE070Object6*)((s32)self + (s32)target7);
        target7++;
        target7->unk00 = result;
        ((LibBattleSetup*)state)->set_file_buffer(j, (result + 0x7F) & ~0x7F, ((LibBattleSetup*)state)->file_buffer_owned(j));
    }

    for (s32 i = 0; i < 0x1A; i++)
    {
        s32 result2 = ((LibBattleSetup*)state)->get_file_key(i);

        if (result2 != -1 && ((LibBattleSetup*)state)->get_file_buffer(i) == 0 && i != 0x19)
        {
            self->unkc0 += resident_get_resource_size((ResidentArchive*)g_resource_archive, result2);
            self->unkbc++;
        }
    }

    if (((LibBattleSetup*)state)->get_file_buffer(0x19) != 0)
    {
        self->unk49_bits.bit1 = 0;
    }
    else
    {
        self->unk49_bits.bit1 = 1;
    }

    self->unk274 = 0;
    self->unk66 = 0;
    self->unk278 = 0;
    self->unk68 = 0;
    self->unk27c = 0;
    self->unk6a = 0;
    self->unkc8 = 0;
    self->unk90 = 0;
    self->unke0 = 0;
    self->unke8 = 0;
    self->unkcc = 0;
    self->unka4 = 0;
    self->unka0 = 0;
    func_001F25D0(0x6000);
    Battle1EE070Object7* target = new (0) Battle1EE070Object7;

    self->unke4 = target;
    self->unk4d0 = 0;
    self->unk4d4 = 0;
    self->unk4dc = 0;
    return self;
}

struct Battle1EE5A0Save
{
    u8 unk00[0x26];
    u8 unk26[2];
    u8 unk28;
    u8 unk29[0x7B];
    u16 unka4;
    u16 unka6;
};

struct Battle1EE5A0Data
{
    u8 unk00[0x4];
    Battle1EE5A0Save* unk04;
};

struct Battle1EE5A0Actor
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
};

s32 func_001E3BE0(const LibCharacterRecord* record, s32 agility);

s32 func_001E4CC0(const LibCharacterRecord* record, s32 mp);

s32 func_001E5400(const LibCharacterRecord* record, s32 hp);

s32 func_001E7AB0(const LibCharacterRecord* record, s32 intelligence);

s32 func_001E7B60(const LibCharacterRecord* record, s32 hit);

s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack);

s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense);

s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack);

s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense);

s32 lib_character_set_effective_agility(LibCharacterRecord* record, s32 agility);

s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit);

s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence);

s32 lib_character_set_hp(LibCharacterRecord* record, s32 hp);

s32 lib_character_set_mp(LibCharacterRecord* record, s32 mp);

u32 lib_character_get_hp(LibCharacterRecord* record);

u32 lib_character_get_mp(LibCharacterRecord* record);

u32 lib_character_add_flags(LibCharacterRecord* record, u32 bits);

u32 lib_character_mask_flags(LibCharacterRecord* record, u32 bits);

/**
 * @brief Store the base HP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base HP, limited first.
 */
static inline void set_base_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001E5400(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_base_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the maximum HP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum HP, limited first.
 */
static inline void set_max_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001E5400(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_max_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));

    if (value < static_cast<s32>(lib_character_get_hp(record)))
    {
        lib_character_set_hp(record, value);
    }
}

/**
 * @brief Store the current HP, limited to the maximum, and update the down flag; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Current HP, limited first.
 */
static inline void set_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001E5400(record, value);

    if (value > decoded_max_hp(record))
    {
        value = decoded_max_hp(record);
    }

    if (value == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (value != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the base MP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base MP, limited first.
 */
static inline void set_base_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001E4CC0(record, value);
    record->encoded_base_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
}

/**
 * @brief Store the maximum MP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum MP, limited first.
 */
static inline void set_max_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001E4CC0(record, value);
    record->encoded_max_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));

    if (value < static_cast<s32>(lib_character_get_mp(record)))
    {
        lib_character_set_mp(record, value);
    }
}

/**
 * @brief Store the current MP, limited to the maximum, and update the down flag; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Current MP, limited first.
 */
static inline void set_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = func_001E4CC0(record, value);

    if (value > decoded_max_mp(record))
    {
        value = decoded_max_mp(record);
    }

    if (value == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (value != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
}

/**
 * @brief Store the base attack, when the checksum holds.
 * @param record Record to change.
 * @param value Base attack, limited first.
 */
static inline void set_base_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);
        record->encoded_base_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the effective attack and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective attack, limited first.
 */
static inline void set_effective_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_effective_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);

        if (value < func_001E7C10(record))
        {
            lib_character_set_attack(record, value);
        }
    }
}

/**
 * @brief Store the current attack, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current attack, limited first.
 */
static inline void set_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);

        if (value > static_cast<s32>(record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the base defense, when the checksum holds.
 * @param record Record to change.
 * @param value Base defense, limited first.
 */
static inline void set_base_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = limit_by_type_above(record, value, 9999, 9999, 99999, 99999);
        record->encoded_base_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);
    }
}

/**
 * @brief Store the effective defense and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective defense, limited first.
 */
static inline void set_effective_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_effective_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);

        if (value < func_001E7BD0(record))
        {
            lib_character_set_defense(record, value);
        }
    }
}

/**
 * @brief Store the current defense, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current defense, limited first.
 */
static inline void set_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);

        if (value > static_cast<s32>(record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);
    }
}

/**
 * @brief Store the base HIT, when the checksum holds.
 * @param record Record to change.
 * @param value Base HIT, limited first.
 */
static inline void set_base_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective HIT and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective HIT, limited first.
 */
static inline void set_effective_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = func_001E7B60(record, value);
        record->encoded_effective_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < func_001E7B20(record))
        {
            lib_character_set_hit(record, value);
        }
    }
}

/**
 * @brief Store the current HIT, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current HIT, limited first.
 */
static inline void set_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the base agility, when the checksum holds.
 * @param record Record to change.
 * @param value Base agility, limited first.
 */
static inline void set_base_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the effective agility and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective agility, limited first.
 */
static inline void set_effective_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = func_001E3BE0(record, value);
        record->encoded_effective_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);

        if (value < lib_character_get_effective_agility(record))
        {
            lib_character_set_effective_agility(record, value);
        }
    }
}

/**
 * @brief Store the current agility, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current agility, limited first.
 */
static inline void set_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the base intelligence, when the checksum holds.
 * @param record Record to change.
 * @param value Base intelligence, limited first.
 */
static inline void set_base_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective intelligence and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective intelligence, limited first.
 */
static inline void set_effective_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = func_001E7AB0(record, value);
        record->encoded_effective_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < record->lib_character_get_intelligence())
        {
            lib_character_set_intelligence(record, value);
        }
    }
}

/**
 * @brief Store the current intelligence, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current intelligence, limited first.
 */
static inline void set_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Read the difficulty from the game's option block, after validating its checksum.
 * @param options Option block.
 * @return Difficulty, or zero for a failed checksum.
 */
static inline u8 read_difficulty(const Battle1EE5A0Save* options)
{
    if (options->unka4 != (func_00457470(options->unka6, options->unk26, (const u8*)&options->unka4 - options->unk26) & 0xFFFF))
    {
        return 0;
    }

    return options->unk28;
}

void func_001EE5A0(void* self, Battle1EE5A0Actor* actor)
{
    LibCharacterRecord* record = actor->unkb84;
    s32 value;

    switch (read_difficulty(((Battle1EE5A0Data*)D_1B6468)->unk04))
    {
        case 0:
        {
            value = character_max_hp(record) * 7 / 10;
            set_base_hp(record, value);
            set_max_hp(record, value);
            set_hp(record, value);

            value = character_max_mp(record) * 7 / 10;
            set_base_mp(record, value);
            set_max_mp(record, value);
            set_mp(record, value);

            value = character_effective_attack(record) * 75 / 100;
            set_base_attack(record, value);
            set_effective_attack(record, value);
            set_attack(record, value);

            value = character_effective_defense(record) * 8 / 10;
            set_base_defense(record, value);
            set_effective_defense(record, value);
            set_defense(record, value);

            value = character_effective_agility(record) * 8 / 10;
            set_base_agility(record, value);
            set_effective_agility(record, value);
            set_agility(record, value);

            value = character_effective_intelligence(record) * 8 / 10;
            set_base_intelligence(record, value);
            set_effective_intelligence(record, value);
            set_intelligence(record, value);
            break;
        }

        case 1:
            return;

        case 2:
        {
            value = character_max_hp(record) * 15 / 10;
            set_base_hp(record, value);
            set_max_hp(record, value);
            set_hp(record, value);

            value = character_max_mp(record) * 15 / 10;
            set_base_mp(record, value);
            set_max_mp(record, value);
            set_mp(record, value);

            value = character_effective_attack(record) * 14 / 10;
            set_base_attack(record, value);
            set_effective_attack(record, value);
            set_attack(record, value);

            value = character_effective_defense(record) * 14 / 10;
            set_base_defense(record, value);
            set_effective_defense(record, value);
            set_defense(record, value);

            value = character_effective_hit(record) + 80;
            set_base_hit(record, value);
            set_effective_hit(record, value);
            set_hit(record, value);

            value = character_effective_agility(record) + 90;
            set_base_agility(record, value);
            set_effective_agility(record, value);
            set_agility(record, value);

            value = character_effective_intelligence(record) * 13 / 10;
            set_base_intelligence(record, value);
            set_effective_intelligence(record, value);
            set_intelligence(record, value);
            break;
        }

        case 3:
        {
            float rate = 1.8f + 2.5f * (character_max_hp(record) / 5000000.0f);
            rate = ee_min_tied(rate, 3.0f);
            value = (s32)(rate * character_max_hp(record));
            set_base_hp(record, value);
            set_max_hp(record, value);
            set_hp(record, value);

            rate = 1.8f + 2.5f * (character_max_mp(record) / 500000.0f);
            rate = ee_min_tied(rate, 3.0f);
            value = (s32)(rate * character_max_mp(record));
            set_base_mp(record, value);
            set_max_mp(record, value);
            set_mp(record, value);

            rate = 1.8f + 2.0f * (character_effective_attack(record) / 3200.0f);
            rate = ee_min_tied(rate, 2.5f);
            value = (s32)(rate * character_effective_attack(record));
            set_base_attack(record, value);
            set_effective_attack(record, value);
            set_attack(record, value);

            value = character_effective_defense(record) * 17 / 10;
            set_base_defense(record, value);
            set_effective_defense(record, value);
            set_defense(record, value);

            value = character_effective_hit(record) + 128;
            set_base_hit(record, value);
            set_effective_hit(record, value);
            set_hit(record, value);

            value = character_effective_agility(record) + 135 + (s32)(20.0f * rate);
            set_base_agility(record, value);
            set_effective_agility(record, value);
            set_agility(record, value);

            value = character_effective_intelligence(record) * 2;
            set_base_intelligence(record, value);
            set_effective_intelligence(record, value);
            set_intelligence(record, value);
            break;
        }
    }

    if (character_hp(record) <= 0)
    {
        set_base_hp(record, 1);
        set_max_hp(record, 1);
        set_hp(record, 1);
    }

    if (character_mp(record) <= 0)
    {
        set_base_mp(record, 1);
        set_max_mp(record, 1);
        set_mp(record, 1);
    }

    if (character_attack(record) <= 0)
    {
        set_base_attack(record, 1);
        set_effective_attack(record, 1);
        set_attack(record, 1);
    }

    if (character_defense(record) <= 0)
    {
        set_base_defense(record, 1);
        set_effective_defense(record, 1);
        set_defense(record, 1);
    }
}

struct Battle1F2470Object;

struct Battle1F2470Object2
{
    Battle1F2470Object* unk00;
    s32 unk04;
};

struct Battle1F2470Object3
{
    s32 unk00;
    u8 unk04[0x4];
};

struct Battle1F2470Object
{
    u8 unk00[0xC];
    Battle1F2470Object3 unk0c[1];
};

/**
 * @brief Get an entry's first field from a file of indexed data.
 * @param self Indexed data.
 * @param value Entry.
 * @return The field, or -1 when there is no such entry.
 */
s32 func_001F2470(Battle1F2470Object2* self, s32 value)
{
    Battle1F2470Object* target = self->unk00;

    if (target == 0)
    {
        return -1;
    }

    if (value < 0 || value >= self->unk04)
    {
        return -1;
    }

    return target->unk0c[value].unk00;
}

/**
 * @brief Get an entry's address from a file of indexed data.
 * @param self Indexed data.
 * @param index Entry.
 * @return The entry, or zero when there is none.
 */
s32 func_001F24C0(BattleIndexedData* self, s32 index)
{
    BattleIndexedDataBlock* block = self->block;

    if (block == 0)
    {
        return 0;
    }

    if (index < 0 || index >= self->count)
    {
        return 0;
    }

    s32 offset = block->entries[index].offset;

    if (offset == 0)
    {
        return 0;
    }

    return (s32)block + offset;
}

/**
 * @brief Remember a descriptor and one of its fields.
 * @param cache Cache.
 * @param descriptor Descriptor.
 */
void func_001F2520(CachedDescriptorF2520* cache, DescriptorF2520* descriptor)
{
    cache->descriptor = descriptor;
    cache->unk04 = descriptor->unk06;
}

s32 malloc_guess(s32 value0);

/** @brief Search for the largest block the heap can give, and free every block it tries. */
void func_001F2530()
{
    s32 state3 = (s32)D_50CE00 + ((s32)D_10000 + 0x1000);
    s32 state2 = 0x2000000 - (state3 + 0x1000);
    s32 state = state2 >> 1;

    while (state > 2)
    {
        s32 result = malloc_guess(state2);

        if (result != 0)
        {
            free((void*)result);
            state2 += state;
        }
        else
        {
            state2 -= state;
            state >>= 1;
        }
    }
}

/**
 * @brief Allocate a block and free it again.
 * @param value Size in bytes.
 */
void func_001F25D0(s32 value)
{
    s32 result = (s32)memalign(0x40, value);

    if (result != 0)
    {
        free((void*)result);
    }
}

/**
 * @brief Set up a GIF tag for four textured vertices, each with its own colour.
 * @param tag Tag.
 */
void func_001F2610(GsGifTag* tag)
{
    tag->tag = 0xE400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_ST;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    tag->fields.register4 = GIF_REGISTER_RGBAQ;
    tag->fields.register5 = GIF_REGISTER_ST;
    tag->fields.register6 = GIF_REGISTER_XYZ2;
    tag->fields.register7 = GIF_REGISTER_RGBAQ;
    tag->fields.register8 = GIF_REGISTER_ST;
    tag->fields.register9 = GIF_REGISTER_XYZ2;
    tag->fields.register10 = GIF_REGISTER_RGBAQ;
    tag->fields.register11 = GIF_REGISTER_ST;
    tag->fields.register12 = GIF_REGISTER_XYZ2;
    tag->fields.register13 = GIF_REGISTER_NOP;
}

/**
 * @brief Set up a GIF tag for two textured vertices of one colour.
 * @param tag Tag.
 */
void func_001F2740(GsGifTag* tag)
{
    tag->tag = 0x6400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_ST;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    tag->fields.register4 = GIF_REGISTER_ST;
    tag->fields.register5 = GIF_REGISTER_XYZ2;
}

/**
 * @brief Set up a GIF tag for four vertices, each with its own colour.
 * @param tag Tag.
 */
void func_001F27E0(GsGifTag* tag)
{
    tag->tag = 0xA400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_RGBAQ;
    tag->fields.register4 = GIF_REGISTER_XYZ2;
    tag->fields.register5 = GIF_REGISTER_RGBAQ;
    tag->fields.register6 = GIF_REGISTER_XYZ2;
    tag->fields.register7 = GIF_REGISTER_RGBAQ;
    tag->fields.register8 = GIF_REGISTER_XYZ2;
    tag->fields.register9 = GIF_REGISTER_NOP;
}

/**
 * @brief Set up a GIF tag for four vertices of one colour.
 * @param tag Tag.
 */
void func_001F28C0(GsGifTag* tag)
{
    tag->tag = 0x6400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    tag->fields.register4 = GIF_REGISTER_XYZ2;
    tag->fields.register5 = GIF_REGISTER_XYZ2;
}

/**
 * @brief Set up a GIF tag for three vertices of one colour.
 * @param tag Tag.
 */
void func_001F2960(GsGifTag* tag)
{
    tag->tag = 0x6400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_XYZ2;
    tag->fields.register4 = GIF_REGISTER_XYZ2;
    tag->fields.register5 = GIF_REGISTER_NOP;
}

/**
 * @brief Set up a GIF tag for one vertex.
 * @param tag Tag.
 */
void func_001F2A00(GsGifTag* tag)
{
    tag->tag = 0x4400000000000001;
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_PRIM;
    tag->fields.register1 = GIF_REGISTER_RGBAQ;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_NOP;
}

struct Battle1F2A80Object
{
    u8 unk00[0xC];
    s32 unk0c;
    u8 unk10[0x4];
    s32 unk14;
    s16 unk18;
};

struct Battle1F2A80Object2
{
    u8 unk00[0x60];
    s32 unk60;
};

struct Battle1F2A80Object3
{
    u8 unk00[0x20];
    u64 unk20;
    u8 unk28[0x18];
    u64 unk40;
    u8 unk48[0x38];
    u8 unk80[1];
};

struct Battle1F2A80Object5
{
    s16 unk00;
    s16 unk02;
    u8 unk04[0x4];
    s32 unk08;
};

struct Battle1F2A80Object6
{
    u8 unk00[0x60];
    s32 unk60;
};

struct Battle1F2A80Object7
{
    u8 unk00[0x20];
    u64 unk20;
    u8 unk28[0x58];
    u8 unk80[1];
};

extern u8 D_15BED0[];

void func_004DC4F0(void* object0, u32 value1, u32 value2, void* object3, u32 value4, void* object5);

/** Frees a texture upload once its transfer has finished, with vtable D_15BED0 in main data. */
class BattleClass15BED0 : public LibDmaCallbacks
{
public:
    /**
     * @brief Remember the allocation.
     * @param allocation Allocation to free.
     */
    BattleClass15BED0(void* allocation) : allocation(allocation)
    {
    }

    /**
     * @brief Queue the allocation and this object for release.
     * @param value Notification value; unused.
     */
    virtual void on_packet_complete(u32 value);

    void* allocation;
};

/**
 * @brief Upload a texture's image and palette, each only when it has a destination. The data is freed after the
 * last transfer.
 * @param value Texture file.
 * @param value2 Block to free afterwards.
 * @param value3 Palette pixel format.
 * @param value4 Palette address, or zero.
 * @param value5 Image address, or zero.
 * @param value6 Palette X position.
 * @param value7 Palette Y position.
 * @param value8 Image X position.
 * @param value9 Image Y position.
 * @param value10 Palette buffer width in pixels, or zero for the file's.
 * @param value11 Image buffer width in pixels, or zero for the file's.
 */
void func_001F2A80(s32 value, s32 value2, s16 value3, s32 value4, s32 value5, s16 value6, s32 value7, s16 value8, s16 value9, s32 value10, s32 value11)
{
    s32 state3;
    s32 state2;
    Battle1F2A80Object* target8 = (Battle1F2A80Object*)(value + 0x10);

    if (value5 != 0)
    {
        Battle1F2A80Object2* target2 = (Battle1F2A80Object2*)func_00100AC0(0x70, 0);
        func_00121FE0(0);
        Battle1F2A80Object3* target6 = (Battle1F2A80Object3*)((s32)target8 + target8->unk14);

        if (value11 <= 0)
        {
            state3 = (target6->unk20 >> 0x30) & 0x3F;
        }
        else
        {
            state3 = value11 / 0x40;
        }

        u64 value40 = target6->unk40;
        func_0012F868(target2, (s16)value5, (s16)state3, target8->unk18, value8, value9, (s16)(value40 & 0xFFF), (s16)((value40 >> 0x20) & 0xFFF));
        BattleClass15BED0* target5 = 0;
        target2->unk60 = (s32)target6->unk80;

        if (value4 == 0)
        {
            BattleClass15BED0* target3 = new (0) BattleClass15BED0((void*)value2);

            target5 = target3;
        }

        func_00121FE0(0);
        func_004DC4F0(D_1B65DC, 1, 1, target2, 0, target5);
    }

    Battle1F2A80Object5* target7 = (Battle1F2A80Object5*)((s32)target8 + target8->unk0c);

    if (value4 != 0)
    {
        Battle1F2A80Object6* target = (Battle1F2A80Object6*)func_00100AC0(0x70, 0);
        func_00121FE0(0);
        Battle1F2A80Object7* target9 = (Battle1F2A80Object7*)((s32)target8 + target7->unk08);

        if (value10 <= 0)
        {
            state2 = (target9->unk20 >> 0x30) & 0x3F;
        }
        else
        {
            state2 = value10 / 0x40;
        }

        func_0012F868(target, (s16)value4, (s16)state2, value3, value6, (s16)value7, target7->unk00, target7->unk02);
        target->unk60 = (s32)target9->unk80;
        BattleClass15BED0* target4 = new (0) BattleClass15BED0((void*)value2);

        func_00121FE0(0);
        func_004DC4F0(D_1B65DC, 1, 1, target, 0, target4);
    }
}

/**
 * @brief Free the uploaded data and this callback once the transfer is done.
 * @param value Unused.
 */
void BattleClass15BED0::on_packet_complete(u32 value)
{
    resident_queue_allocation_release((ResidentReleaseQueues*)g_resident_release_queues, allocation);
    resident_queue_allocation_release((ResidentReleaseQueues*)g_resident_release_queues, this);
}

struct Battle1F2D40Object13;
struct Battle1F2D40Object7;
struct Battle1F2D40Object14;
class Battle1F2D40Object9;

struct Battle1F2D40Object
{
    s16 unk00;
    u8 unk02[0x8];
};

struct Battle1F2D40Object2
{
    u8 unk00[0x18];
    Battle1F2D40Object13* unk18;
    u8 unk1c[0x4C];
    Battle1F2D40Object14* unk68;
};

struct Battle1F2D40Object13
{
    u8 unk00[0xD0];
    s32 unkd0;
};

struct Battle1F2D40Object3
{
    s16 unk00;
    u8 unk02[0x8];
};

struct Battle1F2D40Object5
{
    s16 unk00;
    u8 unk02[0x8];
};

struct Battle1F2D40Object6
{
    s16 unk00;
    u8 unk02[0x8];
};

struct Battle1F2D40Object11
{
    u8 unk00[0x24];
    LibWidget* unk24[2];
    Battle1F2D40Object7* unk2c[2];
    Battle1F2D40Object9* unk34;
};

struct Battle1F2D40Object7
{
    s32 unk00;
    u8 unk04[0x34];
    s8 unk38;
    u8 unk39[0x3];
    s8 unk3c;
    u8 unk3d[0x4B];
    s32 unk88;
    u8 unk8c[0x88];
};

struct Battle1F2D40Object14
{
    u8 unk00[0x100];
    s32 unk100;
};

struct Battle1F2D40Object8
{
    s16 unk00;
    u8 unk02[0x8];
};

class Battle1F2D40Object9
{
public:
    virtual void func_slot08(s32 value0);
};

struct Battle1F2D40Object12
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s8 unk0c;
    u8 unk0d[0x3];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    float unk1c;
    s32 unk20;
    u8 unk24[0xC];
};

extern Battle1F2D40Object D_3DC1D0[];
extern Battle1F2D40Object3 D_3DC1D2[];

extern Battle1F2D40Object5 D_3DC1D4[];
extern Battle1F2D40Object6 D_3DC1D6[];

void func_004C6190(void* object0, void* object1);

extern Battle1F2D40Object8 D_3DC1D8[];

s32 func_0024FFF0(void* object0);

struct Battle24FE90Object;

s32 func_0024FE90(Battle24FE90Object* self, void* object, s32 value, u16 value2);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Create a panel with its text; for the second argument zero also an object from func_0024FFF0.
 * @param self Object that keeps them.
 * @param value Row of the position table.
 * @param value2 Slot to fill, zero or one.
 */
void func_001F2D40(Battle1F2D40Object11* self, s32 value, s32 value2)
{
    Battle1F2D40Object7* target2;
    LibWidget* target;
    Battle1F2D40Object12 data;
    float scale2 = D_3DC1D0[value].unk00;
    float scale = D_3DC1D2[value].unk00;
    s32 state = value2 != 0;
    void* valued0 = (void*)((Battle1F2D40Object2*)D_1B6468)->unk18->unkd0;

    if (valued0 != 0)
    {
        target = new (0) LibPanel;

        if (target != 0)
        {
            lib_panel_init_rectangle((LibPanel*)target, 0, scale2, scale, D_3DC1D4[value].unk00, D_3DC1D6[value].unk00, 88.0f);
            func_004C6190(valued0, target);
            self->unk24[state] = target;
        }

        target2 = (Battle1F2D40Object7*)new (0) LibTextWidget;

        if (target2 != 0)
        {
            ((LibTextWidget*)target2)->init_resource_rectangle(-512.0f, 13.0f + scale, 0.0f, 0.0f, ((Battle1F2D40Object2*)D_1B6468)->unk68->unk100, D_3DC1D8[value].unk00, 0);
            target2->unk88 = 0x3FA66666;
            target2->unk3c = 1;
            func_004C6190(valued0, target2);
            self->unk2c[state] = target2;
        }
    }

    if (value2 == 0)
    {
        Battle1F2D40Object9* target3 = (Battle1F2D40Object9*)func_00100AC0(0x130, 0);

        if (target3 != 0)
        {
            target3 = (Battle1F2D40Object9*)func_0024FFF0(target3);
        }

        if (target3 != 0)
        {
            data.unk00 = 2;
            data.unk04 = 0;
            data.unk08 = 0x5C100600;
            data.unk10 = 0;
            data.unk1c = -1.0f;
            data.unk14 = 0;
            data.unk18 = 0;
            data.unk20 = 0;
            data.unk0c = 0;

            if (func_0024FE90((Battle24FE90Object*)target3, &data, 0xFFFC7B, 0) != 0)
            {
                ((LibRenderer*)g_renderer)->insert_node_after(((LibRenderer*)g_renderer)->sentinel.previous, target3, -1);
            }
            else
            {
                if (target3 != 0)
                {
                    target3->func_slot08(1);
                }

                target3 = 0;
            }
        }

        self->unk34 = target3;
    }
}
#pragma pop

struct Battle1F3050Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15E880[];
extern u8 D_15E8FC[];

struct Battle1FEE00Object3;

void* func_001FEE00(Battle1FEE00Object3* self, s16 value);

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F3050(Battle1F3050Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15E880;
        self->unkd0 = (s32)D_15E8FC;

        if (self != 0)
        {
            self->unk00 = (s32)D_15C470;
            self->unkd0 = (s32)D_15C4EC;
            func_001FEE00((Battle1FEE00Object3*)self, 0);
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle1F30E0Object2;
struct Battle1F30E0Object4;
struct Battle1F30E0Object5;
class Battle1F30E0Object6;

struct Battle1F30E0Object7
{
    u8 unk00[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    u8 unk20[0x4];
    s32 unk24;
    Battle1F30E0Object4* unk28;
    s32 unk2c;
    Battle1F30E0Object5* unk30;
    Battle1F30E0Object6* unk34;
    s32 unk38;
};

struct Battle1F30E0Object
{
    u8 unk00[0x68];
    Battle1F30E0Object2* unk68;
};

struct Battle1F30E0Object2Bits3
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle1F30E0Object2
{
    u8 unk00[0x3];
    union
    {
        u8 unk03;
        Battle1F30E0Object2Bits3 unk03_bits;
    };
};

struct Battle1F30E0Object4
{
    u8 unk00[0x3D];
    s8 unk3d;
};

struct Battle1F30E0Object5
{
    u8 unk00[0x3D];
    s8 unk3d;
};

class Battle1F30E0Object6
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

s32 func_0011C7C0(s32 value0);

s32 func_0011C7D0(s32 value0);

void func_001F2D40(Battle1F2D40Object11* self, s32 value, s32 value2);

void func_0011ED90(s32 value0, void* object1);

static inline s32 get_state()
{
    s32 state;

    if (func_0011C7C0(D_1B65E4) != 0)
    {
        state = 0;
    }
    else if (func_0011C7D0(D_1B65E4) > 300)
    {
        state = 1;
    }
    else
    {
        state = -1;
    }

    return state;
}

/**
 * @brief Show a panel while get_state reports a state, then remove it and show the other widgets again.
 * @param self Object.
 */
void func_001F30E0(Battle1F30E0Object7* self)
{
    switch (self->unk14)
    {
        case 0:

            s32 state2 = get_state();

            if (state2 >= 0)
            {
                self->unk38 = state2;
                Battle1F30E0Object2* target4 = ((Battle1F30E0Object*)D_1B6468)->unk68;
                target4->unk03 |= 8;
                g_field_runtime->unk5ff = 0;
                func_001F2D40((Battle1F2D40Object11*)self, state2, 0);
                Battle1F30E0Object4* target5 = self->unk28;

                if (target5 != 0)
                {
                    target5->unk3d = 0;
                }

                Battle1F30E0Object5* target6 = self->unk30;

                if (target6 != 0)
                {
                    target6->unk3d = 0;
                }

                self->unk14++;
            }

            break;
        case 1:

            s32 state = get_state();

            if (state < 0 || self->unk38 != state)
            {
                Battle1F30E0Object6* target = self->unk34;

                if (target != 0 && target != 0)
                {
                    func_004D65C0(target);
                    self->unk34->func_slot10();
                    self->unk34 = 0;
                }

                ((Battle1F30E0Object*)D_1B6468)->unk68->unk03 &= ~8;
                g_field_runtime->unk5ff = 1;
                self->unk14++;
                return;
            }

            break;
        case 2:
            void* value24 = (void*)self->unk24;

            if (value24 != 0)
            {
                func_0011ED90(D_1B65F4, value24);
                self->unk24 = 0;
            }

            void* value2c = (void*)self->unk2c;

            if (value2c != 0)
            {
                func_0011ED90(D_1B65F4, value2c);
                self->unk2c = 0;
            }

            Battle1F30E0Object4* target2 = self->unk28;

            if (target2 != 0)
            {
                target2->unk3d = 1;
            }

            Battle1F30E0Object5* target3 = self->unk30;

            if (target3 != 0)
            {
                target3->unk3d = 1;
            }

            self->unk14++;
            self->unk18 = 0;
            self->unk1c = 0;
            break;
        default:
            self->unk14 = 0;
            break;
    }
}

/**
 * @brief Run func_001F30E0.
 * @param object Object.
 */
void func_001F3300(void* object)
{
    func_001F30E0((Battle1F30E0Object7*)object);
}

class Battle1F3320Object;

struct Battle1F3320Object2
{
    s32 unk00;
    u8 unk04[0x20];
    s32 unk24[2];
    s32 unk2c[2];
    Battle1F3320Object* unk34;
};

class Battle1F3320Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

extern u8 D_15BEE0[];

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F3320(Battle1F3320Object2* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BEE0;

        for (s32 i = 0; i < 2; i++)
        {
            void* value24 = (void*)self->unk24[i];

            if (value24 != 0)
            {
                resident_enqueue_object((ResidentReleaseQueues*)g_resident_release_queues, value24);
            }

            void* value2c = (void*)self->unk2c[i];

            if (value2c != 0)
            {
                resident_enqueue_object((ResidentReleaseQueues*)g_resident_release_queues, value2c);
            }
        }

        Battle1F3320Object* target = self->unk34;

        if (target != 0)
        {
            lib_object_detach_owner(target);
            self->unk34->func_slot10();
            self->unk34 = 0;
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

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle1F3440Object
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    s8 unk0f;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    s32 unk38;
};

/**
 * @brief Construct the object.
 * @param self Storage.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F3440(Battle1F3440Object* self)
{
    self->unk00 = (s32)D_15BE40;
    self->unk00 = (s32)D_15BE50;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk00 = (s32)D_15BE60;
    self->unk0e = 0;
    self->unk0f = 0;
    self->unk10 = 0;
    self->unk00 = (s32)D_15BEE0;
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk1c = 0;
    self->unk20 = 0;
    self->unk24 = 0;
    self->unk2c = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk34 = 0;
    self->unk38 = 0;
    return self;
}

struct Battle36F790Object;

void* func_0036F790(Battle36F790Object* self);

struct Battle30BD90Object;

void* func_0030BD90(Battle30BD90Object* self);

struct Battle309340Object;

void* func_00309340(Battle309340Object* self);

struct Battle3080F0Object;

void* func_003080F0(Battle3080F0Object* self);

struct Battle3059A0Object;

void* func_003059A0(Battle3059A0Object* self);

struct Battle302D10Object;

void* func_00302D10(Battle302D10Object* self);

struct Battle2FF2C0Object;

void* func_002FF2C0(Battle2FF2C0Object* self);

struct Battle2FD100Object;

void* func_002FD100(Battle2FD100Object* self);

struct Battle2FB890Object;

void* func_002FB890(Battle2FB890Object* self);

struct Battle2F9540Object;

void* func_002F9540(Battle2F9540Object* self);

struct Battle2F6D40Object;

void* func_002F6D40(Battle2F6D40Object* self);

/**
 * @brief Allocate an enemy and run its constructor.
 * @param size Size of its class.
 * @param construct Constructor.
 * @return The enemy, or null.
 */
template <class T> static inline BattleEnemyActor* create_actor(u32 size, void* (*construct)(T*))
{
    void* actor = operator new(size, 0);

    if (actor != 0)
    {
        actor = construct((T*)actor);
    }

    return (BattleEnemyActor*)actor;
}

/**
 * @brief Create the enemy class of a kind.
 * @param self Unused.
 * @param kind Enemy kind.
 * @return The enemy, or null.
 */
BattleEnemyActor* func_001F34C0(void* self, u32 kind)
{
    switch (kind)
    {
        case 0x268:
        case 0x267:
        case 0x249:
        case 0x217:
        case 0x216:
        case 0x215:
        case 0x214:
            return create_actor(0x3000, func_0036F790);

        case 0x69:
        case 0x68:
        case 0x67:
        case 0x66:
        case 0x1:
            return new (0) BattleClass16A380;

        case 0x71:
        case 0x70:
        case 0x6F:
        case 0x6E:
        case 0x3:
            return new (0) BattleClass16A230;

        case 0x243:
        case 0x1A9:
        case 0x1A8:
        case 0x1A7:
        case 0x1A6:
        case 0x47:
            return new (0) BattleClass169D60;

        case 0x237:
        case 0x235:
        case 0x22F:
        case 0x22E:
        case 0x22D:
        case 0x20D:
        case 0x1FF:
        case 0x1FA:
            return new (0) BattleClass169C10;

        case 0x236:
        case 0x1FB:
            return new (0) BattleClass169AC0;

        case 0x14D:
        case 0x14C:
        case 0x14B:
        case 0x14A:
        case 0x32:
            return new (0) BattleClass16A8C0;

        case 0x115:
        case 0x114:
        case 0x113:
        case 0x112:
        case 0x25:
            return new (0) BattleClass16AA10;

        case 0x99:
        case 0x98:
        case 0x97:
        case 0x96:
        case 0xD:
            return new (0) BattleClass169970;

        case 0xCD:
        case 0xCC:
        case 0xCB:
        case 0xCA:
        case 0x15:
            return new (0) BattleClass1696D0;

        case 0x9D:
        case 0x9C:
        case 0x9B:
        case 0x9A:
        case 0xE:
            return new (0) BattleClass169820;

        case 0xF9:
        case 0xF8:
        case 0xF7:
        case 0xF6:
        case 0x1F:
            return new (0) BattleClass169430;

        case 0x229:
        case 0x228:
        case 0x227:
        case 0x20F:
        case 0x20E:
            return new (0) BattleClass169040;

        case 0x159:
        case 0x158:
        case 0x157:
        case 0x156:
        case 0x33:
            return new (0) BattleClass1692E0;

        case 0xD5:
        case 0xD4:
        case 0xD3:
        case 0xD2:
        case 0x17:
            return new (0) BattleClass169580;

        case 0x199:
        case 0x198:
        case 0x197:
        case 0x196:
        case 0x43:
            return new (0) BattleClass169190;

        case 0x241:
        case 0x213:
        case 0x212:
        case 0x211:
        case 0x119:
        case 0x118:
        case 0x117:
        case 0x116:
        case 0x26:
            return new (0) BattleClass16A4D0;

        case 0x23D:
            return new (0) BattleClass16AB60;

        case 0x89:
        case 0x88:
        case 0x87:
        case 0x86:
        case 0x9:
            return new (0) BattleClass168EF0;

        case 0x275:
        case 0x259:
        case 0x105:
        case 0x104:
        case 0x103:
        case 0x102:
        case 0x101:
        case 0x100:
        case 0xFF:
        case 0xFE:
        case 0x62:
        case 0x21:
            return new (0) BattleClass1689B0;

        case 0xF5:
        case 0xF4:
        case 0xF3:
        case 0xF2:
        case 0xF1:
        case 0xF0:
        case 0xEF:
        case 0xEE:
        case 0x61:
        case 0x1E:
            return new (0) BattleClass168B00;

        case 0x251:
        case 0x185:
        case 0x184:
        case 0x183:
        case 0x182:
        case 0xBD:
        case 0xBC:
        case 0xBB:
        case 0xBA:
        case 0x3E:
        case 0x11:
            return new (0) BattleClass168290;

        case 0x161:
        case 0x160:
        case 0x15F:
        case 0x15E:
        case 0x35:
            return new (0) BattleClass168470;

        case 0x12D:
        case 0x12C:
        case 0x12B:
        case 0x12A:
        case 0x2B:
            return new (0) BattleClass168710;

        case 0x263:
        case 0x25E:
        case 0x1B9:
        case 0x1B8:
        case 0x1B7:
        case 0x1B6:
        case 0x4B:
            return new (0) BattleClass167FF0;

        case 0x273:
        case 0x257:
        case 0x145:
        case 0x144:
        case 0x143:
        case 0x142:
        case 0x30:
            return new (0) BattleClass1685C0;

        case 0x109:
        case 0x108:
        case 0x107:
        case 0x106:
        case 0x22:
            return new (0) BattleClass168860;

        case 0xE5:
        case 0xE4:
        case 0xE3:
        case 0xE2:
        case 0x1B:
            return new (0) BattleClass168DA0;

        case 0x189:
        case 0x188:
        case 0x187:
        case 0x186:
        case 0x3F:
            return new (0) BattleClass168140;

        case 0x151:
        case 0x150:
        case 0x14F:
        case 0x14E:
        case 0x64:
            return new (0) BattleClass1668D0;

        case 0x191:
        case 0x190:
        case 0x18F:
        case 0x18E:
        case 0x41:
            return new (0) BattleClass166B70;

        case 0x95:
        case 0x94:
        case 0x93:
        case 0x92:
        case 0xC:
            return new (0) BattleClass167680;

        case 0xB9:
        case 0xB8:
        case 0xB7:
        case 0xB6:
        case 0x10:
            return new (0) BattleClass1673E0;

        case 0x238:
        case 0x200:
            return new (0) BattleClass166780;

        case 0x149:
        case 0x148:
        case 0x147:
        case 0x146:
        case 0x31:
            return new (0) BattleClass166E10;

        case 0x26E:
        case 0x252:
        case 0x171:
        case 0x170:
        case 0x16F:
        case 0x16E:
        case 0x39:
            return new (0) BattleClass166CC0;

        case 0x8D:
        case 0x8C:
        case 0x8B:
        case 0x8A:
        case 0xA:
            return new (0) BattleClass167D50;

        case 0x1CD:
        case 0x1CC:
        case 0x1CB:
        case 0x1CA:
        case 0x50:
            return new (0) BattleClass1677D0;

        case 0x242:
        case 0x135:
        case 0x134:
        case 0x133:
        case 0x132:
        case 0x2D:
            return new (0) BattleClass167B00;

        case 0x15D:
        case 0x15C:
        case 0x15B:
        case 0x15A:
        case 0x34:
            return new (0) BattleClass167920;

        case 0x1AD:
        case 0x1AC:
        case 0x1AB:
        case 0x1AA:
        case 0x48:
            return new (0) BattleClass166A20;

        case 0x271:
        case 0x255:
        case 0x232:
        case 0x111:
        case 0x110:
        case 0x10F:
        case 0x10E:
        case 0x24:
            return new (0) BattleClass167140;

        case 0x264:
        case 0x25F:
        case 0xDD:
        case 0xDC:
        case 0xDB:
        case 0xDA:
        case 0x19:
            return new (0) BattleClass167290;

        case 0xB5:
        case 0xB4:
        case 0xB3:
        case 0xB2:
        case 0xB1:
        case 0xB0:
        case 0xAF:
        case 0xAE:
        case 0xAD:
        case 0xAC:
        case 0xAB:
        case 0xAA:
        case 0xA9:
        case 0xA8:
        case 0xA7:
        case 0xA6:
        case 0xA5:
        case 0xA4:
        case 0xA3:
        case 0xA2:
        case 0xA1:
        case 0xA0:
        case 0x9F:
        case 0x9E:
        case 0x60:
        case 0x5F:
        case 0x5E:
        case 0x5D:
        case 0x5C:
        case 0xF:
            return new (0) BattleClass167530;

        case 0x139:
        case 0x138:
        case 0x137:
        case 0x136:
        case 0x2E:
            return new (0) BattleClass166F60;

        case 0x1ED:
        case 0x1EC:
        case 0x1EB:
        case 0x1EA:
        case 0x58:
            return new (0) BattleClass1664E0;

        case 0x261:
        case 0x25C:
        case 0x17D:
        case 0x17C:
        case 0x17B:
        case 0x17A:
        case 0x3C:
            return new (0) BattleClass166630;

        case 0x85:
        case 0x84:
        case 0x83:
        case 0x82:
        case 0x8:
            return new (0) BattleClass167EA0;

        case 0x11D:
        case 0x11C:
        case 0x11B:
        case 0x11A:
        case 0x27:
            return new (0) BattleClass16A770;

        case 0x165:
        case 0x164:
        case 0x163:
        case 0x162:
        case 0x36:
            return new (0) BattleClass16A620;

        case 0x274:
        case 0x258:
        case 0x169:
        case 0x168:
        case 0x167:
        case 0x166:
        case 0x37:
            return new (0) BattleClass16A0E0;

        case 0x1E5:
        case 0x1E4:
        case 0x1E3:
        case 0x1E2:
        case 0x56:
            return new (0) BattleClass169F20;

        case 0x195:
        case 0x194:
        case 0x193:
        case 0x192:
        case 0x42:
            return new (0) BattleClass165C70;

        case 0x239:
        case 0x201:
            return new (0) BattleClass165400;

        case 0x75:
        case 0x74:
        case 0x73:
        case 0x72:
        case 0x4:
            return new (0) BattleClass166390;

        case 0x79:
        case 0x78:
        case 0x77:
        case 0x76:
        case 0x5:
            return new (0) BattleClass166240;

        case 0x7D:
        case 0x7C:
        case 0x7B:
        case 0x7A:
        case 0x6:
            return new (0) BattleClass1660F0;

        case 0x23A:
        case 0x202:
            return new (0) BattleClass1652B0;

        case 0x1D9:
        case 0x1D8:
        case 0x1D7:
        case 0x1D6:
        case 0x53:
            return new (0) BattleClass1655E0;

        case 0x1A5:
        case 0x1A4:
        case 0x1A3:
        case 0x1A2:
        case 0x46:
            return new (0) BattleClass1659D0;

        case 0x1B5:
        case 0x1B4:
        case 0x1B3:
        case 0x1B2:
        case 0x4A:
            return new (0) BattleClass165730;

        case 0x1A1:
        case 0x1A0:
        case 0x19F:
        case 0x19E:
        case 0x45:
            return new (0) BattleClass165B20;

        case 0x125:
        case 0x124:
        case 0x123:
        case 0x122:
        case 0x29:
            return new (0) BattleClass165DC0;

        case 0x23C:
        case 0x209:
            return new (0) BattleClass165160;

        case 0xC5:
        case 0xC4:
        case 0xC3:
        case 0xC2:
        case 0x13:
            return new (0) BattleClass165FA0;

        case 0x1B1:
        case 0x1B0:
        case 0x1AF:
        case 0x1AE:
        case 0x49:
            return new (0) BattleClass165880;

        case 0x234:
        case 0x233:
        case 0x20B:
            return new (0) BattleClass164480;

        case 0x23E:
        case 0x22C:
        case 0x22B:
        case 0x22A:
        case 0x226:
        case 0x225:
        case 0x224:
        case 0x223:
        case 0x222:
        case 0x221:
        case 0x220:
        case 0x21F:
        case 0x210:
        case 0x20A:
        case 0x208:
        case 0x206:
            return new (0) BattleClass168C50;

        case 0x26F:
        case 0x253:
        case 0x230:
        case 0x175:
        case 0x174:
        case 0x173:
        case 0x172:
        case 0x3A:
            return new (0) BattleClass164870;

        case 0x272:
        case 0x256:
        case 0x141:
        case 0x140:
        case 0x13F:
        case 0x13E:
        case 0x13D:
        case 0x13C:
        case 0x13B:
        case 0x13A:
        case 0x63:
        case 0x2F:
            return new (0) BattleClass1649C0;

        case 0xE9:
        case 0xE8:
        case 0xE7:
        case 0xE6:
        case 0x1C:
            return new (0) BattleClass164C60;

        case 0xE1:
        case 0xE0:
        case 0xDF:
        case 0xDE:
        case 0x1A:
            return new (0) BattleClass164E60;

        case 0xFD:
        case 0xFC:
        case 0xFB:
        case 0xFA:
        case 0x20:
            return new (0) BattleClass164B10;

        case 0x277:
        case 0x25B:
        case 0x18D:
        case 0x18C:
        case 0x18B:
        case 0x18A:
        case 0x40:
            return new (0) BattleClass164720;

        case 0x155:
        case 0x154:
        case 0x153:
        case 0x152:
        case 0x65:
            return new (0) BattleClass1645D0;

        case 0x91:
        case 0x90:
        case 0x8F:
        case 0x8E:
        case 0xB:
            return new (0) BattleClass164FB0;

        case 0xC9:
        case 0xC8:
        case 0xC7:
        case 0xC6:
        case 0x14:
            return new (0) BattleClass16B7C0;

        case 0xD1:
        case 0xD0:
        case 0xCF:
        case 0xCE:
        case 0x16:
            return new (0) BattleClass16B5E0;

        case 0x262:
        case 0x25D:
        case 0xD9:
        case 0xD8:
        case 0xD7:
        case 0xD6:
        case 0x18:
            return new (0) BattleClass16B490;

        case 0x270:
        case 0x254:
        case 0x10D:
        case 0x10C:
        case 0x10B:
        case 0x10A:
        case 0x23:
            return new (0) BattleClass16B340;

        case 0x23B:
        case 0x203:
            return new (0) BattleClass16AE00;

        case 0x1C9:
        case 0x1C8:
        case 0x1C7:
        case 0x1C6:
        case 0x4F:
            return new (0) BattleClass16B1F0;

        case 0x16D:
        case 0x16C:
        case 0x16B:
        case 0x16A:
        case 0x38:
            return new (0) BattleClass164330;

        case 0x276:
        case 0x25A:
        case 0x179:
        case 0x178:
        case 0x177:
        case 0x176:
        case 0x3B:
            return new (0) BattleClass1641E0;

        case 0x1F1:
        case 0x1F0:
        case 0x1EF:
        case 0x1EE:
        case 0x59:
            return new (0) BattleClass16B0A0;

        case 0x204:
            return new (0) BattleClass16ACB0;

        case 0x21E:
        case 0x1FE:
        case 0x1FD:
        case 0x1FC:
        case 0x1F9:
        case 0x1F8:
        case 0x1F7:
        case 0x1F6:
        case 0x5B:
            return new (0) BattleClass16AF50;

        case 0x81:
        case 0x80:
        case 0x7F:
        case 0x7E:
        case 0x7:
            return new (0) BattleClass164090;

        case 0x121:
        case 0x120:
        case 0x11F:
        case 0x11E:
        case 0x28:
            return new (0) BattleClass163F40;

        case 0x129:
        case 0x128:
        case 0x127:
        case 0x126:
        case 0x2A:
            return new (0) BattleClass163DF0;

        case 0x278:
        case 0x1BD:
        case 0x1BC:
        case 0x1BB:
        case 0x1BA:
        case 0x4C:
            return new (0) BattleClass163CA0;

        case 0x1C1:
        case 0x1C0:
        case 0x1BF:
        case 0x1BE:
        case 0x4D:
            return new (0) BattleClass163B50;

        case 0x1C5:
        case 0x1C4:
        case 0x1C3:
        case 0x1C2:
        case 0x4E:
            return new (0) BattleClass163990;

        case 0x1D1:
        case 0x1D0:
        case 0x1CF:
        case 0x1CE:
        case 0x51:
            return new (0) BattleClass163840;

        case 0x1D5:
        case 0x1D4:
        case 0x1D3:
        case 0x1D2:
        case 0x52:
            return new (0) BattleClass1636F0;

        case 0x1E1:
        case 0x1E0:
        case 0x1DF:
        case 0x1DE:
        case 0x55:
            return new (0) BattleClass163240;

        case 0x231:
        case 0x1E9:
        case 0x1E8:
        case 0x1E7:
        case 0x1E6:
        case 0x57:
            return new (0) BattleClass163570;

        case 0x260:
        case 0x205:
            return new (0) BattleClass163420;

        case 0x1F5:
        case 0x1F4:
        case 0x1F3:
        case 0x1F2:
        case 0x5A:
            return new (0) BattleClass1630F0;

        case 0x23F:
            return new (0) BattleClass162FA0;

        case 0x240:
            return new (0) BattleClass162E50;

        case 0x26D:
        case 0x244:
            return create_actor(0x3000, func_0030BD90);

        case 0x245:
            return create_actor(0x2FE0, func_00309340);

        case 0x246:
            return create_actor(0x2FF0, func_003080F0);

        case 0x247:
            return create_actor(0x2FF0, func_003059A0);

        case 0x266:
        case 0x265:
        case 0x248:
            return create_actor(0x3030, func_00302D10);

        case 0x26A:
        case 0x269:
        case 0x24A:
            return create_actor(0x3020, func_002FF2C0);

        case 0x26C:
        case 0x26B:
        case 0x24B:
            return create_actor(0x2FE0, func_002FD100);

        case 0x24C:
            return create_actor(0x3020, func_002FB890);

        case 0x24D:
            return create_actor(0x2FF0, func_002F9540);

        case 0x24E:
            return create_actor(0x2FD0, func_002F6D40);

        default:
            return new (0) BattleEnemyActor;
    }
}

/**
 * @brief Set a record's value.
 * @param record Record.
 * @param value New value.
 * @return The record.
 */
RecordF5C* func_001F5CD0(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

/**
 * @brief Empty a record.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5CE0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

/**
 * @brief Set a record's value.
 * @param record Record.
 * @param value New value.
 * @return The record.
 */
RecordF5C* func_001F5D00(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

/**
 * @brief Empty a record.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5D10(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

/**
 * @brief Return a record as it is.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5D30(RecordF5C* record)
{
    return record;
}

/**
 * @brief Set a record's value.
 * @param record Record.
 * @param value New value.
 * @return The record.
 */
RecordF5C* func_001F5D40(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

/**
 * @brief Empty a record.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5D50(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

/**
 * @brief Set a record's value.
 * @param record Record.
 * @param value New value.
 * @return The record.
 */
RecordF5C* func_001F5D70(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

/**
 * @brief Empty a record.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5D80(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

/**
 * @brief Set a record's value.
 * @param record Record.
 * @param value New value.
 * @return The record.
 */
RecordF5C* func_001F5DA0(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

/**
 * @brief Empty a record.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5DB0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

/**
 * @brief Return a record as it is.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5DD0(RecordF5C* record)
{
    return record;
}

/**
 * @brief Set a record's value.
 * @param record Record.
 * @param value New value.
 * @return The record.
 */
RecordF5C* func_001F5DE0(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

/**
 * @brief Empty a record.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5DF0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

/**
 * @brief Clear the second field of four entries.
 * @param state Object with the entries.
 */
void func_001F5E10(StateF5E10* state)
{
    state->entries[0].unk04 = 0;
    state->entries[1].unk04 = 0;
    state->entries[2].unk04 = 0;
    state->entries[3].unk04 = 0;
}

/**
 * @brief Set a record's value.
 * @param record Record.
 * @param value New value.
 * @return The record.
 */
RecordF5C* func_001F5E30(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

/**
 * @brief Empty a record.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5E40(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

/**
 * @brief Reset the state after an actor's own fields.
 * @param state Actor.
 */
void func_001F5E60(StateF5E60* state)
{
    state->unk2F90 = 0;
    state->unk2F94 = 0;
    state->unk2FA4 = 0;
    state->unk2FB4 = 0;
    state->unk2FC4 = 0;
    state->unk2FC8 = 0;
    state->unk2FD4 = -1;
}

/**
 * @brief Set a record's value.
 * @param record Record.
 * @param value New value.
 * @return The record.
 */
RecordF5C* func_001F5E90(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

/**
 * @brief Set a record's value.
 * @param record Record.
 * @param value New value.
 * @return The record.
 */
RecordF5C* func_001F5EA0(RecordF5C* record, void* value)
{
    record->unk0C = value;
    return record;
}

/**
 * @brief Empty a record.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5EB0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

/**
 * @brief Empty a record.
 * @param record Record.
 * @return The record.
 */
RecordF5C* func_001F5ED0(RecordF5C* record)
{
    record->unk00 = -1;
    record->unk04 = -1;
    record->unk08 = -1;
    record->unk0C = 0;
    return record;
}

struct Battle2B54D0Object;

void* func_002B54D0(Battle2B54D0Object* self);

struct Battle2E9C20Object;

void* func_002E9C20(Battle2E9C20Object* self);

struct Battle2D8380Object;

void* func_002D8380(Battle2D8380Object* self);

struct Battle2DEEA0Object;

void* func_002DEEA0(Battle2DEEA0Object* self);

struct Battle2CF9D0Object;

void* func_002CF9D0(Battle2CF9D0Object* self);

struct Battle2E5560Object;

void* func_002E5560(Battle2E5560Object* self);

struct Battle2C5B80Object;

void* func_002C5B80(Battle2C5B80Object* self);

struct Battle2BAB50Object;

void* func_002BAB50(Battle2BAB50Object* self);

struct Battle2F2C80Object;

void* func_002F2C80(Battle2F2C80Object* self);

struct Battle2EE190Object;

void* func_002EE190(Battle2EE190Object* self);

void* func_001F5EF0(void* self, s32 kind)
{
    void* result = 0;

    switch (kind)
    {
        case 1:
        {
            void* memory = (void*)func_00100AC0(0x2F50, 0);

            if (memory != 0)
            {
                memory = func_002B54D0((Battle2B54D0Object*)memory);
            }

            result = memory;
            break;
        }
        case 2:
        {
            void* memory = (void*)func_00100AC0(0x2F10, 0);

            if (memory != 0)
            {
                memory = func_002E9C20((Battle2E9C20Object*)memory);
            }

            result = memory;
            break;
        }
        case 3:
        {
            void* memory = (void*)func_00100AC0(0x2F90, 0);

            if (memory != 0)
            {
                memory = func_002D8380((Battle2D8380Object*)memory);
            }

            result = memory;
            break;
        }
        case 4:
        {
            void* memory = (void*)func_00100AC0(0x2F10, 0);

            if (memory != 0)
            {
                memory = func_002DEEA0((Battle2DEEA0Object*)memory);
            }

            result = memory;
            break;
        }
        case 5:
        {
            void* memory = (void*)func_00100AC0(0x2F60, 0);

            if (memory != 0)
            {
                memory = func_002CF9D0((Battle2CF9D0Object*)memory);
            }

            result = memory;
            break;
        }
        case 6:
        {
            void* memory = (void*)func_00100AC0(0x2F40, 0);

            if (memory != 0)
            {
                memory = func_002E5560((Battle2E5560Object*)memory);
            }

            result = memory;
            break;
        }
        case 7:
        {
            void* memory = (void*)func_00100AC0(0x2FF0, 0);

            if (memory != 0)
            {
                memory = func_002C5B80((Battle2C5B80Object*)memory);
            }

            result = memory;
            break;
        }
        case 8:
        {
            void* memory = (void*)func_00100AC0(0x2F30, 0);

            if (memory != 0)
            {
                memory = func_002BAB50((Battle2BAB50Object*)memory);
            }

            result = memory;
            break;
        }
        case 9:
        {
            void* memory = (void*)func_00100AC0(0x2F70, 0);

            if (memory != 0)
            {
                memory = func_002F2C80((Battle2F2C80Object*)memory);
            }

            result = memory;
            break;
        }
        case 10:
        {
            void* memory = (void*)func_00100AC0(0x2F10, 0);

            if (memory != 0)
            {
                memory = func_002EE190((Battle2EE190Object*)memory);
            }

            result = memory;
            break;
        }
    }

    return result;
}

class BattleActor;

s32 func_002AD020(BattleActor* self, void* object);

/**
 * @brief Start a line's voice with func_002AD020.
 * @param index Line.
 */
void BattleClass15BF00::start_line(s32 index)
{
    voices[index] = func_002AD020(actors[index], (void*)files[index]);
}

s32 func_002AD100(BattleActor* self, void* object);

/**
 * @brief Start a line's voice with func_002AD100.
 * @param index Line.
 */
void BattleClass15BF20::start_line(s32 index)
{
    voices[index] = func_002AD100(actors[index], (void*)files[index]);
}

struct Battle1F6160Object
{
    u8 unk00[0x4];
    s32 unk04;
    s32 unk08;
};

/**
 * @brief Play the lines in order, each after its delay, skip those of actors for which func_00291010 holds, and
 * free the data after the last one.
 */
void BattleClass15BF40::update()
{
    bool state2 = 0;

    if (D_1B6468->unk68->unk01 >= 9)
    {
        state2 = 1;
        goto block_34;
    }

    if (unk18 > 0)
    {
        for (s32 j = 0; j < line_count; j++)
        {
            if (func_00291010(actors[j]) && states[j] == 0)
            {
                states[j] = 2;
                turn++;
            }

            switch (states[j])
            {
                case 0:
                    if (turn >= j)
                    {
                        if (!(D_1B6468->unk68->unk02 & 0x2B))
                        {
                            delays[j] -= D_1B6468->unk54;
                        }

                        if (delays[j] <= 0.0f)
                        {
                            start_line(j);

                            if (voices[j] == -1)
                            {
                                states[j] = 2;
                                turn++;
                            }
                            else
                            {
                                data[j] = 0;
                                states[j]++;
                            }
                        }
                    }

                    break;
                case 1:
                    if (has_length[j] == 0)
                    {
                        Battle1F6160Object* target = (Battle1F6160Object*)resident_sound_get_voice_data((ResidentSound*)g_sound, voices[j]);

                        if (target != 0)
                        {
                            const u16* frames = (const u16*)((u8*)target + target->unk08);
                            float scale = frames[target->unk04 - 1];

                            if (j + 1 < 4)
                            {
                                delays[j + 1] += scale * delay_scale;
                            }

                            has_length[j] = 1;
                            turn++;
                        }
                    }

                    if (resident_sound_is_active((ResidentSound*)g_sound, voices[j]) == 0)
                    {
                        states[j]++;
                    }

                    break;
                case 2:
                    operator delete((void*)data[j]);
                    data[j] = 0;
                    finished_count++;
                    states[j]++;
                    break;
            }
        }

    block_34:

        if (finished_count >= line_count)
        {
            state2 = 1;
        }

        if (state2)
        {
            s32 state = 0;

            for (s32 i = 0; i < 4; i++)
            {
                void* value38 = (void*)data[i];

                if (value38 != 0)
                {
                    operator delete(value38);
                    data[i] = 0;
                }

                if (data[i] == 0)
                {
                    state++;
                }
            }

            if (state >= 4)
            {
                lib_object_detach_owner(this);
                destroy();
            }
        }
    }
}

struct Battle1F6470Object
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x10];
    s32 unk28[4];
    s32 unk38[4];
    s32 unk48[12];
    float unk78[1];
};

/**
 * @brief Queue a file when fewer than four are queued.
 * @param self Object with the queue.
 * @param value Owner to store with it.
 * @param value2 File.
 * @param value3 The file's data.
 * @param amount Amount to store with it.
 */
void func_001F6470(Battle1F6470Object* self, s32 value, s32 value2, s32 value3, float amount)
{
    s32 value14 = self->unk14;

    if (value14 < 4)
    {
        self->unk28[value14] = value2;
        self->unk38[self->unk14] = value3;
        self->unk48[self->unk14] = value;
        self->unk78[self->unk14] = amount;
        self->unk14++;
    }
}

inline BattleClass15BF40::~BattleClass15BF40()
{
    D_1B6468->unk18->unk1e0--;
}

/** @brief Start with no lines. */
BattleClass15BF40::BattleClass15BF40() : line_count(0), unk18(0), finished_count(0), turn(0)
{
    for (s32 i = 0; i < 4; i++)
    {
        files[i] = 0;
        data[i] = 0;
        actors[i] = 0;
        states[i] = 0;
        voices[i] = -1;
        delays[i] = 0.0f;
    }

    for (s32 i = 0; i < 4; i++)
    {
        has_length[i] = 0;
    }

    D_1B6468->unk18->unk1e0++;
}

struct Battle1F6660Object6;
struct Battle1F6660Object4;
struct Battle1F6660Object2;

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

struct Battle1F6660Object
{
    u8 unk00[0x18];
    Battle1F6660Object6* unk18;
    u8 unk1c[0x4C];
    Battle1F6660Object4* unk68;
};

struct Battle1F6660Object6
{
    u8 unk00[0x60];
    s32 unk60;
};

struct Battle1F6660Object4
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x2A];
    Battle1F6660Object2* unk84;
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
 * @brief Load the object's texture, upload it and mark it as ready a few frames later. A failed allocation is tried
 * again up to seven times.
 * @param object Object.
 */
void func_001F6660(void* object)
{
    s32 result;
    Battle1F6660Object3* target3;
    Battle1F6660Object5* self = (Battle1F6660Object5*)object;
    u8 valuee1 = self->unke1;
    void* value60 = (void*)((Battle1F6660Object*)D_1B6468)->unk18->unk60;

    switch (valuee1)
    {
        case 0:
            if (self->unke2 <= 7)
            {
                result = 0;
                const Battle1F6660Object2* target = ((Battle1F6660Object*)D_1B6468)->unk68->unk84;
                s32 count = target->count;

                if (target == 0)
                {
                    target3 = 0;
                }
                else if (0x42 >= count)
                {
                    target3 = 0;
                }
                else
                {
                    s32 offset = target->entries[0x42].offset;

                    if (offset == 0)
                    {
                        target3 = 0;
                    }
                    else
                    {
                        target3 = (Battle1F6660Object3*)((u8*)target + offset);
                    }
                }

                s32 state = target3->unk08 + 0x80;

                if (D_1B6684 != 0)
                {
                    result = func_001135B0(D_1B6684, state);
                }

                if (result == 0)
                {
                    result = func_001DF530((Battle1DF530Object*)((Battle1F6660Object*)D_1B6468)->unk18, state, 0x80);
                }

                if (result != 0)
                {
                    self->unke8 = (void*)result;
                    self->unke4 = (void*)((result + 0x7F) & ~0x7F);
                    self->unkec = func_00257BE0(value60, (s32)target3, (s32)self->unke4, 0, 1);
                    self->unke1++;
                    return;
                }

                self->unke2++;
                return;
            }

            self->unke1 = 0xFF;
            break;
        case 1:
            if (func_00257B30((s32)value60, self->unkec) == 0)
            {
                func_00257AD0((s32)value60, self->unkec);
                BattleData_68* target2 = D_1B6468->unk68;
                func_001F2A80((s32)self->unke4, (s32)self->unke8, 0x2C, (u16)target2->unk56, (u16)target2->unk58, 0x100, 0, 0, 0, 0x200, 0);
                self->unke8 = 0;
                self->unke1++;
                return;
            }
        default:
            break;
        case 6:
        case 5:
        case 4:
        case 3:
        case 2:
            self->unke1 = valuee1 + 1;
            break;
        case 7:
            self->unk121 = 1;
            self->unke1++;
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

extern s32 D_3DC1C0[];

void func_001F6880(Battle1F6880Object* self, s32 value)
{
    self->unke0 = 3;
    self->unk122 = 1;
    self->unkb8 = 0;
    self->unk100 = value;
    self->unk108 = 0;

    if (value == 3)
    {
        self->unk10c = -6.0f;
        self->unk110 = 1.75f;
        self->unk114 = 0x3FD33333;
    }
    else
    {
        self->unk10c = 64.0f;
        self->unk114 = *(s32*)&self->unk110 = 0x3FB33333;
    }

    self->unk118 = -500.0f;
    self->unk11c = D_3DC1C0[value];

    if (value == 3)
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

void func_001F6910(Battle1F6910Object* self, s32 value)
{
    self->unke0 = 0;
    self->unkb8 = 0;
    self->unk100 = value;
    self->unk108 = 0;
    self->unk10c = -18.0f;
    self->unk110 = 0x3FD9999A;
    self->unk114 = 0x3FD9999A;
    self->unk118 = 0;

    if (value == 0)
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

struct Battle1F6980World
{
    u8 unk00[0x68];
    Battle1F6980Texture* unk68;
};

struct Battle1F6980Owner
{
    u8 unk00[0x98];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x34];
    s64 unkf0;
    s64 unkf8;
    u8 unk100[0x4];
    s32 unk104;
    float unk108;
    float unk10c;
    float unk110;
    float unk114;
    float unk118;
    u32 unk11c;
    u8 unk120[0x2];
    u8 unk122;
};

void func_001F6980(Battle1F6980Owner* self, s32 buffer, float offset)
{
    u16 page = ((Battle1F6980World*)D_1B6468)->unk68->unk56;
    u16 block = ((Battle1F6980World*)D_1B6468)->unk68->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37 | (u64)7 << 56);
    offset += self->unk118;
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xC);
    float level = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float x = (float)self->unk98 + (320.0f + (self->unk108 + offset)) * scale_x;
    float y = (float)self->unk9c + 0.5f * (224.0f + self->unk10c) * scale_y;
    packet[0] = self->unkf0;
    packet[1] = self->unkf8;
    packet[2] = 0x256;
    u32* color = (u32*)(packet + 3);
    set_color(color, make_color(level, 0x808080));

    {
        BattleImageRegion* image;

        if (self->unk122 != 0)
        {
            image = &((Battle1F6980World*)D_1B6468)->unk68->unk94->unk04[self->unk104];
        }
        else
        {
            image = &((Battle1F6980World*)D_1B6468)->unk68->unk8c->unk04[self->unk104];
        }

        float width = self->unk110 * ((float)(u32)image->width * scale_x);
        float height = self->unk114 * (0.5f * (float)(u32)image->height * scale_y);
        float left = x - 0.5f * width;
        float top = y - 0.5f * height;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_position(left + width, top + height, 0xFFF442);
        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)(packet + 8));
    }

    u16 page2 = ((Battle1F6980World*)D_1B6468)->unk68->unk56;
    u16 block2 = ((Battle1F6980World*)D_1B6468)->unk68->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block2 << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page2 | 0x626C20000ULL | (u64)block2 << 37);
    packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xC);
    x -= 6.0f;
    y -= 6.0f;
    packet[0] = self->unkf0;
    packet[1] = self->unkf8;
    packet[2] = 0x256;
    u32* color2 = (u32*)(packet + 3);
    set_color(color2, scale_alpha(self->unk11c, level));

    {
        BattleImageRegion* image;

        if (self->unk122 != 0)
        {
            image = &((Battle1F6980World*)D_1B6468)->unk68->unk94->unk04[self->unk104];
        }
        else
        {
            image = &((Battle1F6980World*)D_1B6468)->unk68->unk8c->unk04[self->unk104];
        }

        float width = self->unk110 * ((float)(u32)image->width * scale_x);
        float height = self->unk114 * (0.5f * (float)(u32)image->height * scale_y);
        float left = x - 0.5f * width;
        float top = y - 0.5f * height;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_position(left + width, top + height, 0xFFF442);
        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)(packet + 8));
    }
}

struct Battle1F7220Object;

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

void func_001F6980(Battle1F6980Owner* self, s32 buffer, float offset);

extern u8 D_1B6068[4];

extern u8 D_3DC1A0[];
extern u8 D_3DC1A4[];

/**
 * @brief Fill the current packet.
 * @param self Object.
 */
void func_001F7220(Battle1F7220Object4* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1F7220Object* target = self->unk90[self->unkbf];
    target->unk08 = target->unk00 + 0x40;
    target->unk0c = target->unk08;
    target->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)target, *(s64*)0x4ED330);

    if (self->unk122 == 0)
    {
        s32 value100 = self->unk100;

        switch (value100)
        {
            case 0:
            case 1:
                func_001F6980((Battle1F6980Owner*)self, (s32)target, 0.0f);
                break;
        }
    }
    else if (self->unk121 != 0)
    {
        s32 value1002 = self->unk100;

        if (value1002 == 3)
        {
            func_001F6980((Battle1F6980Owner*)self, (s32)target, 0.0f);
        }
        else
        {
            self->unk104 = D_1B6068[value1002];
            func_001F6980((Battle1F6980Owner*)self, (s32)target, ((Battle1F7220Object2*)D_3DC1A0)[self->unk100].unk00);
            self->unk104 = 1;
            func_001F6980((Battle1F6980Owner*)self, (s32)target, ((Battle1F7220Object3*)D_3DC1A4)[self->unk100].unk00);
        }
    }

    self->unkbc[self->unkbf] = 1;
}

class Battle1F7380Object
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
    u8 unke1;
    u8 unke2[0x6];
    void* unke8;
    u8 unkec[0x14];
    s32 unk100;
    u8 unk104[0x14];
    float unk118;
    u8 unk11c[0x4];
    u8 unk120;
    u8 unk121;
};

struct Battle220840Object;

s32 func_00220840(Battle220840Object* self, s32 value);

float func_001FED80(void* object0, float value1, float value2, float value3);

void func_001F6660(void* object0);

void func_001F7220(Battle1F7220Object4* self);

void func_001F7380(Battle1F7380Object* self)
{
    BattleData_68* target = D_1B6468->unk68;
    u8 value1 = target->unk01;
    float value58 = D_1B6468->unk58;

    if (value1 >= 9)
    {
        self->unk120 = 1;
        goto block_34;
    }

    if (!(target->unk02 & 9))
    {
        u8 valuee0 = self->unke0;

        switch (valuee0)
        {
            case 0:
                self->unkb8 = 0.0f;

                if (self->unk100 == 0)
                {
                    func_00220840((Battle220840Object*)D_1B6468, 4);
                }
                else
                {
                    func_00220840((Battle220840Object*)D_1B6468, 2);
                }

                self->unke0++;
            case 1:
                float scale = self->unkb8 + 0.2f * value58;
                self->unkb8 = scale;

                if (!(scale < 1.0f))
                {
                    self->unkb8 = 1.0f;
                    self->unke0++;
                }

                break;
            case 3:
                if (self->unk121 == 0)
                {
                    if (self->unke1 == 0xFF)
                    {
                        goto block_16;
                    }
                }
                else
                {
                block_16:

                    if (self->unk100 == 3)
                    {
                        func_00220840((Battle220840Object*)D_1B6468, 3);
                    }

                    self->unke0++;
                }

                break;
            case 4:
                float scale2 = self->unkb8 + 0.1f * value58;
                self->unkb8 = scale2;

                if (!(scale2 < 1.0f))
                {
                    self->unkb8 = 1.0f;
                }

                float result = func_001FED80(self, 6.0f, self->unk118, 0.0f);
                self->unk118 = result;

                if (!(result < 0.0f) && !(self->unkb8 < 1.0f))
                {
                    self->unke0++;
                }

                break;
            case 5:
                if (value1 >= 8)
                {
                    self->unke0 = valuee0 + 1;
                }

                break;
            case 6:
                float scale3 = self->unkb8 - 0.06f * value58;
                self->unkb8 = scale3;

                if (scale3 <= 0.0f)
                {
                    self->unkb8 = 0.0f;
                }

                float result2 = func_001FED80(self, 7.0f, self->unk118, 500.0f);
                self->unk118 = result2;

                if (!(result2 < 500.0f) && self->unkb8 <= 0.0f)
                {
                    self->unke0++;
                }

                break;
            default:
                self->unkb8 = 0.0f;
                self->unk120 = 1;
                break;
        }

    block_34:

        if (self->unk120 != 0)
        {
            operator delete(self->unke8);
            self->unke8 = 0;
            self->unkbe = 0;
            lib_object_detach_owner(self);
            self->func_slot10();
            return;
        }

        if (self->unke0 >= 3)
        {
            func_001F6660(self);
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        func_001F7220((Battle1F7220Object4*)self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

struct Battle1F76C0Object3
{
    u8 unk00[0x90];
    LibPacketBuffer* unk90[2];
    u8 unk98[0x26];
    s8 unkbe;
    u8 unkbf[0x31];
    u8 unkf0[1];
};

extern u8 D_15BC90[];

/**
 * @brief Create the packets and set up their GIF tag.
 * @param self Object.
 * @return One, or zero when a packet can't be created.
 */
s32 func_001F76C0(Battle1F76C0Object3* self)
{
    if (!create_packets(self->unk90, 0x6C))
    {
        return 0;
    }

    self->unkbe = 1;
    func_001F2740((GsGifTag*)self->unkf0);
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

/** @brief Start in the first state with nothing shown. */
BattleClass15BF60::BattleClass15BF60() : BattleClass15C470(1)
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

struct Battle1F7840Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1F7840Owner
{
    u8 unk00[0x90];
    Battle1F7840Buffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x28];
    s64 unke8;
    s64 unkf0;
    s32 unkf8;
    float unkfc;
    float unk100;
    float unk104;
};

void func_001F7840(Battle1F7840Owner* self)
{

    self->unkbc[self->unkbf] = 0;
    Battle1F7840Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    u16 page = D_1B6468->unk68->unk56;
    u16 block = D_1B6468->unk68->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37 | (u64)7 << 56);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xC);
    float level = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float x = (float)self->unk98 + (320.0f + self->unkfc) * scale_x;
    float y = (float)self->unk9c + 0.5f * (224.0f + self->unk100) * scale_y;
    packet[0] = self->unke8;
    packet[1] = self->unkf0;
    packet[2] = 0x256;
    u32* color = (u32*)(packet + 3);

    set_color(color, make_color(level, 0x808080));

    if (self->unkf8 == 0x3B && !(D_1B6468->unk68->unk02 & 9))
    {
        x += battle_random_below(8.0f);
        y += battle_random_below(4.0f);
    }

    {
        BattleImageRegion* image = get_image(self->unkf8);
        float width = 1.1f * (self->unk104 * ((float)(u32)image->width * scale_x));
        float height = self->unk104 * (0.5f * (float)(u32)image->height * scale_y);
        float left = x - 0.5f * width;
        float top = y - 0.5f * height;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_position(left + width, top + height, 0xFFF442);
        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)(packet + 8));
    }

    u16 page2 = D_1B6468->unk68->unk56;
    u16 block2 = D_1B6468->unk68->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block2 << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page2 | 0x626C20000ULL | (u64)block2 << 37);
    packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xC);
    x -= 6.0f;
    y -= 6.0f;
    packet[0] = self->unke8;
    packet[1] = self->unkf0;
    packet[2] = 0x256;
    packet += 3;

    if (self->unkf8 == 0x3B)
    {
        u32* color2 = (u32*)packet;
        packet++;
        set_color(color2, make_color(level, 0xE2290));
    }
    else
    {
        u32* color2 = (u32*)packet;
        packet++;
        set_color(color2, make_color(level, 0x104480));
    }

    {
        BattleImageRegion* image = get_image(self->unkf8);
        float width = 1.1f * (self->unk104 * ((float)(u32)image->width * scale_x));
        float height = self->unk104 * (0.5f * (float)(u32)image->height * scale_y);
        float left = x - 0.5f * width;
        float top = y - 0.5f * height;
        set_uv((float*)packet, image->uv_start);
        packet[1] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(packet + 2);
        set_uv(uv2, image->uv_end);
        packet[3] = pack_position(left + width, top + height, 0xFFF442);
        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)(packet + 4));
    }

    self->unkbc[self->unkbf] = 1;
}

class Battle1F81B0Object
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
    u8 unke1[0x17];
    s32 unkf8;
    u8 unkfc[0x8];
    float unk104;
    float unk108;
    u8 unk10c;
};

void func_001F7840(Battle1F7840Owner* self);

void func_001F81B0(Battle1F81B0Object* self)
{
    BattleData_68* target = D_1B6468->unk68;
    float value58 = D_1B6468->unk58;
    u8 value1 = target->unk01;

    if (value1 >= 5)
    {
        self->unk10c = 1;
        goto block_25;
    }

    if (!(target->unk02 & 9))
    {
        u8 valuee0 = self->unke0;

        switch (valuee0)
        {
            case 0:
                self->unkb8 = 0.0f;
                self->unk104 = 0.0f;
                self->unk108 = 0.0f;
                self->unke0++;
                self->unkf8 = 0x3A;
            case 1:
                float scale = self->unk108 + value58;
                self->unk108 = scale;

                if (!(scale < 30.0f))
                {
                    func_00220840((Battle220840Object*)D_1B6468, 0);
                    self->unk108 = 0.0f;
                    self->unke0++;
                }

                break;
            case 2:
                float scale2 = self->unkb8 + 0.2f * value58;
                self->unkb8 = scale2;

                if (!(scale2 < 1.0f))
                {
                    self->unkb8 = 1.0f;
                }

                float scale3 = self->unk104 + 0.25f * value58;
                self->unk104 = scale3;

                if (!(scale3 <= 2.2f))
                {
                    self->unke0++;
                }

                break;
            case 3:
                float scale4 = self->unk104 - 0.18f * value58;
                self->unk104 = scale4;

                if (scale4 <= 1.9f)
                {
                    self->unk104 = 1.9f;
                    self->unke0++;
                }

                break;
            case 4:
                if (value1 >= 3)
                {
                    self->unke0 = valuee0 + 1;
                }

                break;
            case 5:
                self->unkb8 = 0.5f;
                self->unk104 = 7.6f;
                self->unk108 = 0.0f;
                self->unke0++;
                self->unkf8 = 0x3B;
                func_00220840((Battle220840Object*)D_1B6468, 1);
                break;
            case 6:
                float scale5 = self->unkb8 + 0.2f * value58;
                self->unkb8 = scale5;

                if (!(scale5 < 1.0f))
                {
                    self->unkb8 = 1.0f;
                }

                float scale6 = self->unk104 - 0.6f * value58;
                self->unk104 = scale6;

                if (scale6 <= 2.8f)
                {
                    self->unk104 = 2.8f;
                    self->unke0++;
                }

                break;
            default:
                float scale7 = self->unk108 + value58;
                self->unk108 = scale7;

                if (!(scale7 < 55.0f))
                {
                    self->unk108 = 0.0f;
                    self->unkb8 = 0.0f;
                    self->unk10c = 1;
                    self->unke0++;
                }

                break;
        }

    block_25:

        if (self->unk10c != 0)
        {
            self->unkbe = 0;
            lib_object_detach_owner(self);
            self->func_slot10();
            return;
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        func_001F7840((Battle1F7840Owner*)self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

/**
 * @brief Start the packet's transfer on VIF1.
 * @param channel DMA channel number.
 */
void BattleClass15C080::submit_dma(u32 channel)
{
    dma_pending = 1;
    *(volatile u32*)0x10009020 = packet_size;
    *(volatile u32*)0x10009010 = packet_address;
    *(volatile u32*)0x1000E010 = 2;
    *(volatile u32*)0x10009000 = 0x101;
}

/**
 * @brief Finish the transfer.
 * @param channel DMA channel number.
 */
void BattleClass15C080::complete_dma(u32 channel)
{
    func_4D00B0(this);
}

/** @brief Queue the packet on the VIF1 DMA queue. */
void BattleClass15C080::render()
{
    resident_dma_queue_push((ResidentDmaQueue*)g_vif1_dma_queue, this);
}

struct Battle1F8560Area
{
    u8 unk00[0xC];
    s16 width;
    s16 height;
};

struct Battle1F8560Display
{
    u8 unk00[0x3C60];
    Battle1F8560Area area;
};

u64 func_004DBCA0(void* object0, s32 value1);

s32 func_0011F640(ResidentPacket* packet);

u32 func_0011F760(ResidentPacket* packet);

/**
 * @brief Build the packet that clears a buffer in columns 64 pixels wide. It's built again only when the frame
 * register changes.
 * @param matrix Unused.
 * @param context Unused.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
void BattleClass15C080::build_packet(const void* matrix, void* context)
{
    s64 frame = func_004DBCA0(display, 0) | (s64)0xFFFFFF << 32;

    if (this->frame != frame)
    {
        this->frame = frame;
        resident_packet_rewind((ResidentPacket*)packet);
        u64* cursor = (u64*)resident_packet_reserve((ResidentPacket*)packet, 0);
        *cursor++ = 0;
        u32* vif = (u32*)cursor;
        *vif = 0x06008000;
        *cursor++ = 0;
        u32* direct = vif + 1;
        owner = (LibUpdateList*)g_renderer;
        Battle1F8560Area* area = &display->area;
        *cursor++ = GIF_TAG_NREG(1) | 6;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = frame;
        *cursor++ = GS_REGISTER_FRAME_1;
        *cursor++ = 0x32000000 | (s64)1 << 32;
        *cursor++ = GS_REGISTER_ZBUF_1;
        *cursor++ = 0x30000;
        *cursor++ = GS_REGISTER_TEST_1;
        *cursor++ = 6;
        *cursor++ = GS_REGISTER_PRIM;
        *cursor++ = 0;
        *cursor++ = GS_REGISTER_FBA_1;
        *cursor++ = 0x8000ULL << 16;
        *cursor++ = GS_REGISTER_RGBAQ;
        s32 columns = area->width / 64;
        s32 left = (0x800 - area->width / 2) * 16;
        s32 top = (0x800 - area->height / 2) * 16;
        *cursor++ = (s64)columns | GIF_TAG_NREG(2) | GIF_TAG_FLG_REGLIST;
        *cursor = 0;
        GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
        tag->fields.register0 = GIF_REGISTER_XYZ2;
        tag->fields.register1 = GIF_REGISTER_XYZ2;
        cursor++;

        for (s32 i = 0; i < columns; i++)
        {
            *cursor++ = (s64)top << 16 | (s64)(left + i * 1024) | (s64)0xFFFFFF << 32;
            *cursor++ = (s64)(top + area->height * 16) << 16 | (s64)(left + (i + 1) * 1024) | (s64)0xFFFFFF << 32;
        }

        *cursor++ = GIF_TAG_NREG(1) | 0x8003;
        *cursor = 0;
        reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_AD;
        cursor++;
        *cursor++ = func_004DBCA0(display, 0);
        *cursor++ = GS_REGISTER_FRAME_1;
        *cursor++ = func_004DBCA0(display, 1);
        *cursor++ = GS_REGISTER_ZBUF_1;
        *cursor++ = func_004DBCA0(display, 4);
        *cursor++ = GS_REGISTER_TEST_1;
        resident_packet_align_cursor((ResidentPacket*)packet, (u8*)cursor);
        packet_size = func_0011F640((ResidentPacket*)packet);
        *direct = (packet_size - 2) | 0x51000000;
        packet_address = func_0011F760((ResidentPacket*)packet);
    }

    packet_built = 1;
}
#pragma pop

#pragma push
#pragma inline_depth(7)
/** @brief Delete the packet buffer, then destroy the object. */
BattleClass15C080::~BattleClass15C080()
{
    delete packet;
}
#pragma pop

/** @brief Free the packet storage unless it is borrowed. */
LibPacketBuffer::~LibPacketBuffer()
{
    if (!unk14)
    {
        delete unk04;
    }
}

/** @brief Create an empty packet. */
BattleClass15C080::BattleClass15C080()
{
    build_pass = 0;
    type_id = 0x4028;
    draw_flags = 0x400;
    packet = new (0) LibPacketBuffer(0x40);
    FlushCache(0);
    frame = 0;
}

struct Battle1F8E00Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
};

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001F8E00(Battle1F8E00Object* self, s16 value)
{
    s32 state;

    if (self != 0)
    {
        self->unk00 = (s32)D_178A90;
        s32 value8c = self->unk8c;
        s32 state2 = g_active_layer_mask;
        state = ~value8c;
        self->unk8c = value8c & state;
        g_active_layer_mask &= state;

        if (state2 != g_active_layer_mask)
        {
            g_layer_mask_changed = 1;
        }

        if (self != 0)
        {
            self->unk00 = (s32)D_15BCE0;

            if (self != 0)
            {
                self->unk00 = (s32)D_15BCB0;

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
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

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

extern s16 D_3DC190[];
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
void func_001F8F80(Battle1F8F80Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1F8F80Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    u16 page = D_1B6468->unk68->unk56;
    u16 block = D_1B6468->unk68->unk58;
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

struct Battle1F9740Object6;
struct Battle1F9740Object;
struct Battle1F9740Object7;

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

struct Battle1F9740Object2
{
    u8 unk00[0x68];
    Battle1F9740Object7* unk68;
};

struct Battle1F9740Object7
{
    u8 unk00[0x104];
    s32 unk104;
    s32 unk108;
    u8 unk10c[0x4];
    s32 unk110;
};

struct Battle1F9740Object4
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

struct BattleObjectB84;

u8 func_00290F90(const BattleObjectB84* object);

void func_004C6DF0(void* object0, s32 value1, u32 value2, u8 value3);

s32 func_004C6A40(void* object0);

s32 func_004C69B0(void* object0);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
void func_001F9740(Battle1F9740Object5* self)
{
    float scale2;
    float scale;
    s32 state2;
    s32 state3;
    Battle1F9740Object6* target2;
    s32 value108;
    s32 state;
    LibCharacterRecord* target4;
    u8 valuee4;
    target2 = self->unk26c;

    if (target2 != 0)
    {
        target2->unk3d = 1;
        state2 = 0x808080;
        Battle1F9740Object* target = self->unk268;
        state3 = 0x20202;

        if (target != 0)
        {
            target4 = target->unkb84;
        }
        else
        {
            target4 = 0;
        }

        s32 value10e = self->unk10e;
        scale = 1.8f;
        valuee4 = self->unke4[value10e];

        switch (valuee4)
        {
            case 0:
                state = target4->character_id;
                value108 = ((Battle1F9740Object2*)D_1B6468)->unk68->unk108;

                if (func_0028FDF0((BattleActor*)target, 0) == 0)
                {
                    state += 0x2BB;
                }

                break;
            case 1:
                value108 = ((Battle1F9740Object2*)D_1B6468)->unk68->unk104;

                if (func_00290F90((const BattleObjectB84*)target) || !(self->unk268->unk6b8 < 672183.9f))
                {
                    state = 9;
                }
                else
                {
                    g_field_runtime->message_arguments[0] = character_hp(target4);
                    s32 result2 = character_max_hp(target4);
                    state = 7;
                    g_field_runtime->message_arguments[1] = result2;
                }

                break;
            case 2:
                value108 = ((Battle1F9740Object2*)D_1B6468)->unk68->unk104;

                if (func_00290F90((const BattleObjectB84*)target) || !(self->unk268->unk6b8 < 673965.8f))
                {
                    state = 10;
                }
                else
                {
                    g_field_runtime->message_arguments[0] = character_mp(target4);
                    s32 result3 = character_max_mp(target4);
                    state = 8;
                    g_field_runtime->message_arguments[1] = result3;
                }

                break;
            case 3:
                value108 = ((Battle1F9740Object2*)D_1B6468)->unk68->unk104;
                state = self->unkf4[value10e];
                break;
            case 4:
                value108 = ((Battle1F9740Object2*)D_1B6468)->unk68->unk110;
                state = self->unkf4[value10e] + 0x543;
                state2 = 0x207680;
                state3 = 0x61420;
                break;
            case 5:
                value108 = ((Battle1F9740Object2*)D_1B6468)->unk68->unk104;
                state = self->unkf4[value10e];
                state2 = 0x807A6B;
                state3 = 0x261306;
                break;
            case 6:
                value108 = ((Battle1F9740Object2*)D_1B6468)->unk68->unk110;
                state = self->unkf4[value10e];
                state2 = 0x807A6B;
                state3 = 0x261306;
                scale = 0.8f;
                break;
        }

        func_004C6DF0(target2, value108, state, 0);
        target2->unk94 = state2;
        target2->unk3c = 1;
        target2->unk98 = state3;
        scale2 = 1.0f;
        target2->unk3c = 1;
        s32 result = func_004C6A40(target2);

        if (valuee4 == 0 || (u32)(valuee4 - 4) <= 1 || valuee4 == 6)
        {
            if (result >= 40)
            {
                scale2 = 0.82f;
            }
            else if (result >= 0x20)
            {
                scale2 = 0.86f;
            }
            else if (result >= 0x16)
            {
                scale2 = 0.9f;
            }
            else if (result >= 0xC)
            {
                scale2 = 0.95f;
            }
        }
        else if (valuee4 == 3)
        {
            scale2 = 0.92f;
        }

        if (valuee4 == 6 || valuee4 == 4)
        {
            if (result >= 0x24)
            {
                scale = 0.5f;
            }
            else if (result >= 0x1C)
            {
                scale = 0.7f;
            }

            scale2 *= 0.95f;
        }

        target2->unk80 = 0.9166667f * scale2;
        target2->unk3c = 1;
        Battle1F9740Object4* target3 = (Battle1F9740Object4*)func_004C69B0(target2);
        self->unk290 = target3->unk08;
        self->unk294 = target3->unk0c;

        if (valuee4 == 6)
        {
            self->unk290 *= 0.88f;
        }

        target2->unk18 = -320.0f + self->unk2a0;
        target2->unk1c = -172.0f;
        target2->unk3c = 1;
        target2->unk28 = 0;
        target2->unk3c = 1;
        target2->unk88 = scale;
        target2->unk3c = 1;
    }
}
#pragma pop

struct Battle1F9DE0Object7;
class Battle1F9DE0Object6;

struct Battle1F9DE0Object
{
    u8 unk00[0x68];
    Battle1F9DE0Object7* unk68;
};

struct Battle1F9DE0Object7
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02[0xA];
    s16 unk0c;
};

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

s32 func_001F9DE0(Battle1F9DE0Object5* self)
{
    // TODO: the volatile read is only there to make unk68 load again; I haven't found the original reason.
    if (((Battle1F9DE0Object*)D_1B6468)->unk68->unk0c == 0xF6 && ((volatile Battle1F9DE0Object*)((Battle1F9DE0Object*)D_1B6468))->unk68->unk01 >= 5)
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
                        s32 value = 0;

                        switch (self->unk268->unk574[i])
                        {
                            case 5:
                            case 4:
                                value = 0xB;
                                value += i;
                                break;
                            case 1:
                            case 2:
                            case 3:
                                value = 0xF;
                                value += i;
                                break;
                        }

                        if (value != 0)
                        {
                            self->unke4[count] = kind;
                            self->unkf4[count] = value;
                            count++;
                        }
                    }

                    break;
                case 4:
                    if (self->unkf0 == 1 && func_0028FDF0((BattleActor*)self->unk268, 0) == 1)
                    {
                        Battle1F9DE0Object6* target = self->unk268;

                        for (s32 j = 0; j < 2; j++)
                        {
                            if (target->func_slot90(j) != 0 && target->func_slot94(j) != 0)
                            {
                                self->unke4[count] = kind;
                                self->unkf4[count] = target->func_slot90(j);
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

s32 func_001FA0A0(BattleEnemyActor* self, void* object)
{
    Battle1FA0A0Object* target = (Battle1FA0A0Object*)((s32)object + (s32)self);
    return target->unkf00 ^ (self->unkf10 & 0x3D);
}

struct Battle1FA0C0Object
{
    u8 unk00[0xEF8];
    s32 unkef8[3];
    s32 unkf04;
};

/**
 * @brief Decode one of the enemy's values.
 * @param self Enemy.
 * @param value Index of the value.
 * @return The value.
 */
s32 func_001FA0C0(Battle1FA0C0Object* self, s32 value)
{
    return self->unkef8[value] ^ (self->unkf04 ^ 0x4CC45916);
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
 * @brief Queue an entry when the ring of entries has room.
 * @param self Object with the ring.
 * @param value The entry's object.
 * @param value2 The entry's kind.
 * @param value3 The entry's number.
 */
void func_001FA0F0(Battle1FA0F0Object2* self, s32 value, s8 value2, s16 value3)
{
    s32 index = self->unk110;

    if (((index + 1) & 0x2F) != self->unk114)
    {
        self->unk118[index] = value;
        self->unk1d8[index] = value2;
        self->unk208[index] = value3;
        index++;

        if (index >= 0x30)
        {
            index = 0;
        }

        self->unk110 = index;
    }
}

struct Battle1FA150Object2;
struct Battle1FA150Object6;
struct Battle1FA150Object3;
struct Battle1FA150Object8;
struct Battle1FA150Object9;
class Battle1FA150Object10;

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

struct Battle1F9DE0Object5;

s32 func_001F9DE0(Battle1F9DE0Object5* self);

void func_001F9740(Battle1F9740Object5* self);

void func_001F8F80(Battle1F8F80Owner* self);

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

/** @brief Take the entries from the ring one at a time: slide the message in, hold it and slide it out. */
void BattleClass15C110::update()
{
    Battle1FA150Object7* value = (Battle1FA150Object7*)this;
    float scale3;
    float value58 = ((Battle1FA150Object*)D_1B6468)->unk58;
    Battle1FA150Object2* target2 = ((Battle1FA150Object*)D_1B6468)->unk68;
    s32 value1 = target2->unk01;

    if (value1 > 0)
    {
        if (value1 >= 9)
        {
            value->unkbe = 0;
            func_004D65C0(value);
            value->func_slot10();
            return;
        }

        if (!(target2->unk02 & 0x29))
        {
            switch (value->unke0)
            {
                case 0:
                    if (func_001F9DE0((Battle1F9DE0Object5*)value) != 0)
                    {
                        if (value->unkf0 == 2)
                        {
                            func_00112400(D_1B65F8, 20, 0, 0, 0x7F, 0x40, 0);
                        }
                        else
                        {
                            func_00112400(D_1B65F8, 8, 0, 0, 0x7F, 0x40, 0);
                        }

                        value->unke0++;
                    }

                    break;
                case 1:
                    func_001F9740((Battle1F9740Object5*)value);
                    value->unk298 = 0.0f;
                    value->unk2a0 = -(40.0f + value->unk290);
                    value->unkb8 = 1.0f;
                    value->unke0++;
                case 2:
                    float result = func_001FED80(value, 3.0f, value->unk2a0, value->unk298);
                    value->unk2a0 = result;

                    if (!(result < value->unk298))
                    {
                        s32 valuee4 = value->unke4[value->unk10e];

                        if (valuee4 == 6 || valuee4 == 5)
                        {
                            value->unk2a8 = 70.0f;
                        }
                        else
                        {
                            value->unk2a8 = 50.0f;
                        }

                        value->unke0++;
                    }

                    break;
                case 3:
                    float scale = value->unk2a8 - value58;
                    value->unk2a8 = scale;

                    if (scale <= 0.0f)
                    {
                        value->unk2a8 = 0.0f;
                        value->unk298 = -(40.0f + value->unk290);
                        value->unk29c = 0.0f;
                        value->unke0++;
                    }

                    break;
                default:
                    value->unk2a0 = func_001FED80(value, 6.0f, value->unk2a0, value->unk298);
                    float scale2 = value->unkb8 - 0.125f * value58;
                    value->unkb8 = scale2;

                    if (scale2 <= 0.0f)
                    {
                        value->unk2a0 = value->unk298;
                        value->unkb8 = 0.0f;
                        value->unk26c->unk3d = 0;
                        value->unk10e++;

                        if (value->unk10e >= value->unk10c)
                        {
                            s32 index = value->unk114;
                            value->unk118[index] = 0;
                            index++;

                            if (index >= 0x30)
                            {
                                index = 0;
                            }

                            value->unk114 = index;
                            value->unke0 = 0;
                        }
                        else
                        {
                            value->unke0 = 1;
                        }
                    }

                    break;
            }

            if (value->unke0 >= 2)
            {
                Battle1FA150Object3* target = value->unk268;
                s32 valuee42 = value->unke4[value->unk10e];

                if (target != 0 && !func_00290F90((const BattleObjectB84*)target))
                {
                    LibCharacterRecord* target5 = value->unk268->unkb84;

                    if (valuee42 == 1)
                    {
                        g_field_runtime->message_arguments[0] = character_hp(target5);
                        g_field_runtime->message_arguments[1] = character_max_hp(target5);
                        value->unk26c->unk3c = 1;
                    }
                    else if (valuee42 == 2)
                    {
                        g_field_runtime->message_arguments[0] = character_mp(target5);
                        g_field_runtime->message_arguments[1] = character_max_mp(target5);
                        value->unk26c->unk3c = 1;
                    }
                }
            }

            if (value->unke0 > 0)
            {
                Battle1FA150Object2* target6 = ((Battle1FA150Object*)D_1B6468)->unk68;

                if (target6->unk08_bits.bit7 != 0)
                {
                    LibCharacterEquipment* equipment = (LibCharacterEquipment*)((Battle1FA150Object*)D_1B6468)->unk18->unk70->unk78[((volatile Battle1FA150Object*)((Battle1FA150Object*)D_1B6468))->unk68->unk00]->func_slotA0();
                    float scale4 = 0.0f;

                    for (s32 i = 0; i < 7; i++)
                    {
                        if (checked_tactical_skill_state(equipment, i) != 0)
                        {
                            scale4 += 26.5f;
                        }
                    }

                    scale3 = 20.5f + scale4;
                }
                else if (target6->unk07_bits.bit7 != 0)
                {
                    scale3 = 102.0f;
                }
                else
                {
                    scale3 = 0.0f;
                }

                value->unk2a4 = func_001FED80(value, 3.0f, value->unk2a4, scale3);
            }
        }

        if (value->unke0 > 0)
        {
            Battle1FA150Object6* target3 = value->unk26c;

            if (target3 != 0)
            {
                float named200 = -172.0f + value->unk2a4;
                target3->unk18 = -302.0f + value->unk2a0;
                target3->unk1c = named200;
                target3->unk3c = 1;
                target3->unk28 = 128.0f * value->unkb8;
                target3->unk3c = 1;
            }
        }

        if (!(value->unkb8 <= 0.0f) && value->unke0 > 0)
        {
            func_001F8F80((Battle1F8F80Owner*)value);
            value->unkbe = 1;
            return;
        }

        value->unkbe = 0;
    }
}
#pragma pop

BattleClass15C110::~BattleClass15C110()
{
    if (unk26c != 0)
    {
        unk26c->destroy();
        unk26c = 0;
    }
}

struct Battle1FA9F0Object3;
struct Battle1FA9F0Object6;
struct Battle1FA9F0Object5;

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

struct Battle1FA9F0Object4
{
    u8 unk00[0x18];
    Battle1FA9F0Object5* unk18;
    u8 unk1c[0x4C];
    Battle1FA9F0Object6* unk68;
};

struct Battle1FA9F0Object6
{
    u8 unk00[0x10C];
    s32 unk10c;
};

struct Battle1FA9F0Object5
{
    u8 unk00[0xC8];
    void* unkc8;
};

void func_001F27E0(GsGifTag* tag);

/** @brief Create the packets and start with an empty ring of entries. */
BattleClass15C110::BattleClass15C110() : BattleClass15C470(1)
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

    func_001F27E0((GsGifTag*)self->unk270);
    func_001F2740((GsGifTag*)self->unk280);
    Battle1FA9F0Object3* target2 = (Battle1FA9F0Object3*)new (0) LibTextWidget;

    if (target2 != 0)
    {
        ((LibTextWidget*)target2)->init_resource_rectangle(-320.0f, -172.0f, 0.0f, 0.0f, ((Battle1FA9F0Object4*)D_1B6468)->unk68->unk10c, 1, 1);
        target2->unk84 = 0x3F6AAAAB;
        target2->unk80 = 0x3F6AAAAB;
        target2->unk3c = 1;
        target2->unk88 = 0x3FE66666;
        target2->unk3c = 1;
        target2->unk3d = 0;
        func_004C6190(((Battle1FA9F0Object4*)D_1B6468)->unk18->unkc8, target2);
    }

    self->unk290 = 0;
    self->unk294 = 0;
    self->unk2a8 = 0;
    self->unk298 = 0;
    self->unk29c = 0;
    self->unk2a0 = 0;
    self->unk2a4 = 0;
    self->unk2a8 = 0;
    self->unk26c = target2;
}

struct Battle1FAC70Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1FAC70Owner
{
    u8 unk00[0x90];
    Battle1FAC70Buffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x28];
    s64 unke8;
    s64 unkf0;
    s64 unkf8;
    s64 unk100;
    float unk108;
    float unk10c;
    float unk110;
    u8 unk114;
};

extern u8 D_3DF638[];

s32 sprintf(char* destination, const char* format, ...);

extern u8 D_3DF640[];

s32 strcpy_guess(void* value0, void* value1);

extern u8 D_3DF648[];

s32 func_0013CA60(void* object0);

/**
 * @brief Put an alpha value into a colour.
 * @param alpha Alpha.
 * @param color Colour without alpha.
 * @return The colour.
 */
static inline u32 make_color_1FAC70(float alpha, u32 color)
{
    return ((u32)alpha << 24) | color;
}

void func_001FAC70(Battle1FAC70Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1FAC70Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    u16 page = D_1B6468->unk68->unk56;
    u16 block = D_1B6468->unk68->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xF);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float x = (float)self->unk98 + scale_x * (320.0f + (self->unk110 + self->unk108));
    float y = (float)self->unk9c + 0.5f * (224.0f + self->unk10c) * scale_y;
    float time = D_1B6468->unk68->unkbc;
    bool over = false;

    if (!(time < 59940.0f) || time <= -1.0f)
    {
        over = true;
    }

    packet[0] = self->unkf8;
    packet[1] = self->unk100;
    float bar_width;

    if (over)
    {
        bar_width = 120.0f;
    }
    else
    {
        bar_width = 160.0f;
    }

    s32 bar_x = x - (bar_width - 33.0f) * scale_x;
    s32 bar_y = y - 13.0f * scale_y;
    packet[2] = 0x24C;
    u32 dark = scale_alpha(0x10DC, alpha);
    s64 row = (s64)(bar_y << 4) << 16;
    s64 column = bar_x << 4;
    s64 bottom;
    s64 right;
    *(u32*)(packet + 3) = dark;
    packet[4] = column | row | (s64)0xFFF442 << 32;
    u32 light = scale_alpha(0x641C78B0, alpha);
    *(u32*)(packet + 5) = light;
    right = (s32)(16.0f * ((float)bar_x + bar_width * scale_x));
    packet[6] = right | row | (s64)0xFFF442 << 32;
    *(u32*)(packet + 7) = dark;
    bottom = (s64)(s32)(16.0f * ((float)bar_y + 0.5f * (28.0f * scale_y))) << 16;
    s64 edge = (s32)(16.0f * ((float)bar_x - 22.0f * scale_x));
    packet[8] = edge | bottom | (s64)0xFFF442 << 32;
    *(u32*)(packet + 9) = light;
    packet[10] = right | bottom | (s64)0xFFF442 << 32;
    packet[11] = 0;
    packet += 12;

    if (over)
    {
        packet[0] = self->unke8;
        packet[1] = self->unkf0;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, scale_alpha(0x80808080, alpha));
        BattleImageRegion* image = get_image(15);
        float width = 1.65f * ((float)(u32)image->width * scale_x);
        float height = 1.65f * (0.5f * (float)(u32)image->height * scale_y);
        float top = y - height;
        float left = x - 48.0f;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_position(left, top, 0xFFF442);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_position(left + width, top + height, 0xFFF442);
        packet += 8;
    }
    else
    {
        u32 color = 0x80808080;

        if (!(time < 0.0f) && time / 60.0f <= 11.0f && (s32)(1.6666666f * time) % 100 >= 50)
        {
            color = 0x8038407C;

            if (self->unk114 == 0)
            {
                func_00112400(D_1B65F8, 0xE, 0, 0, 0x7F, 0x40, 0x2AF8);
                self->unk114 = 1;
            }
        }
        else
        {
            self->unk114 = 0;
        }

        s32 i = 0;
        u32 shade;
        s32 hundredths = (s32)(1.6666666f * time) % 100;
        shade = scale_alpha(color, alpha);

        for (; i < 2; i++)
        {
            char text[4];
            s32 digits[7];

            if (i == 0)
            {
                s32 value;

                if (!(time < 59940.0f) || time <= -1.0f)
                {
                    value = 99;
                }
                else
                {
                    value = hundredths;
                }

                sprintf(text, (const char*)D_3DF638, value);
            }
            else if (!(time < 59940.0f) || time <= -1.0f)
            {
                strcpy_guess(text, D_3DF640);
            }
            else
            {
                sprintf(text, (const char*)D_3DF648, (s32)(time / 60.0f));
            }

            s32 count = func_0013CA60(text);

            for (s32 j = 0; j < count; j++)
            {
                digits[j] = text[j] - 0xB;
            }

            float digit_x = x;

            for (s32 j = count - 1; j >= 0; j--)
            {
                packet[0] = self->unke8;
                packet[1] = self->unkf0;
                const float base = y;
                packet[2] = 0x256;
                set_color((u32*)(packet + 3), shade);
                BattleImageRegion* image = get_image(digits[j]);
                float width = (float)(u32)image->width * scale_x;
                float height = 0.5f * (float)(u32)image->height * scale_y;

                if (i == 0)
                {
                    width *= 0.85f;
                    height *= 0.85f;
                }
                else
                {
                    width *= 1.4f;
                    height *= 1.4f;
                }

                float top = base - height;
                float left = digit_x - 0.5f * width;
                float* uv = (float*)(packet + 4);
                set_uv(uv, image->uv_start);
                packet[5] = pack_position(left, top, 0xFFF442);
                float* uv2 = (float*)(packet + 6);
                set_uv(uv2, image->uv_end);
                packet[7] = pack_position(left + width, top + height, 0xFFF442);
                packet += 8;

                if (i == 0)
                {
                    digit_x -= 12.0f;
                }
                else
                {
                    digit_x -= 19.0f;
                }
            }

            x -= 30.0f;
        }
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
    self->unkbc[self->unkbf] = 1;
}

class Battle1FB9F0Object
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
    u8 unke1[0x2F];
    float unk110;
};

void func_001FAC70(Battle1FAC70Owner* self);

/**
 * @brief Move the object in, keep it until the battle's unkbc runs out or its unk01 reaches 5, then move it out and
 * remove it.
 * @param self Object.
 */
void func_001FB9F0(Battle1FB9F0Object* self)
{
    BattleData* target2 = D_1B6468;
    BattleData_68* target = target2->unk68;

    if (!(target->unk02 & 9))
    {
        if (target->unk01 >= 9)
        {
            self->unke0 = 0xFF;
        }

        switch (self->unke0)
        {
            case 0:
                self->unkb8 = 1.0f;
                self->unke0++;
            case 1:
                float result = func_001FED80(self, 5.0f, self->unk110, 0.0f);
                self->unk110 = result;

                if (result <= 0.0f)
                {
                    self->unke0++;
                }

                break;
            case 2:
                if (D_1B6468->unk68->unkbc <= 0.0f || D_1B6468->get_unk68()->unk01 >= 5)
                {
                    self->unk110 = 0.0f;
                    self->unke0++;
                }

                break;
            case 3:
                float result2 = func_001FED80(self, 5.0f, self->unk110, 160.0f);
                self->unk110 = result2;

                if (!(result2 < 160.0f))
                {
                    self->unke0++;
                }

                break;
            default:
                self->unkbe = 0;
                lib_object_detach_owner(self);
                self->func_slot10();
                return;
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        func_001FAC70((Battle1FAC70Owner*)self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

struct Battle1FBBC0Object2;

struct Battle1FBBC0Object3
{
    u8 unk00[0x90];
    u8 unk90[46];
    s8 unkbe;
    u8 unkbf[0x29];
    u8 unke8[16];
    u8 unkf8[16];
    float unk108;
    float unk10c;
    float unk110;
};

struct Battle1FBBC0Object
{
    Battle1FBBC0Object2* unk00;
};

struct Battle1FBBC0Object2
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
};

/**
 * @brief Create both packets and set the initial position.
 * @param self Object.
 * @return One, or zero when a packet couldn't be allocated.
 */
// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 func_001FBBC0(Battle1FBBC0Object3* self)
{
    Battle1FBBC0Object* target;
    s32 state;
    bool state2;
    state = 0;
    target = (Battle1FBBC0Object*)self->unk90;
loop_1:
    Battle1FBBC0Object2* target2 = (Battle1FBBC0Object2*)operator new(0x1C, 0);

    if ((bool)(target2 != 0))
    {
        target2->unk18 = (s32)D_15BC90;
        target2->unk04 = 0;
        target2->unk15 = 0;
        resident_packet_allocate((ResidentPacket*)target2, 0x7C);
    }

    target->unk00 = target2;

    if (target->unk00 == 0)
    {
        state2 = 0;
    }
    else
    {
        state++;
        target++;

        if (state >= 2)
        {
            FlushCache(0);
            state2 = 1;
        }
        else
        {
            goto loop_1;
        }
    }

    if (!state2)
    {
        return 0;
    }

    self->unkbe = 1;
    func_001F27E0((GsGifTag*)self->unkf8);
    func_001F2740((GsGifTag*)self->unke8);
    self->unk108 = 290.0f;
    self->unk10c = 105.0f;
    self->unk110 = 159.0f;
    return 1;
}
#pragma pop

struct Battle1FBCC0Object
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
    s8 unke3;
    u8 unke4[0x30];
    s8 unk114;
};

/** @brief Start hidden. */
BattleClass15C1A0::BattleClass15C1A0() : BattleClass15C470(1)
{
    Battle1FBCC0Object* self = (Battle1FBCC0Object*)this;
    type_id = 0x4017;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->unkb8 = 0;
    self->unk114 = 0;
}

struct Battle1FBD50Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1FBD50Owner
{
    u8 unk00[0x90];
    Battle1FBD50Buffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x24];
    float unke4;
    float unke8;
    float unkec;
    u8 unkf0[0x4];
    float unkf4;
    u8 unkf8[0x8];
    float unk100;
    float unk104;
    u8 unk108[0x4];
    s32 unk10c;
    s32 unk110[4];
    s32 unk120;
    u8 unk124[0x4];
    s32 unk128;
    u8 unk12c[0x4];
    s64 unk130;
    s64 unk138;
    s64 unk140;
    s64 unk148;
    u8 unk150[0x2];
    u8 unk152;
    u8 unk153;
};

struct Battle1FBD50Vertex
{
    u32 color;
    s64 position;
};

struct Battle1FBD50Panel
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle1FBD50Vertex vertices[4];
    s64 unk58;
};

struct Battle1FBD50Span
{
    s32 start;
    s32 end;
};

extern u32 D_3DC160[3][4];
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
void func_001FBD50(Battle1FBD50Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1FBD50Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    s32 origin_x = self->unk98;
    s32 origin_y = self->unk9c;
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    u16 page = D_1B6468->unk68->unk56;
    u16 block = D_1B6468->unk68->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xB);
    Battle1FBD50Panel* panel = (Battle1FBD50Panel*)packet;
    panel->unk00 = self->unk140;
    panel->unk08 = self->unk148;
    float center = self->unke4 + self->unkec;
    float extra = 22.0f * (float)(self->unk10c - 1);
    s32 x = (s32)((float)origin_x + scale_x * (320.0f + (center - (50.0f + extra))));
    s32 y = (s32)((float)origin_y + 0.5f * (224.0f + (13.0f + self->unke8)) * scale_y);
    panel->unk10 = 0x24C;
    panel->vertices[0].color = scale_alpha(scale_rgb(0x000020FF, 0.2f + 0.8f * self->unk100), alpha);
    panel->vertices[0].position = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF31B << 32;
    panel->vertices[1].color = scale_alpha(scale_rgb(0x642088E0, 0.2f + 0.8f * self->unk100), alpha);
    panel->vertices[1].position = (s64)(s32)(16.0f * ((float)x + (124.0f + extra) * scale_x)) | (s64)(y * 16) << 16 | (s64)0xFFF31B << 32;
    panel->vertices[2].color = scale_alpha(scale_rgb(0x000020FF, 0.2f + 0.8f * self->unk100), alpha);
    panel->vertices[2].position = (s64)(s32)(16.0f * ((float)x - 22.0f * scale_x)) | (s64)(s32)(16.0f * ((float)y + 0.5f * (24.0f * scale_y))) << 16 | (s64)0xFFF31B << 32;
    panel->vertices[3].color = scale_alpha(scale_rgb(0x642088E0, 0.2f + 0.8f * self->unk100), alpha);
    panel->vertices[3].position = (s64)(s32)(16.0f * ((float)x + (124.0f + extra) * scale_x)) | (s64)(s32)(16.0f * ((float)y + 0.5f * (24.0f * scale_y))) << 16 | (s64)0xFFF31B << 32;
    panel->unk58 = 0;
    s32 left = (s32)((float)origin_x + (320.0f + center) * scale_x);
    s32 top = (s32)((float)origin_y + 0.5f * (224.0f + (17.0f + self->unke8)) * scale_y);
    BattleImageRegion* image = get_image(35);
    float sprite_alpha = self->unkb8;
    packet[12] = self->unk130;
    packet[13] = self->unk138;
    packet[14] = 0x256;
    u32* color_out = (u32*)(packet + 15);
    s32 color = make_color(sprite_alpha, 0x407890);
    set_color(color_out, color);
    s32 width = (s32)((float)(u32)image->width * scale_x);
    float* uv = (float*)(packet + 16);
    set_uv(uv, image->uv_start);
    packet[17] = (s64)(left * 16) | (s64)(top * 16) << 16 | (s64)0xFFF31B << 32;
    float* uv2 = (float*)(packet + 18);
    set_uv(uv2, image->uv_end);
    packet[19] = (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16 | (s64)((left + width) * 16) | (s64)0xFFF31B << 32;
    packet += 20;

    if (self->unk128 >= 2)
    {
        BattleImageRegion* image = get_image(36);
        packet[0] = self->unk130;
        packet[1] = self->unk138;
        packet[2] = 0x256;
        set_color((u32*)(packet + 3), color);
        left += (float)width - 2.0f * scale_x;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = (s64)(left * 16) | (s64)(top * 16) << 16 | (s64)0xFFF31B << 32;
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = (s64)(s32)(16.0f * ((float)left + (float)(u32)image->width * scale_x)) | (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16 | (s64)0xFFF31B << 32;
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
    Battle1FBD50Span columns[4];
    Battle1FBD50Span rows[4];
    float scale = 1.2f * self->unkf4;
    s32 offset = 0;
    s32 height;

    for (s32 i = 0; i < self->unk10c; i++)
    {
        BattleImageRegion* image = get_image(self->unk110[i] + 37);
        float width = scale_x * (scale * (float)(u32)image->width);
        height = (s32)(0.5f * (scale_y * (scale * (float)(u32)image->height)));
        columns[i].start = offset;
        rows[i].start = 0;
        columns[i].end = offset + (s32)width;
        rows[i].end = height;
        offset += (s32)(width - 2.0f * scale * scale_x);
    }

    s32 move_x = (s32)((float)origin_x + ((float)((s32)(10.0f * scale) - offset) + (320.0f + (center - 17.5f)) * scale_x));
    s32 move_y = (s32)((float)origin_y + ((float)((s32)(8.0f * scale) - height) + 0.5f * (224.0f + (25.0f + self->unke8)) * scale_y));

    for (s32 i = 0; i < self->unk10c; i++)
    {
        columns[i].start += move_x;
        rows[i].start += move_y;
        columns[i].end += move_x;
        rows[i].end += move_y;
    }

    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xC);
    float level = self->unkb8 * self->unk100;

    for (s32 i = 0; i < self->unk10c; i++)
    {
        BattleImageRegion* image = get_image(self->unk110[i] + 37);
        packet[0] = self->unk130;
        packet[1] = self->unk138;
        packet[2] = 0x256;
        set_color((u32*)(packet + 3), make_color(level, 0x808080));
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = (s64)(columns[i].start * 16) | (s64)(rows[i].start * 16) << 16 | (s64)0xFFF31B << 32;
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = (s64)(columns[i].end * 16) | (s64)(rows[i].end * 16) << 16 | (s64)0xFFF31B << 32;
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED328);
    packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0x30);
    s32 kind;
    s32 count;

    if (self->unk152 != 0 || self->unk120 >= 100)
    {
        count = 4;

        if (self->unk120 >= 100)
        {
            scale = 1.0f + 0.002f * (float)self->unk120;
        }

        if (self->unk153 != 0)
        {
            kind = 2;
            scale *= 1.8f;
        }
        else
        {
            kind = 1;
        }

        if (scale > 12.0f)
        {
            scale = 12.0f;
        }
    }
    else
    {
        scale = 1.0f;
        kind = 0;
        count = 1;
    }

    for (s32 j = 0; j < count; j++)
    {
        float spread_x;
        float spread_y;

        if (self->unk153 != 0)
        {
            spread_x = scale * ((1.2f - self->unk104) * (12.0f + 16.0f * (float)j));
            spread_y = scale * ((1.2f - self->unk104) * (8.0f + 7.5f * (float)j));
        }
        else
        {
            spread_x = scale * ((1.2f - self->unk104) * (12.0f + 9.5f * (float)j));
            spread_y = scale * ((1.2f - self->unk104) * (8.0f + 5.0f * (float)j));
        }

        float level = self->unkb8 * self->unk104;

        if (level > 0.0f)
        {
            for (s32 i = 0; i < self->unk10c; i++)
            {
                BattleImageRegion* image = get_image(self->unk110[i] + 37);
                packet[0] = self->unk130;
                packet[1] = self->unk138;
                u32* color_out = (u32*)(packet + 3);
                packet[2] = 0x256;
                set_color(color_out, scale_alpha(D_3DC160[kind][j], level));
                float* uv = (float*)(packet + 4);
                set_uv(uv, image->uv_start);
                packet[5] = (s64)(s32)(16.0f * ((float)columns[i].start - spread_x)) | (s64)(s32)(16.0f * ((float)rows[i].start - spread_y)) << 16 | (s64)0xFFF31B << 32;
                float* uv2 = (float*)(packet + 6);
                set_uv(uv2, image->uv_end);
                packet[7] = (s64)(s32)(16.0f * (spread_x + (float)columns[i].end)) | (s64)(s32)(16.0f * (spread_y + (float)rows[i].end)) << 16 | (s64)0xFFF31B << 32;
                packet += 8;
            }
        }
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
    self->unkbc[self->unkbf] = 1;
}
#pragma pop

typedef struct ConstantByteSetterOwnertext_001FD660
{
    u8 unk00[0x12E];
    u8 unk12e;
} ConstantByteSetterOwnertext_001FD660;

struct Battle1FD660Object2
{
    u8 unk00[0x108];
    s32 unk108;
    s32 unk10c;
    s32 unk110[6];
    s32 unk128;
};

void func_0010D710(void* object0, s32 value1, s32 value2, s32 value3);

/**
 * @brief Set the number to show, limited to 1 to 9999, and measure its digits.
 * @param self Object.
 * @param value Number.
 */
void func_001FD660(Battle1FD660Object2* self, s32 value)
{
    char text[16];
    s32 number = value;
    number += 812;

    if (number > 10811)
    {
        number = 10811;
    }

    number -= 812;

    if (number <= 0)
    {
        number = 1;
    }

    func_0010D710(text, number, 0, 0x20);
    s32 count = func_0013CA60(text);
    self->unk10c = count;
    u16 width = 0;

    for (s32 i = 0; i < count; i++)
    {
        s32 digit = text[i] - 0x30;
        u16 step = get_image(digit + 37)->width - 2;
        self->unk110[i] = digit;
        width += step;
    }

    self->unk108 = width;
    self->unk128 = number;
}

class Battle1FD960Object2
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
    u8 unke1[0xB];
    float unkec;
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    u8 unk108[0x18];
    s32 unk120;
    s32 unk124;
    u8 unk128[0x28];
    u8 unk150;
    u8 unk151;
    u8 unk152;
    s8 unk153;
    u8 unk154;
};

struct Battle1FD660Object2;

void func_001FD660(Battle1FD660Object2* self, s32 value);

struct Battle1FBD50Owner;

void func_001FBD50(Battle1FBD50Owner* self);

void func_001FD960(Battle1FD960Object2* self)
{
    float frames = D_1B6468->unk58;
    s32 step = (u32)frames & 0xFF;

    if (!(D_1B6468->unk68->unk02 & 0x29))
    {
        switch (self->unke0)
        {
            case 0:
                if (self->unk120 >= 2)
                {
                    self->unkbe = 1;
                    self->unkb8 = 1.0f;
                    self->unkec = 170.0f;
                    self->unkf0 = 40.0f;
                    self->unke0++;
                }

                break;
            case 1:
                for (s32 i = 0; i < (u8)step; i++)
                {
                    self->unkf0 -= 4.37f;

                    if (self->unkf0 < 2.0f)
                    {
                        self->unkf0 = 2.0f;
                    }

                    self->unkec -= self->unkf0;
                }

                if (self->unkec < 0.0f)
                {
                    self->unkec = 0.0f;
                    self->unke0++;
                }

                break;
            case 2:
                if (self->unk150 != 0 || self->unk120 <= 0)
                {
                    self->unkf0 = -12.0f;
                    self->unke0++;
                }

                break;
            case 3:
                for (s32 i = 0; i < (u8)step; i++)
                {
                    self->unkf0 += 3.0f;

                    if (self->unkf0 > 1.0f)
                    {
                        self->unkf0 *= 1.15f;
                    }

                    self->unkec += self->unkf0;
                }

                if (self->unk120 >= 2 && self->unk120 != self->unk124)
                {
                    self->unke0 = 1;
                }
                else if (self->unkec > 170.0f)
                {
                    self->unkec = 170.0f;
                    self->unkbe = 0;
                    self->unkb8 = 0.0f;

                    if (self->unk150 != 0)
                    {
                        self->unke0++;
                    }
                    else
                    {
                        self->unke0 = 0;
                    }
                }

                break;
            default:
                self->unkbe = 0;
                func_004D65C0(self);
                self->func_slot10();
                return;
        }

        if (self->unk120 != self->unk124)
        {
            if (self->unk154 != 0)
            {
                self->unkfc = 140.0f;
            }
            else
            {
                self->unkfc = 75.0f;
            }

            if (self->unk120 >= 2)
            {
                func_001FD660((Battle1FD660Object2*)self, self->unk120);
                self->unkf4 = 4.2f;
                self->unkf8 = 1.025f;
                self->unk100 = 0.2f;
                self->unk151 = 0;

                if (self->unk120 / 10 != self->unk124 / 10)
                {
                    self->unk104 = 0.12f;
                    self->unk152 = 1;
                }
                else
                {
                    self->unk104 = 0.0f;
                    self->unk152 = 0;
                }

                if (self->unk120 / 100 != self->unk124 / 100)
                {
                    self->unk153 = 1;
                }
                else
                {
                    self->unk153 = 0;
                }
            }
        }

        self->unk154 = 0;

        if (self->unkf4 > 1.0f)
        {
            for (s32 i = 0; i < (u8)step; i++)
            {
                self->unkf8 -= 0.15f;

                if (self->unkf8 < 0.08f)
                {
                    self->unkf8 = 0.08f;
                }

                self->unkf4 -= self->unkf8;
            }

            if (self->unkf4 < 1.0f)
            {
                self->unkf4 = 1.0f;
            }
        }

        self->unk100 += 0.12f * frames;

        if (self->unk100 > 1.0f)
        {
            self->unk100 = 1.0f;
        }

        if (self->unkf4 < 1.05f)
        {
            if (self->unk104 == 0.0f && self->unk151 == 0)
            {
                self->unk104 = 1.0f;
                self->unk151 = 1;
            }

            if (self->unk152 != 0)
            {
                self->unk104 -= 0.07f * frames;
            }
            else
            {
                self->unk104 -= 0.08f * frames;
            }

            if (self->unk104 < 0.0f)
            {
                self->unk104 = 0.0f;
            }
        }

        if (self->unkfc > 0.0f && !(D_1B6468->unk68->unk02 & 2))
        {
            self->unkfc -= frames;

            if (self->unkfc <= 0.0f)
            {
                self->unk120 = 0;
            }
        }

        self->unk124 = self->unk120;
    }

    if (self->unkb8 > 0.0f)
    {
        func_001FBD50((Battle1FBD50Owner*)self);
        self->unkbe = 1;
    }
    else
    {
        self->unkbe = 0;
    }
}

struct Battle1FDF60Object
{
    u8 unk00[0x120];
    s32 unk120;
    u8 unk124[0x30];
    s8 unk154;
};

/**
 * @brief Add to the amount and set the flag at unk154, unless bit 7 of the battle's unk2c is set.
 * @param self Object.
 * @param value Amount to add.
 */
void func_001FDF60(Battle1FDF60Object* self, s32 value)
{
    if (D_1B6468->unk2c_bits.bit7 == 0)
    {
        self->unk120 += value;
        self->unk154 = 1;
    }
}

struct Battle1FDFA0Object
{
    u8 unk00[0x120];
    s32 unk120;
};

/**
 * @brief Add to the amount, unless bit 7 of the battle's unk2c is set.
 * @param self Object.
 * @param value Amount to add.
 */
void func_001FDFA0(Battle1FDFA0Object* self, s32 value)
{
    if (D_1B6468->unk2c_bits.bit7 == 0)
    {
        self->unk120 += value;
    }
}

struct Battle1FDFD0Object2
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
    u8 unk98[0x38];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    float unke4;
    float unke8;
    float unkec;
    u8 unkf0[0x4];
    float unkf4;
    u8 unkf8[0x4];
    s32 unkfc;
    u8 unk100[0x20];
    s32 unk120;
    s32 unk124;
    u8 unk128[0x8];
    u8 unk130[16];
    u8 unk140[16];
    s8 unk150;
    u8 unk151[0x3];
    s8 unk154;
};

/** @brief Create the packets and set the initial position. */
BattleClass15C230::BattleClass15C230() : BattleClass15C470(1)
{
    Battle1FDFD0Object2* self = (Battle1FDFD0Object2*)this;
    type_id = 0x400B;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;

    create_packets(self->unk90, 0xCC);
    func_001F27E0((GsGifTag*)self->unk140);
    func_001F2740((GsGifTag*)self->unk130);
    self->unke4 = 264.0f;
    self->unke8 = 29.0f;
    self->unkec = 170.0f;
    self->unkf4 = 2.0f;
    self->unkfc = 0;
    self->unk120 = 0;
    self->unk124 = self->unk120;
    self->unk150 = 0;
    self->unk154 = 0;
}

struct Battle1FE120Object3;

struct Battle1FE120Object2
{
    u8 unk00[0x90];
    Battle1FE120Object3* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x28];
    s64 unke8;
    s64 unkf0;
    float unkf8;
    float unkfc;
    float unk100;
    u8 unk104[0x4];
    float unk108[4];
    s32 unk118;
};

struct Battle1FE120Object3
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle1FE120Object4
{
    u32 unk00;
    u32 unk04;
    u16 unk08;
    u16 unk0a;
    u8 unk0c;
};

struct Battle1FE120Object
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
    u8 unk40[1];
};

extern u8 D_1B6064[4];

s32 func_004650B0(void* object0, s32 value1);

/**
 * @brief Write a neutral colour with an alpha value and a texture Q of one.
 * @param out Vertex colour.
 * @param alpha Alpha.
 */
static inline void set_alpha(u32* out, float alpha)
{
    out[0] = ((u32)alpha << 24) | 0x808080;
    ((float*)out)[1] = 1.0f;
}

void func_001FE120(Battle1FE120Object2* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle1FE120Object3* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float x = (float)self->unk98 + (320.0f + self->unkf8) * scale_x;
    float y = (float)self->unk9c + 0.5f * (224.0f + self->unkfc) * scale_y;
    s32 phase = self->unk118 & 3;

    for (s32 i = 0; i < 3; i++)
    {
        if (self->unk108[i] > 0.0f && (self->unk108[i] >= 75.0f || phase < 2))
        {
            for (s32 j = 0; j < 2; j++)
            {
                s32 id;
                float level;

                if (j == 0)
                {
                    id = D_1B6064[i];
                    level = alpha;
                }
                else
                {
                    id = 0x4B;
                    level = self->unk100 * alpha;
                }

                void* bank = g_field_runtime;
                u16 page;
                u16 block;

                if (id < 0x22)
                {
                    page = 0;
                    block = 0x3FFC;
                }
                else
                {
                    page = 0x400;
                    block = 0x3FF8;
                }

                LibChunkData data;
                data.func_00456D60((LibResourceChunkHeader*)func_004650B0(bank, id));
                Battle1FE120Object4* image = (Battle1FE120Object4*)data.data;
                resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
                resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x622C10000ULL | (u64)block << 37 | (u64)image->unk0c << 56);
                Battle1FE120Object* packet = (Battle1FE120Object*)resident_packet_reserve((ResidentPacket*)buffer, 3);
                packet->unk00 = self->unke8;
                packet->unk08 = self->unkf0;
                packet->unk10 = 0x256;
                set_alpha((u32*)((s64*)packet + 3), 128.0f * level);
                float* uv = (float*)((s64*)packet + 4);
                set_uv(uv, image->unk00);
                packet->unk28 = pack_position(x, y, 0xFFF37F);
                float* uv2 = (float*)((s64*)packet + 6);
                set_uv(uv2, image->unk04);
                packet->unk38 = pack_position(x + (float)(u32)image->unk08 * scale_x, y + 0.5f * (float)(u32)image->unk0a * scale_y, 0xFFF37F);
                resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet->unk40);
            }
        }

        x += 42.0f * scale_x;
    }

    self->unkbc[self->unkbf] = 1;
}

struct Battle1FE6F0Object3;

class Battle1FE6F0Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x39];
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108[3];
    s32 unk114;
    s32 unk118;
    u8 unk11c;
};

struct Battle1FE6F0Object2Bits2c
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle1FE6F0Object2
{
    u8 unk00[0x2C];
    union
    {
        u8 unk2c;
        Battle1FE6F0Object2Bits2c unk2c_bits;
    };
    u8 unk2d[0x2B];
    float unk58;
    u8 unk5c[0xC];
    Battle1FE6F0Object3* unk68;
};

struct Battle1FE6F0Object3Bits7
{
    u8 bit0 : 3;
    u8 bit3 : 3;
    u8 bit6 : 2;
};

struct Battle1FE6F0Object3
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x4];
    union
    {
        u8 unk07;
        Battle1FE6F0Object3Bits7 unk07_bits;
    };
};

extern u8 D_1B6060[4];

void func_001FE120(Battle1FE120Object2* self);

/**
 * @brief Negate a value.
 * @param value Value.
 * @return The opposite.
 */
static inline bool is_not(bool value)
{
    return !value;
}

void func_001FE6F0(Battle1FE6F0Object4* value)
{

    if (!(((Battle1FE6F0Object2*)D_1B6468)->unk68->unk02 & 0x29))
    {
        float value58 = ((Battle1FE6F0Object2*)D_1B6468)->unk58;
        s32 frames = (s32)value58;

        for (s32 j = 0; j < 3; j++)
        {
            float scale5 = value->unk108[j];

            if (D_1B6060[j] & ((Battle1FE6F0Object2*)D_1B6468)->unk68->unk07_bits.bit3 && scale5 <= 0.0f)
            {
                scale5 = 270.0f;
            }

            // TODO: the volatile read is only there to make the pointer load again; I haven't found the original reason.
            if (!(scale5 <= 0.0f) && !((*(Battle1FE6F0Object2* volatile*)&((Battle1FE6F0Object2*)D_1B6468))->unk68->unk02 & 0x33))
            {
                scale5 -= value58;

                if (scale5 <= 0.0f)
                {
((Battle1FE6F0Object2*)D_1B6468)->unk68->unk07_bits.bit3 &= ~D_1B6060[j];
scale5 = 0.0f;
                }
            }

            value->unk108[j] = scale5;
        }

        bool state = 0;

        for (s32 i = 0; i < 3; i++)
        {
            if (!is_not(value->unk108[i] > 0.0f))
            {
                state = 1;
                break;
            }
        }

        if (!state || value->unk11c != 0)
        {
            value->unkf8 = func_001FED80(value, 5.0f, value->unkf8, -450.0f);
        }
        else
        {
            value->unkf8 = func_001FED80(value, 5.0f, value->unkf8, -298.0f);
        }

        if (((Battle1FE6F0Object2*)D_1B6468)->unk2c_bits.bit4 != 0)
        {
            value->unkfc = func_001FED80(value, 5.0f, value->unkfc, 25.0f);
        }
        else
        {
            value->unkfc = func_001FED80(value, 5.0f, value->unkfc, 64.0f);
        }

        if (value->unk11c != 0 && value->unkf8 <= -450.0f)
        {
            value->unkbe = 0;
            func_004D65C0(value);
            value->func_slot10();
            return;
        }

        if (value->unkf8 <= -450.0f)
        {
            value->unkb8 = 0.0f;
        }
        else
        {
            value->unkb8 = 1.0f;
            value->unk118 += frames;
        }

        switch (value->unk114)
        {
            case 0:
                float scale = value->unk100 - 0.085f * value58;
                value->unk100 = scale;

                if (scale <= 0.3f)
                {
                    value->unk100 = 0.3f;
                    value->unk114++;
                }

                break;
            case 1:
                float scale2 = value->unk104 + value58;
                value->unk104 = scale2;

                if (!(scale2 <= 25.0f))
                {
                    value->unk104 = 0.0f;
                    value->unk114++;
                }

                break;
            case 2:
                float scale3 = value->unk100 + 0.085f * value58;
                value->unk100 = scale3;

                if (!(scale3 < 1.0f))
                {
                    value->unk100 = 1.0f;
                    value->unk114++;
                }

                break;
            default:
                float scale4 = value->unk104 + value58;
                value->unk104 = scale4;

                if (!(scale4 <= 10.0f))
                {
                    value->unk104 = 0.0f;
                    value->unk114 = 0;
                }

                break;
        }
    }

    if (!(value->unkb8 <= 0.0f))
    {
        func_001FE120((Battle1FE120Object2*)value);
        value->unkbe = 1;
        return;
    }

    value->unkbe = 0;
}

struct Battle1FEB00Object2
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
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x11];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x4];
    u8 unke8[16];
    float unkf8;
    float unkfc;
    float unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s8 unk11c;
};

/** @brief Create the packets and start hidden. */
BattleClass15C2C0::BattleClass15C2C0() : BattleClass15C470(1)
{
    Battle1FEB00Object2* self = (Battle1FEB00Object2*)this;
    type_id = 0x4007;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;

    create_packets(self->unk90, 0x5C);
    self->unkb8 = 1.0f;
    self->unkbe = 0;
    self->unk11c = 0;
    func_001F2740((GsGifTag*)self->unke8);
    self->unkf8 = -450.0f;
    self->unkfc = 64.0f;
    self->unk100 = 1.0f;
    self->unk104 = 0;
    self->unk108 = 0;
    self->unk10c = 0;
    self->unk110 = 0;
    self->unk118 = 0;
    self->unk114 = 0;
}

struct Battle1FEC50Object
{
    u8 unk00[0x63];
    s8 unk63;
    u8 unk64[0x58];
    u8 unkbc[2];
    u8 unkbe;
    u8 unkbf;

    u8 get_unkbf() const
    {
        return unkbf;
    }

    u8 unkc0;
};

/**
 * @brief Make the filled packet the one to submit and fill the other one next.
 * @param self Object.
 */
void func_001FEC50(Battle1FEC50Object* self)
{
    self->unk63 = 0;

    if (self->unkbe != 0)
    {
        if (self->unkbc[self->get_unkbf()] == 0)
        {
            if (self->unkbc[self->unkbf ^ 1] == 0)
            {
                return;
            }

            goto block_6;
        }

        self->unkc0 = self->unkbf;
        self->unkbf ^= 1;
    block_6:
        self->unk63 = 1;
    }
}

struct Battle1FECC0Object3;

struct Battle1FECC0Object
{
    u8 unk00[0x90];
    u8 unk90[1];
};

struct Battle1FECC0Object2
{
    Battle1FECC0Object3* unk00;
};

struct Battle1FECC0Object3
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
};

/**
 * @brief Create both packets.
 * @param self Object.
 * @param value Size of a packet, without its header.
 * @return One, or zero when a packet couldn't be allocated.
 */
// TODO: this one only matches with level 4 and loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma opt_loop_invariants off
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
u8 func_001FECC0(Battle1FECC0Object* self, s32 value)
{
    Battle1FECC0Object2* target = (Battle1FECC0Object2*)self->unk90;
    s32 state = 0;

    do
    {
        Battle1FECC0Object3* target2 = (Battle1FECC0Object3*)operator new(0x1C, 0);

        if (!!target2)
        {
            target2->unk18 = (s32)D_15BC90;
            target2->unk04 = 0;
            target2->unk15 = 0;
            resident_packet_allocate((ResidentPacket*)target2, value + 0xC);
        }

        target->unk00 = target2;

        if (target->unk00 == 0)
        {
            return 0;
        }

        state++;
        target++;
    } while (state < 2);

    FlushCache(0);
    return 1;
}
#pragma pop

/**
 * @brief Move a value towards a target by the part of the distance that the frame time covers.
 * @param self Unused.
 * @param amount Time for the whole distance.
 * @param amount2 Value.
 * @param amount3 Target.
 * @return The new value, equal to the target once it's within one.
 */
float func_001FED80(void* self, float amount, float amount2, float amount3)
{
    if (amount2 == amount3)
    {
        return amount3;
    }

    float scale3 = amount3 - amount2;
    float value58 = D_1B6468->unk58;
    float scale = 1.0f / amount * value58;

    if (scale < 1.0f)
    {
        scale3 *= scale;
    }

    float scale2 = amount2;
    scale2 += scale3;

    float difference = amount3 - scale2;
    difference = ee_abs(difference);

    if (difference <= 1.0f)
    {
        scale2 = amount3;
    }

    return scale2;
}

class Battle1FEE00Object2;

struct Battle1FEE00Object3
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
    u8 unk90[1];
};

struct Battle1FEE00Object
{
    Battle1FEE00Object2* unk00;
};

struct Battle1FEE00Object2Base
{
    u8 unk00[0x18];
};

class Battle1FEE00Object2 : public Battle1FEE00Object2Base
{
public:
    virtual void func_slot08(s32 value0);
};

extern u8 D_15C350[];

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001FEE00(Battle1FEE00Object3* self, s16 value)
{
    s32 state;

    if (self != 0)
    {
        Battle1FEE00Object* target = (Battle1FEE00Object*)self->unk90;
        s32 state3 = 0;
        self->unk00 = (s32)D_15C350;

        do
        {
            Battle1FEE00Object2* target2 = target->unk00;

            if (target2 != 0)
            {
                target2->func_slot08(1);
            }

            state3++;
            target->unk00 = 0;
            target++;
        } while (state3 < 2);

        if (self != 0)
        {
            self->unk00 = (s32)D_178A90;
            s32 value8c = self->unk8c;
            s32 state2 = g_active_layer_mask;
            state = ~value8c;
            self->unk8c = value8c & state;
            g_active_layer_mask &= state;

            if (state2 != g_active_layer_mask)
            {
                g_layer_mask_changed = 1;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_15BCE0;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BCB0;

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
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** @brief Start with no packets and the battle's screen origin and scale. */
BattleClass15C350::BattleClass15C350()
{
    draw_flags = 0x400;
    packets[0] = 0;
    packets[1] = 0;
    BattleData* data = D_1B6468;
    unk98 = data->unk1c;
    unk9c = data->unk20;
    unka0 = data->unk24;
    unka4 = data->unk28;
    data = D_1B6468;
    unka8 = data->unk44;
    unkac = data->unk48;
    data = D_1B6468;
    unkb0 = data->unk4c;
    unkb4 = data->unk50;
    unkb8 = 0.0f;
    unkbc = 0;
    unkbd = 0;
    unkbe = 0;
    unkbf = 0;
    packet_index = 0;
}

/**
 * @brief Start the current packet's transfer on VIF1.
 * @param channel DMA channel number.
 */
void BattleClass15C3D0::submit_dma(u32 channel)
{
    dma_pending = 1;
    *(s32*)0x10009020 = packet_sizes[packet_index];
    *(s32*)0x10009010 = packet_addresses[packet_index];
    *(s32*)0x1000E010 = 2;
    *(s32*)0x10009000 = 0x101;
}

/**
 * @brief Finish the transfer.
 * @param channel DMA channel number.
 */
void BattleClass15C3D0::complete_dma(u32 channel)
{
    func_4D00B0(this);
}

/** @brief Queue the packet on the VIF1 DMA queue. */
void BattleClass15C3D0::render()
{
    resident_dma_queue_push((ResidentDmaQueue*)g_vif1_dma_queue, this);
}

struct Battle1FF0E0Object2;

struct Battle1FF0E0Object
{
    u8 unk00[0xBF];
    u8 unkbf;
    u8 unkc0[0x14];
    s32 unkd4[2];
    s32 unkdc[2];
    Battle1FF0E0Object2* unke4;
};

struct Battle1FF0E0Object2
{
    s32 unk00;
};

/**
 * @brief Close a packet and remember its address and size.
 * @param self Object that draws it.
 * @param value Packet.
 */
void func_001FF0E0(Battle1FF0E0Object* self, s32 value)
{
    s32 result = resident_packet_end_unmask_path3((ResidentPacket*)value);
    self->unke4->unk00 = (result - 2) | 0x51000000;
    self->unkd4[self->unkbf] = result;
    self->unkdc[self->unkbf] = resident_packet_get_address((void*)value);
}

struct Battle1FF150Object
{
    s64 unk00;
    u8 unk08[1];
};

struct Battle1FF150Object2
{
    s32 unk00;
    u8 unk04[4];
    u8 unk08[1];
};

struct Battle1FF150Object3
{
    u8 unk00[0xE4];
    s32 unke4;
};

/**
 * @brief Start a packet with a FLUSHA and a DIRECT code and remember its position.
 * @param self Object that draws it.
 * @param value Packet.
 */
void func_001FF150(Battle1FF150Object3* self, s32 value)
{
    Battle1FF150Object* target = (Battle1FF150Object*)resident_packet_reserve((ResidentPacket*)value, 0);
    Battle1FF150Object2* target2 = (Battle1FF150Object2*)target->unk08;
    target->unk00 = 0;
    self->unke4 = (s32)target2->unk04;
    target2->unk00 = 0x6008000;
    *(s64*)&target2->unk00 = 0;
    resident_packet_align_cursor((ResidentPacket*)value, (u8*)(s32)target + 0x10);
}

void func_001FF1C0(void* object) { func_4D00B0(object); }

struct Battle1FF1E0Object
{
    u8 unk00[0x64];
    s8 unk64;
    u8 unk65[0x2B];
    s32 unk90[12];
    u8 unkc0;
    u8 unkc1[0xF];
};

/**
 * @brief Submit the filled packet.
 * @param self Object.
 */
void func_001FF1E0(Battle1FF1E0Object* self)
{
    Battle1FF1E0Object* target = self;
    self->unk64 = 1;

    if (self != 0)
    {
        target++;
    }

    resident_packet_submit((ResidentPacket*)self->unk90[self->unkc0], (void*)target);
}

/** @brief Build the packet in pass one. */
BattleClass15C470::BattleClass15C470()
{
    build_pass = 1;
}

/** One party member's record as the status panel reads it. */
struct BattleStatusRecord
{
    u8 unk00[0x38];
    u8 unk38;
};

/** The battle's status panel, as far as its fields are known: one column for each of the three party members. */
class BattleStatusPanel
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

    virtual void func_slot74(s32 value0);

    virtual void func_slot78(s32 value0);

    u8 unk04[0x8C];
    LibPacketBuffer* packets[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x30];
    BattleActor* unkf0[3];
    LibCharacterRecord** unkfc;
    BattleStatusRecord** unk100;
    u8 unk104;
    u8 unk105[0x3];
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    float unk114;
    float unk118;
    float unk11c;
    float unk120;
    float unk124;
    float unk128;
    float unk12c;
    float unk130;
    float unk134;
    float unk138;
    float unk13c;
    float unk140;
    float unk144;
    float unk148;
    float unk14c[3][3];
    float unk170[3][3];
    float unk194[3];
    float unk1a0[3];
    float unk1ac[3];
    float unk1b8[3];
    float unk1c4;
    float unk1c8;
    float unk1cc;
    float unk1d0;
    float unk1d4;
    s64 unk1d8;
    s64 unk1e0;
    s64 unk1e8;
    s64 unk1f0;
    s64 unk1f8;
    s64 unk200;
    s64 unk208;
    s64 unk210;
    s32 unk218;
    s32 unk21c;
    s32 unk220;
    s32 unk224;
    s32 unk228[3];
    s32 unk234[3][3];
    s32 unk258;
    u8 unk25c;
    u8 unk25d;
    u8 unk25e;
    u8 unk25f;
    u8 unk260[3];
    u8 unk263[3];
};

/**
 * @brief Set a member's counter to 30.
 * @param self Status panel.
 * @param object Member.
 */
void func_001FF280(BattleStatusPanel* self, void* object)
{
    for (s32 i = 0; i < 3; i++)
    {
        if (self->unkf0[i] == (BattleActor*)object)
        {
            self->unk228[i] = 30;
            return;
        }
    }
}

struct Battle1FF2D0Object8;
struct Battle1FF2D0Object9;

struct Battle1FF2D0Object
{
    u8 unk00[0x68];
    Battle1FF2D0Object8* unk68;
};

struct Battle1FF2D0Object8
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
    u8 unk5a[0x32];
    Battle1FF2D0Object9* unk8c;
};

struct Battle1FF2D0Uv
{
    float s;
    float t;
};

struct Battle1FF2D0Color
{
    u32 color;
    float q;
};

struct Battle1FF2D0Object2
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    Battle1FF2D0Color unk18;
    Battle1FF2D0Uv unk20;
    s64 unk28;
    Battle1FF2D0Uv unk30;
    s64 unk38;
    u8 unk40[1];
};

struct Battle1FF2D0Object7
{
    u8 unk00[0x553];
    u8 unk553;
};

struct Battle1FF2D0Object9
{
    u8 unk00[0x4];
    BattleImageRegion* unk04;
};

extern u32 D_3DC150[];

float func_004CC690(float value0);

extern s32 D_3DC140[];

/**
 * @brief Write a colour with its alpha scaled, and the Q value after it.
 * @param out Receives both words.
 * @param color Packed colour.
 * @param alpha Alpha factor.
 */
static inline void set_color(u32* out, u32 color, float alpha)
{
    out[0] = scale_alpha(color, alpha);
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Draw a member's icon, which pulses in brightness.
 * @param self Status panel.
 * @param value Member.
 * @param value2 Packet.
 * @param value3 Actor whose kind selects the icon and its colour.
 */
void func_001FF2D0(BattleStatusPanel* self, s32 value, s32 value2, Battle1FF2D0Object7* value3)
{
    s32 offset = self->unk110 * value;
    Battle1FF2D0Object8* battle = ((Battle1FF2D0Object*)D_1B6468)->unk68;
    u16 value56 = battle->unk56;
    u16 value58 = battle->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)value2, (((u64)value58 << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)value2, (u64)value56 | 0x626C20000ULL | (u64)value58 << 37 | 0x600000000000000ULL);
    Battle1FF2D0Object2* packet = (Battle1FF2D0Object2*)resident_packet_reserve((ResidentPacket*)value2, 3);
    packet->unk00 = self->unk208;
    packet->unk08 = self->unk210;
    s32 kind = value3->unk553;
    u32 color = D_3DC150[kind];
    float factor = 1.0f + 0.2f * func_004CC690(self->unk138);
    scale_rgb_in_place(color, factor);
    packet->unk10 = 0x256;
    set_color((u32*)((s64*)packet + 3), color, 1.0f);
    BattleImageRegion* image = get_image(D_3DC140[kind]);
    float width = 1.7f * ((float)(u32)image->width * self->unka8);
    float drop = 1.0f;
    s32 x = (float)self->unk98 + (self->unka8 * (41.0f + (self->unk128 + (float)offset)) - 0.5f * width);
    s32 y = (float)self->unk9c + 0.5f * (55.0f + self->unk12c) * self->unkac - 1.0f;
    float* uv = (float*)((s64*)packet + 4);
    set_uv(uv, image->uv_start);
    packet->unk28 = (s64)(x << 4) | (s64)(y << 4) << 16 | (s64)0xFFF3ED << 32;
    float* uv2 = (float*)((s64*)packet + 6);
    set_uv(uv2, image->uv_end);
    packet->unk38 = (s64)(s32)(16.0f * ((float)x + width)) | (s64)(s32)(16.0f * ((float)y + drop * (0.5f * (float)(u32)image->height * self->unkac))) << 16 | (s64)0xFFF3ED << 32;
    resident_packet_align_cursor((ResidentPacket*)value2, (u8*)(s32)packet->unk40);
}

struct Battle1FF940Object16;
struct Battle1FF940Object17;

struct Battle1FF940Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
    u8 unk69c[0x280C];
    u8 unk2ea8;
};

struct Battle1FF940Object3
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x3C];
    float unk58;
    u8 unk5c[0xC];
    Battle1FF940Object16* unk68;
};

struct Battle1FF940Object16
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x89];
    Battle1FF940Object17* unk8c;
};

struct Battle1FF940Object17
{
    u8 unk00[0x4];
    BattleImageRegion* unk04;
};

extern u8 D_1B6050;
extern u32 D_1B6058;
extern u32 D_1B605C;
extern u8 D_1B6051;

/**
 * @brief Project a point with the battle camera's matrix.
 * @param out Receives the projected point.
 * @param point Point.
 * @param root Object that holds the matrix.
 */
static inline void project_point(void* out, const void* point, Battle1FF940Object3* root)
{
    vu0_load_matrix((void*)(root->unk18 + 0x120));
    vu0_start_microprogram_vf5(point);
    vu0_wait_microprogram();
    vu0_read_vf6(out);
}

void func_001FF940(BattleStatusPanel* self, s32 index, s32 value2)
{
    s32 last;
    u8* phase;
    float* fade;
    float* height;
    float* speed;
    s32 state;
    state = self->unk100[index]->unk38;
    phase = &self->unk263[index];
    last = self->unk260[index];
    fade = &self->unk194[index];
    height = &self->unk1a0[index];
    speed = &self->unk1ac[index];

    if (state != last)
    {
        Battle1FF940Object2* unit = (Battle1FF940Object2*)self->unkf0[index];
        unit->unk2ea8 = state;
        func_0028A6E0((Battle28A6E0Object*)unit);
        bool changed = false;

        if (state != 5 && last == 5)
        {
            changed = true;
        }
        else if (state == 5 && last != 5)
        {
            changed = true;
        }

        if (changed)
        {
            (*phase) = 1;
            (*height) = -30.0f;
            (*speed) = 5.0f;
            (*fade) = 0.0f;
        }
    }

    float step = ((Battle1FF940Object3*)D_1B6468)->unk58;

    if (((Battle1FF940Object3*)D_1B6468)->unk68->unk02 & 0x29)
    {
        step = 0.0f;
    }

    self->unk260[index] = state;
    s32 ticks = step;

    if ((*phase) == 0)
    {
        return;
    }

    switch ((*phase))
    {
        case 1:
            (*fade) += 0.084f * step;

            if ((*fade) > 1.0f)
            {
                (*fade) = 1.0f;
            }

            for (s32 i = 0; i < ticks; i++)
            {
                (*speed) -= 0.45f;

                if ((*speed) < 0.8f)
                {
                    (*speed) = 0.8f;
                }

                (*height) += (*speed);
            }

            if ((*height) > 0.0f)
            {
                (*height) = 0.0f;
                (*phase) = 2;
            }

            break;
        case 2:
            (*speed) += step;

            if ((*speed) >= 40.0f)
            {
                (*speed) = -5.0f;
                (*phase) = 3;
            }

            break;
        default:
            for (s32 i = 0; i < ticks; i++)
            {
                (*speed) += 0.8f;
                (*height) += (*speed);
            }

            (*fade) -= 0.06f * step;

            if ((*fade) < 0.0f)
            {
                (*fade) = 0.0f;
                (*phase) = 0;
            }

            break;
    }

    Battle1FF940Object3* root = ((Battle1FF940Object3*)D_1B6468);
    Battle1FF940Object2* unit = (Battle1FF940Object2*)self->unkf0[index];
    FieldVec4A position = unit->unk60;
    FieldVec4A screen;
    float size = ((Battle1FF940Object2*)self->unkf0[index])->unk698;
    position.y -= 0.4f * size;
    project_point(&screen, &position, root);
    float offset_x = screen.x - 2048.0f;
    float offset_y = screen.y - 2048.0f;

    if (!(offset_x <= 288.0f && !(offset_x < -288.0f) && offset_y <= 240.0f && !(offset_y < -240.0f)) || screen.z < 0.0f)
    {
        return;
    }

    s32 depth = 0xFFF221;
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)value2, 6);

    for (s32 pass = 0; pass < 2; pass++)
    {
        s32 shift_y;
        s32 shift_x;
        u32 color;
        s32 kind;
        float scale;
        float stretch;

        if (pass == 0)
        {
            if (state == 5)
            {
                scale = 1.15f;
                color = D_1B6058;
                kind = D_1B6050;
            }
            else
            {
                color = D_1B605C;
                kind = D_1B6051;
                scale = 1.4f;
            }

            shift_y = 0;
            stretch = 1.18f;
            shift_x = 0;
        }
        else
        {
            kind = 50;
            color = 0x807C7C7C;
            scale = 1.0f;
            shift_y = -14;
            shift_x = 1;
            stretch = 1.0f;
        }

        *packet++ = self->unk208;
        *packet++ = self->unk210;
        *packet++ = 0x256;
        u32* tint = (u32*)packet++;
        set_color(tint, color, (*fade) * self->unk118);
        BattleImageRegion* image = get_image(kind);
        float width = (float)(u32)image->width * scale;
        s32 x = shift_x + (s32)(screen.x - 0.5f * width * self->unka8);
        s32 y = shift_y + ((s32)screen.y + (s32)(*height));
        float* uv = (float*)packet++;
        set_uv(uv, image->uv_start);
        *packet++ = pack_position(x, y, depth);
        float* uv2 = (float*)packet++;
        set_uv(uv2, image->uv_end);
        *packet++ = (s64)depth << 32 | ((s64)(s32)(16.0f * ((float)x + width * self->unka8)) | (s64)(s32)(16.0f * ((float)y + stretch * (0.5f * (float)(u32)image->height * self->unkac))) << 16);
    }

    resident_packet_align_cursor((ResidentPacket*)value2, (u8*)(s32)packet);
}

struct Battle200120Object7;
struct Battle200120Object8;
struct Battle200120Object
{
    u8 unk00[0x58];
    float unk58;
    u8 unk5c[0xC];
    Battle200120Object7* unk68;
};

struct Battle200120Object7
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x89];
    Battle200120Object8* unk8c;
};

struct Battle200120Object8
{
    u8 unk00[0x4];
    BattleImageRegion* unk04;
};

struct Battle200120Packet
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
    u8 unk40[1];
};

/**
 * @brief Fade a member's icon in while its state is 5 and out otherwise, and draw it.
 * @param self Status panel.
 * @param value Member.
 * @param value2 Packet.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
void func_00200120(BattleStatusPanel* self, s32 value, s32 value2)
{
    float level = self->unk1b8[value];
    float step = ((Battle200120Object*)D_1B6468)->unk58;
    bool closing;

    if (((Battle200120Object*)D_1B6468)->unk68->unk02 & 0x29)
    {
        step = 0.0f;
    }

    if (self->unk100[value]->unk38 != 5)
    {
        level -= 0.1f * step;

        if (level < 0.0f)
        {
            self->unk1b8[value] = 0.0f;
            return;
        }

        closing = true;
    }
    else
    {
        level += 0.1f * step;

        if (level > 1.0f)
        {
            level = 1.0f;
        }

        closing = false;
    }

    self->unk1b8[value] = level;
    level *= self->unk11c;

    if (level > 0.0f)
    {
        float shade = 1.0f + 0.19f * func_004CC690(self->unk13c);
        s32 offset;
        u32 color = (u32)(128.0f * shade) | (u32)(96.0f * shade) << 8 | (u32)(48.0f * shade) << 16 | 0x80000000;
        offset = self->unk110 * value;
        Battle200120Packet* packet = (Battle200120Packet*)resident_packet_reserve((ResidentPacket*)value2, 3);
        packet->unk00 = self->unk208;
        packet->unk08 = self->unk210;
        packet->unk10 = 0x256;
        set_color((u32*)((s64*)packet + 3), color, level);
        s32 x = (float)self->unk98 + self->unka8 * (7.0f + self->unk128 + (float)offset);

        if (closing)
        {
            x += (12.0f - 12.0f * level);
        }
        else
        {
            x += (-12.0f + 12.0f * level);
        }

        s32 y = (float)self->unk9c + 0.5f * (61.0f + self->unk12c) * self->unkac - 1.0f;
        BattleImageRegion* image = get_image(31);
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, y, 0xFFF3ED);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position((float)x + (float)(u32)image->width * self->unka8, (float)y + 0.9f * (level * (0.5f * (float)(u32)image->height * self->unkac)), 0xFFF3ED);
        resident_packet_align_cursor((ResidentPacket*)value2, (u8*)(s32)packet->unk40);
    }
}
#pragma pop

struct Battle2007A0Packet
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
    u8 unk40[1];
};

u8 func_00290FD0(const BattleObjectB84* object);

/**
 * @brief Draw a member's icon that depends on func_00290FD0, lit when it holds and dimmed otherwise.
 * @param self Status panel.
 * @param value Member.
 * @param value2 Packet.
 */
void func_002007A0(BattleStatusPanel* self, s32 value, s32 value2)
{
    float level;
    u32 color;

    if (func_00290FD0((const BattleObjectB84*)(self->unkf0[value])))
    {
        level = 1.0f;
        color = 0x5A8032;
    }
    else
    {
        level = self->unk148;
        color = 0x605080;
    }

    level *= self->unk11c;

    if (level > 0.0f)
    {
        s32 offset = self->unk110 * value;
        Battle2007A0Packet* packet = (Battle2007A0Packet*)resident_packet_reserve((ResidentPacket*)value2, 3);
        u32 tint = 0x80000000;
        u32 shade = (u32)(128.0f * (0.35f + 0.65f * level));
        tint |= ((color & 0xFF) * shade) >> 7;
        tint |= (((color >> 8) & 0xFF) * shade) >> 7 << 8;
        tint |= (((color >> 16) & 0xFF) * shade) >> 7 << 16;
        packet->unk00 = self->unk208;
        packet->unk08 = self->unk210;
        packet->unk10 = 0x256;
        set_color((u32*)((s64*)packet + 3), tint, level);
        s32 x = (float)self->unk98 + self->unka8 * (7.0f + self->unk128 + (float)offset);
        s32 y = (float)self->unk9c + 0.5f * (58.0f + self->unk12c) * self->unkac;
        BattleImageRegion* image = get_image(33);
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, y, 0xFFF3ED);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position((float)x + (float)(u32)image->width * self->unka8, (float)y + 0.5f * (float)(u32)image->height * self->unkac, 0xFFF3ED);
        resident_packet_align_cursor((ResidentPacket*)value2, (u8*)(s32)packet->unk40);
    }
}

struct Battle200C90Object6
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
};

struct Battle200C90Object4
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    float unk1c;
    float unk20[2];
    s64 unk28;
    u32 unk30;
    float unk34;
    float unk38[2];
    s64 unk40;
    u32 unk48;
    float unk4c;
    float unk50[2];
    s64 unk58;
    u32 unk60;
    float unk64;
    float unk68[2];
    s64 unk70;
    s64 unk78;
    u8 unk80[1];
};

float func_004CC4D0(float value0);

/**
 * @brief Get the grey of a brightness.
 * @param level Brightness from zero to one.
 * @return The colour.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline u32 make_gray(float level)
{
    u32 shade = (u32)(128.0f * level);
    return (shade << 16 | (shade << 8 | shade)) | 0x80000000;
}

/**
 * @brief Write a texture corner in ST coordinates.
 * @param out Receives S and T.
 * @param u Column in sixteenths of a texel.
 * @param v Row in sixteenths of a texel, in the upper half.
 */
static inline void set_corner_uv(float* out, const u32& u, const u32& v)
{
    out[0] = 0.00024414f * (float)(((u & 0xFFFF) | (v & 0xFFFF0000)) & 0xFFFF);
    out[1] = 0.00024414f * (float)((((u & 0xFFFF) | (v & 0xFFFF0000)) >> 16) & 0xFFFF);
}

/**
 * @brief Find an image of the first image table of a battle state.
 * @param battle Battle state.
 * @param index Image index.
 * @return Texture region of the image.
 */
static inline BattleImageRegion* get_image(const BattleData* battle, s32 index)
{
    return &((BattleImageRegion*)battle->unk68->unk8c->unk04)[index];
}

void func_00200C90(BattleStatusPanel* self, s32 index, s32 buffer, Battle200C90Object6* actor)
{
    s32 flags = character_flags(actor->unkb84);

    if (flags & 0x7E)
    {
        s32 column = self->unk110 * index;

        for (s32 i = 0; i < 6; i++)
        {
            float offset_x;
            float offset_y;
            float level;
            float scale_x;
            float scale_y;
            float angle;
            s32 icon;
            bool visible;

            level = 1.0f;
            visible = false;
            scale_x = 0.85f;
            scale_y = 0.85f;
            angle = 0.0f;

            switch (i)
            {
                case 0:
                    if (flags & 2)
                    {
                        offset_y = 53.0f;

                        if (self->unk1c8 >= 3.0f)
                        {
                            offset_x = 14.0f;

                            if (self->unk1c8 >= 6.0f)
                            {
                                self->unk1c8 = 0.0f;
                            }
                        }
                        else
                        {
                            offset_x = 16.0f;
                        }

                        icon = 0x4D;
                        visible = true;
                    }

                    break;
                case 1:
                    if (flags & 4)
                    {
                        offset_x = 40.0f + 2.0f * func_004CC690(self->unk1c4);
                        offset_y = 53.0f + 2.0f * func_004CC4D0(self->unk1c4);
                        icon = 0x4B;
                        visible = true;
                    }

                    break;
                case 2:
                    if (flags & 0x20)
                    {
                        level = self->unk1cc;
                        icon = 0x4A;
                        offset_y = 53.0f;
                        offset_x = 64.0f;
                        visible = true;
                    }

                    break;
                case 3:
                    if (flags & 0x40)
                    {
                        scale_x = 1.0f;
                        scale_y = 1.0f;
                        offset_x = 10.0f;
                        offset_y = -6.0f + 3.0f * func_004CC690(self->unk1c4);
                        icon = 0x4F;
                        visible = true;
                    }

                    break;
                case 4:
                    if (flags & 0x10)
                    {
                        angle = -self->unk1d4;
                        offset_x = 41.0f;
                        offset_y = -6.0f;
                        icon = 0x4C;
                        visible = true;
                    }

                    break;
                case 5:
                    if (flags & 8)
                    {
                        scale_x = 0.8f + 0.15f * func_004CC690(self->unk1c4);
                        scale_y = scale_x;
                        offset_x = 66.0f;
                        offset_y = -6.0f;
                        icon = 0x4E;
                        visible = true;
                    }

                    break;
            }

            if (visible)
            {
                BattleImageRegion* image = get_image(D_1B6468, icon);
                u16 page = D_1B6468->unk68->unk56;
                u16 block = D_1B6468->unk68->unk58;
                resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
                resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37 | (u64)image->unk0c << 56);
                Battle200C90Object4* packet = (Battle200C90Object4*)resident_packet_reserve((ResidentPacket*)buffer, 7);
                packet->unk00 = self->unk1f8;
                packet->unk08 = self->unk200;
                packet->unk10 = 0x254;
                float x[4];
                float y[4];
                float width = scale_x * (float)(u32)image->width;
                float height = scale_y * (float)(u32)image->height;
                float left = self->unk98 + self->unka8 * (column + (self->unk128 + offset_x) - 0.5f * width);
                float top = self->unk9c + self->unkac * (0.5f * (self->unk12c + offset_y - 0.5f * height));
                width *= self->unka8;
                height *= 0.5f * self->unkac;
                float right = left + width;
                float bottom = top + height;
                x[0] = left;
                y[0] = top;
                x[1] = right;
                y[1] = top;
                x[2] = left;
                y[2] = bottom;
                x[3] = right;
                y[3] = bottom;

                if (angle != 0.0f)
                {
                    float sine = func_004CC690(angle);
                    float cosine = func_004CC4D0(angle);
                    float center_x = self->unk98 + self->unka8 * (column + (self->unk128 + offset_x));
                    float center_y = self->unk9c + self->unkac * (0.5f * (self->unk12c + offset_y));

                    for (s32 j = 0; j < 4; j++)
                    {
                        float dx = x[j] - center_x;
                        float dy = y[j] - center_y;
                        x[j] = center_x + (dx * cosine - dy * sine);
                        y[j] = center_y + (dx * sine + dy * cosine);
                    }
                }

                u32* out = &packet->unk18;
                u32 color = make_gray(level);
                out[0] = color;
                ((float*)out)[1] = 1.0f;
                float* uv = packet->unk20;
                set_uv(uv, image->uv_start);
                packet->unk28 = pack_position(x[0], y[0], 0xFFF3ED);
                packet->unk30 = color;
                packet->unk34 = 1.0f;
                float* uv2 = packet->unk38;
                set_corner_uv(uv2, image->uv_end, image->uv_start);
                packet->unk40 = pack_position(x[1], y[1], 0xFFF3ED);
                packet->unk48 = color;
                packet->unk4c = 1.0f;
                float* uv3 = packet->unk50;
                set_corner_uv(uv3, image->uv_start, image->uv_end);
                packet->unk58 = pack_position(x[2], y[2], 0xFFF3ED);
                packet->unk60 = color;
                packet->unk64 = 1.0f;
                float* uv4 = packet->unk68;
                set_uv(uv4, image->uv_end);
                packet->unk70 = pack_position(x[3], y[3], 0xFFF3ED);
                packet->unk78 = 0;
                resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet->unk80);
            }
        }
    }
}
#pragma pop

struct Battle2017B0Sprite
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

struct Battle290E00Object;

s32 func_00290E00(Battle290E00Object* self);

void func_002017B0(BattleStatusPanel* self, s32 index, s32 list)
{
    s32 offset = self->unk110 * index;
    Battle2017B0Sprite* packet = (Battle2017B0Sprite*)resident_packet_reserve((ResidentPacket*)list, 0x2D);
    float shift;
    float top;
    float scale_x;
    float scale_y;
    s32 origin_x = self->unk98;
    top = self->unk12c - 5.5f + 8.0f * (1.0f - self->unk11c);
    shift = self->unk128;
    scale_x = self->unka8;
    scale_y = self->unkac;
    s32 origin_y = self->unk9c;

    for (s32 i = 0; i < 3; i++)
    {
        LibCharacterRecord* record = self->unkfc[index];
        s32 value;
        u32 color;

        if (i == 0)
        {
            value = read_character_hp(record);
            value += 0x60C;

            if (value > 0x18CAB)
            {
                value = 0x18CAB;
            }

            value -= 0x60C;

            if (value < 0)
            {
                value = 0;
            }

            if (value <= 0)
            {
                color = 0x802C4490;
            }
            else if (func_00290E00((Battle290E00Object*)self->unkf0[index]) != 0)
            {
                color = 0x80207888;
            }
            else
            {
                color = 0x80808080;
            }
        }
        else if (i == 1)
        {
            value = read_character_mp(record);
            value += 0x27F;

            if (value > 0x1891E)
            {
                value = 0x1891E;
            }

            value -= 0x27F;

            if (value < 0)
            {
                value = 0;
            }

            float ratio = (float)value / (float)read_character_max_mp(record);

            if (value <= 0)
            {
                color = 0x802C4490;
            }
            else if (ratio < 0.3f)
            {
                color = 0x80207888;
            }
            else
            {
                color = 0x80808080;
            }
        }
        else
        {
            value = 0.0625f * record->scaled_fury;

            if (value > 100)
            {
                value = 100;
            }

            if (value < 0)
            {
                value = 0;
            }

            if (value <= 0)
            {
                color = 0x802C4490;
            }
            else if (value >= 100)
            {
                color = 0x80808080;
            }
            else
            {
                color = 0x80207888;
            }

            if (value <= 30)
            {
                float factor = 0.9f + 0.22f * func_004CC690(self->unk140);
                scale_rgb_in_place(color, factor);
            }
        }

        s8 text[16];
        func_0010D710(text, value, 0, 0x20);
        s32 length = func_0013CA60(text);
        float pen = 182.0f;
        const s64* tag = &self->unk208;

        if (i == 2)
        {
            color = scale_alpha(color, self->unk11c);
            BattleImageRegion* image = get_image(0x1E);
            float width = (float)(u32)image->width;
            float height = (float)(u32)image->height;
            pen -= width - 1.2f;
            packet->unk00 = tag[0];
            packet->unk08 = tag[1];
            packet->unk10 = 0x256;
            packet->unk18 = color;
            packet->unk1c = 1.0f;
            s32 x = (float)origin_x + scale_x * ((float)offset + (1.0f + shift + pen));
            s32 y = (float)origin_y + scale_y * ((3.0f + top + (float)(i * 24)) / 2.0f);
            float* uv = (float*)((s64*)packet + 4);
            set_uv(uv, image->uv_start);
            packet->unk28 = pack_fixed_position(x << 4, y << 4, 0xFFF3ED);
            float* uv2 = (float*)((s64*)packet + 6);
            set_uv(uv2, image->uv_end);
            packet->unk38 = pack_fixed_position((s32)(16.0f * ((float)x + width * scale_x)), (s32)(16.0f * ((float)y + height / 2.0f * scale_y)), 0xFFF3ED);
            packet++;
        }

        for (s32 j = 0; j < length; j++)
        {
            BattleImageRegion* image = get_image(text[length - 1 - j] - 0x1C);
            float width = (float)(u32)image->width;
            float height = (float)(u32)image->height;
            pen -= width - 1.2f;
            packet->unk00 = tag[0];
            packet->unk08 = tag[1];
            packet->unk10 = 0x256;
            packet->unk18 = color;
            packet->unk1c = 1.0f;
            s32 x = (float)origin_x + scale_x * ((float)offset + (shift + pen));
            s32 y = (float)origin_y + scale_y * (0.5f * (top - 1.0f + (float)(i * 24)));
            float* uv = (float*)((s64*)packet + 4);
            set_uv(uv, image->uv_start);
            packet->unk28 = pack_fixed_position(x << 4, y << 4, 0xFFF3ED);
            float* uv2 = (float*)((s64*)packet + 6);
            set_uv(uv2, image->uv_end);
            packet->unk38 = pack_fixed_position((s32)(16.0f * ((float)x + width * scale_x)), (s32)(16.0f * ((float)y + 0.5f * height * scale_y)), 0xFFF3ED);
            packet++;
        }
    }

    resident_packet_align_cursor((ResidentPacket*)list, (u8*)(s32)packet);
}

extern s16 D_1B6048[4];
extern u32 D_3DC100[];
extern u32 D_3DC110[][4];

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
void func_002024B0(BattleStatusPanel* self, s32 index, s32 list)
{
    s32 offset = self->unk110 * index;
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)list, 0x2D);
    float base_x = self->unk128;
    float base_y = self->unk12c - 5.5f + 8.0f * (1.0f - self->unk11c);
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    s32 origin_x = self->unk98;
    s32 origin_y = self->unk9c;

    for (s32 i = 0; i < 3; i++)
    {
        float alpha;
        s32 width;
        s32 height;

        if (i == 2)
        {
            alpha = self->unk11c;
        }
        else
        {
            alpha = 1.0f;
        }

        {
            packet[0] = self->unk1e8;
            packet[1] = self->unk1f0;
            packet[2] = 0x24C;
            s32 x = (s32)((float)origin_x + scale_x * (94.0f + base_x + (float)offset));
            width = (s32)(102.0f * scale_x);
            height = (s32)(4.0f * scale_y);
            s32 y = (s32)((float)origin_y + scale_y * ((16.0f + base_y + (float)(i * 24)) / 2.0f));
            *(u32*)(packet + 3) = (u32)(112.0f * alpha) << 24 | 0x101010;
            packet[4] = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[5] = (s64)(y * 16) << 16 | (s64)((x + width) * 16) | (s64)0xFFF3ED << 32;
            packet[6] = (s64)((x - 6) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[7] = (s64)((x - 6 + width) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        }

        {
            s32 x = (s32)((float)origin_x + scale_x * (92.0f + base_x + (float)offset));
            width = (s32)(103.0f * scale_x);
            s32 y = (s32)((float)origin_y + scale_y * ((13.0f + base_y + (float)(i * 24)) / 2.0f));
            height = (s32)(4.0f * scale_y);
            packet[8] = self->unk1e8;
            packet[9] = self->unk1f0;
            packet[10] = 0x24C;
            *(u32*)(packet + 11) = scale_alpha(D_3DC100[i], alpha);
            packet[12] = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[13] = (s64)(y * 16) << 16 | (s64)((x + width) * 16) | (s64)0xFFF3ED << 32;
            packet[14] = (s64)((x - 7) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[15] = (s64)((x - 7 + width) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        }

        packet[16] = self->unk1e8;
        packet[17] = self->unk1f0;
        s32 x = (s32)((float)origin_x + scale_x * (93.0f + base_x + (float)offset));
        s32 y = (s32)((float)origin_y + scale_y * ((14.0f + base_y + (float)(i * 24)) / 2.0f));
        height = (s32)(3.0f * scale_y);

        {
            width = (s32)self->unk14c[index][i];
            packet[18] = 0x24C;
            *(u32*)(packet + 19) = make_color(alpha, 0x838C0);
            packet[20] = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[21] = (s64)(y * 16) << 16 | (s64)((x + width) * 16) | (s64)0xFFF3ED << 32;
            packet[22] = (s64)((x - 6) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
            packet[23] = (s64)((x - 6 + width) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        }

        float glow = 1.0f;
        s32 x2 = (s32)((float)origin_x + scale_x * (93.0f + base_x + (float)offset));
        packet[24] = self->unk1d8;
        packet[25] = self->unk1e0;
        LibCharacterRecord* record = self->unkfc[index];
        s32 current;
        s32 maximum;

        if (i == 0)
        {
            current = character_hp(record);
            maximum = character_max_hp(record);
        }
        else if (i == 1)
        {
            current = character_mp(record);
            maximum = character_max_mp(record);
        }
        else
        {
            current = (s32)(0.0625f * record->scaled_fury);
            maximum = 100;

            if ((float)current <= 30.0f)
            {
                glow = 0.8f + 0.2f * func_004CC690(self->unk140);
            }
        }

        packet[26] = 0x24C;
        width = (s32)(98.0f * scale_x * (float)current / (float)maximum);
        *(u32*)(packet + 27) = scale_rgb(scale_alpha(D_3DC110[i][0], alpha), glow);
        packet[28] = (s64)(x2 * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
        *(u32*)(packet + 29) = scale_rgb(scale_alpha(D_3DC110[i][1], alpha), glow);
        packet[30] = (s64)(y * 16) << 16 | (s64)((x2 + width) * 16) | (s64)0xFFF3ED << 32;
        *(u32*)(packet + 31) = scale_rgb(scale_alpha(D_3DC110[i][2], alpha), glow);
        packet[32] = (s64)((x2 - 6) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        *(u32*)(packet + 33) = scale_rgb(scale_alpha(D_3DC110[i][3], alpha), glow);
        packet[34] = (s64)((x2 - 6 + width) * 16) | (s64)((y + height) * 16) << 16 | (s64)0xFFF3ED << 32;
        packet[35] = 0;
        packet += 36;
    }

    resident_packet_align_cursor((ResidentPacket*)list, (u8*)packet);
    u16 page = D_1B6468->unk68->unk56;
    u16 block = D_1B6468->unk68->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)list, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)list, (u64)page | 0x626C20000ULL | (u64)block << 37);
    packet = (s64*)resident_packet_reserve((ResidentPacket*)list, 9);

    for (s32 i = 0; i < 3; i++)
    {
        packet[0] = self->unk208;
        packet[1] = self->unk210;
        u32 color;

        if (i == 2)
        {
            color = make_color(self->unk11c, 0x808080);
        }
        else
        {
            color = 0x80808080;
        }

        packet[2] = 0x256;
        set_color((u32*)(packet + 3), color);
        BattleImageRegion* image = get_image(D_1B6048[i]);
        s32 x = (s32)((float)origin_x + scale_x * (80.0f + base_x + (float)offset));
        s32 y = (s32)((float)origin_y + scale_y * ((base_y + 23.5f * (float)i) / 2.0f));
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = (s64)(x * 16) | (s64)(y * 16) << 16 | (s64)0xFFF3ED << 32;
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = (s64)(s32)(16.0f * ((float)x + (float)(u32)image->width * scale_x)) | (s64)(s32)(16.0f * ((float)y + (float)(u32)image->height / 2.0f * scale_y)) << 16 | (s64)0xFFF3ED << 32;
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)list, (u8*)packet);
}
#pragma pop

struct Battle203B70Object2;

struct Battle203B70ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle203B70Object
{
    u8 unk00[0x2C];
    union
    {
        u8 unk2c;
        Battle203B70ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x37];
    s32 unk64;
    Battle203B70Object2* unk68;
    u8 unk6c[0x4];
    s32 unk70;
};

struct Battle203B70Object2
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x5];
    u8 unk08;
    u8 unk09[0x51];
    u16 unk5a;
    u16 unk5c;
};

struct Battle203B70Object3
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
};

struct Battle203B70Packet
{
    GsGifTag tag;
    s64 unk10;
    u32 unk18;
    float unk1c;
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
    u8 unk40[1];
};

s32 func_0010CC40(s32 value0, s32 value1);

/**
 * @brief Write a colour scaled by a brightness and a texture Q of one.
 * @param out Vertex colour.
 * @param color Colour.
 * @param level Brightness.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline void set_lit_color(u32* out, u32 color, float level)
{
    out[0] = scale_rgb(color, level);
    ((float*)out)[1] = 1.0f;
}

/**
 * @brief Pack the middle of a texel as a GS UV value.
 * @param u Column.
 * @param v Row.
 * @return The packed value.
 */
static inline s64 pack_uv(s32 u, s32 v)
{
    return ((u << 4) + 8) | ((v << 4) + 8) << 16;
}

void func_00203B70(BattleStatusPanel* self, s32 value, s32 value2, LibCharacterRecord* value3, s32 value4)
{
    s32 offset = self->unk110 * value;
    s32 fallen = character_flags(value3);
    fallen &= 1;
    Battle203B70Object2* battle = ((Battle203B70Object*)D_1B6468)->unk68;
    u16 page = battle->unk5a;
    u16 row = battle->unk5c;

    if (fallen != 0)
    {
        row += 12;
    }
    else
    {
        row += (u16)(value * 256 / 64);
    }

    resident_packet_set_tex0_2((ResidentPacket*)value2, (((u64)row << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)value2, (u64)page | 0x5E1B10000ULL | (u64)row << 37);
    Battle203B70Object3* packet = (Battle203B70Object3*)resident_packet_reserve((ResidentPacket*)value2, 16);
    s32 shake_x = 0;
    s32 shake_y = 0;

    if (self->unk228[value] > 0 && !(((Battle203B70Object*)D_1B6468)->unk68->unk02 & 0x29))
    {
        s32 range = self->unk228[value] * 8 / 30;
        shake_x = func_0010CC40(-range, range);
        shake_y = func_0010CC40(-range, range);
    }

    u32 back = 0x60060E18;
    u32 color;

    if (fallen != 0)
    {
        color = 0x805E706E;
        back = 0x6010141C;
    }
    else if (func_00290FD0((const BattleObjectB84*)((void*)self->unkf0[value])))
    {
        color = 0x4C807A78;
        back = 0x14000000;
    }
    else
    {
        color = 0x80808080;
    }

    s32 u = value * 72;
    s32 x, y, width, height;

    if (((Battle203B70Object*)D_1B6468)->unk68->unk08 & 1)
    {
        x = (float)shake_x + ((float)self->unk98 + self->unka8 * (12.0f + self->unk128 + (float)offset));
        y = (float)shake_y + ((float)self->unk9c + 0.5f * (self->unk12c - 10.0f) * self->unkac);
        width = 3.0f + 0.75f * (72.0f * self->unka8);
        height = 36.0f * self->unkac;
    }
    else
    {
        x = (float)shake_x + ((float)self->unk98 + self->unka8 * (5.0f + self->unk128 + (float)offset));
        y = (float)shake_y + ((float)self->unk9c + 0.5f * (self->unk12c - 8.0f) * self->unkac);
        width = 72.0f * self->unka8;
        height = 36.0f * self->unkac;
    }

    if (back != 0)
    {
        packet->unk00 = self->unk1e8;
        packet->unk08 = self->unk1f0;
        packet->unk10 = 0x24C;
        packet->unk18 = back;
        packet->unk20 = pack_position(x, y, 0xFFF3ED);
        packet->unk28 = (s64)(y << 4) << 16 | (s64)((x + width) << 4) | (s64)0xFFF3ED << 32;
        packet->unk30 = pack_position(x, y + height, 0xFFF3ED);
        packet->unk38 = pack_position(x + width, y + height, 0xFFF3ED);
        packet++;
    }

    float level;

    if (((Battle203B70Object*)D_1B6468)->unk2c_bits.bit7 == 0 && (((Battle203B70Object*)D_1B6468)->unk70 == value4 || (((Battle203B70Object*)D_1B6468)->unk64 & 9) == 9))
    {
        level = 0.82f + 0.25f * func_004CC690(self->unk114);
    }
    else
    {
        level = 1.0f;
    }

    self->unk108 = ((Battle203B70Object*)D_1B6468)->unk64 & 9;
    self->unk10c = ((Battle203B70Object*)D_1B6468)->unk70;
    Battle203B70Packet* image = (Battle203B70Packet*)packet;
    image->tag.tag = 0x6400000000000001;
    image->tag.registers = 0;
    image->tag.fields.register0 = GIF_REGISTER_PRIM;
    image->tag.fields.register1 = GIF_REGISTER_RGBAQ;
    image->tag.fields.register2 = GIF_REGISTER_UV;
    image->tag.fields.register3 = GIF_REGISTER_XYZ2;
    image->tag.fields.register4 = GIF_REGISTER_UV;
    image->tag.fields.register5 = GIF_REGISTER_XYZ2;
    image->unk10 = 0x356;
    set_lit_color((u32*)((s64*)image + 3), color, level);
    x += 2;
    y += 2;
    width -= 4;
    height -= 4;
    image->unk20 = pack_uv(u, 0);
    image->unk28 = pack_position(x, y, 0xFFF3ED);
    image->unk30 = pack_uv(u + 72, 72);
    image->unk38 = pack_position(x + width, y + height, 0xFFF3ED);
    resident_packet_align_cursor((ResidentPacket*)value2, (u8*)(s32)image->unk40);
}
#pragma pop

struct Battle204370Object
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    u32 unk28;
    u8 unk2c[0x4];
    s64 unk30;
    u32 unk38;
    u8 unk3c[0x4];
    s64 unk40;
    u32 unk48;
    u8 unk4c[0x4];
    s64 unk50;
    s64 unk58;
    u8 unk60[1];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Scale a color's alpha.
 * @param color Color to change.
 * @param alpha Scale, 30 for the full alpha.
 */
static inline void fade_color_by_ticks(u32& color, s32 alpha)
{
    u32 scaled = (color >> 0x18) & 0xFF;
    scaled = scaled * alpha / 30;
    color = scaled << 0x18 | (color & 0xFFFFFF);
}

/**
 * @brief Draw the background of a member's panel, coloured by its counter.
 * @param self Status panel.
 * @param index Member.
 * @param value2 Packet.
 */
void func_00204370(BattleStatusPanel* self, s32 index, s32 value2)
{
    if (self->unk11c >= 1.0f)
    {
        s32 offset = self->unk110 * index;
        Battle204370Object* packet = (Battle204370Object*)resident_packet_reserve((ResidentPacket*)value2, 6);
        packet->unk00 = self->unk1d8;
        packet->unk08 = self->unk1e0;
        s32 x = self->unk98 + self->unka8 * (self->unk128 + offset);
        s32 y = self->unk9c + (self->unk12c - 15.0f) / 2.0f * self->unkac;
        s32 width = 200.0f * self->unka8;
        s32 height = 46.0f * self->unkac;
        u32 colors[2];
        colors[0] = 0x580830C8;
        colors[1] = 0xC81040E0;

        for (s32 i = 0; i < 2; i++)
        {
            fade_color_by_ticks(colors[i], self->unk228[index]);
        }

        packet->unk10 = 0x24C;
        packet->unk18 = colors[0];
        packet->unk20 = pack_position(x, y, 0xFFF3EB);
        packet->unk28 = colors[0];
        packet->unk30 = (s64)(y << 4) << 0x10 | (s64)((x + width) << 4) | (s64)0xFFF3EB << 0x20;
        packet->unk38 = colors[1];
        packet->unk40 = pack_position(x, y + height, 0xFFF3EB);
        packet->unk48 = colors[1];
        packet->unk50 = pack_position(x + width, y + height, 0xFFF3EB);
        packet->unk58 = 0;
        resident_packet_align_cursor((ResidentPacket*)value2, (u8*)(s32)packet->unk60);
    }
}
#pragma pop

struct Battle2045B0Tag
{
    s64 unk00;
    s64 unk08;
};

struct Battle2045B0Object2
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    u32 unk28;
    u8 unk2c[0x4];
    s64 unk30;
    u32 unk38;
    u8 unk3c[0x4];
    s64 unk40;
    u32 unk48;
    u8 unk4c[0x4];
    s64 unk50;
    s64 unk58;
};

struct Battle2045B0Object3
{
    Battle2045B0Tag unk00;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
};

/**
 * @brief Pack a screen position as a GS XYZ2 value in front of everything.
 * @param x X in pixels.
 * @param y Y in pixels.
 * @return The packed value.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline s64 pack_position_yx(s32 x, s32 y)
{
    return (s64)(y << 4) << 16 | (s64)(x << 4) | (s64)0xFFF3E3 << 32;
}

/**
 * @brief Scale a colour's alpha.
 * @param color Colour to change.
 * @param alpha Scale in sixty-fourths.
 */
static inline void fade_color_fixed(u32& color, float alpha)
{
    color = (color & 0xFFFFFF) | ((color & 0xFF000000) >> 24) * (u32)alpha >> 6 << 24;
}

/**
 * @brief Draw the frame around the active member's panel, sliding it to the member's place.
 * @param self Status panel.
 * @param value Member.
 * @param value2 Packet.
 */
void func_002045B0(BattleStatusPanel* self, s32 value, s32 value2)
{
    if (self->unk11c >= 1.0f)
    {
        if (self->unk258 != D_1B6468->unk68->unk00)
        {
            self->unk130 = 0.0f;
        }

        self->unk258 = D_1B6468->unk68->unk00;
        s32 offset = self->unk110 * value;
        s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)value2, 12);

        if (!(D_1B6468->unk68->unk02 & 0x29))
        {
            float delta = (float)offset - self->unk134;
            delta = delta / (4.0f / (float)D_1B6468->unk58);
            self->unk134 += delta;
        }

        s32 x = self->unk98 + self->unka8 * (self->unk128 + self->unk134);
        s32 y = self->unk9c + (self->unk12c - 15.0f) / 2.0f * self->unkac;
        s32 width = 200.0f * self->unka8;
        s32 height = 46.0f * self->unkac;
        u32 colors[2];
        colors[0] = 0x20C05002;
        colors[1] = 0x78D0C808;

        for (s32 i = 0; i < 2; i++)
        {
            fade_color_fixed(colors[i], 52.0f + 28.0f * func_004CC690(self->unk130));
        }

        Battle2045B0Object2* quad = (Battle2045B0Object2*)packet;
        quad->unk00 = self->unk1d8;
        quad->unk08 = self->unk1e0;
        quad->unk10 = 0x24C;
        quad->unk18 = colors[0];
        quad->unk20 = pack_position(x, y, 0xFFF3E3);
        quad->unk28 = colors[0];
        quad->unk30 = pack_position_yx(x + width, y);
        quad->unk38 = colors[1];
        quad->unk40 = pack_position(x, y + height, 0xFFF3E3);
        quad->unk48 = colors[1];
        quad->unk50 = pack_position(x + width, y + height, 0xFFF3E3);
        quad->unk58 = 0;
        packet += 12;

        if (!(D_1B6468->unk68->unk02 & 0x29))
        {
            float step = D_1B6468->unk58;

            switch (self->unk25d)
            {
                case 0:
                    self->unk144 += 0.095f * step;

                    if (self->unk144 > 0.95f)
                    {
                        self->unk144 = 0.95f;
                        self->unk25d++;
                    }

                    break;
                case 1:
                    self->unk25c += (u8)(s32)step;

                    if (self->unk25c > 0x1C)
                    {
                        self->unk25c = 0;
                        self->unk25d++;
                    }

                    break;
                case 2:
                    self->unk144 -= 0.095f * step;

                    if (self->unk144 < 0.25f)
                    {
                        self->unk144 = 0.25f;
                        self->unk25d++;
                    }
                default:
                    self->unk25c += (u8)(s32)step;

                    if (self->unk25c > 0xF)
                    {
                        self->unk25c = 0;
                        self->unk25d = 0;
                    }

                    break;
            }
        }

        Battle2045B0Tag* tag = (Battle2045B0Tag*)&self->unk1e8;

        for (s32 j = 0; j < 4; j++)
        {
            Battle2045B0Object3* edge = (Battle2045B0Object3*)packet;
            edge->unk00 = *tag;
            edge->unk10 = 0x24C;
            float level = 0.21f + 0.75f * self->unk144;
            u32 color = (u32)(12.0f * level) | (u32)(168.0f * level) << 8 | (u32)(176.0f * level) << 16 | 0x80000000;
            edge->unk18 = scale_alpha(color, self->unk144);

            if (j == 0)
            {
                edge->unk20 = pack_position(x, y - 2, 0xFFF3E3);
                edge->unk28 = pack_position_yx(x + width, y - 2);
                edge->unk30 = pack_position(x, y, 0xFFF3E3);
                edge->unk38 = pack_position_yx(x + width, y);
                packet += 8;
            }
            else if (j == 1)
            {
                edge->unk20 = pack_position_yx(x + width, y);
                edge->unk28 = pack_position_yx(x + width + 2, y);
                edge->unk30 = pack_position(x + width, y + height, 0xFFF3E3);
                edge->unk38 = pack_position(x + width + 2, y + height, 0xFFF3E3);
                packet += 8;
            }
            else if (j == 2)
            {
                edge->unk20 = pack_position(x, y + height, 0xFFF3E3);
                edge->unk28 = pack_position(x + width, y + height, 0xFFF3E3);
                edge->unk30 = pack_position(x, y + height + 2, 0xFFF3E3);
                edge->unk38 = pack_position(x + width, y + height + 2, 0xFFF3E3);
                packet += 8;
            }
            else
            {
                edge->unk20 = pack_position(x - 2, y, 0xFFF3E3);
                edge->unk28 = pack_position(x, y, 0xFFF3E3);
                edge->unk30 = pack_position(x - 2, y + height, 0xFFF3E3);
                edge->unk38 = pack_position(x, y + height, 0xFFF3E3);
                packet += 8;
            }
        }

        resident_packet_align_cursor((ResidentPacket*)value2, (u8*)(s32)packet);
    }
}
#pragma pop

struct Battle204CA0Object8;

struct Battle204CA0Object
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle204CA0Object2
{
    GsGifTag tag;
    s64 unk10;
    s64 unk18;
    u8 unk20[1];
};

struct Battle204CA0Object4Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle204CA0Object4
{
    u8 unk00[0x2C];
    union
    {
        u8 unk2c;
        Battle204CA0Object4Bits2c unk2c_bits;
    };
    u8 unk2d[0x3B];
    Battle204CA0Object8* unk68;
};

struct Battle204CA0Object8Bits7
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle204CA0Object8
{
    u8 unk00;
    u8 unk01[0x6];
    union
    {
        u8 unk07;
        Battle204CA0Object8Bits7 unk07_bits;
    };
};

struct Battle204CA0Object5
{
    s16 unk00;
};

void func_002045B0(BattleStatusPanel* self, s32 value, s32 value2);

void func_00204370(BattleStatusPanel* self, s32 index, s32 value2);

void func_00203B70(BattleStatusPanel* self, s32 value, s32 value2, LibCharacterRecord* value3, s32 value4);

void func_00200C90(BattleStatusPanel* self, s32 index, s32 buffer, Battle200C90Object6* actor);

void func_002024B0(BattleStatusPanel* self, s32 index, s32 list);

void func_002017B0(BattleStatusPanel* self, s32 index, s32 list);

void func_002007A0(BattleStatusPanel* self, s32 value, s32 value2);

void func_00200120(BattleStatusPanel* self, s32 value, s32 value2);

void func_001FF2D0(BattleStatusPanel* self, s32 value, s32 value2, Battle1FF2D0Object7* value3);

void func_001FF940(BattleStatusPanel* self, s32 index, s32 value2);

/**
 * @brief Fill the current packet with the panels of all members.
 * @param self Status panel.
 */
void func_00204CA0(BattleStatusPanel* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle204CA0Object* target4 = (Battle204CA0Object*)self->packets[self->unkbf];
    target4->unk08 = target4->unk00 + 0x40;
    target4->unk0c = target4->unk08;
    self->func_slot74((s32)target4);
    target4->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)target4, *(s64*)0x4ED330);
    Battle204CA0Object* target3 = (Battle204CA0Object*)self->packets[self->unkbf];
    Battle204CA0Object2* target5 = (Battle204CA0Object2*)resident_packet_reserve((ResidentPacket*)target3, 2);
    target5->tag.tag = 0x1000000000000001;
    target5->tag.registers = 0;
    target5->tag.fields.register0 = GIF_REGISTER_AD;
    target5->unk10 = 0x5000D;
    target5->unk18 = 0x48;
    resident_packet_align_cursor((ResidentPacket*)target3, (u8*)(s32)target5->unk20);

    for (s32 i = 0; i < 3; i++)
    {
        BattleActor* target6 = self->unkf0[i];

        if (target6 != 0 && target6->unk558 == ((Battle204CA0Object4*)D_1B6468)->unk68->unk00 && ((Battle204CA0Object4*)D_1B6468)->unk2c_bits.bit7 == 0)
        {
            func_002045B0(self, i, (s32)target4);
            break;
        }
    }

    for (s32 j = 0; j < 3; j++)
    {
        Battle204CA0Object5* target = (Battle204CA0Object5*)self->unkfc[j];

        if (target->unk00 != 0)
        {
            if (self->unk228[j] > 0)
            {
                func_00204370(self, j, (s32)target4);
            }

            func_00203B70(self, j, (s32)target4, (LibCharacterRecord*)target, (s32)self->unkf0[j]);
            BattleActor* target2 = self->unkf0[j];

            if (target2 != 0)
            {
                func_00200C90(self, j, (s32)target4, (Battle200C90Object6*)target2);
            }

            func_002024B0(self, j, (s32)target4);
            func_002017B0(self, j, (s32)target4);

            if (((Battle204CA0Object4*)D_1B6468)->unk68->unk07_bits.bit6 != 0 && func_00291010(self->unkf0[j]) == 0)
            {
                func_002007A0(self, j, (s32)target4);
            }
            else if (((Battle204CA0Object4*)D_1B6468)->unk2c_bits.bit7 == 0)
            {
                func_00200120(self, j, (s32)target4);
            }

            if (((Battle204CA0Object4*)D_1B6468)->unk2c_bits.bit7 != 0)
            {
                func_001FF2D0(self, j, (s32)target4, (Battle1FF2D0Object7*)self->unkf0[j]);
            }

            func_001FF940(self, j, (s32)target4);
        }
    }

    self->func_slot78((s32)target4);
    self->unkbc[self->unkbf] = 1;
}

struct Battle204FA0Object4;
struct Battle204FA0Object3;
struct Battle204FA0Object
{
    u8 unk00[0x18];
    Battle204FA0Object3* unk18;
    u8 unk1c[0x3C];
    float unk58;
    u8 unk5c[0x8];
    s32 unk64;
    Battle204FA0Object4* unk68;
    u8 unk6c[0x4];
    s32 unk70;
};

struct Battle204FA0Object4Bits7
{
    u8 bit0 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle204FA0Object4
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02;
    u8 unk03[0x4];
    union
    {
        u8 unk07;
        Battle204FA0Object4Bits7 unk07_bits;
    };
};

struct Battle204FA0Object3
{
    u8 unk00[0x90];
    s32 unk90;
};

void func_00204CA0(BattleStatusPanel* self);

/**
 * @brief Get the battle's record at unk68.
 * @param battle Battle data.
 * @return The record.
 */
static inline Battle204FA0Object4* get_setup(const Battle204FA0Object* battle)
{
    return battle->unk68;
}

/** @brief Slide the panels in, keep them during the battle and slide them out again. */
void BattleClass15C500::update()
{
    BattleStatusPanel* self = (BattleStatusPanel*)this;
    float time = ((Battle204FA0Object*)D_1B6468)->unk58;
    s32 frames = time;
    u8 phase = ((Battle204FA0Object*)D_1B6468)->unk68->unk01;

    if (phase >= 6 && !(get_setup(((Battle204FA0Object*)D_1B6468))->unk07 & 7) && self->unk11c > 0.0f)
    {
        self->unk11c -= 0.03f * time;
        self->unk120 += 0.18f * time;

        if (self->unk120 > 6.0f)
        {
            self->unk120 = 6.0f;
        }

        if (self->unk11c < 0.0f)
        {
            self->unk11c = 0.0f;
        }
    }

    if (phase >= 8 && self->unk104 == 0)
    {
        self->unk104 = 1;
    }

    if (phase >= 9)
    {
        self->unkbe = 0;
        ((Battle204FA0Object*)D_1B6468)->unk18->unk90 = 0;
        func_004D65C0(self);
        self->func_slot10();
        return;
    }

    if (((Battle204FA0Object*)D_1B6468)->unk68->unk02 & 0x29)
    {
        time = 0.0f;
        frames = 0;
    }
    else
    {
        switch (self->unk218)
        {
            case 0:
                s32 wait = self->unk21c;

                wait += frames;

                if (wait > 15)
                {
                    self->unkbe = 1;
                    wait = 0;
                    self->unkb8 = 1.0f;
                    self->unk218++;
                }

                self->unk21c = wait;
                break;
            case 1:
                for (s32 i = 0; i < frames; i++)
                {
                    self->unk124 += 2.85f;

                    if (self->unk124 > -1.0f)
                    {
                        self->unk124 = -1.0f;
                    }

                    self->unk120 += self->unk124;
                }

                if (self->unk120 < 0.0f)
                {
                    self->unk120 = 0.0f;
                    self->unk218++;
                }

                self->unk12c = 354.0f + self->unk120;
                break;
            case 2:
                if (self->unk104 != 0)
                {
                    self->unk124 = 29.2f;
                    self->unk218++;
                }

                self->unk12c = 354.0f + self->unk120;
                break;
            case 3:
                self->unk118 -= 0.125f;

                if (self->unk118 < 0.0f)
                {
                    self->unk118 = 0.0f;
                }

                for (s32 i = 0; i < frames; i++)
                {
                    self->unk124 -= 2.9f;

                    if (self->unk124 < 2.0f)
                    {
                        self->unk124 = 2.0f;
                    }

                    self->unk120 += self->unk124;
                }

                if (self->unk120 > 120.0f)
                {
                    self->unk120 = 120.0f;
                    self->unk218++;
                }

                self->unk12c = 354.0f + self->unk120;
                break;
            default:
                self->unkbe = 0;
                ((Battle204FA0Object*)D_1B6468)->unk18->unk90 = 0;
                func_004D65C0(self);
                self->func_slot10();
                return;
        }
    }

    self->unk1d0 -= time;

    if (self->unk1cc == 1.0f && self->unk1d0 <= 0.0f)
    {
        self->unk1cc = 1.95f;
        self->unk1d0 = 75.0f;
    }

    self->unk130 += 0.065f * time;
    self->unk13c += 0.058f * time;
    self->unk138 += 0.078f * time;
    self->unk140 += 0.17f * time;
    self->unk114 += 0.14f * time;
    self->unk1c4 += 0.1f * time;
    self->unk1c8 += time;
    self->unk1d4 += 0.025f * time;

    if (self->unk1cc > 1.0f)
    {
        self->unk1cc -= 0.1f * time;
    }
    else
    {
        self->unk1cc = 1.0f;
    }

    if (self->unk10c != ((Battle204FA0Object*)D_1B6468)->unk70 || self->unk108 != (((Battle204FA0Object*)D_1B6468)->unk64 & 9))
    {
        self->unk114 = 5.0f;
    }

    if (self->unk130 > 500000.0f)
    {
        self->unk130 = 0.0f;
    }

    if (self->unk13c > 500000.0f)
    {
        self->unk13c = 0.0f;
    }

    if (self->unk138 > 500000.0f)
    {
        self->unk138 = 0.0f;
    }

    if (self->unk140 > 500000.0f)
    {
        self->unk140 = 0.0f;
    }

    if (self->unk1c4 > 500000.0f)
    {
        self->unk1c4 = 0.0f;
    }

    if (self->unk1c8 > 500000.0f)
    {
        self->unk1c8 = 0.0f;
    }

    if (self->unk1d4 > 400000.0f)
    {
        self->unk1d4 = 0.0f;
    }

    if (self->unk114 > 400000.0f)
    {
        self->unk114 = 0.0f;
    }

    for (s32 j = 0; j < 3; j++)
    {
        if (self->unkfc[j]->character_id != 0)
        {
            if (self->unk228[j] > 0)
            {
                s32 left = self->unk228[j] - frames;

                if (left < 0)
                {
                    left = 0;
                }

                self->unk228[j] = left;
            }

            for (s32 i = 0; i < 3; i++)
            {
                s32 delay = self->unk234[j][i];
                float shown = self->unk14c[j][i];
                float width = self->unk170[j][i];
                s32 current;
                s32 maximum;

                if (delay > 0)
                {
                    delay -= frames;

                    if (delay < 0)
                    {
                        delay = 0;
                    }
                }

                if (delay <= 0 && shown > 0.0f)
                {
                    shown -= 1.85f * time;

                    if (shown < 0.0f)
                    {
                        shown = 0.0f;
                    }
                }

                LibCharacterRecord* record = self->unkfc[j];

                if (i == 0)
                {
                    current = character_hp(record);
                    maximum = character_max_hp(record);
                }
                else if (i == 1)
                {
                    current = character_mp(record);
                    maximum = character_max_mp(record);
                }
                else
                {
                    current = 0.0625f * record->scaled_fury;
                    maximum = 100;
                }

                float target = 98.0f * self->unka8 * current / maximum;

                if (width != target)
                {
                    shown = width;
                    delay = 20;
                }

                self->unk234[j][i] = delay;
                self->unk14c[j][i] = shown;
                self->unk170[j][i] = target;
            }
        }
    }

    if (((Battle204FA0Object*)D_1B6468)->unk68->unk07_bits.bit6 && !(get_setup(((Battle204FA0Object*)D_1B6468))->unk02 & 0x29))
    {
        switch (self->unk25f)
        {
            case 0:
                self->unk148 += 0.125f * time;

                if (self->unk148 >= 1.0f)
                {
                    self->unk148 = 1.0f;
                    self->unk25f++;
                }

                break;
            case 1:
                self->unk25e += frames;

                if (self->unk25e > 20)
                {
                    self->unk25e = 0;
                    self->unk25f++;
                }

                break;
            case 2:
                self->unk148 -= 0.125f * time;

                if (self->unk148 <= 0.25f)
                {
                    self->unk148 = 0.25f;
                    self->unk25f++;
                }
            default:
                self->unk25e += frames;

                if (self->unk25e > 8)
                {
                    self->unk25e = 0;
                    self->unk25f = 0;
                }

                break;
        }
    }

    if (self->unkb8 > 0.0f)
    {
        func_00204CA0(self);
        self->unkbe = 1;
    }
    else
    {
        self->unkbe = 0;
    }
}

BattleClass15C500::~BattleClass15C500()
{
}

struct Battle205BD0Object13;
struct Battle205BD0Object4;
struct Battle205BD0Object5;
struct Battle205BD0Object14;
struct Battle205BD0Object6;
struct Battle205BD0Object7;
struct Battle205BD0Object15;

struct Battle205BD0Object10
{
    s32 unk00[3];
};

struct Battle205BD0Object11
{
    float unk00[3];
};

struct Battle205BD0Object12
{
    s32 unk00[3];
};

struct Battle205BD0Object9
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x22];
    LibPacketBuffer* unk90[2];
    u8 unk98[0x10];
    float unka8;
    u8 unkac[0x24];
    s32 unkd0;
    u8 unkd4[0x1C];
    s32 unkf0[3];
    Battle205BD0Object4* unkfc;
    Battle205BD0Object5* unk100;
    s8 unk104;
    u8 unk105;
    u8 unk106[0x2];
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    float unk114;
    float unk118;
    float unk11c;
    float unk120;
    float unk124;
    float unk128;
    float unk12c;
    s32 unk130;
    float unk134;
    s32 unk138;
    s32 unk13c;
    s32 unk140;
    float unk144;
    s32 unk148;
    Battle205BD0Object10 unk14c[3];
    Battle205BD0Object11 unk170[6];
    float unk1b8[3];
    float unk1c4;
    float unk1c8;
    float unk1cc;
    float unk1d0;
    float unk1d4;
    u8 unk1d8[16];
    u8 unk1e8[16];
    u8 unk1f8[16];
    u8 unk208[16];
    s32 unk218;
    s32 unk21c;
    s32 unk220;
    s32 unk224;
    s32 unk228[3];
    Battle205BD0Object12 unk234[3];
    s32 unk258;
    s8 unk25c;
    s8 unk25d;
    s8 unk25e;
    s8 unk25f;
    u8 unk260[3];
    s8 unk263[3];
};

struct Battle205BD0Object3Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle205BD0Object3Bits2d
{
    u8 bit0 : 3;
    u8 bit3 : 2;
    u8 bit5 : 2;
    u8 bit7 : 1;
};

struct Battle205BD0Object3
{
    u8 unk00[0x4];
    Battle205BD0Object6* unk04;
    u8 unk08[0x10];
    Battle205BD0Object13* unk18;
    u8 unk1c[0x10];
    union
    {
        u8 unk2c;
        Battle205BD0Object3Bits2c unk2c_bits;
    };
    union
    {
        u8 unk2d;
        Battle205BD0Object3Bits2d unk2d_bits;
    };
    u8 unk2e[0x3A];
    Battle205BD0Object14* unk68;
};

struct Battle205BD0Object13
{
    u8 unk00[0x1C];
    u8 unk1c[12];
    u8 unk28[72];
    Battle205BD0Object7* unk70;
};

struct Battle205BD0Object4
{
    LibCharacterRecord* unk00[1];
};

struct Battle205BD0Object5
{
    Battle205BD0Object15* unk00[1];
};

struct Battle205BD0Object14
{
    u8 unk00;
};

struct Battle205BD0Object6
{
    u8 unk00[0x26];
    u8 unk26;
    u8 unk27[0x7D];
    u16 unka4;
    u16 unka6;
};

struct Battle205BD0Object7
{
    u8 unk00[0x78];
    s32 unk78[11];
};

struct Battle205BD0Object15
{
    u8 unk00[0x38];
    u8 unk38;
};

void func_001F28C0(GsGifTag* tag);

void func_001F2610(GsGifTag* tag);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Read the first byte of a checked block.
 * @param block The block.
 * @return The byte, or zero for a failed checksum.
 */
static inline s32 get_count(Battle205BD0Object6* block)
{
    if (block->unka4 != func_00457470(block->unka6, &block->unk26, (u8*)&block->unka4 - &block->unk26))
    {
        return 0;
    }

    return block->unk26;
}

/** @brief Create the packets and set the bars of every member from the current HP, MP and fury. */
BattleClass15C500::BattleClass15C500()
{
    Battle205BD0Object9* self = (Battle205BD0Object9*)this;
    type_id = 0x4003;
    self->unk218 = 0;
    self->unk21c = 0;
    self->unk220 = 0;
    self->unk224 = 0;
    create_packets(self->unk90, 0x31E);
    func_001F27E0((GsGifTag*)self->unk1d8);
    func_001F28C0((GsGifTag*)self->unk1e8);
    func_001F2610((GsGifTag*)((s32)self->unk1f8));
    func_001F2740((GsGifTag*)self->unk208);
    self->unkfc = (Battle205BD0Object4*)((Battle205BD0Object3*)D_1B6468)->unk18->unk1c;
    self->unk100 = (Battle205BD0Object5*)((Battle205BD0Object3*)D_1B6468)->unk18->unk28;
    self->unk118 = 1.0f;
    self->unk11c = 1.0f;
    self->unk120 = 126.0f;
    self->unk124 = -28.0f;
    self->unk12c = 354.0f + self->unk120;

    if (((Battle205BD0Object3*)D_1B6468)->unk2c_bits.bit7 != 0 && ((Battle205BD0Object3*)D_1B6468)->unk2d_bits.bit3 + ((Battle205BD0Object3*)D_1B6468)->unk2d_bits.bit5 < 3)
    {
        self->unk110 = 250;
        self->unk128 = 95.0f;
    }
    else
    {
        self->unk110 = 204;
        self->unk128 = 15.0f;
    }

    self->unk130 = 0;
    self->unk138 = 0;
    self->unk13c = 0;
    self->unk140 = 0;
    self->unk148 = 0;
    self->unk258 = ((Battle205BD0Object3*)D_1B6468)->unk68->unk00;
    self->unk104 = 0;
    self->unk105 = get_count(((Battle205BD0Object3*)D_1B6468)->unk04);
    s32 count;
    s32 j;
    s32 i;
    s32 current;
    s32 maximum;
    LibCharacterRecord* record;
    Battle205BD0Object7* group;
    count = 0;
    group = ((Battle205BD0Object3*)D_1B6468)->unk18->unk70;

    for (j = 0; j < 3; j++)
    {
        if (self->unkfc->unk00[j]->character_id != 0)
        {
            self->unkf0[j] = group->unk78[count];

            for (i = 0; i < 3; i++)
            {
                record = self->unkfc->unk00[j];

                if (i == 0)
                {
                    current = character_hp(record);
                    maximum = character_max_hp(record);
                }
                else if (i == 1)
                {
                    current = character_mp(record);
                    maximum = character_max_mp(record);
                }
                else
                {
                    current = 0.0625f * record->scaled_fury;
                    maximum = 100;
                }

                self->unk228[j] = 0;
                self->unk234[j].unk00[i] = 0;
                self->unk14c[j].unk00[i] = 0;
                self->unk170[j].unk00[i] = 98.0f * self->unka8 * current / maximum;
            }

            self->unk260[j] = self->unk100->unk00[j]->unk38;
            self->unk263[j] = 0;

            if (count == ((Battle205BD0Object3*)D_1B6468)->unk68->unk00)
            {
                self->unk134 = self->unk110 * j;
                self->unk258 = count;
            }

            count++;
        }
        else
        {
            self->unkf0[j] = 0;
        }

        self->unk1b8[j] = 0.0f;
    }

    self->unk25c = 0;
    self->unk25d = 0;
    self->unk25e = 0;
    self->unk25f = 0;
    self->unk144 = 0.5f;
    self->unk1c4 = 0.0f;
    self->unk1c8 = 0.0f;
    self->unk1cc = 1.0f;
    self->unk1d0 = 0.0f;
    self->unk1d4 = 0.0f;
    self->unk108 = 0;
    self->unk10c = 0;
    self->unk114 = 0.0f;
}
#pragma pop

/** @brief Destroy the object; its base deletes the packet buffers. */
struct Battle206230Object4;
struct Battle206230Object10;

struct Battle206230Object11
{
    u8 unk00[0x90];
    Battle206230Object4* unk90[6];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[0x34];
    float unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    u8 unk110[0x4];
    float unk114;
    u8 unk118[0x4];
    Battle206230Object10* unk11c;
    u8 unk120;
};

struct Battle206230Object4
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle206230Object6
{
    u8 unk00[0x78];
    Battle206230Object10* unk78[11];
};

struct Battle206230Object10
{
    u8 unk00[0x60];
    float unk60;
    u8 unk64[0x4];
    float unk68;
};
extern const s64 D_4ED330;

/**
 * @brief Start a packet buffer again.
 * @param buffer Buffer.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline void reset_buffer(Battle206230Object4* buffer)
{
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
}

/**
 * @brief Exchange two entries.
 * @param first First entry.
 * @param second Second entry.
 */
static inline void swap_entries(Battle206230Object10*& first, Battle206230Object10*& second)
{
    Battle206230Object10* entry = first;
    first = second;
    second = entry;
}

/**
 * @brief Draw a rectangle a little larger than an area.
 * @param buffer Packet buffer.
 * @param x Left.
 * @param y Top.
 * @param width Width.
 * @param height Height.
 * @param scale_x Horizontal screen scale.
 * @param scale_y Vertical screen scale.
 * @param color Colour.
 */
static inline void draw_outline(Battle206230Object4* buffer, s32 x, s32 y, s32 width, s32 height, float scale_x, float scale_y, u32 color)
{
    s32 left = (float)x - 2.0f * scale_x;
    s32 top = (float)y - scale_y;
    resident_packet_add_rectangle((ResidentPacket*)buffer, left, top, left + (s32)((float)width + 5.0f * scale_x), top + (s32)((float)height + 2.5f * scale_y), 0xFFF37F, color);
}

void func_00206230(Battle206230Object11* self, s32 index)
{
    if (D_1B6468->unk2c_bits.bit7)
    {
        self->unk11c = 0;
    }

    self->unkbc[index] = 0;
    s32 width;
    s32 height;
    s32 x;
    s32 y;
    float scale_x;
    float scale_y;
    float right;
    scale_x = self->unka8;
    scale_y = self->unkac;

    if (D_1B6468->unk68->unk08_bits.bit5)
    {
        right = 602.0f + 0.165f * self->unk10c;
    }
    else
    {
        right = 602.0f + self->unk114;
    }

    float top = 14.0f + 0.5f * self->unk10c;
    float left = 12.0f + self->unkf4;
    height = (6.0f + self->unkf8) * scale_y;
    Battle206230Object4* buffer = self->unk90[index];
    reset_buffer(buffer);
    x = scale_x * (right - left);
    y = top * scale_y;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, D_4ED330);
    width = left * scale_x;
    s32 x1 = x + width;
    s32 x2 = x1 + 1;
    resident_packet_add_rectangle((ResidentPacket*)buffer, x - 1, y - 2, x2, y, 0xFFF37F, (u32)(88.0f * self->unkb8) << 24 | 0xE0A04);
    s32 y1 = y + height;
    s32 y2 = y1 + 1;
    resident_packet_add_rectangle((ResidentPacket*)buffer, x1, y - 1, x1 + 2, y2, 0xFFF37F, (u32)(88.0f * self->unkb8) << 24 | 0xE0A04);
    resident_packet_add_rectangle((ResidentPacket*)buffer, x - 1, y1, x2, y1 + 2, 0xFFF37F, (u32)(88.0f * self->unkb8) << 24 | 0xE0A04);
    resident_packet_add_rectangle((ResidentPacket*)buffer, x - 2, y - 1, x, y2, 0xFFF37F, (u32)(88.0f * self->unkb8) << 24 | 0xE0A04);
    resident_packet_add_rectangle((ResidentPacket*)buffer, x, y, x1, y1, 0xFFF37F, (u32)(64.0f * self->unkb8) << 24 | 0xC120A);
    Battle206230Object10* focus = 0;
    s32 selected = -1;
    s32 focused = -1;
    s32 count = 0;
    Battle206230Object6* group = (Battle206230Object6*)D_1B6468->unk18->unk70;
    Battle206230Object10* entries[11];

    for (s32 i = 0; i < 11; i++)
    {
        Battle206230Object10* entry = group->unk78[i];

        if (entry != 0 && !func_00290FD0((const BattleObjectB84*)entry) && (func_0028FDF0((BattleActor*)entry, 0) == 0 || !func_00291010((BattleActor*)entry)))
        {
            if (self->unk11c == entry)
            {
                selected = count;
            }

            if (!D_1B6468->unk2c_bits.bit7 && i == D_1B6468->unk68->unk00)
            {
                focused = count;
                focus = entry;
            }

            entries[count] = entry;
            count++;
        }
    }

    if (selected == -1)
    {
        if (focused != -1)
        {
            swap_entries(entries[0], entries[focused]);
        }
    }
    else if (selected == focused)
    {
        swap_entries(entries[0], entries[focused]);
    }
    else
    {
        if (focused != -1)
        {
            Battle206230Object10** slot = &entries[focused];
            Battle206230Object10* entry = entries[0];
            entries[0] = *slot;
            *slot = entry;
        }

        Battle206230Object10** slot = &entries[selected];
        Battle206230Object10* entry = entries[0];
        entries[0] = *slot;
        *slot = entry;
    }

    u32 alpha = (u32)(128.0f * self->unkb8);

    for (s32 i = count - 1; i >= 0; i--)
    {
        Battle206230Object10* entry = entries[i];
        x = scale_x * (right - self->unkf4 - 3.0f - 6.0f + self->unkf4 * (entry->unk60 - self->unk104) / self->unkfc);
        y = scale_y * (3.0f + (top - 1.5f) + self->unkf8 * (self->unk108 - entry->unk68) / self->unk100);
        width = 6.0f * scale_x;
        height = 3.0f * scale_y;

        if (entry == focus && entry != self->unk11c)
        {
            u32 color;
            float level;

            if (selected == -1)
            {
                color = 0xA0A0A0;
                level = 128.0f + 56.0f * func_004CC690(self->unkf0);
            }
            else
            {
                color = 0x888888;
                level = 100.0f + 56.0f * func_004CC690(self->unkf0);
            }

            color |= ((u32)level * alpha >> 7) << 24;
            draw_outline(buffer, x, y, width, height, scale_x, scale_y, color);
        }

        bool marked = false;

        if (entry == self->unk11c)
        {
            marked = true;
        }
        else if (self->unk120)
        {
            if ((self->unk120 & 1) && func_0028FDF0((BattleActor*)entry, 0) == 0)
            {
                marked = true;
            }
            else if ((self->unk120 & 2) && func_0028FDF0((BattleActor*)entry, 0) == 1)
            {
                marked = true;
            }
        }

        if (marked)
        {
            u32 color = 0x60BAC4;
            float level = 128.0f + 56.0f * func_004CC690(self->unkf0);
            color |= ((u32)level * alpha >> 7) << 24;
            draw_outline(buffer, x, y, width, height, scale_x, scale_y, color);
        }

        u32 color;

        if (func_0028FDF0((BattleActor*)entry, 0) == 0)
        {
            if (func_00291010((BattleActor*)entry))
            {
                color = 0xA85018;
            }
            else if (func_00290E00((Battle290E00Object*)entry))
            {
                color = 0x30A0B8;
            }
            else
            {
                color = 0xF89030;
            }
        }
        else
        {
            color = 0x142CD0;
        }

        color |= alpha << 24;
        resident_packet_add_rectangle((ResidentPacket*)buffer, x, y, x + width, y + height, 0xFFF37F, color);
    }

    self->unkbc[index] = 1;
}
#pragma pop

struct Battle206CB0Object3;

struct Battle206CB0Object
{
    u8 unk00[0x58];
    float unk58;
    u8 unk5c[0xC];
    Battle206CB0Object3* unk68;
};

struct Battle206CB0Object3Bits7
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle206CB0Object3
{
    u8 unk00[0x2];
    u8 unk02;
    u8 unk03[0x4];
    union
    {
        u8 unk07;
        Battle206CB0Object3Bits7 unk07_bits;
    };
};

class Battle206CB0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0xB4];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x20];
    s32 unke0;
    s32 unke4;
    u8 unke8[0x8];
    float unkf0;
    u8 unkf4[0x18];
    float unk10c;
    u8 unk110[0x11];
    u8 unk121;
};

void func_00206230(Battle206230Object11* self, s32 index);

/**
 * @brief Fade the object in, draw it and fade it out when it's no longer wanted.
 * @param self Object.
 */
void func_00206CB0(Battle206CB0Object2* self)
{
    float step = ((Battle206CB0Object*)D_1B6468)->unk58;

    if (!(((Battle206CB0Object*)D_1B6468)->unk68->unk02 & 0x29))
    {
        switch (self->unke0)
        {
            case 0:
            {
                s32 time = self->unke4;
                time += (s32)step;

                if (time > 15)
                {
                    self->unkbe = 1;
                    time = 0;
                    self->unke0++;
                }

                self->unke4 = time;
                break;
            }
            case 1:
                self->unkb8 += 0.04f * step;

                if (self->unkb8 > 1.0f)
                {
                    self->unkb8 = 1.0f;
                    self->unke0++;
                }

                break;
            case 2:
                if (self->unk121 != 0)
                {
                    self->unke0++;
                }

                break;
            case 3:
                self->unkb8 -= 0.03f * step;

                if (self->unkb8 < 0.0f)
                {
                    self->unkb8 = 0.0f;
                    self->unke0++;
                }

                break;
            default:
                self->unkbe = 0;
                func_004D65C0(self);
                self->func_slot10();
                return;
        }

        self->unk10c = func_001FED80(self, 3.0f, self->unk10c, ((Battle206CB0Object*)D_1B6468)->unk68->unk07_bits.bit7 != 0 ? 106.0f : 0.0f);
        self->unkf0 += 0.125f * step;

        if (self->unkf0 > 50000.0f)
        {
            self->unkf0 = 0.0f;
        }
    }

    if (self->unkb8 > 0.0f)
    {
        func_00206230((Battle206230Object11*)self, self->unkbf);
        self->unkbe = 1;
    }
    else
    {
        self->unkbe = 0;
    }
}

struct Battle206EE0Object6;
struct Battle206EE0Object8;
struct Battle206EE0Object4;
struct Battle206EE0Object7;

struct Battle206EE0Object5
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x22];
    LibPacketBuffer* unk90[2];
    u8 unk98[0x14];
    float unkac;
    u8 unkb0[0x20];
    s32 unkd0;
    u8 unkd4[0xC];
    s32 unke0;
    s32 unke4;
    s32 unke8;
    s32 unkec;
    s32 unkf0;
    float unkf4;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
    float unk108;
    float unk10c;
    float unk110;
    float unk114;
    float unk118;
    s32 unk11c;
    s8 unk120;
    s8 unk121;
};

struct Battle206EE0Object3
{
    u8 unk00[0x18];
    Battle206EE0Object6* unk18;
    u8 unk1c[0x4C];
    Battle206EE0Object7* unk68;
};

struct Battle206EE0Object6
{
    u8 unk00[0x6C];
    Battle206EE0Object8* unk6c;
};

struct Battle206EE0Object8
{
    u8 unk00[0x78];
    Battle206EE0Object4* unk78;
};

struct Battle206EE0Object4
{
    u8 unk00[0x1B4];
    float unk1b4;
    float unk1b8;
    float unk1bc;
    float unk1c0;
};

struct Battle206EE0Object7Bits8
{
    u8 bit0 : 5;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle206EE0Object7
{
    u8 unk00[0x8];
    union
    {
        u8 unk08;
        Battle206EE0Object7Bits8 unk08_bits;
    };
};

/** @brief Create the packets and take the scale from the model's bounds. */
BattleClass15C5A0::BattleClass15C5A0() : BattleClass15C470(1)
{
    Battle206EE0Object5* self = (Battle206EE0Object5*)this;
    type_id = 0x4002;
    self->unke0 = 0;
    self->unke4 = 0;
    self->unke8 = 0;
    self->unkec = 0;
    create_packets(self->unk90, 0x9E);
    self->unk121 = 0;
    self->unkf0 = 0;
    Battle206EE0Object4* target3 = ((Battle206EE0Object3*)D_1B6468)->unk18->unk6c->unk78;
    self->unk104 = target3->unk1b4;
    self->unk108 = target3->unk1c0;
    float scale2;
    float scale;
    float right;
    float left;
    float bottom;
    float top;
    right = target3->unk1b8;
    left = target3->unk1b4;
    bottom = target3->unk1c0;
    top = target3->unk1bc;
    scale = bottom - top;
    self->unk118 = self->unkac;
    scale2 = right - left;

    if (((Battle206EE0Object3*)D_1B6468)->unk68->unk08 & 1)
    {
        self->unkf4 = 0.75f * (0.015f * scale2);
        self->unkf8 = 0.5f * (0.015f * scale);
    }
    else
    {
        self->unkf4 = 0.015f * scale2;
        self->unkf8 = 0.5f * (0.015f * scale);
    }

    self->unkfc = scale2;
    self->unk100 = scale;
    self->unk10c = 0;
    self->unk110 = 0;

    if (((Battle206EE0Object3*)D_1B6468)->unk68->unk08_bits.bit5 != 0)
    {
        self->unk114 = 0.0f;
    }
    else
    {
        self->unk114 = 17.0f;
    }

    self->unk11c = 0;
    self->unk120 = 0;
}

struct Battle207100Buffer
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle207100Owner
{
    u8 unk00[0x90];
    Battle207100Buffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x28];
    u8 unke8[0x4];
    float unkec;
    float unkf0;
    u8 unkf4[0x8];
    float unkfc;
    float unk100;
    u8 unk104[0x4];
    s64 unk108;
    s64 unk110;
    s64 unk118;
    s64 unk120;
    s8 unk128;
    u8 unk129;
};

struct Battle207100Gradient
{
    u32 unk00;
    u32 unk04;
    u32 unk08;
    u32 unk0c;
};

extern Battle207100Gradient D_3DC0E0[];
extern u8 D_1B6034[4];
extern u8 D_1B6038[8];
extern u32 D_1B6040[2];

void func_00207100(Battle207100Owner* self)
{
    self->unkbc[self->unkbf] = 0;
    Battle207100Buffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, (s64)(*(s64*)0x4ED330));
    u16 page = D_1B6468->unk68->unk56;
    u16 block = D_1B6468->unk68->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s32 side = self->unk128 == 0;
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 0xE);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    s32 x = (float)self->unk98 + scale_x * (320.0f + (self->unkfc + self->unkec));
    s32 y = (float)self->unk9c + scale_y * (0.5f * (224.0f + (self->unk100 + self->unkf0)));
    packet[0] = self->unk108;
    packet[1] = self->unk110;
    s32 bar_y = (float)y + 4.5f * scale_y;
    float top_width;
    float bottom_width;

    if (self->unk128 >= 0)
    {
        top_width = 170.0f;
        bottom_width = 160.0f;
    }
    else
    {
        top_width = 150.0f;
        bottom_width = 140.0f;
    }

    packet[2] = 0x24C;
    *(u32*)(packet + 3) = scale_alpha(D_3DC0E0[side].unk00, alpha);
    packet[4] = pack_fixed_position(x << 4, bar_y << 4, 0xFFF37F);
    *(u32*)(packet + 5) = scale_alpha(D_3DC0E0[side].unk04, alpha);
    packet[6] = pack_fixed_position((s32)(16.0f * ((float)x + top_width * scale_x)), bar_y << 4, 0xFFF37F);
    *(u32*)(packet + 7) = scale_alpha(D_3DC0E0[side].unk08, alpha);
    s32 bottom = (s32)(16.0f * ((float)bar_y + 0.5f * (9.0f * scale_y)));
    packet[8] = pack_fixed_position(x << 4, bottom, 0xFFF37F);
    *(u32*)(packet + 9) = scale_alpha(D_3DC0E0[side].unk0c, alpha);
    packet[10] = pack_fixed_position((s32)(16.0f * ((float)x + bottom_width * scale_x)), bottom, 0xFFF37F);
    packet[11] = 0;
    packet += 12;

    if (self->unk128 >= 0)
    {
        packet[0] = self->unk118;
        packet[1] = self->unk120;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, scale_alpha(0x80808080, alpha));
        BattleImageRegion* image = get_image(D_1B6034[self->unk128]);
        float width = (float)(u32)image->width * scale_x;
        s32 left = (float)x + 29.0f * scale_x - 0.5f * width;
        s32 top = (float)y + scale_y;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_fixed_position(left << 4, top << 4, 0xFFF37F);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        s64 low = (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16;
        s64 right = (s64)(s32)(16.0f * ((float)left + width));
        packet[7] = right | low | (s64)0xFFF37F << 32;
        packet += 8;
    }

    {
        packet[0] = self->unk118;
        packet[1] = self->unk120;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, scale_alpha(0x80808080, alpha));
        BattleImageRegion* image = get_image(12);
        s32 left;

        if (self->unk128 <= -1)
        {
            left = (float)x + 16.0f * scale_x;
        }
        else
        {
            left = (float)x + 40.0f * scale_x;
        }

        s32 top = (float)y + 1.5f * scale_y;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_fixed_position(left << 4, top << 4, 0xFFF37F);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        s64 low = (s64)(s32)(16.0f * ((float)top + 0.5f * (float)(u32)image->height * scale_y)) << 16;
        s64 right = (s64)(s32)(16.0f * ((float)left + (float)(u32)image->width * scale_x));
        packet[7] = right | low | (s64)0xFFF37F << 32;
        packet += 8;
    }

    if (self->unk129 != 2)
    {
        packet[0] = self->unk118;
        packet[1] = self->unk120;
        packet[2] = 0x256;
        u32* color = (u32*)(packet + 3);
        set_color(color, scale_alpha(D_1B6040[side], alpha));
        float factor = 1.0f;
        BattleImageRegion* image = get_image(D_1B6038[self->unk129]);
        s32 left;

        if (self->unk128 <= -1)
        {
            left = (float)x + 68.0f * scale_x;
        }
        else
        {
            left = (float)x + 92.0f * scale_x;
            factor = 0.86f;
        }

        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_fixed_position(left << 4, y << 4, 0xFFF37F);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_fixed_position((s32)(16.0f * ((float)left + factor * ((float)(u32)image->width * scale_x))), (s32)(16.0f * ((float)y + (float)(u32)image->height / 2.0f * scale_y)), 0xFFF37F);
        packet += 8;
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
    self->unkbc[self->unkbf] = 1;
}

struct Battle2080C0Object4;
struct Battle2080C0Object6;
struct Battle2080C0Object5;

struct Battle2080C0Object3
{
    u8 unk00[0xE4];
    Battle2080C0Object4* unke4;
    Battle2080C0Object5* unke8;
    u8 unkec[0x3C];
    s8 unk128;
    s8 unk129;
};

struct Battle2080C0Object4
{
    u8 unk00[0x78];
    BattleActor* unk78[1];
};

struct Battle2080C0Object
{
    Battle2080C0Object6* unk00;
};

struct Battle2080C0Object6
{
    u8 unk00[0x74];
    s32 unk74;
};

struct Battle2080C0Object5
{
    u8 unk00[0x74];
    s32 unk74[1];
};

extern u8 D_1B6030[4];

float func_002ABD90(void* object0, void* object1);

/**
 * @brief Work out whether the target is within reach: 0 within 500 units, 1 further away, 2 when either side is
 * missing or func_00291010 holds for it.
 * @param self Object.
 */
void func_002080C0(Battle2080C0Object3* self)
{
    BattleActor* target2;
    void* value74;
    s32 value128 = self->unk128;

    if (value128 <= -1)
    {
        target2 = self->unke4->unk78[D_1B6468->unk68->unk00];
        Battle2080C0Object* target3 = (Battle2080C0Object*)&self->unke8;
        value74 = (void*)target3->unk00->unk74;
    }
    else
    {
        for (s32 i = 0; i < 0xB; i++)
        {
            BattleActor* target = self->unke4->unk78[i];

            if (target != 0 && D_1B6030[value128] == target->unk553)
            {
                target2 = target;
                break;
            }
        }

        value74 = (void*)self->unke8->unk74[value128];
    }

    if (target2 == 0)
    {
        self->unk129 = 2;
        return;
    }

    if (func_00291010(target2) || value74 == 0 || func_00291010((BattleActor*)value74))
    {
        self->unk129 = 2;
        return;
    }

    if (!(func_002ABD90(target2, value74) < 500.0f))
    {
        self->unk129 = 1;
        return;
    }

    self->unk129 = 0;
}

struct Battle208200Object5;
class Battle208200Object6;

struct Battle208200Object4Bits7
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle208200Object4Bits8
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle208200Object4
{
    u8 unk00;
    u8 unk01[0x1];
    u8 unk02;
    u8 unk03[0x4];
    union
    {
        u8 unk07;
        Battle208200Object4Bits7 unk07_bits;
    };
    union
    {
        u8 unk08;
        Battle208200Object4Bits8 unk08_bits;
    };
};

class Battle208200Object3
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
    u8 unke1[0x1];
    u8 unke2;
    u8 unke3[0x1];
    Battle208200Object5* unke4;
    u8 unke8[0x4];
    float unkec;
    float unkf0;
    float unkf4;
    u8 unkf8[0x30];
    s8 unk128;
    u8 unk129[0x1];
    u8 unk12a;
};

struct Battle208200Object5
{
    u8 unk00[0x78];
    Battle208200Object6* unk78[1];
};

class Battle208200Object6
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

struct Battle2080C0Object3;

void func_002080C0(Battle2080C0Object3* self);

void func_00207100(Battle207100Owner* self);

void func_00208200(Battle208200Object3* self)
{
    s32 step = (u32)D_1B6468->unk58 & 0xFF;

    if (!(D_1B6468->unk68->unk02 & 0x29))
    {
        switch (self->unke0)
        {
            case 0:
            {
                s32 level = self->unke2 + (u8)step;

                if (level > 15)
                {
                    level = 0;
                    self->unkb8 = 1.0f;
                    self->unke0++;
                }

                self->unke2 = level;
                break;
            }
            case 1:
                for (s32 i = 0; i < (u8)step; i++)
                {
                    self->unkf4 -= 3.0f;

                    if (self->unkf4 < 2.0f)
                    {
                        self->unkf4 = 2.0f;
                    }

                    self->unkec += self->unkf4;
                }

                if (self->unkec > 0.0f)
                {
                    self->unkec = 0.0f;
                    self->unkf4 = 32.0f;
                    self->unke0++;
                }

                break;
            case 2:
                if (self->unk12a != 0)
                {
                    self->unkec = 0.0f;
                    self->unkf4 = 32.0f;
                    self->unke0++;
                }

                break;
            case 3:
                for (s32 j = 0; j < (u8)step; j++)
                {
                    self->unkf4 -= 3.0f;

                    if (self->unkf4 < 2.0f)
                    {
                        self->unkf4 = 2.0f;
                    }

                    self->unkec -= self->unkf4;
                }

                if (self->unkec < -160.0f)
                {
                    self->unkec = -160.0f;
                    self->unke0++;
                }

                break;
            default:
                self->unkbe = 0;
                func_004D65C0(self);
                self->func_slot10();
                return;
        }

        if (self->unk128 <= -1)
        {
            Battle208200Object4* state = (Battle208200Object4*)D_1B6468->unk68;
            float width;

            if (state->unk08_bits.bit7 != 0)
            {
                s32 index = ((volatile BattleData*)D_1B6468)->unk68->unk00;
                LibCharacterEquipment* equipment = (LibCharacterEquipment*)self->unke4->unk78[index]->func_slotA0();
                float total = 0.0f;

                for (s32 k = 0; k < 7; k++)
                {
                    if (checked_tactical_skill_state(equipment, k) != 0)
                    {
                        total += 26.5f;
                    }
                }

                width = 20.5f + total;
            }
            else if (state->unk07_bits.bit7 != 0)
            {
                width = 102.0f;
            }
            else
            {
                width = 0.0f;
            }

            self->unkf0 = func_001FED80(self, 3.0f, self->unkf0, width);
        }
    }

    func_002080C0((Battle2080C0Object3*)self);

    if (self->unkb8 > 0.0f)
    {
        func_00207100((Battle207100Owner*)self);
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

struct Battle208630Object5;

struct Battle208630Object4
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x22];
    LibPacketBuffer* unk90[2];
    u8 unk98[0x38];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    s32 unke4;
    s32 unke8;
    float unkec;
    s32 unkf0;
    float unkf4;
    s32 unkf8;
    float unkfc;
    float unk100;
    u8 unk104[0x4];
    u8 unk108[16];
    u8 unk118[16];
    s8 unk128;
    s8 unk129;
    s8 unk12a;
};

struct Battle208630Object3
{
    u8 unk00[0x18];
    Battle208630Object5* unk18;
};

struct Battle208630Object5
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x54];
    s32 unk70;
};

/**
 * @brief Create the packets and set the initial position.
 * @param value Pair of actors to measure and place to draw at; negative for the current actors.
 */
BattleClass15C630::BattleClass15C630(s32 value) : BattleClass15C470(1)
{
    Battle208630Object4* self = (Battle208630Object4*)this;
    type_id = 0x4008;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->unk129 = 2;

    create_packets(self->unk90, 0x34);
    func_001F27E0((GsGifTag*)self->unk108);
    func_001F2740((GsGifTag*)self->unk118);
    self->unkfc = -320.0f;

    if (value == 1)
    {
        self->unk100 = -178.0f;
    }
    else
    {
        self->unk100 = -200.0f;
    }

    self->unkec = -160.0f;
    self->unkf0 = 0;
    self->unkf4 = 32.0f;
    self->unkf8 = 0;
    self->unk12a = 0;
    self->unk128 = value;
    self->unke4 = ((Battle208630Object3*)D_1B6468)->unk18->unk70;
    self->unke8 = ((Battle208630Object3*)D_1B6468)->unk18->unk18;
}

struct Battle2087D0Object6;
struct Battle2087D0Object4;
struct Battle2087D0Object2;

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

struct Battle2087D0Object
{
    u8 unk00[0x18];
    Battle2087D0Object6* unk18;
    u8 unk1c[0x4C];
    Battle2087D0Object4* unk68;
};

struct Battle2087D0Object6
{
    u8 unk00[0x60];
    s32 unk60;
};

struct Battle2087D0Object4
{
    u8 unk00[0x5E];
    u16 unk5e;
    u16 unk60;
    u8 unk62[0x22];
    Battle2087D0Object2* unk84;
};

struct Battle2087D0Object2Entry
{
    s32 offset;
    s32 unk04;
};

struct Battle2087D0Object2
{
    u8 unk00[0x6];
    u16 count;
    Battle2087D0Object2Entry entries[1];
};

struct Battle2087D0Object3
{
    u8 unk00[0x8];
    s32 unk08;
};

void func_002087D0(void* object)
{
    s32 result;
    Battle2087D0Object3* target3;
    Battle2087D0Object5* self = (Battle2087D0Object5*)object;
    void* value60 = (void*)((Battle2087D0Object*)D_1B6468)->unk18->unk60;

    switch (self->unk11c)
    {
        case 0:
            if (self->unk120 <= 7)
            {
                result = 0;
                const Battle2087D0Object2* target = ((Battle2087D0Object*)D_1B6468)->unk68->unk84;
                s32 count = target->count;

                if (target == 0)
                {
                    target3 = 0;
                }
                else if (0x3B >= count)
                {
                    target3 = 0;
                }
                else
                {
                    s32 offset = target->entries[0x3B].offset;

                    if (offset == 0)
                    {
                        target3 = 0;
                    }
                    else
                    {
                        target3 = (Battle2087D0Object3*)((u8*)target + offset);
                    }
                }

                s32 state = target3->unk08 + 0x80;

                if (D_1B6684 != 0)
                {
                    result = func_001135B0(D_1B6684, state);
                }

                if (result == 0)
                {
                    result = func_001DF530((Battle1DF530Object*)(((Battle2087D0Object*)D_1B6468)->unk18), state, 0x80);
                }

                if (result != 0)
                {
                    self->unk118 = (void*)result;
                    self->unk114 = (void*)((result + 0x7F) & ~0x7F);
                    self->unk124 = func_00257BE0(value60, (s32)target3, (s32)self->unk114, 0, 1);
                    self->unk11c++;
                    return;
                }

                self->unk120++;
                return;
            }

            self->unk11c = 0xFF;
            break;
        case 1:
            if (func_00257B30((s32)value60, self->unk124) == 0)
            {
                func_00257AD0((s32)value60, self->unk124);
                BattleData_68* target2 = D_1B6468->unk68;
                func_001F2A80((s32)self->unk114, (s32)self->unk118, 0x2C, (u16)target2->unk5e, (u16)target2->unk60, 0, 0, 0, 0, 0, 0);
                self->unk118 = 0;
                self->unk11c++;
                return;
            }
        default:
            break;
        case 6:
        case 5:
        case 4:
        case 3:
        case 2:
            self->unk11c = self->unk11c + 1;
            break;
        case 7:
            self->unk12d = 1;
            self->unk11c++;
            break;
    }
}

struct Battle2089F0Object6;
struct Battle2089F0Object7;

struct Battle2089F0Object4
{
    u8 unk00[0x90];
    LibPacketBuffer* unk90[2];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x3];
    u8 unkbf;
    u8 unkc0[0x28];
    s64 unke8;
    s64 unkf0;
    float unkf8;
    float unkfc;
    float unk100;
    float unk104;
};

struct Battle2089F0Object
{
    u8 unk00[0x68];
    Battle2089F0Object6* unk68;
};

struct Battle2089F0Object6
{
    u8 unk00[0x5E];
    u16 unk5e;
    u16 unk60;
    u8 unk62[0x2E];
    Battle2089F0Object7* unk90;
};

struct Battle2089F0Object7
{
    u8 unk00[0x4];
    BattleImageRegion* unk04;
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

extern float D_3DC0D0[];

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
    return &((BattleImageRegion*)D_1B6468->unk68->unk90->unk04)[index];
}

/**
 * @brief Draw the four images of the current packet.
 * @param self Object.
 */
void func_002089F0(Battle2089F0Object4* self)
{
    LibPacketBuffer* buffer = self->unk90[self->unkbf];
    buffer->unk08 = buffer->unk00 + 0x40;
    buffer->unk0c = buffer->unk08;
    buffer->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)buffer, *(s64*)0x4ED330);
    u16 page = ((Battle2089F0Object*)D_1B6468)->unk68->unk5e;
    u16 block = ((Battle2089F0Object*)D_1B6468)->unk68->unk60;
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)buffer, (u64)page | 0x626C18000ULL | (u64)block << 37);
    Battle2089F0Packet* packet = (Battle2089F0Packet*)resident_packet_reserve((ResidentPacket*)buffer, 12);
    float scaleX = self->unka8;
    float scaleY = self->unkac;
    s32 x = self->unk98 + (320.0f + self->unkf8) * scaleX;
    s32 y = self->unk9c + 0.5f * (224.0f + self->unkfc) * scaleY;

    for (s32 i = 0; i < 4; i++)
    {
        BattleImageRegion* image = get_second_image(i);
        s32 left = x - (s32)(0.5f * (float)image->width * scaleX);
        s32 top = y + scaleY * (0.5f * D_3DC0D0[i]);
        packet->unk00 = self->unke8;
        packet->unk08 = self->unkf0;
        float alpha = self->unkb8;

        if (i == 0)
        {
            alpha *= self->unk100;
        }
        else
        {
            alpha *= self->unk104;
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

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)(s32)packet);
}

/** Store 0x1 at receiver offset 0x12E. */
void func_00208EA0(void* object)
{
    ConstantByteSetterOwnertext_001FD660* receiver = (ConstantByteSetterOwnertext_001FD660*)object;
    receiver->unk12e = 0x1;
}

class Battle208EB0Object;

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

void func_002087D0(void* object0);

void func_002089F0(Battle2089F0Object4* self);

void func_00208EB0(Battle208EB0Object2* self)
{
    float value58 = D_1B6468->unk58;
    u8 state = (u32)value58;
    func_002087D0(self);
    BattleData_68* target2 = D_1B6468->unk68;

    if (target2->unk01 >= 9)
    {
        self->unkbe = 0;
        Battle208EB0Object* target = self->unk110;

        if (target != 0)
        {
            lib_object_detach_owner(target);
            self->unk110->func_slot10();
            self->unk110 = 0;
        }

        operator delete(self->unk118);
        self->unk118 = 0;
        lib_object_detach_owner(self);
        self->func_slot10();
        return;
    }

    if (!(target2->unk02 & 9))
    {
        u8 valuee3 = self->unke3;

        if (valuee3 < 0xF)
        {
            self->unke3 += state;
        }
        else if (valuee3 >= 0xF && self->unk128 == -1 && self->unk12d != 0)
        {
            self->unk12c = 1;
        }

        if (self->unke0 > 0 && !(self->unk100 <= 0.25f) && D_1B6468->unk68->unk01 <= 7)
        {
            
            if (self->unk10c < 1.0f)
            {
                self->unk10c += 0.0008f;

                if (!(self->unk10c <= 1.0f))
                {
                    self->unk10c = 1.0f;
                }

                D_1B6468->unk18->unk78->unk50 = self->unk10c;
            }
        }

        s32 value128 = self->unk128;

        if (value128 != -1 && !(self->unk100 <= 0.25f))
        {
            resident_sound_play_voice_resource((ResidentSound*)g_sound, value128, 0, 0x7F, 0x40, 0);
            self->unk128 = -1;
        }

        u8 valuee0 = self->unke0;

        switch (valuee0)
        {
            case 0:
                float scale3 = self->unk108 + value58;
                self->unk108 = scale3;

                if (!(scale3 < 75.0f))
                {
                    self->unk108 = 0.0f;
                    self->unke0++;
                }

                break;
            case 1:
                if (!(self->unk100 <= 0.95f))
                {
                    self->unke0 = valuee0 + 1;
                }

                break;
            case 2:
                float scale4 = self->unk104 + 0.0064f * value58;
                self->unk104 = scale4;

                if (!(scale4 < 1.0f))
                {
                    self->unk104 = 1.0f;
                    self->unke0++;
                }

                break;
        }

        if (self->unke0 > 0)
        {
            float value100 = self->unk100;

            if (value100 < 1.0f)
            {
                float scale2 = value100 + 0.007f * value58;
                self->unk100 = scale2;

                if (!(scale2 < 1.0f))
                {
                    self->unk100 = 1.0f;
                }
            }
        }
    }

    if (!(self->unkb8 <= 0.0f) && self->unk12d != 0)
    {
        self->unkbc[self->unkbf] = 0;
        func_002089F0((Battle2089F0Object4*)self);
        self->unkbc[self->unkbf] = 1;
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

class Battle209260Object3;
struct Battle209260Object9;
struct Battle209260Object10;
struct Battle209260Object8;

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
    Battle209260Object3* unk110;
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

class Battle209260Object3
{
public:
    virtual void func_slot08(s32 value0);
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

struct Battle209260Object5
{
    u8 unk00[0x4];
    Battle209260Object8* unk04;
    u8 unk08[0x10];
    Battle209260Object9* unk18;
    u8 unk1c[0x13];
    u8 unk2f;
};

struct Battle209260Object9
{
    u8 unk00[0x78];
    Battle209260Object10* unk78;
};

struct Battle209260Object10
{
    u8 unk00[0x50];
    s32 unk50;
};

struct Battle209260Object8Bits24
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle209260Object8
{
    u8 unk00[0x24];
    union
    {
        u8 unk24;
        Battle209260Object8Bits24 unk24_bits;
    };
};

s32 func_00209260(Battle209260Object6* self)
{
    Battle209260Object7 data;

    if (!create_packets(self->unk90, 0x2C))
    {
        return 0;
    }

    self->unkbe = 1;
    self->unk12e = 0;
    func_001F2740((GsGifTag*)self->unke8);
    self->unkf8 = 0;
    self->unkfc = -105.0f;
    self->unk100 = 0;
    self->unk104 = 0;
    self->unk108 = 0;
    Battle209260Object3* target3 = (Battle209260Object3*)func_00100AC0(0x130, 0);

    if (target3 != 0)
    {
        target3 = (Battle209260Object3*)func_0024FFF0(target3);
    }

    if (target3 != 0)
    {
        data.unk00 = 2;
        data.unk04 = 0;
        data.unk08 = 0x801E1E16;
        data.unk18 = 0;
        data.unk10 = 65.0f;
        data.unk1c = 0;
        data.unk14 = 720.0f;
        data.unk20 = 0;
        data.unk0c = 0;

        if (func_0024FE90((Battle24FE90Object*)target3, &data, 0xFFFC30, 3) != 0)
        {
            ((LibRenderer*)g_renderer)->insert_node_after(g_renderer, target3, -1);
        }
        else
        {
            if (target3 != 0)
            {
                target3->func_slot08(1);
            }

            target3 = 0;
        }
    }

    self->unk110 = target3;
    self->unk114 = 0;
    self->unk118 = 0;
    self->unk12c = 0;
    self->unk12d = 0;
    self->unk11c = 0;
    self->unk120 = 0;
    ((Battle209260Object5*)D_1B6468)->unk18->unk78->unk50 = 0x3E23D70A;
    self->unk10c = 0x3E23D70A;
    s32 value2f = ((Battle209260Object5*)D_1B6468)->unk2f;

    if (((Battle209260Object5*)D_1B6468)->unk04->unk24_bits.bit4 != 0 && value2f != 0)
    {
        s32 state = -1;

        if (value2f == 0x5E)
        {
            state = func_0010CAA0(6) + 0x16C1;
        }
        else if (value2f == 0x5F)
        {
            state = func_0010CAA0(5) + 0x16CF;
        }
        else if (value2f == 0x59)
        {
            state = 0x1606;
        }
        else if (value2f == 0x52)
        {
            state = 0x15DF;
        }

        self->unk128 = state;
    }

    return 1;
}

struct Battle2094F0Object
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x4A];
    float unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x44];
    s32 unk128;
};

/** @brief Start fully visible. */
BattleClass15C6C0::BattleClass15C6C0() : BattleClass15C470(1)
{
    Battle2094F0Object* self = (Battle2094F0Object*)this;
    type_id = 0x400C;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;
    self->unkb8 = 1.0f;
    self->unk128 = -1;
}

struct Battle209590Owner
{
    u8 unk00[0x98];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x245C];
    s64 unk2518;
    s64 unk2520;
    u8 unk2528[0x50];
    float unk2578;
    float unk257c;
    float unk2580;
    u8 unk2584[0x4];
    float unk2588;
    u8 unk258c[0x4];
    float unk2590;
};

struct Battle209590Sprite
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

extern u16 D_1B6028[4];
extern float D_3DC0C0[];

/**
 * @brief Get an image's size.
 * @param index Image.
 * @param width Receives the width.
 * @param height Receives the height.
 */
static inline void get_size(s32 index, float& width, float& height)
{
    BattleImageRegion* images = (BattleImageRegion*)D_1B6468->unk68->unk8c->unk04;
    width = (float)(u32)((BattleImageRegion*)((u8*)images + index * sizeof(BattleImageRegion)))->width;
    height = (float)(u32)((BattleImageRegion*)((u8*)images + index * sizeof(BattleImageRegion)))->height;
}

/**
 * @brief Draw the three images in a row, pulsing in brightness.
 * @param self Object.
 * @param list Packet.
 */
void func_00209590(Battle209590Owner* self, s32 list)
{
    BattleData_68* texture = D_1B6468->unk68;
    u16 page = texture->unk56;
    u16 block = texture->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)list, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)list, (u64)page | 0x626C20000ULL | (u64)block << 37);
    Battle209590Sprite* packet = (Battle209590Sprite*)resident_packet_reserve((ResidentPacket*)list, 9);
    float level = self->unkb8 * self->unk2588;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float x = (float)self->unk98 + scale_x * (320.0f + (self->unk2578 + self->unk2580));
    float y = (float)self->unk9c + 0.5f * (224.0f + self->unk257c) * scale_y;

    float width = 0.0f;

    for (s32 i = 0; i < 3; i++)
    {
        float image_width;
        float image_height;
        get_size(D_1B6028[i], image_width, image_height);
        width += image_width;
    }

    x -= 0.5f * (1.15f * width * scale_x);

    for (s32 i = 0; i < 3; i++)
    {
        packet->unk00 = self->unk2518;
        packet->unk08 = self->unk2520;
        packet->unk10 = 0x256;
        u32 color = ((u32)(128.0f * level) << 24) | 0x144C80;
        u32* out = &packet->unk18;
        float factor = 0.84f + 0.28f * func_004CC690(self->unk2590);
        u32 shade = color;
        scale_rgb_in_place(shade, factor);
        out[0] = shade;
        ((float*)out)[1] = 1.0f;
        BattleImageRegion* image = get_image(D_1B6028[i]);
        float image_width = 1.15f * ((float)(u32)image->width * scale_x);
        float image_height = 1.1f * (0.5f * (float)(u32)image->height * scale_y);
        x += scale_x * D_3DC0C0[i];
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_position(x, y, 0xFFF2B7);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_position(x + image_width, y + image_height, 0xFFF2B7);
        x += image_width;
        packet++;
    }

    resident_packet_align_cursor((ResidentPacket*)list, (u8*)(s32)packet);
}

struct Battle209D40Owner
{
    u8 unk00[0x98];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x243C];
    s64 unk24f8;
    s64 unk2500;
    u8 unk2508[0x10];
    s64 unk2518;
    s64 unk2520;
    u8 unk2528[0x8];
    s32 unk2530;
    u8 unk2534[0xC];
    float unk2540;
    float unk2544;
    u8 unk2548[0x4];
    float unk254c;
    u8 unk2550[0x18];
    float unk2568;
    u8 unk256c[0x4];
    float unk2570;
    float unk2574;
};

/**
 * @brief Pack a sprite corner in fixed point, vertical position first.
 * @param x Horizontal position in sixteenths of a pixel.
 * @param y Vertical position in sixteenths of a pixel.
 * @param depth Depth value.
 * @return Packed fixed-point position.
 */
static inline s64 pack_fixed_position_yx(s32 x, s32 y, s32 depth)
{
    return (s64)y << 16 | (s64)x | (s64)depth << 32;
}

/**
 * @brief Combine an alpha that is already in place with a color.
 * @param level Alpha in the top byte.
 * @param rgb Packed color without alpha.
 * @return Packed color.
 */
static inline u32 join_color(u32 level, u32 rgb)
{
    return level | rgb;
}

void func_00209D40(Battle209D40Owner* self, s32 list)
{
    u16 page = D_1B6468->unk68->unk56;
    u16 block = D_1B6468->unk68->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)list, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)list, (u64)page | 0x626C20000ULL | (u64)block << 37);
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)list, 0x1E);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    float x = (float)self->unk98 + scale_x * (320.0f + (self->unk2570 + self->unk2568));
    float y = (float)self->unk9c + 0.5f * (224.0f + self->unk2574) * scale_y;
    bool chained = func_003F5CC0(D_1B6468->unk10) >= 1;
    packet[0] = self->unk24f8;
    packet[1] = self->unk2500;
    float bar_height;

    if (chained)
    {
        bar_height = 65.0f;
    }
    else
    {
        bar_height = 20.0f;
    }

    packet[2] = 0x24C;
    u32 dark = scale_alpha(0xD0F460, alpha);
    float height = scale_y * bar_height;
    *(u32*)(packet + 3) = dark;
    u32* out;
    s64 top = (s64)(s32)(16.0f * (y - 0.5f * height)) << 16;
    s64 left = (s32)(16.0f * (x - 130.0f * scale_x));
    packet[4] = left | top | (s64)0xFFF2B7 << 32;
    u32 light = scale_alpha(0x70682800, alpha);
    *(u32*)(packet + 5) = light;
    packet[6] = (s64)(s32)(16.0f * x) | top | (s64)0xFFF2B7 << 32;
    *(u32*)(packet + 7) = dark;
    packet[8] = pack_fixed_position_yx((s32)(16.0f * (x - 158.0f * scale_x)), (s32)(16.0f * y), 0xFFF2B7);
    *(u32*)(packet + 9) = light;
    packet[10] = pack_fixed_position((s32)(16.0f * x), (s32)(16.0f * y), 0xFFF2B7);
    packet[11] = 0;
    packet[12] = self->unk2518;
    packet[13] = self->unk2520;
    packet[14] = 0x256;
    out = (u32*)(packet + 15);
    u32 level = (u32)(128.0f * alpha) << 24;
    set_color(out, level | 0x806848);
    x -= 78.0f * scale_x;
    y += scale_y;
    float base_x = x;

    {
        BattleImageRegion* image = get_image(62);
        float width = 1.05f * ((float)(u32)image->width * scale_x);
        float height = 1.05f * (0.5f * (float)(u32)image->height * scale_y);
        x -= 0.5f * width;
        y -= 0.5f * height;
        float* uv = (float*)(packet + 16);
        set_uv(uv, image->uv_start);
        packet[17] = pack_position(x, y, 0xFFF2B7);
        float* uv2 = (float*)(packet + 18);
        set_uv(uv2, image->uv_end);
        packet[19] = pack_position(x + width, y + height, 0xFFF2B7);
    }

    BattleData* manager = D_1B6468;
    s32 count = (manager->unk68->unk66 & 0xFF00) >> 8 == ((manager->unk68->unk54 ^ manager->unk68->unk66) & 0xFF) ? (manager->unk68->unk54 ^ D_1B6468->unk68->unk66) - 0x27 : 0;
    u32 color;

    if (count <= 0)
    {
        float glow = 0.8f + 0.2f * func_004CC690(self->unk254c);
        color = (u32)(72.0f * glow) << 16 | ((u32)(128.0f * glow) | (u32)(64.0f * glow) << 8) | 0x80000000;
    }
    else if (!(self->unk2540 < 0.8f * self->unk2544) || count <= 20)
    {
        if ((self->unk2530 & 3) >= 2)
        {
            color = 0x80808080;
        }
        else
        {
            color = 0x80106060;
        }

        if (count <= 20)
        {
            color &= 0xFF00FFFF;
        }
    }
    else
    {
        color = 0x80808080;
    }

    x += 20.0f * scale_x;
    y -= 11.0f * scale_y;
    packet[20] = self->unk2518;
    packet[21] = self->unk2520;
    packet[22] = 0x256;
    out = (u32*)(packet + 23);
    color = scale_alpha(color, alpha);
    set_color(out, color);

    {
        BattleImageRegion* image = get_image(30);
        float width = (float)(u32)image->width * scale_x;
        float height = 1.1f * (0.5f * (float)(u32)image->height * scale_y);
        float top = y + 2.0f * scale_y;
        float* uv = (float*)(packet + 24);
        set_uv(uv, image->uv_start);
        packet[25] = pack_position(x, top, 0xFFF2B7);
        float* uv2 = (float*)(packet + 26);
        set_uv(uv2, image->uv_end);
        packet[27] = pack_position(x + width, top + height, 0xFFF2B7);
    }

    x -= scale_x;
    packet += 28;
    char text[4];
    func_0010D710(text, count, 0, 0x20);

    for (s32 i = func_0013CA60(text) - 1; i >= 0; i--)
    {
        packet[0] = self->unk2518;
        packet[1] = self->unk2520;
        packet[2] = 0x256;
        set_color((u32*)(packet + 3), color);
        const float top = y;
        BattleImageRegion* image = get_image(text[i] - 0x1C);
        float width = 1.25f * ((float)(u32)image->width * scale_x);
        float height = 1.1f * (0.5f * (float)(u32)image->height * scale_y);
        x -= width - 2.0f;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_position(x, top, 0xFFF2B7);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_position(x + width, top + height, 0xFFF2B7);
        packet += 8;
    }

    if (chained)
    {
        packet[0] = self->unk2518;
        packet[1] = self->unk2520;
        packet[2] = 0x256;
        set_color((u32*)(packet + 3), level | 0x308080);
        y -= 5.0f * scale_y;
        BattleImageRegion* image = get_image(63);
        float width = 1.05f * ((float)(u32)image->width * scale_x);
        float height = 1.05f * (0.5f * (float)(u32)image->height * scale_y);
        base_x -= 0.5f * width;
        y -= 0.5f * height;
        float* uv = (float*)(packet + 4);
        set_uv(uv, image->uv_start);
        packet[5] = pack_position(base_x, y, 0xFFF2B7);
        float* uv2 = (float*)(packet + 6);
        set_uv(uv2, image->uv_end);
        packet[7] = pack_position(base_x + width, y + height, 0xFFF2B7);
        packet += 8;
        char chain_text[4];
        func_0010D710(chain_text, func_003F5CC0(D_1B6468->unk10), 0, 0x20);
        s32 length = func_0013CA60(chain_text);
        base_x += 39.0f * scale_x;
        y -= 15.5f * scale_y;

        for (s32 i = length - 1; i >= 0; i--)
        {
            packet[0] = self->unk2518;
            packet[1] = self->unk2520;
            packet[2] = 0x256;
            set_color((u32*)(packet + 3), join_color(level, 0x808080));
            const float top = y;
            BattleImageRegion* image = get_image(chain_text[i] - 0xB);
            float width = 1.08f * ((float)(u32)image->width * scale_x);
            float height = 1.08f * (0.5f * (float)(u32)image->height * scale_y);
            base_x -= width - 1.0f;
            float* uv = (float*)(packet + 4);
            set_uv(uv, image->uv_start);
            packet[5] = pack_position(base_x, top, 0xFFF2B7);
            float* uv2 = (float*)(packet + 6);
            set_uv(uv2, image->uv_end);
            packet[7] = pack_position(base_x + width, top + height, 0xFFF2B7);
            packet += 8;
        }
    }

    resident_packet_align_cursor((ResidentPacket*)list, (u8*)(s32)packet);
}

struct Battle20B1D0Object5;

struct Battle20B1D0Object4
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    u32 unk20;
    u8 unk24;
    u8 unk25[0x3];
};

struct Battle20B1D0Object3
{
    u8 unk00[0xA8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x28];
    Battle20B1D0Object4 unke4[230];
    u8 unk24d4[0x4];
    s64 unk24d8;
    s64 unk24e0;
    s64 unk24e8;
    s64 unk24f0;
};

struct Battle20B1D0Object
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    s32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
};

struct Battle20B1D0Object2
{
    u8 unk00[0x58];
    float unk58;
    u8 unk5c[0xC];
    Battle20B1D0Object5* unk68;
};

struct Battle20B1D0Object5
{
    u8 unk00[0x2];
    u8 unk02;
};

float func_004CC2D0(float angle, void* out);

/**
 * @brief Turn a point around a centre.
 * @param rotation Cosine in z and sine in w.
 * @param center_x Centre X.
 * @param center_y Centre Y.
 * @param x X from the centre.
 * @param y Y from the centre.
 * @param px Receives X.
 * @param py Receives Y.
 */
// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
static inline void rotate_point(const FieldVec4A& rotation, float center_x, float center_y, float x, float y, float& px, float& py)
{
    px = center_x + (rotation.z * x - rotation.w * y);
    py = center_y + (rotation.w * x + rotation.z * y);
}

void func_0020B1D0(Battle20B1D0Object3* self, s32 value2)
{
    float alpha = self->unkb8;

    if (!(alpha <= 0.0f))
    {
        Battle20B1D0Object* packet = (Battle20B1D0Object*)resident_packet_reserve((ResidentPacket*)value2, 690);
        float step = ((Battle20B1D0Object2*)D_1B6468)->unk58;
        s32 fade = (s32)step * 2;
        Battle20B1D0Object4* entry = self->unke4;

        for (s32 i = 0; i < 230; i++, entry++)
        {
            u32 color = entry->unk20;
            s32 level = (color & 0xFF000000) >> 0x18;

            if (level > 0)
            {
                if (!(((Battle20B1D0Object2*)D_1B6468)->unk68->unk02 & 0x29))
                {
                    level -= fade;

                    if (level <= 0)
                    {
                        level = 0;
                    }

                    entry->unk20 = (color & 0xFFFFFF) | (level << 0x18);
                    entry->unk00 += entry->unk10 * step;
                    entry->unk04 += entry->unk14 * step;
                    entry->unk14 += 0.08f;
                    entry->unk10 *= 0.98f;
                    entry->unk18 += entry->unk1c * step;
                }

                if (entry->unk24 != 0)
                {
FieldVec4A rotation;
float width, full, x, y, height, center_x, center_y, px, py;
func_004CC2D0(entry->unk18, &rotation);
width = entry->unk08;
full = entry->unk0c;
x = entry->unk00;
y = entry->unk04;
height = 0.5f * full;
center_x = x + 0.5f * width * self->unka8;
center_y = y + 0.5f * height * self->unkac;
                    packet->unk00 = self->unk24e8;
                    packet->unk08 = self->unk24f0;
                    packet->unk10 = 0x24B;
                    packet->unk18 = (entry->unk20 & 0xFFFFFF) | ((u32)((float)(entry->unk20 >> 0x18) * alpha) << 0x18);
px = center_x + (rotation.z * (x - center_x) - rotation.w * (y - center_y));
py = center_y + (rotation.w * (x - center_x) + rotation.z * (y - center_y));
packet->unk20 = pack_position(px, py, 0xFFF2B7);
px = center_x + (rotation.z * (x + width - center_x) - rotation.w * (y + height - center_y));
py = center_y + (rotation.w * (x + width - center_x) + rotation.z * (y + height - center_y));
packet->unk28 = pack_position(px, py, 0xFFF2B7);
px = center_x + (rotation.z * (x - center_x) - rotation.w * (y + full - center_y));
py = center_y + (rotation.w * (x - center_x) + rotation.z * (y + full - center_y));
packet->unk30 = pack_position(px, py, 0xFFF2B7);
                    packet->unk38 = 0;
                    packet = (Battle20B1D0Object*)((u8*)packet + 0x40);
                }
                else
                {
                    packet->unk00 = self->unk24d8;
                    packet->unk08 = self->unk24e0;
                    packet->unk10 = 0x248;
                    packet->unk18 = (entry->unk20 & 0xFFFFFF) | ((u32)((float)(entry->unk20 >> 0x18) * alpha) << 0x18);
                    packet->unk20 = pack_position(entry->unk00, entry->unk04, 0xFFF2B7);
                    packet->unk28 = 0;
                    packet = (Battle20B1D0Object*)((u8*)packet + 0x30);
                }
            }
        }

        resident_packet_align_cursor((ResidentPacket*)value2, (u8*)(s32)packet);
    }
}
#pragma pop

struct Battle20B6C0Object2
{
    u8 unk00[0xA8];
    float unka8;
    float unkac;
    u8 unkb0[0x34];
    u8 unke4[9340];
    float unk2560;
    float unk2564;
};

struct Battle20B6C0Object
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    s32 unk20;
    s8 unk24;
    u8 unk25[0x3];
};

/**
 * @brief Start new particles in free slots.
 * @param self Object.
 * @param value Number of particles to start.
 */
// TODO: this one only matches with level 4 and inline depth 7; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
void func_0020B6C0(Battle20B6C0Object2* self, s32 value)
{
    Battle20B6C0Object* target = (Battle20B6C0Object*)self->unke4;
    s32 state2 = 0;
    s32 state = 0;

    do
    {
        if (!(target->unk20 & 0xFF000000))
        {
            if (((battle_random() & 0xFFFF) < 0x3E80) != 0)
            {
                target->unk00 = self->unk2560 + self->unka8 * (6.0f * battle_random_fraction());
                target->unk04 = self->unk2564;
                target->unk08 = self->unka8 * (4.0f + 8.0f * battle_random_fraction());
                target->unk0c = self->unkac * (4.0f + 8.0f * battle_random_fraction());
                target->unk18 = 2.0f * battle_random_fraction();
                target->unk1c = 0.4f - 0.8f * battle_random_fraction();
                target->unk20 = (battle_random() & 0x1F) + 0x60 << 0x18 | 0xECF4FF;
                target->unk24 = 1;
            }
            else
            {
                target->unk00 = self->unk2560 + self->unka8 * (6.0f * battle_random_fraction());
                target->unk04 = self->unk2564;
                target->unk20 = (battle_random() & 0x1F) << 8 | 0x80E0F0FF;
                target->unk24 = 0;
            }

            state2++;
            target->unk10 = 6.0f * battle_random_fraction() - 3.0f;
            target->unk14 = -2.8f * battle_random_fraction();

            if (state2 < value)
            {
                goto block_7;
            }

            break;
        }

    block_7:
        state++;
        target++;
    } while (state < 230);
}
#pragma pop

struct Battle20BC20OwnerBits2598
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle20BC20Owner
{
    u8 unk00[0x98];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x243C];
    s64 unk24f8;
    s64 unk2500;
    s64 unk2508;
    s64 unk2510;
    s64 unk2518;
    s64 unk2520;
    s32 unk2528;
    u8 unk252c[0x8];
    s32 unk2534;
    u8 unk2538[0x10];
    float unk2548;
    u8 unk254c[0x4];
    float unk2550;
    float unk2554;
    u8 unk2558[0x8];
    float unk2560;
    float unk2564;
    u8 unk2568[0x30];
    Battle20BC20OwnerBits2598 unk2598;
};

struct Battle20BC20Gradient
{
    u32 unk00;
    u32 unk04;
};

struct Battle20BC20Corner
{
    u32 color;
    float q;
    s64 position;
};

struct Battle20BC20Bar
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u32 unk1c;
    s64 unk20[4];
    s64 unk40;
    s64 unk48;
    s64 unk50;
    Battle20BC20Corner unk58[4];
    s64 unk98;
};

struct Battle20BC20Sprite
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

extern Battle20BC20Gradient D_3DC0A0[];

void func_0020BC20(Battle20BC20Owner* self, s32 list)
{
    BattleData_68* texture = D_1B6468->unk68;
    u16 page = texture->unk56;
    u16 block = texture->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)list, (((u64)block << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)list, (u64)page | 0x626C20000ULL | (u64)block << 37);
    Battle20BC20Bar* bar = (Battle20BC20Bar*)resident_packet_reserve((ResidentPacket*)list, 9);
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    s32 x = (float)self->unk98 + (320.0f + self->unk2550) * scale_x;
    s32 y = (float)self->unk9c + 0.5f * (224.0f + self->unk2554) * scale_y;
    bar->unk00 = self->unk2508;
    bar->unk08 = self->unk2510;
    bar->unk10 = 0x24C;

    bar->unk18 = ((u32)(88.0f * alpha) << 24) | 0x61004;
    s64 bottom;
    s64 row = y << 4;
    s64 column = x << 4;
    s64 right;
    bar->unk20[0] = column | row << 16 | (s64)0xFFF2B7 << 32;
    right = (s32)(16.0f * ((float)x + 13.0f * scale_x));
    bottom = (s64)(s32)(16.0f * ((float)y + 112.0f * scale_y)) << 16;
    bar->unk20[1] = right | row << 16 | (s64)0xFFF2B7 << 32;
    bar->unk20[2] = column | bottom | (s64)0xFFF2B7 << 32;
    bar->unk20[3] = right | bottom | (s64)0xFFF2B7 << 32;
    s32 left = (float)x + 4.0f * scale_x;
    s32 top = (float)y + scale_y;
    bar->unk40 = self->unk24f8;
    bar->unk48 = self->unk2500;
    s32 amount = self->unk2534;
    s32 height = 110.0f * (float)amount / 6400.0f;
    s32 first = 0;

    if (self->unk2598.bit2)
    {
        first = 2;
    }

    u32 colors[2];

    for (s32 i = first; i < first + 2; i++)
    {
        colors[i - first] = 0x80000000;
        // TODO: This self copy only keeps the element address in a register, it is a guess.
        colors[i - first] = colors[i - first];

        for (s32 j = 0; j < 3; j++)
        {
            s32 from = (D_3DC0A0[i].unk00 >> (j * 8)) & 0xFF;
            s32 to = (D_3DC0A0[i].unk04 >> (j * 8)) & 0xFF;
            s32 level;

            if (self->unk2598.bit2)
            {
                level = from + self->unk2528 * (to - from) / 120;
            }
            else
            {
                level = from + amount * (to - from) / 6400;
            }

            colors[i - first] |= level << (j * 8);
        }
    }

    float glow;

    if (!self->unk2598.bit2 && amount > 0x12C0)
    {
        glow = alpha * (1.0f - 0.6f * func_004CC690(self->unk2548));
    }
    else
    {
        glow = alpha;
    }

    self->unk2560 = (float)left;
    float fill_y = (float)top + scale_y * (110.0f - (float)height);
    self->unk2564 = fill_y;
    bar->unk50 = 0x24C;
    bar->unk58[0].color = scale_alpha(colors[0], glow);
    bar->unk58[0].position = pack_fixed_position(left << 4, (s32)(16.0f * fill_y), 0xFFF2B7);
    bar->unk58[1].color = scale_alpha(colors[0], glow);
    float right_edge = (float)left + 6.0f * scale_x;
    bar->unk58[1].position = pack_fixed_position((s32)(16.0f * right_edge), (s32)(16.0f * fill_y), 0xFFF2B7);
    bar->unk58[2].color = scale_alpha(colors[1], glow);
    float bottom_edge = (float)top + 110.0f * scale_y;
    bar->unk58[2].position = pack_fixed_position(left << 4, (s32)(16.0f * bottom_edge), 0xFFF2B7);
    bar->unk58[3].color = scale_alpha(colors[1], glow);
    bar->unk58[3].position = pack_fixed_position((s32)(16.0f * right_edge), (s32)(16.0f * bottom_edge), 0xFFF2B7);
    bar->unk98 = 0;
    bar++;

    if (self->unk2598.bit2)
    {
        Battle20BC20Sprite* packet = (Battle20BC20Sprite*)bar;
        packet->unk00 = self->unk2518;
        packet->unk08 = self->unk2520;
        s32 color;
        u16 id;

        if (self->unk2598.bit2)
        {
            id = 0x42;
            float fade = 1.0f - 0.5f * ((float)self->unk2528 / 120.0f);
            u32 red = 136.0f * fade;
            u32 green = 108.0f * fade;
            u32 blue = 44.0f * fade;
            color = (blue << 16 | (red | green << 8)) | 0x80000000;
            scale_x *= 1.1f;
            y += 6;
        }
        else
        {
            id = 0x22;
            color = 0x80808080;
        }

        packet->unk10 = 0x256;
        set_color((u32*)((s64*)packet + 3), color, alpha);
        BattleImageRegion* image = get_image(id);
        s32 image_x = (float)x - (float)(image->width - 1) * scale_x;
        s32 image_y = (float)y + (108.0f - 0.5f * (float)(u32)image->height) * scale_y;
        float* uv = (float*)((s64*)packet + 4);
        set_uv(uv, image->uv_start);
        packet->unk28 = pack_fixed_position(image_x << 4, image_y << 4, 0xFFF2B7);
        float* uv2 = (float*)((s64*)packet + 6);
        set_uv(uv2, image->uv_end);
        packet->unk38 = pack_fixed_position((s32)(16.0f * ((float)image_x + (float)(u32)image->width * scale_x)), (s32)(16.0f * ((float)image_y + 0.5f * (float)(u32)image->height * scale_y)), 0xFFF2B7);
        bar = (Battle20BC20Bar*)(packet + 1);
    }

    resident_packet_align_cursor((ResidentPacket*)list, (u8*)(s32)bar);
}

struct Battle20C950Object
{
    u8 unk00[0x253C];
    s32 unk253c;
    u8 unk2540[0x38];
    s32 unk2578;
    float unk257c;
    float unk2580;
    float unk2584;
    float unk2588;
    float unk258c;
    float unk2590;
};

void func_0020C950(Battle20C950Object* value)
{
    s32 value253c = value->unk253c;
    float value58 = D_1B6468->unk58;
    s32 state = value58;

    switch (value253c)
    {
        case 0:
            break;
        case 1:
            value->unk2578 = 0;
            value->unk257c = 10.0f;
            value->unk2580 = -128.0f;
            value->unk2584 = 26.0f;
            value->unk2588 = 0.0f;
            value->unk258c = 0.0f;
            value->unk2590 = 0.0f;
            value->unk253c++;
        case 2:
            float scale3 = value->unk2588 + 0.125f * value58;
            value->unk2588 = scale3;

            if (!(scale3 <= 1.0f))
            {
                value->unk2588 = 1.0f;
            }

            s32 state2 = 0;

            while (state2 < state)
            {
                float scale = value->unk2584 - 2.5f;
                value->unk2584 = scale;

                if (scale < 0.8f)
                {
                    value->unk2584 = 0.8f;
                }

                state2++;
                value->unk2580 += value->unk2584;
            }

            if (!(value->unk2580 <= 0.0f))
            {
                value->unk2580 = 0.0f;
            }

            if (!(value->unk2580 < 0.0f) && !(value->unk2588 < 1.0f))
            {
                value->unk253c++;
            }

            break;
        case 3:
            float scale4 = value->unk258c + value58;
            value->unk258c = scale4;

            if (!(scale4 <= 110.0f))
            {
                value->unk258c = 0.0f;
                value->unk2584 = 0.0f;
                value->unk253c++;
            }

            break;
        case 4:
            s32 state3 = 0;

            while (state3 < state)
            {
                value->unk2584 += 2.3f;

                if (!(value->unk2584 <= 24.0f))
                {
                    value->unk2584 = 24.0f;
                }

                state3++;
                value->unk2580 += value->unk2584;
            }

            float scale5 = value->unk2588 - 0.1f * value58;
            value->unk2588 = scale5;

            if (scale5 < 0.0f)
            {
                value->unk2588 = 0.0f;
                value->unk253c = 0;
            }

            break;
    }

    if (value->unk253c > 0)
    {
        value->unk2590 += 0.19f * value58;
    }
}

struct Battle20CBC0Object4;

struct Battle20CBC0Object3Bits2598
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

class Battle20CBC0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x8C];
    Battle20CBC0Object4* unk90[10];
    float unkb8;
    s8 unkbc[2];
    s8 unkbe;
    u8 unkbf;
    u8 unkc0[0x20];
    u8 unke0;
    u8 unke1;
    u8 unke2;
    u8 unke3[0x2445];
    s32 unk2528;
    s32 unk252c;
    s32 unk2530;
    s32 unk2534;
    s32 unk2538;
    s32 unk253c;
    float unk2540;
    float unk2544;
    float unk2548;
    float unk254c;
    u8 unk2550[0x8];
    float unk2558;
    float unk255c;
    u8 unk2560[0x8];
    float unk2568;
    float unk256c;
    u8 unk2570[0x24];
    float unk2594;
    union
    {
        u8 unk2598;
        Battle20CBC0Object3Bits2598 unk2598_bits;
    };
};

struct Battle20CBC0Object4
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

void func_00209D40(Battle209D40Owner* self, s32 list);

void func_0020BC20(Battle20BC20Owner* self, s32 list);

void func_0020B1D0(Battle20B1D0Object3* self, s32 value2);

void func_00209590(Battle209590Owner* self, s32 list);

void func_0020B6C0(Battle20B6C0Object2* self, s32 value);

void func_0020C950(Battle20C950Object* value);

/**
 * @brief Hide the gauge and delete it.
 * @param self Gauge.
 */
static inline void close_gauge(Battle20CBC0Object3* self)
{
    self->unkbe = 0;
    func_004D65C0(self);
    self->func_slot10();
}

/**
 * @brief Return the fury gauge.
 * @param manager Battle manager.
 * @return Gauge.
 */
static inline void* gauge_of(const BattleData* manager)
{
    return manager->unk10;
}

void func_0020CBC0(Battle20CBC0Object3* self)
{
    float ticks = D_1B6468->unk58;
    s32 steps = ticks;

    if (D_1B6468->unk68->unk01 >= 9)
    {
        close_gauge(self);
        return;
    }

    self->unk2598_bits.bit3 = self->unk2598_bits.bit2;
    void* gauge = gauge_of(D_1B6468);

    if (func_003F5D40(gauge) >= 0x1900)
    {
        self->unk2534 = 0x1900;
        self->unk2598_bits.bit2 = 1;
    }
    else
    {
        if (self->unk2538 >= 0x1900)
        {
            func_00112400(D_1B65F8, 0x1C1, 0, 0, 120, 0x40, 3000);
            func_00112400(D_1B65F8, 0x1E2, 0, 0, 0x70, 0x40, -4000);
            self->unk253c = 1;
        }

        self->unk2598_bits.bit2 = 0;
    }

    self->unk2538 = func_003F5D40(gauge);

    if (!(D_1B6468->unk68->unk02 & 0x29))
    {
        if (!(D_1B6468->unk68->unk02 & 0x12))
        {
            self->unk2540 += D_1B6468->unk58;

            if (!(self->unk2540 < self->unk2544))
            {
                self->unk2540 = 0.0f;
                BattleData* manager = D_1B6468;
                s32 bonus = (manager->unk68->unk66 & 0xFF00) >> 8 == ((manager->unk68->unk54 ^ manager->unk68->unk66) & 0xFF)
                                ? (manager->unk68->unk54 ^ D_1B6468->unk68->unk66) - 0x27
                                : 0;

                if (bonus > 0)
                {
                    s32 rate = clamp_rate(bonus - 10);
                    u16 key = ((rate & 0xFF) << 8) + (resident_next_random_word() & 0xFF);
                    manager->unk68->unk54 = rate ^ key;
                    manager->unk68->unk66 = key;
                    func_00112400(D_1B65F8, 0x10, 0, 0, 0x7F, 0x40, 0);
                }
            }
        }

        switch (self->unke0)
        {
            case 0:
                self->unke1 += static_cast<u8>(static_cast<s32>(D_1B6468->unk58));

                if (self->unke1 > 0xF)
                {
                    self->unk256c = -20.0f;
                    self->unke1 = 0;
                    self->unke0++;
                }

                break;
            case 1:
                self->unk255c += static_cast<float>(D_1B6468->unk58) * 0.04f;

                if (!(self->unk255c <= 1.0f))
                {
                    self->unk255c = 1.0f;
                }

                for (s32 i = 0; i < steps; i++)
                {
                    self->unk256c += 1.28f;

                    if (!(self->unk256c <= -0.8f))
                    {
                        self->unk256c = -0.8f;
                    }

                    self->unk2568 += self->unk256c;
                }

                if (self->unk2568 < 0.0f)
                {
                    self->unk2568 = 0.0f;
                }

                if (!(self->unk255c < 1.0f) && self->unk2568 <= 0.0f)
                {
                    self->unke0++;
                }

                break;
            case 2:
                if (self->unk2598 & 1)
                {
                    self->unk256c = 20.0f;
                    self->unke0++;
                }

                break;
            case 3:
                self->unk2594 -= ticks;

                if (self->unk2594 <= 0.0f)
                {
                    self->unke0++;
                }

                break;
            case 4:
                self->unk255c -= 0.03f * ticks;

                if (self->unk255c < 0.0f)
                {
                    self->unk255c = 0.0f;
                }

                for (s32 i = 0; i < steps; i++)
                {
                    self->unk256c -= 1.28f;

                    if (self->unk256c < 0.8f)
                    {
                        self->unk256c = 0.8f;
                    }

                    self->unk2568 += self->unk256c;
                }

                if (!(self->unk2568 <= 145.0f))
                {
                    self->unk2568 = 145.0f;
                }

                if (self->unk255c <= 0.0f && !(self->unk2568 < 145.0f))
                {
                    self->unke0++;
                }

                break;
            default:
                close_gauge(self);
                return;
        }

        u8 hidden = D_1B6468->unk68->unk07_bits.bit7;

        if (self->unk2598_bits.bit1 != hidden)
        {
            if (hidden == 1)
            {
                self->unke2 = 1;
            }
            else
            {
                self->unke2 = 2;
            }
        }

        self->unk2598_bits.bit1 = hidden;

        if (self->unke2 == 1)
        {
            self->unk2558 -= 0.08f * ticks;

            if (self->unk2558 < 0.0f)
            {
                self->unk2558 = 0.0f;
                self->unke2 = 0;
            }
        }
        else if (self->unke2 == 2)
        {
            self->unk2558 += 0.08f * ticks;

            if (!(self->unk2558 <= 1.0f))
            {
                self->unk2558 = 1.0f;
                self->unke2 = 0;
            }
        }

        s32 amount = func_003F5D40(gauge);

        if (self->unk2534 > amount)
        {
            self->unk2534 -= steps * 0x60;

            if (self->unk2534 <= amount)
            {
                self->unk2534 = amount;
            }

            func_0020B6C0((Battle20B6C0Object2*)self, steps * 4);
        }
        else
        {
            self->unk2534 += steps * 0x1C;

            if (self->unk2534 >= amount)
            {
                self->unk2534 = amount;
            }
        }

        if (self->unk2598_bits.bit2 != 0)
        {
            if (self->unk252c == 0)
            {
                self->unk2528 += steps * 4;

                if (self->unk2528 >= 120)
                {
                    self->unk2528 = 120;
                    self->unk252c++;
                }
            }
            else
            {
                self->unk2528 -= steps * 0x22;

                if (self->unk2528 <= 0)
                {
                    self->unk2528 = 0;
                    self->unk252c--;
                }
            }
        }
        else
        {
            if (func_003F5D40(gauge) > 0x1580)
            {
                self->unk2548 += 0.78f * ticks;
            }
            else
            {
                self->unk2548 += 0.22f * ticks;
            }

            if (!(self->unk2548 <= 50000.0f))
            {
                self->unk2548 = 0.0f;
            }
        }

        self->unk254c += 0.09f * ticks;

        if (!(self->unk254c <= 50000.0f))
        {
            self->unk254c = 0.0f;
        }

        if (!(D_1B6468->unk68->unk02 & 2))
        {
            self->unk2530 += steps;
        }

        func_0020C950((Battle20C950Object*)self);
    }

    self->unkb8 = self->unk2558 * self->unk255c;

    if (!(self->unkb8 <= 0.0f))
    {
        self->unkbc[self->unkbf] = 0;
        Battle20CBC0Object4* packet = self->unk90[self->unkbf];
        packet->unk08 = packet->unk00 + 0x40;
        packet->unk0c = packet->unk08;
        packet->unk15 = 1;
        resident_packet_set_alpha_2((ResidentPacket*)packet, *(s64*)0x4ED330);
        func_00209D40((Battle209D40Owner*)self, (s32)packet);
        func_0020BC20((Battle20BC20Owner*)self, (s32)packet);
        func_0020B1D0((Battle20B1D0Object3*)self, (s32)packet);

        if (self->unk253c > 0)
        {
            func_00209590((Battle209590Owner*)self, (s32)packet);
        }

        self->unkbc[self->unkbf] = 1;
        self->unkbe = 1;
    }
    else
    {
        self->unkbe = 0;
    }
}

struct Battle20D4E0Object4Bits2598
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

struct Battle20D4E0Object4
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x6];
    s16 unk6c;
    u8 unk6e[0x22];
    u8 unk90[46];
    s8 unkbe;
    u8 unkbf[0x11];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[9204];
    u8 unk24d8[16];
    u8 unk24e8[16];
    u8 unk24f8[16];
    u8 unk2508[16];
    u8 unk2518[16];
    s32 unk2528;
    s32 unk252c;
    s32 unk2530;
    s32 unk2534;
    s32 unk2538;
    s32 unk253c;
    s32 unk2540;
    float unk2544;
    s32 unk2548;
    s32 unk254c;
    s32 unk2550;
    float unk2554;
    float unk2558;
    s32 unk255c;
    u8 unk2560[0x8];
    float unk2568;
    s32 unk256c;
    float unk2570;
    s32 unk2574;
    u8 unk2578[0x1C];
    s32 unk2594;
    union
    {
        u8 unk2598;
        Battle20D4E0Object4Bits2598 unk2598_bits;
    };
};

struct Battle20D4E0Object3
{
    u8 unk00[0x20];
    s32 unk20;
    u8 unk24[0x4];
};

void func_001F2A00(GsGifTag* tag);

void func_001F2960(GsGifTag* tag);

/** @brief Create the packets, read the current large value and start with no particles. */
BattleClass15C750::BattleClass15C750() : BattleClass15C470(1)
{
    Battle20D4E0Object4* self = (Battle20D4E0Object4*)this;
    type_id = 0x400A;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;

    create_packets(packets, 0x5E2);
    self->unk2558 = 1.0f;
    self->unk255c = 0;
    self->unkbe = 1;
    self->unk2598_bits.bit0 = 0;
    self->unk2598_bits.bit1 = 0;
    self->unk2598_bits.bit2 = 0;
    func_001F2A00((GsGifTag*)self->unk24d8);
    func_001F2960((GsGifTag*)self->unk24e8);
    func_001F27E0((GsGifTag*)self->unk24f8);
    func_001F28C0((GsGifTag*)self->unk2508);
    func_001F2740((GsGifTag*)self->unk2518);
    self->unk2540 = 0;
    self->unk2544 = 180.0f;
    self->unk2548 = 0;
    self->unk254c = 0;
    self->unk2550 = 0x438F8000;
    self->unk2554 = -199.0f;
    self->unk2568 = 145.0f;
    self->unk256c = 0;
    self->unk2570 = 320.0f;
    self->unk2574 = 0;
    self->unk2594 = 0;
    self->unk2528 = 0;
    self->unk252c = 0;
    self->unk2530 = 0;
    self->unk2538 = ((LibProtectedValues*)D_1B6468->unk10)->get_large_value();
    Battle20D4E0Object3* target3 = (Battle20D4E0Object3*)self->unke4;
    self->unk2534 = self->unk2538;
    self->unk253c = 0;

    for (s32 i = 0; i < 230; i++)
    {
        target3->unk20 = 0;
        target3++;
    }
}

typedef struct N66Vector4Source { float x; float y; float z; float w; } N66Vector4Source;

void lib_vector_segment_interpolate(void* object);

float lib_float_segment_interpolate(void* object, float key);

void func_00217720(void* object);

void func_00218270(void* object);

void func_00217280(void* object);

struct Battle217D70Object;

void func_00217D70(Battle217D70Object* self);

void func_4CE4C0(float* output, const float* input);

extern u8 g_default_bounding_sphere[];
extern u8 D_177BE0[];
extern u8 D_174440[];
extern u8 D_1730F0[];
extern u8 D_15D2B0[];
extern u8 D_15D300[];

void func_00218990(void* object0);

void func_00219390(void* object0);

class Battle219400Object;

void* func_00219400(Battle219400Object* value);

typedef struct WrapperPointerSlots
{
    u8 pad00[0x10];
    void* field10;
    u8 pad14[8];
    void* field1C;
} WrapperPointerSlots;

typedef struct N59Receiver0_0020D730
{
    u32 unk00;
    u8 pad04[0xC];
    void* vtable;
} N59Receiver0_0020D730;

typedef struct ConstantByteSetterOwnertext_0020D730
{
    u8 unk00[0x60];
    u8 unk60;
} ConstantByteSetterOwnertext_0020D730;

typedef struct HalfwordGetterOwnertext_0020D730
{
    u8 unk00[0x18];
    s16 unk18;
    s16 unk1a;
    u8 unk1c[0x4];
    s16 unk20;
    s16 unk22;
    u8 unk24[0x4];
    s16 unk28;
    s16 unk2a;
    u8 unk2c[0xC];
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0xC];
    s16 unk48;
    s16 unk4a;
} HalfwordGetterOwnertext_0020D730;

typedef struct WordGetterOwnertext_0020D730
{
    u8 unk00[0x4];
    u32 unk04;
    u8 unk08[0x8];
    u32 unk10;
    u8 unk14[0x4];
    u32 unk18;
    u8 unk1c[0x4];
    u32 unk20;
    u8 unk24[0xC];
    u32 unk30;
    u8 unk34[0xC];
    u32 unk40;
} WordGetterOwnertext_0020D730;

typedef struct ClearForwardWordOwnertext_0020D730
{
    u8 unk00[0x48];
    u32 unk48;
    u32 unk4c;
} ClearForwardWordOwnertext_0020D730;

/** Four consecutive words cleared by the small reset helpers. */
typedef struct FourWordClearOwnertext_0020D730
{
    u32 words[4];
} FourWordClearOwnertext_0020D730;

typedef struct FlagQuadwordOwnertext_0020D730 { u8 unk00[0x20]; unsigned __int128 slots[3]; u8 ready; } FlagQuadwordOwnertext_0020D730;

typedef struct FlagFloatQuadOwnertext_0020D730
{
    u8 unk00[0x30];
    float values[4];
    u8 unk40[0x10];
    u8 flag50;
} FlagFloatQuadOwnertext_0020D730;

typedef struct FlagFloatTripleOwnertext_0020D730 { u8 pad00[0x40]; float values[3]; u8 pad4C[4]; u8 flag50; } FlagFloatTripleOwnertext_0020D730;

typedef struct PackedModePair
{
    u8 lowMode : 4;
    u8 highMode : 4;
    u8 hasModeFour : 1;
    u8 unk01_1_7 : 7;
} PackedModePair;

typedef struct PackedModesOwner
{
    u8 unk00[0x22];
    PackedModePair at22;
    u8 unk24[0x6];
    PackedModePair at2a;
    u8 unk2c[0x6];
    PackedModePair at32;
    u8 unk34[0xE];
    PackedModePair at42;
    u8 unk44[0xE];
    PackedModePair at52;
} PackedModesOwner;

typedef struct FloatKeyScanEntry_text_0020D730_08
{
    float key00;
    u8 unk04[0x4];
} FloatKeyScanEntry_text_0020D730_08;

typedef struct FloatDiffEntry_text_0020D730_08
{
    u32 unk00;
    float value;
} FloatDiffEntry_text_0020D730_08;

typedef struct FloatDiffEntry_text_0020D730_10
{
    u32 unk00;
    float value;
    u8 unk08[8];
} FloatDiffEntry_text_0020D730_10;

typedef struct FloatKeyScanOwner_text_0020D730_08
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_08* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_0020D730_08;

typedef struct FloatKeyScanEntry_text_0020D730_10
{
    float key00;
    u8 unk04[0x8];
    float key0c;
} FloatKeyScanEntry_text_0020D730_10;

typedef struct FloatKeyScanOwner_text_0020D730_10
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_10* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_0020D730_10;

typedef struct FloatKeyScanEntry_text_0020D730_20
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x10];
} FloatKeyScanEntry_text_0020D730_20;

typedef struct FloatKeyScanOwner_text_0020D730_20
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_20* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_0020D730_20;

typedef struct FloatKeyScanEntry_text_0020D730_30
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x20];
} FloatKeyScanEntry_text_0020D730_30;

typedef struct FloatKeyScanOwner_text_0020D730_30
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_0020D730_30* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0x6];
    s16 count20;
    u8 unk22[0x6];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_0020D730_30;

#define PACK_POSITION(x, y) ((s64)(x) | (s64)(y) << 16 | (s64)0xFFF31B << 32)

struct Battle20D730Cursor
{
    u8 unk00[0x98];
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x2C];
    s64 unke8;
    s64 unkf0;
    u8 unkf8[0x10];
    s64 unk108;
    s64 unk110;
    u8 unk118[0xA0];
    float unk1b8;
    float unk1bc;
    u8 unk1c0[0x22];
    u8 unk1e2;
    u8 unk1e3[0x5];
    u8 unk1e8;
};

void func_0020D730(Battle20D730Cursor* self, s32 buffer)
{
    resident_packet_reserve((ResidentPacket*)buffer, 3);
    float alpha = self->unkb8;
    s32 origin_x = self->unk98;
    float scale_x = self->unka8;
    s32 origin_y = self->unk9c;
    float scale_y = self->unkac;
    s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 6);
    *packet++ = self->unke8;
    *packet++ = self->unkf0;
    u32 outer;
    s32 icon;
    s32 length;
    u32 tint;
    s32 right;
    s32 y;
    u32 inner;

    if (self->unk1e8 != 0)
    {
        outer = 0xE0A028;
        inner = 0x70AC300C;
        icon = 52;
        tint = 0x80807862;
    }
    else if (self->unk1e2 == 0)
    {
        outer = 0xE0A028;
        inner = 0x70AC300C;
        icon = 52;
        tint = 0x80807862;
    }
    else if (self->unk1e2 == 1)
    {
        outer = 0x20B0E8;
        inner = 0x70081E98;
        icon = 51;
        tint = 0x80507780;
    }
    else
    {
        outer = 0x40E820;
        tint = 0;
        icon = -1;
        inner = 0x701E9808;
    }

    length = 40.0f + self->unk1b8 * scale_x;
    right = self->unk1bc + (640.0f * scale_x + (float)origin_x);
    y = 0.5f * (8.8f * scale_y) + (147.0f * scale_y + (float)origin_y);
    *packet++ = 0x24C;
    fade_color(outer, alpha);
    length = right - length;
    *(u32*)packet++ = outer;
    *packet++ = (s64)(y << 4) << 16 | (s64)(length << 4) | (s64)0xFFF31B << 32;
    fade_color(inner, alpha);
    *(u32*)packet++ = inner;
    *packet++ = PACK_POSITION(right << 4, y << 4);
    *(u32*)packet++ = outer;
    s32 bottom = y + (s32)(0.5f * (22.0f * scale_y));
    *packet++ = PACK_POSITION((s32)(16.0f * ((float)length - 16.0f)), bottom << 4);
    *(u32*)packet++ = inner;
    *packet++ = PACK_POSITION(right << 4, bottom << 4);
    *packet++ = 0;

    if (icon >= 0)
    {
        *packet++ = self->unk108;
        *packet++ = self->unk110;
        *packet++ = 0x256;
        u32* rgba = (u32*)packet++;
        set_color(rgba, scale_alpha(tint, alpha));
        BattleImageRegion* image = get_image(icon);
        length = 1.05f * (float)(u32)image->width;
        s32 height = 1.05f * (float)(u32)image->height;
        y = bottom - 5;
        right = self->unk1bc + ((float)origin_x + (640.0f - (float)length - 24.0f) * scale_x);
        set_uv((float*)packet++, image->uv_start);
        *packet++ = pack_position(right, y, 0xFFF31B);
        set_uv((float*)packet++, image->uv_end);
        *packet++ = pack_position((float)right + (float)length * scale_x, (float)y + 0.5f * (float)height * scale_y, 0xFFF31B);
    }

    resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
}

struct Battle20DE80Point
{
    float unk00;
    float unk04;
    u8 unk08[0x8];
};

struct Battle20DE80Cursor
{
    u8 unk00[0xA8];
    float unka8;
    float unkac;
    u8 unkb0[0x8];
    float unkb8;
    u8 unkbc[0x2C];
    s64 unke8;
    s64 unkf0;
    s64 unkf8;
    s64 unk100;
    s64 unk108;
    s64 unk110;
    s32 unk118[4];
    u8 unk128[4];
    u8 unk12c[0x88];
    s32 unk1b4;
    u8 unk1b8[0x26];
    s8 unk1de;
    u8 unk1df[0x2];
    u8 unk1e1;
    u8 unk1e2[0x4E];
    Battle20DE80Point unk230[1];
};

struct Battle20DE80Shadow
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    s64 unk28;
    s64 unk30;
    s64 unk38;
};

struct Battle20DE80Band
{
    s64 unk00;
    s64 unk08;
    s64 unk10;
    u32 unk18;
    u8 unk1c[0x4];
    s64 unk20;
    u32 unk28;
    u8 unk2c[0x4];
    s64 unk30;
    u32 unk38;
    u8 unk3c[0x4];
    s64 unk40;
    u32 unk48;
    u8 unk4c[0x4];
    s64 unk50;
    s64 unk58;
};

extern u32 D_3DC080[][2];

s32 func_00137250(s32 value0);

/** Pack a corner given in fixed-point units. */
#define PACK_WINDOW_POSITION(x, y) ((s64)(x) | (s64)(y) << 16 | (s64)0xFFF43D << 32)

/** Mix one channel of two packed colors, eighteen steps apart. */
#define MIX_CHANNEL(from, to, shift, step) \
    (((*(from) >> (shift)) & 0xFF) + (step) * (s32)(((*(to) >> (shift)) & 0xFF) - ((*(from) >> (shift)) & 0xFF)) / 18)

/**
 * @brief Combine a color with a scaled alpha.
 * @param color Packed color without alpha.
 * @param level Alpha level, up to 128.
 * @param alpha Window alpha factor.
 * @return Packed color.
 */
static inline u32 with_alpha(u32 color, float level, float alpha)
{
    return (u32)(level * alpha) << 24 | color;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
void func_0020DE80(Battle20DE80Cursor* self, s32 buffer)
{
    float width = 33.0f;
    float alpha = self->unkb8;
    float scale_x = self->unka8;
    float scale_y = self->unkac;
    s32 ticks = D_1B6468->unk58;

    if (D_1B6468->unk68->unk02 & 0x29)
    {
        ticks = 0;
    }

    s32 kind = self->unk1de;

    if (kind <= -1)
    {
        kind = self->unk1e1;
    }
    else if (kind == 0)
    {
        kind = 0;
    }
    else
    {
        kind = 1;
    }

    const u32* from = &D_3DC080[kind][0];
    const u32* to = &D_3DC080[kind][1];
    u32 colors[4];

    for (s32 i = 0; i < 4; i++)
    {
        s32* step = &self->unk118[i];
        colors[3 - i] = 0x80000000;
        colors[3 - i] |= MIX_CHANNEL(from, to, 0, self->unk118[i]);
        colors[3 - i] |= MIX_CHANNEL(from, to, 8, self->unk118[i]) << 8;
        colors[3 - i] |= MIX_CHANNEL(from, to, 16, self->unk118[i]) << 16;
        u8& falling = self->unk128[i];

        if (falling == 0)
        {
            *step += ticks;

            if (*step >= 18)
            {
                *step = 18 - *step % 18;
                falling++;
            }
        }
        else
        {
            *step -= ticks;

            if (*step <= 0)
            {
                *step = func_00137250(*step);
                falling--;
            }
        }

        width -= 11.0f;
    }

    for (s32 row = 0; row < self->unk1b4; row++)
    {
        float x = self->unk230[row].unk00;
        float y = self->unk230[row].unk04;
        s32 left[4];
        s32 top[4];

        if (self->unk1e1 != 3)
        {
            s64* packet = (s64*)resident_packet_reserve((ResidentPacket*)buffer, 3);
            *packet++ = self->unk108;
            *packet++ = self->unk110;
            *packet++ = 0x256;
            set_color((u32*)packet++, with_alpha(0x808080, 128.0f, alpha));
            BattleImageRegion* image = get_image(1);
            s32 icon_x = x + (float)(-image->width / 2 + 2) * scale_x;
            s32 icon_y = y - 20.5f * scale_y;
            set_uv((float*)packet++, image->uv_start);
            *packet++ = PACK_WINDOW_POSITION(icon_x << 4, icon_y << 4);
            set_uv((float*)packet++, image->uv_end);
            *packet++ = PACK_WINDOW_POSITION((s32)(16.0f * ((float)icon_x + (float)(u32)image->width * scale_x)),
                                      (s32)(16.0f * ((float)icon_y + (float)(u32)image->height / 2.0f * scale_y)));
            resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)packet);
        }

        Battle20DE80Shadow* shadow = (Battle20DE80Shadow*)resident_packet_reserve((ResidentPacket*)buffer, 6);
        float narrow = 33.0f;

        for (s32 i = 0; i < 4; i++)
        {
            left[i] = x - narrow / 2.0f * scale_x;
            top[i] = y + scale_y * (2.5f * (float)i - 10.0f);
            narrow -= 11.0f;
        }

        width = 33.0f;

        for (s32 i = 0; i < 2; i++)
        {
            shadow->unk00 = self->unkf8;
            s32 grow_x = scale_x * (float)(i * 4 + 4);
            shadow->unk08 = self->unk100;
            s32 grow_y = scale_y * (float)((i * 2 + 2) / 2);
            shadow->unk10 = 0x24C;
            u32 color = with_alpha(0x101010, 64.0f, alpha);
            shadow->unk18 = color;
            shadow->unk20 = PACK_WINDOW_POSITION((left[0] - grow_x) << 4, (top[0] - grow_y) << 4);
            shadow->unk28 = PACK_WINDOW_POSITION((s32)(16.0f * ((float)grow_x + ((float)left[0] + 33.0f * scale_x))), (top[0] - grow_y) << 4);
            shadow->unk30 = PACK_WINDOW_POSITION(left[3] << 4, (top[3] + grow_y + 1) << 4);
            shadow->unk38 = PACK_WINDOW_POSITION(left[3] << 4, (top[3] + grow_y + 1) << 4);
            shadow++;
        }

        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)shadow);
        Battle20DE80Band* band = (Battle20DE80Band*)resident_packet_reserve((ResidentPacket*)buffer, 15);

        for (s32 i = 0; i < 3; i++)
        {
            float next = width - 11.0f;
            band->unk00 = self->unke8;
            band->unk08 = self->unkf0;
            band->unk10 = 0x24C;
            band->unk18 = scale_alpha(colors[i], alpha);
            band->unk20 = PACK_WINDOW_POSITION(left[i] << 4, top[i] << 4);
            band->unk28 = scale_alpha(colors[i], alpha);
            band->unk30 = pack_fixed_position((s32)(16.0f * ((float)left[i] + width * scale_x)), top[i] << 4, 0xFFF43D);
            band->unk38 = scale_alpha(colors[i + 1], alpha);
            band->unk40 = PACK_WINDOW_POSITION(left[i + 1] << 4, top[i + 1] << 4);
            band->unk48 = scale_alpha(colors[i + 1], alpha);
            band->unk50 = pack_fixed_position((s32)(16.0f * ((float)left[i + 1] + next * scale_x)), top[i + 1] << 4, 0xFFF43D);
            band->unk58 = 0;
            width = next;
            band++;
        }

        resident_packet_align_cursor((ResidentPacket*)buffer, (u8*)band);
    }
}
#pragma pop

struct Battle20EB20Object;
struct Battle20EB20Object3;
struct Battle20EB20Object7;
struct Battle20EB20Object4;
struct Battle20EB20Object5;

struct Battle20EB20Object6
{
    u8 unk00[0x90];
    Battle20EB20Object* unk90[11];
    s8 unkbc[3];
    u8 unkbf;
    u8 unkc0[0x20];
    u8 unke0;
    u8 unke1[0x4F];
    Battle20EB20Object7* unk130[11];
    Battle20EB20Object7* unk15c;
    Battle20EB20Object4* unk160;
    Battle20EB20Object5* unk164;
    u8 unk168[0x44];
    s32 unk1ac;
    s32 unk1b0;
    s32 unk1b4;
    u8 unk1b8[0x4];
    float unk1bc;
    u8 unk1c0[0x8];
    float unk1c8;
    u8 unk1cc[0x8];
    float unk1d4;
    u8 unk1d8[0x6];
    s8 unk1de;
    u8 unk1df[0x5];
    u8 unk1e4;
    u8 unk1e5[0x3];
    u8 unk1e8;
    u8 unk1e9[0xB];
    float unk1f4;
    u8 unk1f8[0x28];
    FieldVec4A unk220;
    FieldVec4A unk230[1];
};

struct Battle20EB20Object
{
    s32 unk00;
    u8 unk04[0x4];
    s32 unk08;
    s32 unk0c;
    u8 unk10[0x5];
    s8 unk15;
};

struct Battle20EB20Object2
{
    u8 unk00[0x18];
    s32 unk18;
    u8 unk1c[0x4C];
    Battle20EB20Object3* unk68;
};

struct Battle20EB20Object3
{
    u8 unk00[0x56];
    u16 unk56;
    u16 unk58;
};

struct Battle20EB20Object7
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x628];
    float unk698;
};

struct Battle20EB20Object4
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
};

struct Battle20EB20Object5
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
};

struct Battle20EF00Object;

void func_0020EF00(void* self, Battle20EF00Object* object, float amount);

void func_0020DE80(Battle20DE80Cursor* self, s32 buffer);

void func_0020D730(Battle20D730Cursor* self, s32 buffer);

void func_0020EB20(Battle20EB20Object6* value)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    s32 state3;
    Battle20EB20Object7* target5;
    value->unkbc[value->unkbf] = 0;
    Battle20EB20Object* target3 = value->unk90[value->unkbf];
    target3->unk08 = target3->unk00 + 0x40;
    target3->unk0c = target3->unk08;
    target3->unk15 = 1;
    resident_packet_set_alpha_2((ResidentPacket*)target3, *(s64*)0x4ED330);
    Battle20EB20Object3* target4 = ((Battle20EB20Object2*)D_1B6468)->unk68;
    u16 value56 = target4->unk56;
    u16 value58 = target4->unk58;
    resident_packet_set_tex0_2((ResidentPacket*)target3, (((u64)value58 << 6) & ~0x3FULL) << 31 | 0x8000000621300000ULL);
    resident_packet_set_tex0_2((ResidentPacket*)target3, (u64)value56 | 0x626C20000ULL | (u64)value58 << 37);
    value->unk1b4 = 0;

    if (value->unk1e4 == 0 || value->unk1e8 != 0)
    {
        state3 = 1;
    }
    else
    {
        state3 = value->unk1ac;
    }

    s32 state2 = 0;

    if (value->unke0 != 0)
    {
        s32 state = 0;

        while (state < state3)
        {
            if (value->unk1e4 == 0 || value->unk1e8 != 0)
            {
                if (value->unk1e8 != 0)
                {
                    target5 = value->unk15c;
                }
                else
                {
                    target5 = value->unk130[value->unk1b0];
                }

                vector = value->unk220;
            }
            else
            {
                target5 = value->unk130[state];
                vector = target5->unk60;
                vector.y -= target5->unk698;
            }

            func_0020EF00(value, (Battle20EF00Object*)target5, value->unk1d4);
            vu0_load_matrix((void*)(((Battle20EB20Object2*)D_1B6468)->unk18 + 0x120));
            vu0_start_microprogram_vf5(&vector);
            vu0_wait_microprogram();
            vu0_read_vf6(&vector2);
            float scale2 = vector2.x - 2048.0f;
            float scale = vector2.y - 2048.0f;

            if (scale2 <= 256.0f && !(scale2 < -256.0f) && scale <= 240.0f && !(scale < -208.0f) && !(vector2.z < 0.0f))
            {
                if (!(scale2 <= 240.0f))
                {
                    scale2 = 240.0f;
                }
                else if (scale2 < -240.0f)
                {
                    scale2 = -240.0f;
                }

                if (scale < -148.0f)
                {
                    scale = -148.0f;
                }

                vector2.x = 2048.0f + scale2;
                vector2.y = 2048.0f + scale + value->unk1f4;
                value->unk230[state2] = vector2;
                state2++;
            }

            state++;
        }

        value->unk1b4 = state2;
    }

    if (value->unk1b4 > 0)
    {
        func_0020DE80((Battle20DE80Cursor*)value, (s32)target3);
    }

    if (value->unk1de <= -1)
    {
        func_0020D730((Battle20D730Cursor*)value, (s32)target3);
    }

    Battle20EB20Object4* target = value->unk160;

    if (target != 0)
    {
        target->unk18 = 76.0f + value->unk1bc;
        target->unk1c = 70.0f;
        target->unk3c = 1;
    }

    Battle20EB20Object5* target2 = value->unk164;

    if (target2 != 0)
    {
        target2->unk18 = -300.0f + value->unk1c8;
        target2->unk1c = 68.0f;
        target2->unk3c = 1;
    }

    value->unkbc[value->unkbf] = 1;
}

struct Battle20EF00Object
{
    u8 unk00[0x20];
    FieldVec4A unk20;
};

float func_002705C0(void* object0, void* object1, s32 value2);

/**
 * @brief Set the same X, Y and Z of an object's vector to one amount and apply it.
 * @param self Unused.
 * @param object Object.
 * @param amount Amount.
 */
void func_0020EF00(void* self, Battle20EF00Object* object, float amount)
{
    FieldVec4A vector = object->unk20;
    vector.x = amount;
    vector.y = amount;
    vector.z = amount;
    func_002705C0(object, &vector, 0);
}

struct Battle20EF40Object
{
    u8 unk00[0x130];
    s32 unk130[11];
    void* unk15c;
    u8 unk160[0x4C];
    s32 unk1ac;
    u8 unk1b0[0x38];
    u8 unk1e8;
};

/**
 * @brief Call func_0020EF00 for the single item or for every item of the list.
 * @param self Object.
 */
void func_0020EF40(Battle20EF40Object* self)
{
    if (self->unk1e8 != 0)
    {
        func_0020EF00(self, (Battle20EF00Object*)self->unk15c, 1.0f);
        return;
    }

    for (s32 i = 0; i < self->unk1ac; i++)
    {
        func_0020EF00(self, (Battle20EF00Object*)self->unk130[i], 1.0f);
    }
}

struct Battle20EFD0Object7;
struct Battle20EFD0Object9;
struct Battle20EFD0Object3;
struct Battle20EFD0Object10;
struct Battle20EFD0Object4;
struct Battle20EFD0Object5;
struct Battle20EFD0Object8;
struct Battle20EFD0Object6;

struct Battle20EFD0Object2
{
    u8 unk00[0x12C];
    Battle20EFD0Object7* unk12c;
    Battle20EFD0Object3* unk130[11];
    Battle20EFD0Object3* unk15c;
    Battle20EFD0Object4* unk160;
    u8 unk164[0x4];
    Battle20EFD0Object5* unk168;
    u8 unk16c[0x30];
    s32 unk19c;
    u8 unk1a0[0xC];
    s32 unk1ac;
    s32 unk1b0;
    u8 unk1b4[0x4];
    float unk1b8;
    float unk1bc;
    float unk1c0;
    float unk1c4;
    u8 unk1c8[0x8];
    float unk1d0;
    u8 unk1d4[0xA];
    s8 unk1de;
    u8 unk1df;
    u8 unk1e0[0x2];
    u8 unk1e2;
    u8 unk1e3;
    u8 unk1e4;
    u8 unk1e5[0x3];
    u8 unk1e8;
    s8 unk1e9;
    u8 unk1ea[0x26];
    FieldVec4A unk210[2];
};

struct Battle20EFD0Object7
{
    u8 unk00[0x78];
    Battle20EFD0Object3* unk78[11];
};

struct Battle20EFD0ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle20EFD0Pad
{
    u8 unk00[0x20];
    s32 unk20;
    s32 unk24;
    u8 unk28[0x1C];
};

struct Battle20EFD0Object
{
    Battle20EFD0Pad* unk00;
    u8 unk04[0x14];
    Battle20EFD0Object8* unk18;
    u8 unk1c[0x10];
    union
    {
        u8 unk2c;
        Battle20EFD0ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x37];
    s32 unk64;
    Battle20EFD0Object9* unk68;
    u8 unk6c[0x4];
    Battle20EFD0Object3* unk70;
};

struct Battle20EFD0Object9
{
    u8 unk00;
    u8 unk01[0x107];
    s32 unk108;
};

struct Battle20EFD0Object3
{
    /**
     * @brief Return the position.
     * @return Position.
     */
    const FieldVec4A& position() const
    {
        return unk60;
    }

    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x2F];
    u8 unk553;
    u8 unk554[0x144];
    float unk698;
    u8 unk69c[0x4E8];
    Battle20EFD0Object10* unkb84;
};

struct Battle20EFD0Object10
{
    s16 unk00;
};

struct Battle20EFD0Object4
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x42];
    float unk80;
};

struct Battle20EFD0Object5
{
    u8 unk00[0x58];
    s32 unk58;
};

struct Battle20EFD0Object8
{
    u8 unk00[0x80];
    Battle20EFD0Object6* unk80;
};

struct Battle20EFD0Object6
{
    u8 unk00[0x11C];
    Battle20EFD0Object3* unk11c;
    s8 unk120;
};

struct Battle39EF50Object2;

void func_0039EF50(Battle39EF50Object2* self, s32 value);

/** Test whether a character can't be picked: a fallen enemy, or a fallen ally while the manager allows them. */
#define IS_SKIPPED(character)                                                                                          \
    ((func_0028FDF0((BattleActor*)character, 0) == 1 || (((Battle20EFD0Object*)D_1B6468)->unk2c_bits.bit7 != 0 && func_0028FDF0((BattleActor*)character, 0) == 0))        \
     && func_00291010((BattleActor*)character))

/**
 * @brief Store the shown target character.
 * @param manager Battle manager.
 * @param target Character.
 */
static inline void set_target(Battle20EFD0Object* manager, Battle20EFD0Object3* target)
{
    manager->unk70 = target;
}

/**
 * @brief Read the newly pressed buttons of a controller.
 * @param manager Battle manager.
 * @param port Controller number.
 * @return Button bits.
 */
static inline s32 pressed_buttons(const Battle20EFD0Object* manager, s32 port)
{
    return manager->unk00[port].unk20 & manager->unk00[port].unk24;
}

void func_0020EFD0(Battle20EFD0Object2* self)
{
    FieldVec4A positions[11];
    vu0_load_matrix((void*)((s32)((Battle20EFD0Object*)D_1B6468)->unk18 + 0x120));

    for (s32 i = 0; i < self->unk1ac; i++)
    {
        Battle20EFD0Object3* character = self->unk130[i];
        FieldVec4A position = character->position();
        FieldVec4A screen;
        float height = character->unk698;
        position.y -= 10.0f + height;
        vu0_start_microprogram_vf5(&position);
        vu0_wait_microprogram();
        vu0_read_vf6(&screen);
        screen.x -= 2048.0f;
        screen.y -= 2048.0f;
        screen.z = 1.0f;
        screen.w = 1.0f;
        positions[i] = screen;
    }

    s32 current = self->unk1b0;
    s32 pressed = pressed_buttons(((Battle20EFD0Object*)D_1B6468), self->unk1df);
    bool moved = false;

    if ((pressed & 0xF0) || self->unk1e3 != 0)
    {
        s32 direction;
        u8 found;
        s32 found_list[11];
        s32 count;
        float left;
        float right;
        float top;
        float bottom;

        if (self->unk1e3 == 0)
        {
            float step_left;
            float step_right;
            float step_top;
            float step_bottom;
            left = positions[current].x;
            top = positions[current].y;
            right = left;
            bottom = top;

            if (pressed & 0x10)
            {
                step_left = -9.0f;
                step_right = 9.0f;
                step_top = -30.0f;
                step_bottom = 0.0f;
                direction = 0;
            }
            else if (pressed & 0x40)
            {
                step_left = -9.0f;
                step_right = 9.0f;
                step_bottom = 30.0f;
                step_top = 0.0f;
                direction = 1;
            }
            else if (pressed & 0x80)
            {
                step_left = -37.0f;
                step_top = -10.0f;
                step_bottom = 10.0f;
                step_right = 0.0f;
                direction = 2;
            }
            else if (pressed & 0x20)
            {
                direction = 3;
                step_right = 37.0f;
                step_left = 0.0f;
                step_top = -10.0f;
                step_bottom = 10.0f;
            }

            found = false;

            for (s32 i = 0; i < self->unk1ac; i++)
            {
                if (i == current)
                {
                    continue;
                }

                Battle20EFD0Object3* character = self->unk130[i];

                if (IS_SKIPPED(character))
                {
                    continue;
                }

                if (direction == 0 && positions[i].y < top)
                {
                    found = true;
                    break;
                }

                if (direction == 1 && positions[i].y > top)
                {
                    found = true;
                    break;
                }

                if (direction == 2 && positions[i].x < left)
                {
                    found = true;
                    break;
                }

                if (direction == 3 && positions[i].x > left)
                {
                    found = true;
                    break;
                }
            }

            if (found == false)
            {
                goto done;
            }

            count = 0;

            do
            {
                found = false;
                left += step_left;
                right += step_right;
                top += step_top;
                bottom += step_bottom;

                for (s32 i = 0; i < self->unk1ac; i++)
                {
                    if (i == current)
                    {
                        continue;
                    }

                    Battle20EFD0Object3* character = self->unk130[i];

                    if (IS_SKIPPED(character))
                    {
                        continue;
                    }

                    float x = positions[i].x;
                    float y = positions[i].y;

                    if (left < x && x < right && top < y && y < bottom)
                    {
                        found = true;
                        found_list[count++] = i;
                    }
                }
            } while (!found);

            left = positions[current].x;
            top = positions[current].y;
        }

        s32 nearest = 0;
        float best = 3.4028235e38f;

        if (self->unk1e3 != 0)
        {
            for (s32 i = 0; i < self->unk1ac; i++)
            {
                if (i == current)
                {
                    continue;
                }

                Battle20EFD0Object3* character = self->unk130[i];

                if (IS_SKIPPED(character))
                {
                    continue;
                }

                float dx = left - positions[i].x;
                float dy = top - positions[i].y;
                float distance = ee_sqrt(dx * dx + dy * dy);

                if (!(best <= distance))
                {
                    best = distance;
                    nearest = i;
                }
            }
        }
        else
        {
            for (s32 i = 0; i < count; i++)
            {
                s32 index = found_list[i];
                float dx = left - positions[index].x;
                float dy = top - positions[index].y;
                float distance = ee_sqrt(dx * dx + dy * dy);

                if (!(best <= distance))
                {
                    best = distance;
                    nearest = index;
                }
            }
        }

        self->unk1b0 = nearest;
        self->unk1e2 = func_0028FDF0((BattleActor*)self->unk130[self->unk1b0], 0);

        if (nearest != current)
        {
            moved = true;
        }
    }

done:
    if (current != self->unk1b0)
    {
        s32 message = self->unk130[self->unk1b0]->unkb84->unk00;
        s32 color;

        if (self->unk1de <= -1)
        {
            if (self->unk1e2 == 0)
            {
                message += 0x2BB;
                color = 0x80F0AC30;
            }
            else
            {
                color = 0x801C68F0;
            }
        }
        else if (self->unk1de == 0)
        {
            color = 0x801C68F0;
        }
        else
        {
            color = 0x80F0AC30;
        }

        if (self->unk168 != 0)
        {
            func_0039EF50((Battle39EF50Object2*)self->unk168, color);
        }

        Battle20EFD0Object4* label = self->unk160;

        if (label != 0)
        {
            func_004C6DF0(label, ((Battle20EFD0Object*)D_1B6468)->unk68->unk108, message, 0);
            float scale = 1.1f;
            s32 width = func_004C6A40(label);

            if (width >= 0x11)
            {
                scale = 0.9f;
            }
            else if (width >= 0xC)
            {
                scale = 0.96f;
            }

            label->unk80 = 0.9166667f * scale;
            label->unk3c = 1;
            self->unk1b8 = *(float*)((u8*)func_004C69B0(label) + 8);
        }

        Battle20EFD0Object6* shadow = ((Battle20EFD0Object*)D_1B6468)->unk18->unk80;

        if (shadow != 0)
        {
            shadow->unk11c = self->unk130[self->unk1b0];
        }

        set_target(((Battle20EFD0Object*)D_1B6468), self->unk130[self->unk1b0]);
        func_0020EF00(self, (Battle20EF00Object*)self->unk130[current], 1.0f);
        self->unk1d0 = 1.0f;
    }

    if (moved)
    {
        func_00112400(D_1B65F8, 0, 0, 0, 0x7F, 0x40, 0);
    }
}

struct Battle20F850Object2
{
    u8 unk00[0xE0];
    s8 unke0;
    u8 unke1[0x4F];
    s32 unk130;
    u8 unk134[0x34];
    s32 unk168;
    s32 unk16c;
    u8 unk170[0x28];
    s32 unk198;
    u8 unk19c[0x14];
    s32 unk1b0;
    u8 unk1b4[0xC];
    float unk1c0;
    u8 unk1c4[0x1C];
    u8 unk1e0;
    u8 unk1e1[0x3];
    u8 unk1e4;
};

struct Battle20F850Object
{
    s32 unk00;
};

struct Battle20F850Object3
{
    s32 unk00;
    u8 unk04[0x12C];
};

struct Battle39EFE0Object3;

void func_0039EFE0(Battle39EFE0Object3* self, float amount);

void func_0020EF40(Battle20EF40Object* self);

void func_0020F850(Battle20F850Object2* self)
{
    if (self->unk1e0 != 0xFF)
    {
        void* value168 = (void*)self->unk168;

        if (value168 != 0)
        {
            func_0039EFE0((Battle39EFE0Object3*)value168, 0.0f);
        }

        self->unk1c0 = 56.0f;
        self->unke0 = 0;
        BattleData_18_80* target2 = D_1B6468->unk18->unk80;

        if (target2 != 0)
        {
            target2->unk11c = 0;
            target2->unk120 = 0;
        }

        Battle20F850Object* target = (Battle20F850Object*)&self->unk16c;
        D_1B6468->unk70 = 0;
        D_1B6468->unk64 = 0;

        for (s32 i = 0; i < 0xB; i++)
        {
            target->unk00 = 0;
            target++;
        }

        s32 state2 = 0;

        if (self->unk1e4 != 0)
        {
            s32 state = 0;
            Battle20F850Object2* target3 = self;
            Battle20F850Object2* target4 = self;

            do
            {
                s32 value130 = target3->unk130;

                if (value130 != 0)
                {
                    target4->unk16c = value130;
                    state2++;
                    target4 = (Battle20F850Object2*)((u8*)target4 + 4);
                }

                state++;
                target3 = (Battle20F850Object2*)((u8*)target3 + 4);
            } while (state < 0xB);
        }
        else
        {
            state2++;
            Battle20F850Object3* target5 = (Battle20F850Object3*)(self->unk1b0 * 4);
            target5 = (Battle20F850Object3*)((s32)target5 + (s32)self);
            target5++;
            self->unk16c = target5->unk00;
        }

        self->unk198 = state2;
        D_1B6468->unk2c_bits.bit4 = 0;
        func_0020EF40((Battle20EF40Object*)self);
    }
}

struct Battle20F990Object13;
struct Battle20F990Object10;
struct Battle20F990Object5;
struct Battle20F990Object8;
struct Battle20F990Object9;

struct Battle20F990Object14
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[0x4];
};

struct Battle20F990Object6
{
    s8 unk00;
    u8 unk01[0xB7];
    float unkb8;
    u8 unkbc[0x2];
    s8 unkbe;
    u8 unkbf[0x21];
    u8 unke0;
    u8 unke1;
    u8 unke2[0x4A];
    Battle20F990Object13* unk12c;
    Battle20F990Object5* unk130[12];
    Battle20F990Object9* unk160;
    Battle20F990Object8* unk164;
    void* unk168;
    u8 unk16c[0x3C];
    s32 unk1a8;
    s32 unk1ac;
    s32 unk1b0;
    u8 unk1b4[0x8];
    float unk1bc;
    float unk1c0;
    float unk1c4;
    float unk1c8;
    float unk1cc;
    float unk1d0;
    float unk1d4;
    u16 unk1d8;
    u16 unk1da;
    u16 unk1dc;
    s8 unk1de;
    u8 unk1df;
    s8 unk1e0;
    u8 unk1e1;
    u8 unk1e2[0x1];
    u8 unk1e3;
    u8 unk1e4;
    u8 unk1e5;
    s8 unk1e6;
    u8 unk1e7[0x1];
    u8 unk1e8;
    s8 unk1e9;
    u8 unk1ea[0xA];
    float unk1f4;
    u8 unk1f8[0xC];
    float unk204;
    u8 unk208[0x8];
    Battle20F990Object14 unk210[1];
};

struct Battle20F990Object3
{
    u8 unk00[0x11C];
    s32 unk11c;
    s8 unk120;
};

struct Battle20F990Object13
{
    u8 unk00[0x78];
    Battle20F990Object10* unk78[1];
};

struct Battle20F990Object10
{
    u8 unk00[0x553];
    u8 unk553;
    u8 unk554[0x78];
    s32 unk5cc;
    u8 unk5d0[0x5B4];
    LibCharacterRecord* unkb84;
};

struct Battle20F990Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x174];
    float unk698;
    u8 unk69c[0x4E8];
    LibCharacterRecord* unkb84;
};

struct Battle20F990Object8
{
    u8 unk00[0x3D];
    s8 unk3d;
};

struct Battle20F990Object9
{
    u8 unk00[0x3D];
    s8 unk3d;
};

void func_0020EFD0(Battle20EFD0Object2* self);

struct Battle20EB20Object6;

void func_0020EB20(Battle20EB20Object6* value);

struct Battle20EF40Object;

struct Battle210BA0Object;

void func_00210BA0(Battle210BA0Object* value);

struct Battle210530Object2;

void func_00210530(Battle210530Object2* self);

extern u8 D_1B6024[4];

struct Battle20F850Object2;

void func_0020F850(Battle20F850Object2* self);

struct Battle39F140Object3;
struct Battle39F140Object4;

void func_0039F140(Battle39F140Object3* self, Battle39F140Object4* object);

/**
 * @brief Return the active pressed buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 pressed_buttons(const BattlePads* pads, const s32& index)
{
    return pads->pads[index].pressed & pads->pads[index].button_mask;
}

/**
 * @brief Return the active repeated buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 repeated_buttons(s32 index, const BattlePads* pads)
{
    return pads->pads[index].repeated & pads->pads[index].button_mask;
}

/**
 * @brief Return the active held buttons of a pad.
 * @param pads Pads.
 * @param index Pad index.
 * @return Button bits.
 */
static inline s32 held_buttons(s32 index, const BattlePads* pads)
{
    return pads->pads[index].held & pads->pads[index].button_mask;
}

void func_0020F990(Battle20F990Object6* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    FieldVec4A vector5;
    bool paused = false;
    float ticks = D_1B6468->unk58;
    s32 steps = ticks;
    s32 pressed = pressed_buttons(D_1B6468->pads, self->unk1df);

    if (D_1B6468->unk68->unk02 & 0x29)
    {
        paused = true;
    }
    else
    {
        switch (self->unke0)
        {
            case 0:
                break;
            case 1:
                if (self->unk1ac <= 0)
                {
                    self->unk1e9 = 1;
                    self->unk1e0 = 0;
                    func_00112400(D_1B65F8, 2, 0, 0, 0x7F, 0x40, 0);
                }
                else
                {
                    Battle20F990Object5* selected = self->unk130[self->unk1b0];

                    if ((func_0028FDF0((BattleActor*)((void*)selected), (void*)0) == 1 || (D_1B6468->unk2c_bits.bit7 != 0 && func_0028FDF0((BattleActor*)((void*)selected), (void*)0) == 0)) && func_00291010((BattleActor*)((void*)selected)))
                    {
                        self->unk1e3 = 1;
                    }
                    else
                    {
                        self->unk1e3 = 0;
                    }

                    if (self->unk1e5 == 0 && self->unk1a8 >= 2 && (pressed & 0xC00))
                    {
                        if (pressed & 0x400)
                        {
                            self->unk1e6 = 1;
                        }
                        else if (pressed & 0x800)
                        {
                            self->unk1e6 = 0;
                        }

                        func_0020EF40((Battle20EF40Object*)((void*)self));
                        func_00210BA0((Battle210BA0Object*)((void*)self));

                        if (D_1B6468->unk68->unk01 == 4)
                        {
                            func_00112400(D_1B65F8, 0, 0, 0, 0x7F, 0x40, 0);
                        }

                        if (self->unk168 != 0)
                        {
                            func_0039EFE0((Battle39EFE0Object3*)((void*)self->unk168), (float)0.0f);
                        }

                        Battle20F990Object3* camera = (Battle20F990Object3*)D_1B6468->unk18->unk80;

                        if (camera != 0)
                        {
                            camera->unk11c = 0;
                            camera->unk120 = 0;
                        }

                        D_1B6468->unk70 = 0;
                        D_1B6468->unk64 = 0;
                        self->unk1c0 = 56.0f;
                        self->unk1d0 = 1.0f;
                        func_00210530((Battle210530Object2*)((void*)self));
                        break;
                    }

                    if (self->unk1e8 == 0 && self->unk1e4 == 0)
                    {
                        if ((repeated_buttons(self->unk1df, D_1B6468->pads) & 0xF0) || self->unk1e3 != 0)
                        {
                            func_0020EFD0((Battle20EFD0Object2*)self);
                        }
                    }

                    Battle20F990Object10* member;

                    if (self->unk1de <= -1)
                    {
                        member = self->unk12c->unk78[D_1B6468->unk68->unk00];
                    }
                    else
                    {
                        for (s32 i = 0; i < 11; i++)
                        {
                            Battle20F990Object10* candidate = self->unk12c->unk78[i];

                            if (candidate != 0 && func_0028FDF0((BattleActor*)((void*)candidate), (void*)0) == 0 && D_1B6024[self->unk1de] == candidate->unk553)
                            {
                                member = candidate;
                                break;
                            }
                        }
                    }

                    if (func_00291010((BattleActor*)((void*)member)) || func_00290FD0((const BattleObjectB84*)((void*)member)) || (member->unk5cc & 0x1F) || (character_flags(member->unkb84) & 0x36))
                    {
                        pressed = self->unk1dc;
                    }

                    if (self->unk1e1 == 0)
                    {
                        Battle20F990Object5* target = self->unk130[self->unk1b0];

                        if (target != 0 && (pressed & self->unk1d8))
                        {
                            self->unk1e0 = 1;
                            func_00112400(D_1B65F8, 1, 0, 0, 0x7F, 0x40, 0);

                            if (D_1B6468->unk68->unkf0 != 0)
                            {
                                func_00233AB0((BattleTrophies*)D_1B6468->unk68->unkf0);
                            }
                        }
                        else if (target != 0 && (pressed & self->unk1da))
                        {
                            self->unk1e0 = 2;
                            func_00112400(D_1B65F8, 1, 0, 0, 0x7F, 0x40, 0);

                            if (D_1B6468->unk68->unkf0 != 0)
                            {
                                func_00233AB0((BattleTrophies*)D_1B6468->unk68->unkf0);
                            }
                        }
                        else if (pressed & self->unk1dc)
                        {
                            self->unk1e0 = 0;
                            func_00112400(D_1B65F8, 2, 0, 0, 0x7F, 0x40, 0);
                        }
                    }
                    else if (self->unk1e1 == 1 || self->unk1e1 == 2)
                    {
                        if (pressed & self->unk1d8)
                        {
                            Battle20F990Object5* target = self->unk130[self->unk1b0];

                            if (target != 0 && (func_0028FDF0((BattleActor*)((void*)target), (void*)0) == 0 || !(character_flags(target->unkb84) & 1)))
                            {
                                func_00112400(D_1B65F8, 1, 0, 0, 0x7F, 0x40, 0);
                                self->unk1e0 = 1;
                            }
                            else
                            {
                                func_00112400(D_1B65F8, 3, 0, 0, 0x7F, 0x40, 0);
                            }
                        }
                        else if (pressed & self->unk1da)
                        {
                            self->unk1e0 = 0;
                            func_00112400(D_1B65F8, 2, 0, 0, 0x7F, 0x40, 0);
                        }
                    }
                    else
                    {
                        if (!(self->unk1dc & held_buttons(self->unk1df, D_1B6468->pads)))
                        {
                            self->unk1e0 = 0;
                        }
                    }

                    switch (self->unke1)
                    {
                        case 0:
                            for (s32 i = 0; i < steps; i++)
                            {
                                self->unk204 -= 0.35f;

                                if (self->unk204 < 0.8f)
                                {
                                    self->unk204 = 0.8f;
                                }

                                self->unk1f4 += self->unk204;
                            }

                            if (!(self->unk1f4 < 0.0f))
                            {
                                self->unk1f4 = 0.0f;
                                self->unk204 = -0.4f;
                                self->unke1++;
                            }

                            break;
                        case 1:
                            self->unk1f4 += self->unk204 * ticks;

                            if (self->unk1f4 <= -12.0f)
                            {
                                self->unk1f4 = -12.0f;
                                self->unk204 = 3.0f;
                                self->unke1 = 0;
                            }

                            break;
                    }

                    self->unk1d0 += 0.13f * ticks;

                    if (!(self->unk1d0 < 50000.0f))
                    {
                        self->unk1d0 = 0.0f;
                    }

                    self->unk1d4 = 1.4f + 0.55f * func_004CC690(self->unk1d0);
                }

                func_0020F850((Battle20F850Object2*)((void*)self));
                break;
        }
    }

    if (self->unk1ac <= 0 || self->unk130[self->unk1b0] == 0)
    {
        self->unkbe = 0;
        return;
    }

    if (!paused)
    {
        float goal;

        if (self->unke0 == 1)
        {
            goal = 0.0f;
        }
        else
        {
            goal = 240.0f;
        }

        self->unk1bc = func_001FED80(self, 3.5f, self->unk1bc, goal);

        if (self->unke0 == 1 && self->unk1e5 == 0 && self->unk1a8 >= 2)
        {
            goal = 0.0f;
            D_1B6468->unk2c_bits.bit4 = 1;
        }
        else
        {
            goal = -240.0f;
            D_1B6468->unk2c_bits.bit4 = 0;
        }

        self->unk1c8 = func_001FED80(self, 3.5f, self->unk1c8, goal);
    }

    if (self->unk1c8 <= -240.0f && self->unk164 != 0)
    {
        self->unk164->unk3d = 0;
    }

    if (!(self->unk1bc < 240.0f) && self->unk1c8 <= -240.0f && self->unke0 == 0)
    {
        if (self->unk160 != 0)
        {
            self->unk160->unk3d = 0;
        }

        self->unkbe = 0;
        return;
    }

    if (self->unke0 != 0)
    {
        if (!paused && self->unk1e4 == 0 && self->unk1e8 == 0)
        {
            Battle20F990Object5* target7 = self->unk130[self->unk1b0];
            vector = target7->unk60;
            float ratio = 1.0f / ticks;

            for (s32 j = 0; j < 2; j++)
            {
                if (j == 1)
                {
                    vector.y -= 10.0f + target7->unk698;
                }

                vector5 = vector;
                vector5.x -= self->unk210[j].unk00;
                vector5.y -= self->unk210[j].unk04;
                vector5.z -= self->unk210[j].unk08;
                vector2 = vector5;
                vector4 = vector2;
                vector3 = vector2;
                vector2.x /= 3.0f * ratio;
                vector2.y /= 3.0f * ratio;
                vector2.z /= 3.0f * ratio;
                self->unk210[j].unk00 += vector2.x;
                self->unk210[j].unk04 += vector2.y;
                self->unk210[j].unk08 += vector2.z;
            }

            float size = 1.8f * target7->unk520;

            if (size < 75.0f)
            {
                size = 75.0f;
            }

            if (size < self->unk1cc)
            {
                size = self->unk1cc;
            }

            size -= self->unk1c4;
            size /= 3.0f * ratio;
            self->unk1c4 += size;
        }

        if (self->unk1e4 == 0)
        {
            void* marker = self->unk168;

            if (marker != 0)
            {
                func_0039F140((Battle39F140Object3*)((void*)marker), (Battle39F140Object4*)((void*)self->unk210));
                func_0039EFE0((Battle39EFE0Object3*)((void*)marker), (float)self->unk1c4);
            }
        }
    }

    if (!(self->unkb8 <= 0.0f))
    {
        func_0020EB20((Battle20EB20Object6*)((void*)self));
        self->unkbe = 1;
        return;
    }

    self->unkbe = 0;
}

struct Battle210530Object7;
struct Battle210530Object3;
struct Battle210530Object10;
struct Battle210530Object4;
struct Battle210530Object5;

struct Battle210530Object2
{
    u8 unk00[0x12C];
    Battle210530Object7* unk12c;
    Battle210530Object3* unk130[11];
    Battle210530Object3* unk15c;
    Battle210530Object4* unk160;
    u8 unk164[0x4];
    Battle210530Object5* unk168;
    u8 unk16c[0x30];
    s32 unk19c;
    u8 unk1a0[0xC];
    s32 unk1ac;
    s32 unk1b0;
    u8 unk1b4[0x4];
    float unk1b8;
    float unk1bc;
    float unk1c0;
    float unk1c4;
    u8 unk1c8[0x4];
    float unk1cc;
    u8 unk1d0[0xE];
    s8 unk1de;
    u8 unk1df[0x3];
    u8 unk1e2;
    u8 unk1e3[0x1];
    u8 unk1e4;
    u8 unk1e5[0x3];
    u8 unk1e8;
    s8 unk1e9;
    u8 unk1ea[0x26];
    FieldVec4A unk210[2];
};

struct Battle210530Object7
{
    u8 unk00[0x78];
    Battle210530Object3* unk78[11];
};

struct Battle210530Object3
{
    /**
     * @brief Return the position.
     * @return Position.
     */
    const FieldVec4A& position() const
    {
        return unk60;
    }

    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x2F];
    u8 unk553;
    u8 unk554[0x144];
    float unk698;
    u8 unk69c[0x4E8];
    Battle210530Object10* unkb84;
};

struct Battle210530Object10
{
    s16 unk00;
};

struct Battle210530Object4
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    s8 unk3d;
    u8 unk3e[0x42];
    float unk80;
};

struct Battle210530Object5
{
    u8 unk00[0x58];
    s32 unk58;
};

struct Battle210530Object6
{
    u8 unk00[0x11C];
    Battle210530Object3* unk11c;
    s8 unk120;
};

extern u8 D_1B6020[4];

struct Battle273110Object3;
struct Battle273110Object4;
struct Battle273110Object5;

float func_00273110(Battle273110Object3* self, Battle273110Object4* object, Battle273110Object5* object2, u8 value);

struct Battle39EF80Object2;

void func_0039EF80(Battle39EF80Object2* self, float amount);

/**
 * @brief Empty the list of selectable characters.
 * @param characters Eleven entries.
 */
static inline void clear_characters(Battle210530Object3** characters)
{
    for (s32 i = 0; i < 11; i++, characters++)
    {
        *characters = 0;
    }
}

/**
 * @brief Return the message that names the selection.
 * @param self Target cursor.
 * @param target Selected character.
 * @return Message number.
 */
static inline s32 name_message(const Battle210530Object2* self, Battle210530Object3* const& target)
{
    if (self->unk1e8 != 0)
    {
        return 0x2F1;
    }

    if (self->unk1e4 != 0)
    {
        if (self->unk1e2 == 0xFF)
        {
            return 0x2F0;
        }

        if (self->unk1e2 == 0)
        {
            return 0x2EE;
        }

        return 0x2EF;
    }

    s32 message = target->unkb84->unk00;

    if (self->unk1e2 == 0)
    {
        message += 0x2BB;
    }

    return message;
}

void func_00210530(Battle210530Object2* self)
{
    Battle210530Object3* target;
    Battle210530Object3* member;
    s32 flags = self->unk19c;
    self->unk1e9 = 0;
    clear_characters(self->unk130);

    if (self->unk1de <= -1)
    {
        member = self->unk12c->unk78[D_1B6468->unk68->unk00];
    }
    else
    {
        for (s32 i = 0; i < 11; i++)
        {
            Battle210530Object3* candidate = self->unk12c->unk78[i];

            if (candidate != 0 && func_0028FDF0((BattleActor*)candidate, 0) == 0 && D_1B6020[self->unk1de] == candidate->unk553)
            {
                member = candidate;
                break;
            }
        }
    }

    Battle210530Object7* party = self->unk12c;
    s32 count = 0;
    s32 enemies = flags & 2;

    for (s32 i = 0; i < 11; i++)
    {
        Battle210530Object3* candidate = party->unk78[i];

        if (candidate != 0)
        {
            bool found = false;

            if ((flags & 1) && func_0028FDF0((BattleActor*)candidate, 0) == 0)
            {
                found = true;
            }
            else if (enemies != 0 && (func_0028FDF0((BattleActor*)candidate, 0) == 1 || (D_1B6468->unk2c_bits.bit7 != 0 && func_0028FDF0((BattleActor*)candidate, 0) == 0 && candidate != member)) && !func_00291010((BattleActor*)candidate))
            {
                found = true;
            }

            if (found)
            {
                self->unk130[count++] = candidate;
            }
        }
    }

    self->unk1ac = count;

    if (flags & 8)
    {
        self->unk1e4 = 1;
    }
    else
    {
        self->unk1e4 = 0;
    }

    target = 0;
    self->unk1b0 = 0;
    Battle210530Object3* shown = 0;

    if (self->unk1e4 == 0)
    {
        if ((flags & 3) == 2)
        {
            func_00273110((Battle273110Object3*)self->unk12c, (Battle273110Object4*)member, (Battle273110Object5*)&target, 2);
        }
        else
        {
            target = member;
        }

        if (target != 0)
        {
            for (s32 i = 0; i < self->unk1ac; i++)
            {
                if (self->unk130[i] == target)
                {
                    self->unk1b0 = i;
                    break;
                }
            }
        }
        else
        {
            self->unk1b0 = 0;
            target = self->unk130[self->unk1b0];
        }

        if (self->unk1e8 != 0)
        {
            self->unk15c = member;
            shown = member;
        }
        else
        {
            shown = target;
        }

        for (s32 i = 0; i < 2; i++)
        {
            self->unk210[i] = shown->position();
        }

        self->unk210[1].y -= shown->unk698;
        self->unk1e2 = func_0028FDF0((BattleActor*)target, 0);
    }
    else if ((flags & 3) == 3)
    {
        self->unk1e2 = 0xFF;
    }
    else if (flags & 1)
    {
        self->unk1e2 = 0;
    }
    else
    {
        self->unk1e2 = 1;
    }

    s32 message = name_message(self, target);
    Battle210530Object4* target6 = self->unk160;

    if (target6 != 0)
    {
        func_004C6DF0(target6, D_1B6468->unk68->unk108, message, 0);
        float scale = 1.1f;
        s32 result = func_004C6A40(target6);

        if (result >= 0x11)
        {
            scale = 0.9f;
        }
        else if (result >= 0xC)
        {
            scale = 0.96f;
        }

        target6->unk80 = 0.9166667f * scale;
        target6->unk3c = 1;
        self->unk1b8 = *(float*)((u8*)func_004C69B0(target6) + 8);
        target6->unk3d = 1;
    }

    if (self->unk1e4 == 0)
    {
        Battle210530Object5* target7 = self->unk168;

        if (target7 != 0)
        {
            float scale2 = 1.8f * shown->unk520;

            if (scale2 < self->unk1cc)
            {
                scale2 = self->unk1cc;
            }

            if (scale2 < 75.0f)
            {
                scale2 = 75.0f;
            }

            func_0039F140((Battle39F140Object3*)target7, (Battle39F140Object4*)self->unk210);
            func_0039EFE0((Battle39EFE0Object3*)target7, scale2);
            func_0039EF80((Battle39EF80Object2*)target7, 0.3f);
            target7->unk58 = 0;
            self->unk1c4 = scale2;
            s32 state4;

            if (self->unk1de <= -1)
            {
                if (self->unk1e2 == 0)
                {
                    state4 = 0x80F0AC30;
                }
                else
                {
                    state4 = 0x801C68F0;
                }
            }
            else if (self->unk1de == 0)
            {
                state4 = 0x801C68F0;
            }
            else
            {
                state4 = 0x80F0AC30;
            }

            func_0039EF50((Battle39EF50Object2*)target7, state4);
        }

        Battle210530Object6* target10 = (Battle210530Object6*)D_1B6468->unk18->unk80;

        if (target10 != 0)
        {
            target10->unk11c = shown;
            target10->unk120 = 0;
        }

        D_1B6468->unk70 = (BattleData_70*)shown;
        D_1B6468->unk64 = flags;
    }
    else
    {
        u8 state7 = 0;
        Battle210530Object6* target9 = (Battle210530Object6*)D_1B6468->unk18->unk80;

        if (target9 != 0)
        {
            if (flags & 1)
            {
                state7 |= 1;
            }

            if (enemies != 0)
            {
                state7 |= 2;
            }

            target9->unk120 = state7;
            target9->unk11c = 0;
        }

        D_1B6468->unk70 = 0;
        D_1B6468->unk64 = flags;
    }

    self->unk1bc = 240.0f;
    self->unk1c0 = -56.0f;
    Battle210530Object4* target3 = self->unk160;

    if (target3 != 0)
    {
        target3->unk18 = 76.0f + self->unk1bc;
        target3->unk1c = 70.0f;
        target3->unk3c = 1;
    }
}

struct Battle210BA0Object
{
    u8 unk00[0x19C];
    s32 unk19c;
    s32 unk1a0;
    s32 unk1a4;
    u8 unk1a8[0x3E];
    u8 unk1e6;
    u8 unk1e7;
};

void func_00210BA0(Battle210BA0Object* value)
{
    s32 state = value->unk1a4;
    s32 value1a0 = value->unk1a0;
loop_1:

    if (value->unk1e6)
    {
        state++;

        if (state > 5)
        {
            state = 0;
        }
    }
    else
    {
        state--;

        if (state < 0)
        {
            state = 5;
        }
    }

    switch (state)
    {
        case 0:
            if ((value1a0 & 5) == 5 && !value->unk1e7)
            {
                value->unk19c = 5;
            }
            else
            {
                goto loop_1;
            }

            break;
        case 1:
            if ((value1a0 & 9) == 9)
            {
                value->unk19c = 9;
            }
            else
            {
                goto loop_1;
            }

            break;
        case 2:
            if ((value1a0 & 6) == 6 && !value->unk1e7)
            {
                value->unk19c = 6;
            }
            else
            {
                goto loop_1;
            }

            break;
        case 3:
            if ((value1a0 & 10) == 10)
            {
                value->unk19c = 10;
            }
            else
            {
                goto loop_1;
            }

            break;
        case 4:
            if ((value1a0 & 7) == 7)
            {
                value->unk19c = 7;
            }
            else
            {
                goto loop_1;
            }

            break;
        case 5:
            if ((value1a0 & 0xB) == 0xB)
            {
                value->unk19c = 0xB;
            }
            else
            {
                goto loop_1;
            }

            break;
        default:
            goto loop_1;
    }

    value->unk1a4 = state;
}

struct Battle210CF0Object;

struct Battle210CF0Object2
{
    u8 unk00[0x164];
    Battle210CF0Object* unk164;
    u8 unk168[0x4];
    s32 unk16c[11];
    s32 unk198;
    s32 unk19c;
    s32 unk1a0;
    s32 unk1a4;
    s32 unk1a8;
    u8 unk1ac[0x1C];
    float unk1c8;
    float unk1cc;
    s32 unk1d0;
    u8 unk1d4[0xC];
    u8 unk1e0;
    s8 unk1e1;
    u8 unk1e2[0x3];
    s8 unk1e5;
    u8 unk1e6[0x1];
    s8 unk1e7;
    s8 unk1e8;
};

struct Battle210CF0Object
{
    u8 unk00[0x18];
    float unk18;
    float unk1c;
    u8 unk20[0x1C];
    s8 unk3c;
    s8 unk3d;
};

void func_00210CF0(Battle210CF0Object2* self, s8 value, s32 value2, s32 value3, s8 value4, float amount)
{
    self->unk1e0 = 0xFF;
    self->unk1e1 = value;
    s32 state = 0;
    self->unk1a0 = value2;
    self->unk1e5 = value4;
    self->unk1cc = amount;
    self->unk1d0 = 0;
    self->unk1e7 = 0;

    if (value2 & 0x10)
    {
        self->unk1e8 = 1;
    }
    else
    {
        self->unk1e8 = 0;
    }

    if (value3 != 0)
    {
        self->unk19c = value3;
        s32 value19c = self->unk19c;

        if ((value19c & 5) == 5)
        {
            if (value19c & 2)
            {
                self->unk1e7 = 1;
            }
            else
            {
                self->unk1a4 = 0;
                state++;
            }
        }

        if ((value19c & 9) == 9)
        {
            state++;
            self->unk1a4 = 1;
        }

        if ((value19c & 6) == 6)
        {
            if (value19c & 1)
            {
                self->unk1e7 = 1;
            }
            else
            {
                state++;
                self->unk1a4 = 2;
            }
        }

        if ((value19c & 10) == 10)
        {
            state++;
            self->unk1a4 = 3;
        }

        if ((value19c & 7) == 7)
        {
            state++;
            self->unk1a4 = 4;
        }

        if ((value19c & 0xB) == 0xB)
        {
            state++;
            self->unk1a4 = 5;
        }
    }
    else
    {
        if ((value2 & 0xB) == 0xB)
        {
            state++;
            self->unk1a4 = 5;
            self->unk19c = 0xB;
        }

        if ((value2 & 7) == 7)
        {
            state++;
            self->unk1a4 = 4;
            self->unk19c = 7;
        }

        if ((value2 & 10) == 10)
        {
            state++;
            self->unk1a4 = 3;
            self->unk19c = 10;
        }

        if ((value2 & 6) == 6)
        {
            if (value2 & 1)
            {
                self->unk1e7 = 1;
            }
            else
            {
                self->unk1a4 = 2;
                state++;
                self->unk19c = 6;
            }
        }

        if ((value2 & 9) == 9)
        {
            state++;
            self->unk1a4 = 1;
            self->unk19c = 9;
        }

        if ((value2 & 5) == 5)
        {
            if (value2 & 2)
            {
                self->unk1e7 = 1;
            }
            else
            {
                self->unk1a4 = 0;
                self->unk19c = 5;
                state++;
            }
        }
    }

    self->unk1a8 = state;
    self->unk1c8 = -240.0f;
    Battle210CF0Object* target = self->unk164;

    if (target != 0)
    {
        target->unk18 = -300.0f + self->unk1c8;
        target->unk1c = 68.0f;
        target->unk3c = 1;
        target->unk3d = 1;
    }

    self->unk198 = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        self->unk16c[i] = 0;
    }

    D_1B6468->unk2c_bits.bit4 = 0;
    func_00210530((Battle210530Object2*)self);
}

BattleClass15C7E0::~BattleClass15C7E0()
{
    if (unk160 != 0)
    {
        unk160->destroy();
        unk160 = 0;
    }

    if (unk164 != 0)
    {
        unk164->destroy();
        unk164 = 0;
    }
}

struct Battle211090Object2;
struct Battle211090Object4;
struct Battle211090Object5;
struct Battle211090Object11;
struct Battle211090Object10;
struct Battle211090Object6;
class Battle211090Object7;

struct Battle211090Object8
{
    s32 unk00;
    u8 unk04[0x61];
    s8 unk65;
    u8 unk66[0x2A];
    u8 unk90[40];
    float unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0xC];
    s8 unke0;
    s8 unke1;
    s8 unke2;
    s8 unke3;
    u8 unke4[0x4];
    u8 unke8[16];
    u8 unkf8[16];
    u8 unk108[16];
    s32 unk118;
    s32 unk11c;
    s32 unk120;
    s32 unk124;
    s8 unk128;
    s8 unk129;
    s8 unk12a;
    s8 unk12b;
    s32 unk12c;
    s32 unk130[12];
    Battle211090Object5* unk160;
    Battle211090Object6* unk164;
    Battle211090Object7* unk168;
    u8 unk16c[0x44];
    s32 unk1b0;
    u8 unk1b4[0x8];
    float unk1bc;
    u8 unk1c0[0x8];
    float unk1c8;
    u8 unk1cc[0xC];
    u16 unk1d8;
    u16 unk1da;
    u16 unk1dc;
    s8 unk1de;
    s8 unk1df;
    u8 unk1e0;
    u8 unk1e1[0x2];
    s8 unk1e3;
    s8 unk1e4;
    u8 unk1e5[0x4];
    s8 unk1e9;
    u8 unk1ea[0x6];
    FieldVec4A unk1f0;
    FieldVec4A unk200;
};

struct Battle211090Object
{
    Battle211090Object2* unk00;
};

struct Battle211090Object2
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0xD];
    s8 unk15;
    u8 unk16[0x2];
    s32 unk18;
};

struct Battle211090Object3
{
    u8 unk00[0x4];
    Battle211090Object4* unk04;
    u8 unk08[0x10];
    Battle211090Object10* unk18;
    u8 unk1c[0x4C];
    Battle211090Object11* unk68;
};

struct Battle211090Object4
{
    u16 unk00;
    u16 unk02;
    u8 unk04[0x2];
    u16 unk06;
};

struct Battle211090Object5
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
    u8 unk8c[0x10];
    s32 unk9c;
    u8 unka0[0x74];
};

struct Battle211090Object11
{
    u8 unk00[0x104];
    s32 unk104;
    s32 unk108;
};

struct Battle211090Object10
{
    u8 unk00[0x70];
    s32 unk70;
    u8 unk74[0x40];
    void* unkb4;
    u8 unkb8[0x10];
    void* unkc8;
};

struct Battle211090Object6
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
    u8 unk88[0xC];
    s32 unk94;
    s32 unk98;
    s32 unk9c;
    u8 unka0[0x74];
};

class Battle211090Object7
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x3C];
    s32 unk58;
    u8 unk5c[0x4];
    s8 unk60;
    s8 unk61;
};

struct Battle211090Object9
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
};

struct Battle39F9F0Object;

void* func_0039F9F0(Battle39F9F0Object* self);

s32 func_00243E70(void* object0, void* object1, s32 value2, s32 value3);

/**
 * @brief Clear the eleven tracked characters.
 * @param entry First entry.
 */
static inline void clear_entries(s32* entry)
{
    for (s32 i = 0; i < 11; i++, entry++)
    {
        *entry = 0;
    }
}

/**
 * @brief Create the packets, the text widgets and the empty lists.
 * @param value Mode; negative creates the text widgets.
 */
// TODO: this one only matches with loop-invariant motion off; I haven't worked out what the original did.
#pragma push
#pragma opt_loop_invariants off
BattleClass15C7E0::BattleClass15C7E0(s32 value) : BattleClass15C470(1)
{
    Battle211090Object8* self = (Battle211090Object8*)this;
    Battle211090Object9 data;
    self->unke0 = 0;
    self->unke1 = 0;
    self->unke2 = 0;
    self->unke3 = 0;

    clear_entries(self->unk130);

    self->unk118 = 0;
    self->unk128 = 0;
    self->unk11c = 4;
    self->unk129 = 0;
    self->unk120 = 9;
    self->unk12a = 0;
    self->unk124 = 0xD;
    self->unk12b = 0;
    Battle211090Object* target = (Battle211090Object*)self->unk90;
    s32 state = 0;

    while (1)
    {
        Battle211090Object2* target2 = (Battle211090Object2*)new (0) LibPacketBuffer(0x23C);

        target->unk00 = target2;

        if (target->unk00 == 0)
        {
            break;
        }

        state++;
        target++;

        if (state >= 2)
        {
            func_00121FE0(0);
            break;
        }
    }

    self->unkb8 = 1.0f;
    clear_vector((LibVector4*)&self->unk1f0);
    self->unk1f0.y = -12.0f;
    self->unk1f0.w = 1.0f;
    clear_vector((LibVector4*)&self->unk200);
    self->unk200.y = 3.0f;
    self->unk200.w = 1.0f;
    self->unk1b0 = 0;
    self->unk1e0 = 0xFF;
    self->unk1e3 = 0;
    self->unk1e4 = 0;
    self->unk1bc = 240.0f;
    self->unk1c8 = -240.0f;
    func_001F27E0((GsGifTag*)self->unke8);
    func_001F28C0((GsGifTag*)self->unkf8);
    func_001F2740((GsGifTag*)self->unk108);
    Battle211090Object4* target6 = ((Battle211090Object3*)D_1B6468)->unk04;
    self->unk1d8 = target6->unk00;
    self->unk1da = target6->unk02;
    self->unk1dc = target6->unk06;
    self->unk1de = value;

    if (value == 0)
    {
        self->unk1df = 0;
    }
    else if (value == 1)
    {
        self->unk1df = 1;
    }
    else
    {
        self->unk1df = 0;
    }

    self->unk160 = 0;

    if (value <= -1)
    {
        Battle211090Object5* target3 = (Battle211090Object5*)new (0) LibTextWidget;

        if (target3 != 0)
        {
            ((LibTextWidget*)target3)->init_resource_rectangle(76.0f, 70.0f, 220.0f, 22.0f, ((Battle211090Object3*)D_1B6468)->unk68->unk108, 1, 1);
            target3->unk84 = 0x3F6AAAAB;
            target3->unk80 = 0x3F6AAAAB;
            target3->unk3c = 1;
            target3->unk9c = 2;
            target3->unk3c = 1;
            target3->unk88 = 0x3F4CCCCD;
            target3->unk3c = 1;
            target3->unk3d = 0;
            func_004C6190(((Battle211090Object3*)D_1B6468)->unk18->unkc8, target3);
            self->unk160 = target3;
        }
    }

    self->unk164 = 0;

    if (value <= -1)
    {
        Battle211090Object6* target4 = (Battle211090Object6*)new (0) LibTextWidget;

        if (target4 != 0)
        {
            ((LibTextWidget*)target4)->init_resource_rectangle(-300.0f, 68.0f, 220.0f, 22.0f, ((Battle211090Object3*)D_1B6468)->unk68->unk104, 6, 1);
            target4->unk84 = 0x3F6AAAAB;
            target4->unk80 = 0x3F6AAAAB;
            target4->unk3c = 1;
            target4->unk9c = 0;
            target4->unk3c = 1;
            target4->unk80 = 0x3F666666;
            target4->unk3c = 1;
            target4->unk94 = 0x807A6B;
            target4->unk3c = 1;
            target4->unk98 = 0x2C1206;
            target4->unk3c = 1;
            target4->unk3d = 0;
            func_004C6190(((Battle211090Object3*)D_1B6468)->unk18->unkc8, target4);
            self->unk164 = target4;
        }
    }

    Battle211090Object7* target5 = (Battle211090Object7*)func_00100AC0(0x70, 0);

    if (target5 != 0)
    {
        target5 = (Battle211090Object7*)(s32)func_0039F9F0((Battle39F9F0Object*)target5);
    }

    if (target5 != 0)
    {
        data.unk00 = 0;
        data.unk04 = 0;
        data.unk08 = 0;
        data.unk0c = 0;
        func_0039F140((Battle39F140Object3*)target5, (Battle39F140Object4*)&data);
        func_0039EFE0((Battle39EFE0Object3*)target5, 0.0f);
        func_0039EF80((Battle39EF80Object2*)target5, 0.5f);
        target5->unk58 = 0;
        func_0039EF50((Battle39EF50Object2*)target5, 0x80FFFFFF);
        target5->unk60 = 0x18;
        target5->unk61 = 10;
        s32 result = func_00243E70(((Battle211090Object3*)D_1B6468)->unk18->unkb4, target5, 1, 2);

        if (result >= 0)
        {
            target5->unk14 = 2;
            target5->unk18 = result;
            target5->func_slot1C();
        }
        else
        {
            target5->func_slot10();
        }
    }

    self->unk168 = target5;
    self->unk12c = ((Battle211090Object3*)D_1B6468)->unk18->unk70;
    self->unk1e9 = 0;
}
#pragma pop

/**
 * @brief Do nothing; subclasses may react.
 * @param value Unused.
 */
void LibDmaCallbacks::on_packet_notify(u32 value)
{
}

/**
 * @brief Do nothing; subclasses may react.
 * @param value Unused.
 */
void LibDmaCallbacks::on_packet_complete(u32 value)
{
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Copy the position. */
void LibPositionTransform::copy_translation(const LibVector4* value)
{
    copy_vector(&translation, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Copy the position. */
void LibPositionTransform::set_translation_vector(const LibVector4* value)
{
    copy_vector(&translation, value);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Store the position components and set the homogeneous component to one. */
void LibPositionTransform::set_translation(float x, float y, float z)
{
    translation.x = x;
    translation.y = y;
    translation.z = z;
    translation.w = 1.0f;
}
#pragma pop

/**
 * @brief Report the default list kind.
 * @param object Object.
 * @return Always three.
 */
s32 func_00211690(void* object)
{
    return 3;
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_002116A0(void* object)
{
}

/**
 * @brief Copy a translation and ask for a new matrix.
 * @param object Transform.
 * @param value Translation.
 */
void func_002116B0(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[0] = *value;
}

struct Battle2116D0Object
{
    u8 unk00[0x20];
    float unk20;
    float unk24;
    float unk28;
    float unk2c;
    u8 unk30[0x20];
    s8 unk50;
};

/**
 * @brief Set the translation and ask for a new matrix.
 * @param self Transform.
 * @param amount X.
 * @param amount2 Y.
 * @param amount3 Z.
 */
void func_002116D0(Battle2116D0Object* self, float amount, float amount2, float amount3)
{
    self->unk50 = 1;
    self->unk20 = amount;
    self->unk24 = amount2;
    self->unk28 = amount3;
    self->unk2c = 1.0f;
}

/**
 * @brief Set the orientation's components and ask for a new matrix.
 * @param object Transform.
 * @param x X.
 * @param y Y.
 * @param z Z.
 * @param w W.
 */
void func_002116F0(void* object, float x, float y, float z, float w)
{
    FlagFloatQuadOwnertext_0020D730* receiver = (FlagFloatQuadOwnertext_0020D730*)object;
    receiver->flag50 = 1;
    receiver->values[0] = x;
    receiver->values[1] = y;
    receiver->values[2] = z;
    receiver->values[3] = w;
}

/**
 * @brief Copy an orientation and ask for a new matrix.
 * @param object Transform.
 * @param value Orientation.
 */
void func_00211710(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[1] = *value;
}

/**
 * @brief Copy an orientation and ask for a new matrix.
 * @param object Transform.
 * @param value Orientation.
 */
void func_00211730(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[1] = *value;
}

/**
 * @brief Set the orientation from rotation angles and ask for a new matrix.
 * @param object Transform.
 * @param input Angles.
 */
void func_00211750(void* object, const float* input)
{
    FlagFloatQuadOwnertext_0020D730* receiver = (FlagFloatQuadOwnertext_0020D730*)object;
    receiver->flag50 = 1;
    func_4CE4C0(receiver->values, input);
}

/**
 * @brief Set the orientation from rotation angles and ask for a new matrix.
 * @param object Transform.
 * @param input Angles.
 */
void func_00211780(void* object, const float* input)
{
    FlagFloatQuadOwnertext_0020D730* receiver = (FlagFloatQuadOwnertext_0020D730*)object;
    receiver->flag50 = 1;
    func_4CE4C0(receiver->values, input);
}

/**
 * @brief Set the orientation from rotation angles and ask for a new matrix.
 * @param object Transform.
 * @param x Angle around X.
 * @param y Angle around Y.
 * @param z Angle around Z.
 */
void func_002117B0(u8* object, float x, float y, float z)
{
    N66Vector4Source value;
    object[0x50] = 1;
    value.x = x;
    value.y = y;
    value.z = z;
    value.w = 1.0f;
    func_4CE4C0((float*)(object + 0x30), &value.x);
}

/**
 * @brief Copy a scale and ask for a new matrix.
 * @param object Transform.
 * @param value Scale.
 */
void func_002117F0(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[2] = *value;
}

/**
 * @brief Copy a scale and ask for a new matrix.
 * @param object Transform.
 * @param value Scale.
 */
void func_00211810(void* object, const unsigned __int128* value)
{
    FlagQuadwordOwnertext_0020D730* receiver = (FlagQuadwordOwnertext_0020D730*)object;
    receiver->ready = 1;
    receiver->slots[2] = *value;
}

/**
 * @brief Set the scale and ask for a new matrix.
 * @param object Transform.
 * @param x Scale along X.
 * @param y Scale along Y.
 * @param z Scale along Z.
 */
void func_00211830(void* object, float x, float y, float z)
{
    FlagFloatTripleOwnertext_0020D730* receiver = (FlagFloatTripleOwnertext_0020D730*)object;
    receiver->flag50 = 1;
    receiver->values[0] = x;
    receiver->values[1] = y;
    receiver->values[2] = z;
}

struct Battle211850Object
{
    s32 unk00;
    u8 unk04[0x88];
    s32 unk8c;
};

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00211850(Battle211850Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15BD30;

        if (self != 0)
        {
            self->unk00 = (s32)D_178A90;
            s32 value8c = self->unk8c;
            s32 state = ~value8c;
            s32 state2 = g_active_layer_mask;
            self->unk8c = value8c & state;
            g_active_layer_mask &= state;

            if (state2 != g_active_layer_mask)
            {
                g_layer_mask_changed = 1;
            }

            if (self != 0)
            {
                self->unk00 = (s32)D_15BCE0;

                if (self != 0)
                {
                    self->unk00 = (s32)D_15BCB0;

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
                }
            }
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Draw in bucket zero.
 * @param object Object.
 */
void func_00211940(void* object)
{
    ConstantByteSetterOwnertext_0020D730* receiver = (ConstantByteSetterOwnertext_0020D730*)object;
    receiver->unk60 = 0;
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_00211950(void* object)
{
}

/**
 * @brief Report no centre for box culling.
 * @param object Object.
 * @return Always zero.
 */
s32 func_00211960(void* object)
{
    return 0;
}

/**
 * @brief Test whether a fade value is not zero or more.
 * @param value Fade value.
 * @return One when it is negative, otherwise zero.
 */
s32 func_00211970(float value)
{
    s32 result = 1;

    if (!(value < 0.0f))
    {
        result = 0;
    }

    return result;
}

/**
 * @brief Get the default bounding sphere.
 * @return The sphere.
 */
const void* func_00211990(void)
{
    return g_default_bounding_sphere;
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_002119A0(void* object)
{
}

/**
 * @brief Report no copy.
 * @param object Object.
 * @return Always zero.
 */
s32 func_002119B0(void* object)
{
    return 0;
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_002119C0(void* object)
{
}

/**
 * @brief Do nothing; the base class's version.
 * @param object Object.
 */
void func_002119D0(void* object)
{
}

/**
 * @brief Report the default list kind.
 * @param object Object.
 * @return Always three.
 */
s32 func_002119E0(void* object)
{
    return 3;
}

struct FieldVtableB5CE0
{
    const void* vtable;
};

/**
 * @brief Destroy the object.
 * @param receiver Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
void* func_002119F0(void* receiver, s16 value)
{
    FieldVtableB5CE0* object = (FieldVtableB5CE0*)receiver;

    if (receiver != 0)
    {
        object->vtable = D_15BE90;

        if (receiver != 0)
        {
            object->vtable = D_15BE60;
            lib_object_detach_owner(receiver);

            if (receiver != 0)
            {
                object->vtable = D_15BE50;

                if (receiver != 0)
                {
                    object->vtable = D_15BE40;
                }
            }
        }

        if (value > 0)
        {
            operator delete(receiver);
        }
    }

    return receiver;
}

/**
 * @brief Report zero; the base class's answer.
 * @param object Object.
 * @return Always zero.
 */
s32 func_00211A80(void* object)
{
    return 0;
}

/** Object that sets the battle up, with vtable D_15BEB0 in main data. */
class BattleClass15BEB0 : public LibListObject
{
public:
    virtual ~BattleClass15BEB0();

    /** @brief Run the next step of the setup. */
    virtual void update();
};

BattleClass15BEB0::~BattleClass15BEB0()
{
}

BattleClass15BF00::~BattleClass15BF00()
{
}

BattleClass15BF20::~BattleClass15BF20()
{
}

BattleClass15BF60::~BattleClass15BF60()
{
}

/** @brief Draw in bucket nine. */
void BattleClass15BF60::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/**
 * @brief Do nothing; subclasses may add to the packet.
 * @param packet Packet.
 */
void BattleClass15C350::func_slot74(ResidentPacket* packet)
{
}

/**
 * @brief Do nothing; subclasses may add to the packet.
 * @param packet Packet.
 */
void BattleClass15C350::func_slot78(ResidentPacket* packet)
{
}

BattleClass15BFF0::~BattleClass15BFF0()
{
}

/** @brief Draw in bucket nine. */
void BattleClass15BFF0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Draw in bucket zero. */
void BattleClass15C080::set_default_draw_bucket()
{
    draw_bucket = 0;
}

/**
 * @brief Get a sphere so large that the object is never culled.
 * @return The sphere.
 */
const LibVector4* BattleClass15C080::get_bounding_sphere()
{
    s32 stack[4];
    stack[0] = 0;
    stack[3] = 0x7149F2CA;
    stack[1] = 0;
    const LibVector4* result = (const LibVector4*)stack;
    stack[2] = 0;
    return result;
}

/** @brief Draw in bucket nine. */
void BattleClass15C110::set_default_draw_bucket()
{
    draw_bucket = 9;
}

BattleClass15C1A0::~BattleClass15C1A0()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C1A0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

BattleClass15C230::~BattleClass15C230()
{
}

/** @brief Draw in bucket 6 by default. */
void BattleClass15C230::set_default_draw_bucket()
{
    draw_bucket = 6;
}

BattleClass15C2C0::~BattleClass15C2C0()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C2C0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C500::set_default_draw_bucket()
{
    draw_bucket = 9;
}

BattleClass15C5A0::~BattleClass15C5A0()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C5A0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

BattleClass15C630::~BattleClass15C630()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C630::set_default_draw_bucket()
{
    draw_bucket = 9;
}

BattleClass15C6C0::~BattleClass15C6C0()
{
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C6C0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

BattleClass15C750::~BattleClass15C750()
{
}

/** @brief Draw in bucket 6 by default. */
void BattleClass15C750::set_default_draw_bucket()
{
    draw_bucket = 6;
}

/** @brief Draw in bucket 9 by default. */
void BattleClass15C7E0::set_default_draw_bucket()
{
    draw_bucket = 9;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_scalar_track_pool_init(BootTrackPool<BootPooledFloatTrack>* pool, s32 count)
{
    return pool->init(count);
}

BootPooledFloatTrack::~BootPooledFloatTrack()
{
}

/** @brief Construct the track. */
BootPooledFloatTrack::BootPooledFloatTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00212730(BootTrackPool<BootPooledFloatTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_vector_track_pool_init(BootTrackPool<BootPooledVectorTrack>* pool, s32 count)
{
    return pool->init(count);
}

FieldPooledVectorTrack::~FieldPooledVectorTrack()
{
}

FieldPooledVectorTrack::FieldPooledVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00212D60(BootTrackPool<BootPooledVectorTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 func_00212F00(BootTrackPool<BootPooledSlerpQuaternionTrack>* pool, s32 count)
{
    return pool->init(count);
}

BootPooledSlerpQuaternionTrack::~BootPooledSlerpQuaternionTrack()
{
}

/** @brief Construct the track. */
BootPooledSlerpQuaternionTrack::BootPooledSlerpQuaternionTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00213300(BootTrackPool<BootPooledSlerpQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_track_pool_init(BootTrackPool<BootPooledFloatCurveTrack>* pool, s32 count)
{
    return pool->init(count);
}

BootPooledFloatCurveTrack::~BootPooledFloatCurveTrack()
{
}

/** @brief Construct the track. */
BootPooledFloatCurveTrack::BootPooledFloatCurveTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_002138B0(BootTrackPool<BootPooledFloatCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_vector_track_pool_init(BootTrackPool<BootPooledVectorCurveTrack>* pool, s32 count)
{
    return pool->init(count);
}

FieldPooledHermiteVectorTrack::~FieldPooledHermiteVectorTrack()
{
}

FieldPooledHermiteVectorTrack::FieldPooledHermiteVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00213E60(BootTrackPool<BootPooledVectorCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 func_00214000(BootTrackPool<BootPooledFloatQuaternionTrack>* pool, s32 count)
{
    return pool->init(count);
}

struct Battle2142C0Object
{
    s32 unk00;
};

struct Battle2179E0Object;

void* func_002179E0(Battle2179E0Object* self, s16 value);

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
void* func_002142C0(Battle2142C0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_177BE0;
        func_002179E0((Battle2179E0Object*)self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Construct the object.
 * @param object Storage.
 * @return The object.
 */
void* func_00214320(void* object)
{
    func_00218990(object);
    *(void**)object = D_177BE0;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00214360(BootTrackPool<BootPooledFloatQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 func_002144F0(BootTrackPool<BootPooledQuaternionCurveTrack>* pool, s32 count)
{
    return pool->init(count);
}

FieldPooledQuaternionCurveTrack::~FieldPooledQuaternionCurveTrack()
{
}

/**
 * @brief Construct the object.
 * @param object Storage.
 * @return The object.
 */
void* func_00214820(void* object)
{
    func_00219390(object);
    *(void**)object = D_174440;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00214860(BootTrackPool<BootPooledQuaternionCurveTrack>* pool)
{
    pool->release();
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_packed_track_pool_init(BootTrackPool<BootPooledQuaternionTrack>* pool, s32 count)
{
    return pool->init(count);
}

FieldPooledPackedQuaternionTrack::~FieldPooledPackedQuaternionTrack()
{
}

/**
 * @brief Construct the object.
 * @param object Storage.
 * @return The object.
 */
void* func_00214D40(void* object)
{
    func_00219400((Battle219400Object*)object);
    *(void**)object = D_1730F0;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void func_00214D80(BootTrackPool<BootPooledQuaternionTrack>* pool)
{
    pool->release();
}

/**
 * @brief Interpolate a vector track's current segment.
 * @param object Track.
 */
void func_00214F20(void* object)
{
    lib_vector_segment_interpolate(object);
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_00214F40(void* object)
{
}

/**
 * @brief Destroy an object and free it, unless it's null.
 * @param object Object, or null.
 */
void func_00214F50(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00214FD0(void* object)
{
    return 0;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00214FE0(void* object)
{
    return 0;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00214FF0(void* object)
{
    return 0;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00215000(void* object)
{
    return 0;
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_00215010(void* object)
{
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_00215020(void* object)
{
}

/** @brief Return a pooled track to its pool, or delete an ordinary track. */
void LibPooledVectorCurveTrack::release()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

void func_002181B0(void* object0);

class BootPooledVectorCurveTrack;

void func_002185C0(BootTrackPool<BootPooledVectorCurveTrack>* pool, BootPooledVectorCurveTrack* track);

/**
 * @brief Release a vector curve track and return it to the shared pool.
 * @param self Track.
 */
void func_00215090(void* self)
{
    func_002181B0(self);
    func_002185C0(g_vector_curve_track_pool, (BootPooledVectorCurveTrack*)self);
}

/**
 * @brief Interpolate a float track's current segment.
 * @param object Track.
 * @param key Position on the track.
 * @return The value.
 */
float func_002150C0(void* object, float key)
{
    return lib_float_segment_interpolate(object, key);
}

/** @brief Return a pooled track to its pool, or delete an ordinary track. */
void LibPooledVectorTrack::release()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

void func_00217660(void* object0);

class BootPooledVectorTrack;

void func_00218570(BootTrackPool<BootPooledVectorTrack>* pool, BootPooledVectorTrack* track);

/**
 * @brief Release a vector track and return it to the shared pool.
 * @param self Track.
 */
void func_00215140(void* self)
{
    func_00217660(self);
    func_00218570(g_vector_track_pool, (BootPooledVectorTrack*)self);
}

struct ResetVector90_0020D730 { u8 pad[0x90]; FieldVec4B value; };

/**
 * @brief Reset the object with a zero vector.
 * @param object Object.
 */
void func_00215170(void* object)
{
    ((ResetVector90_0020D730*)object)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_00217280(object);
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B vector_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Vector to add.
 * @return left plus right, keeping left's fourth component.
 */
static inline FieldVec4B vector_sum(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x += right.x;
    value.y += right.y;
    value.z += right.z;
    return value;
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B vector_scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

#pragma push
#pragma optimization_level 3
/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A LibVectorTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;

    if (!key_array || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < key_array[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&key_array[0].value);
    }

    if (key < key_array[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&key_array[0].value);
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&key_array[state.key_count - 1].value);
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        LibVectorTrackKey* first = lower >= 0 ? key_array + lower : &single_key;
        sample_history.reset();
        sample_history.push_sample(first->value.w, reinterpret_cast<const FieldVec4A*>(&first->value));
        s32 last = state.key_count - 1;
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < key_array[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < key_array[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            LibVectorTrackKey* entries = key_array;
            LibVectorTrackKey* second = entries + upper_index;
            sample_history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&entries[0].value));
        }
        else if (lower < upper_index)
        {
            LibVectorTrackKey* second = key_array + upper_index;
            sample_history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&second->value));
        }
        else
        {
            LibVectorTrackKey* second = key_array + last;
            sample_history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&key_array[upper_index].value));
        }
    }

    FieldVec4B result = sample_history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
        (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        FieldVec4B delta = vector_difference(key_array[state.key_count - 1].value, key_array[0].value);
        result += vector_scaled((float)state.cycle_count, delta);
    }

    value_rate = vector_scaled(1.0f / g_frame_ticks, vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}
#pragma pop

/**
 * @brief Subtract the first three components.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return Difference, keeping the left vector's fourth component.
 */
static inline FieldVec4A sequence_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Write the difference between the last and first key values.
 * @param output Receives the difference.
 */
void LibVectorTrack::get_end_delta(void* output) const
{
    if (key_array != 0)
    {
        *static_cast<FieldVec4B*>(output) = sequence_difference(static_cast<const LibVectorTrackKey*>(key_array)[state.key_count - 1].value,
                                                                 static_cast<const LibVectorTrackKey*>(key_array)[0].value);
    }
}
#pragma pop

/**
 * @brief Get the vector at the object's value.
 * @param object Object.
 * @param output Receives the vector.
 */
void func_00215710(const void* object, FieldVec4B* output)
{
    *output = *(const FieldVec4A*)((const u8*)object + 0xA0);
}

void func_00215730(void* object)
{
    ClearForwardWordOwnertext_0020D730* state = (ClearForwardWordOwnertext_0020D730*)object;
    state->unk48 = 0;
    func_00217720(object);
}

/**
 * @brief Get the span between the first and the last key.
 * @param object Track.
 * @param output Receives the span; unchanged when the track has no keys.
 */
void func_00215750(const void* object, float* output)
{
    const FloatKeyScanOwner_text_0020D730_08* receiver = (const FloatKeyScanOwner_text_0020D730_08*)object;
    FloatDiffEntry_text_0020D730_08* entries = (FloatDiffEntry_text_0020D730_08*)receiver->entries;

    if (entries != 0)
    {
        *output = entries[receiver->count18 - 1].value - entries[0].value;
    }
}

void func_00215780(const void* object, float* value)
{
    *value = *(const float*)((const u8*)object + 0x4C);
}

FieldQuaternionHistory::FieldQuaternionHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

FieldVectorHistory::FieldVectorHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldVectorHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Construct the object.
 * @param receiver Storage.
 * @return The object.
 */
void* func_002158B0(void* receiver)
{
    N59Receiver0_0020D730* object = (N59Receiver0_0020D730*)receiver;
    func_00216B30(receiver);
    object->vtable = D_15D300;
    object->unk00 = 0;
    return receiver;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param key Sort key, stored in the value's w.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorKeyTrack::on_append_key(const FieldVec4A* value, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorTrackKey*>(key_array)[state.key_count].value = *value;
    static_cast<LibVectorTrackKey*>(key_array)[state.key_count].value.w = key;
    state.span = key - static_cast<LibVectorTrackKey*>(key_array)[0].value.w;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key, stored in the value's w.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorKeyTrack::on_replace_key(s32 index, float key, const FieldVec4A* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorTrackKey*>(key_array)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key, or null.
 * @param value Receives the value, or null.
 * @param first Unused; these keys have no tangents.
 * @param second Unused; these keys have no tangents.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibVectorKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const LibVectorTrackKey*>(key_array)[index].value.w;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = static_cast<const LibVectorTrackKey*>(key_array)[index].value;
    }

    return 1;
}
#pragma pop

struct ResetVectorB0_0020D730 { u8 pad[0xB0]; FieldVec4B value; };

/**
 * @brief Reset the object with a zero vector.
 * @param object Object.
 */
void func_00215AA0(void* object)
{
    ((ResetVectorB0_0020D730*)object)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_00217D70((Battle217D70Object*)object);
}

/**
 * @brief Return a vector curve track's last keyframe.
 * @param track Track with at least one keyframe.
 * @return The last keyframe.
 */
static inline LibVectorCurveTrackKey& last_entry(LibVectorCurveTrackBase* track)
{
    return static_cast<LibVectorCurveTrackKey*>(track->key_array)[track->state.key_count - 1];
}

/**
 * @brief Return a keyframe's key.
 * @param entry Keyframe.
 * @return The key, stored in the value's fourth component.
 */
static inline float key_of(const LibVectorCurveTrackKey* entry)
{
    return entry->value.w;
}

#pragma push
#pragma optimization_level 3
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key, extrapolating past either end, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A LibVectorCurveTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    FieldVec4B result;

    if (!key_array || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
    }

    extrapolate = 0;

    if (key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.cycle_count)
        {
            if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
            }

            if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value);
            }
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            LibVectorCurveTrackKey* first = lower >= 0 ? static_cast<LibVectorCurveTrackKey*>(key_array) + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                  (key < static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                LibVectorCurveTrackKey* entries = static_cast<LibVectorCurveTrackKey*>(key_array);
                LibVectorCurveTrackKey* second = entries + upper;
                curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                            reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&entries[0].value),
                                            reinterpret_cast<const FieldVec4A*>(&entries[0].in_tangent));
            }
            else if (lower < upper)
            {
                LibVectorCurveTrackKey* second = static_cast<LibVectorCurveTrackKey*>(key_array) + upper;
                curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                            reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                            reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
            else
            {
                LibVectorCurveTrackKey* second = static_cast<LibVectorCurveTrackKey*>(key_array) + last;
                curve_segment.set_endpoints(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                            reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                            reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
        }

        result = curve_segment.interpolate(wrapped_key);

        if (state.cycle_count && ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0)))
        {
            FieldVec4B delta = vector_difference(static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value,
                                          static_cast<LibVectorCurveTrackKey*>(key_array)[0].value);
            result += vector_scaled((float)state.cycle_count, delta);
        }
    }
    else
    {
        FieldVec4B slope;

        if (wrapped_key < key)
        {
            slope = vector_scaled(1.0f / (last_entry(this).value.w - key_of(static_cast<LibVectorCurveTrackKey*>(key_array) + (state.key_count - 2))),
                           static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].in_tangent);
            result = vector_sum(static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value, vector_scaled(key - last_entry(this).value.w, slope));
        }
        else
        {
            slope = vector_scaled(1.0f / (key_of(static_cast<LibVectorCurveTrackKey*>(key_array) + 1) - key_of(static_cast<LibVectorCurveTrackKey*>(key_array))),
                           static_cast<LibVectorCurveTrackKey*>(key_array)[0].out_tangent);
            result = vector_sum(static_cast<LibVectorCurveTrackKey*>(key_array)[0].value,
                         vector_scaled(key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w, slope));
        }
    }

    value_rate = vector_scaled(g_inverse_frame_ticks, vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}
#pragma pop

/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::append_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value.w = key;
    state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    state.key_count++;
    return 1;
}

/**
 * @brief Return a vector, or a zeroed fallback when it is missing.
 * @param vector Optional vector.
 * @param zero Storage for the zero vector.
 * @return The vector, or zero after clearing it.
 */
static inline const FieldVec4A* track_vector(const FieldVec4A* vector, FieldVec4A* zero)
{
    if (!vector)
    {
        zero->x = 0.0f;
        zero->y = 0.0f;
        zero->z = 0.0f;
        zero->w = 0.0f;
        return zero;
    }

    return vector;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Append a keyframe, using zero vectors for missing auxiliary vectors.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key the keyframe sits at.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    return append_curve_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::replace_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    return 1;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Replace an indexed keyframe, using zero vectors for missing auxiliary vectors.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    return replace_curve_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Insert a keyframe, using zero vectors for missing auxiliary vectors.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorCurveTrack::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    return insert_curve_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Store a single keyframe, using zero vectors for missing auxiliary vectors.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key the keyframe sits at.
 */
void LibVectorCurveTrack::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    out_tangent = track_vector(static_cast<const FieldVec4A*>(out_tangent), &zero_second);
    in_tangent = track_vector(static_cast<const FieldVec4A*>(in_tangent), &zero_first);
    set_single_curve_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the first auxiliary vector.
 * @param second Receives the second auxiliary vector.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibVectorCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value.w;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value;
    }

    if (first)
    {
        *static_cast<FieldVec4B*>(first) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].in_tangent;
    }

    if (second)
    {
        *static_cast<FieldVec4B*>(second) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].out_tangent;
    }

    return 1;
}

/** @brief Reset to a single zero keyframe at key zero. */
void LibVectorCurveTrack::reset_keys()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    set_single_key(&zero, &zero, &zero, 0.0f);
}

/**
 * @brief Get the vector at the object's value.
 * @param object Object.
 * @param output Receives the vector.
 */
void func_002166C0(const void* object, FieldVec4B* output)
{
    *output = *(const FieldVec4A*)((const u8*)object + 0xC0);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Return the difference between the endpoint vectors.
 * @param output Receives the difference.
 */
void LibVectorCurveTrack::get_end_delta(void* output) const
{
    if (key_array != 0)
    {
        *static_cast<FieldVec4B*>(output) = sequence_difference(static_cast<const LibVectorCurveTrackKey*>(key_array)[state.key_count - 1].value,
                                      static_cast<const LibVectorCurveTrackKey*>(key_array)[0].value);
    }
}
#pragma pop

void func_00216760(void* object)
{
    ClearForwardWordOwnertext_0020D730* state = (ClearForwardWordOwnertext_0020D730*)object;
    state->unk4c = 0;
    func_00218270(object);
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a keyframe, with zero for a missing tangent.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibFloatCurveTrack::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    return append_curve_key(static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace a keyframe, with zero for a missing tangent.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @return Nonzero when the keyframe was stored.
 */
bool LibFloatCurveTrack::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    return replace_curve_key(index, key, static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a keyframe, with zero for a missing tangent.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibFloatCurveTrack::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    return insert_curve_key(index, key, static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Store the single keyframe, with zero for a missing tangent.
 * @param value Keyframe value.
 * @param in_tangent Incoming tangent, or null for zero.
 * @param out_tangent Outgoing tangent, or null for zero.
 * @param key Sort key.
 */
void LibFloatCurveTrack::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    float in_value;
    float out_value;
    out_value = (out_tangent == 0) ? 0.0f : *static_cast<const float*>(out_tangent);
    out_tangent = &out_value;
    in_value = (in_tangent == 0) ? 0.0f : *static_cast<const float*>(in_tangent);
    in_tangent = &in_value;
    set_single_curve_key(static_cast<const float*>(value), static_cast<const float*>(in_tangent), static_cast<const float*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/** @brief Reset to a single zero keyframe at key zero. */
void LibFloatCurveTrack::reset_keys()
{
    float zero = 0.0f;
    set_single_key(&zero, &zero, &zero, 0.0f);
}
#pragma pop

void func_00216940(const void* object, float* value)
{
    *value = *(const float*)((const u8*)object + 0x50);
}

/**
 * @brief Get the span between the first and the last key.
 * @param object Track.
 * @param output Receives the span; unchanged when the track has no keys.
 */
void func_00216950(const void* object, float* output)
{
    const FloatKeyScanOwner_text_0020D730_10* receiver = (const FloatKeyScanOwner_text_0020D730_10*)object;
    FloatDiffEntry_text_0020D730_10* entries = (FloatDiffEntry_text_0020D730_10*)receiver->entries;

    if (entries != 0)
    {
        *output = entries[receiver->count20 - 1].value - entries[0].value;
    }
}

FieldHermiteVectorSegment::FieldHermiteVectorSegment()
{
}

/**
 * @brief Set the segment from the keys, values and tangents at its two ends.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 */
void FieldHermiteVectorSegment::set_segment(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent,
                                            const FieldVec4A* to_value, const FieldVec4A* to_tangent)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

BootFloatSegmentBase::BootFloatSegmentBase()
{
}

#pragma push
#pragma inline_depth(7)
/**
 * @brief Set the segment from the values, tangents and keys at its two ends.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 */
void BootFloatSegmentBase::set_endpoints(const float* from_value, const float* from_tangent, const float* to_value, const float* to_tangent, float from_key,
                                         float to_key)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}
#pragma pop

FieldQuaternionHistoryBase::FieldQuaternionHistoryBase()
{
    clear_samples();
}

/** @brief Forget the stored samples. */
void FieldQuaternionHistoryBase::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

FieldVectorHistoryBase::FieldVectorHistoryBase()
{
    clear_samples();
}

/** @brief Forget the stored samples. */
void FieldVectorHistoryBase::clear_samples()
{
    sample_count = 0;
    next_index = 0;
    unk14 = 0;
    unk18 = 0;
}

/**
 * @brief Construct the object.
 * @param object Storage.
 * @return The object.
 */
void* func_00216B30(void* object)
{
    ((WrapperPointerSlots*)object)->field10 = D_15D2B0;
    static_cast<LibLinearFloatHistory*>(object)->reset();
    return object;
}

/** @brief Forget the stored samples. */
void LibLinearFloatHistory::reset()
{
    sample_count = 0;
    next_index = 0;
    unk08 = 0;
    unk0C = 0;
}

struct Battle216B90Object
{
    s32 unk00;
};

extern u8 D_15D220[];

void func_00216C00(void* object0);

extern u8 D_15C920[];

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00216B90(Battle216B90Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D220;
        func_00216C00(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatKey*>(keys);
    }

    keys = 0;
}

struct Battle216C50Object
{
    s32 unk00;
};

extern u8 D_15D190[];

void func_00216CC0(void* object0);

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00216C50(Battle216C50Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D190;
        func_00216CC0(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** 48-byte keyframe of FieldQuaternionCurveTrackBase: a key, a rotation and its control rotation. */
struct FieldQuaternionCurveKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldQuaternionCurveKey();

    float key;
    FieldVec4B value;
    FieldVec4B control;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldQuaternionCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    }

    keys = 0;
}

struct Battle216D10Object
{
    s32 unk00;
};

extern u8 D_15D100[];

s32 func_00216F80(void* object0);

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00216D10(Battle216D10Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15D100;
        func_00216F80(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Reset array storage, counts, packed controls, and cached indices.
 */
void LibFloatQuaternionTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

/** Set the low mode and record whether either mode equals four. */
void func_00216E10(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the high packed mode and record whether either mode equals four. */
void func_00216E70(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Return the word at receiver offset 0x30. */
u32 func_00216ED0(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk30;
}

/** Return the signed halfword at receiver offset 0x38. */
s16 func_00216EE0(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk38;
}

/** Return the signed halfword at receiver offset 0x3A. */
s16 func_00216EF0(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk3a;
}

/**
 * @brief Clear the four words.
 * @param object Object.
 */
void func_00216F00(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldSlerpQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/** Return the word at receiver offset 0x4. */
u32 func_00216F70(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float LibVectorTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorTrackKey* last_entry = key_array + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

FieldVectorTrackBase::~FieldVectorTrackBase()
{
    free_keys();
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
#pragma inline_bottom_up on
/** @brief Reset the keys, counts, modes and cached indices. */
void LibVectorTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibVectorTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->value.w - key_array[0].value.w;
}

/** Set the low packed mode at 0x32 and record whether either mode equals four. */
void func_00217360(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at32.lowMode = mode;
    receiver->at32.hasModeFour = receiver->at32.lowMode == 4 || receiver->at32.highMode == 4;
}

/** Set the high packed mode at 0x32 and record whether either mode equals four. */
void func_002173C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at32.highMode = mode;
    receiver->at32.hasModeFour = receiver->at32.lowMode == 4 || receiver->at32.highMode == 4;
}

/** Return the word at receiver offset 0x20. */
u32 func_00217420(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk20;
}

/** Return the signed halfword at receiver offset 0x28. */
s16 func_00217430(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk28;
}

/** Return the signed halfword at receiver offset 0x2A. */
s16 func_00217440(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk2a;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_00217450(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<FloatKeyScanOwner_text_0020D730_10*>(object);
    s16 count = receiver->count28;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Clear the four words.
 * @param object Object.
 */
void func_002174A0(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/** Return the key span between the first and last entries. */
float func_002174C0(void* object)
{
    const FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_10*>(object);
    s32 count = receiver->count28;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_10* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_10* lastEntry = entries + --count;
    float first = entries[0].key0c;
    float last = lastEntry->key0c;
    return last - first;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].value.w)
        {
            LibVectorTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibVectorTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Wrap a key by the first-to-last key span.
 * @param key Key to wrap.
 * @return Key with the whole spans it is past the first key removed.
 */
float LibVectorTrackBase::wrap_key(float key) const
{
    LibVectorTrackKey* last = key_array + (state.key_count - 1);
    float first = key_array[0].value.w;
    float span = last->value.w - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}
#pragma pop

/** Return the word at receiver offset 0x4. */
u32 func_00217650(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

struct Battle2176B0Object
{
    s32 unk00;
};

extern u8 D_15CFE0[];

void func_00217990(void* object0);

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002176B0(Battle2176B0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CFE0;
        func_00217990(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Reset the keys, counts, modes and cached indices. */
void LibQuaternionTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Allocate storage for a number of keyframes, dropping any keys the track owned.
 * @param count Keyframes to hold.
 */
void LibQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibQuaternionTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}
#pragma pop

/** Set the low packed mode at 0x22 and record whether either mode equals four. */
void func_00217850(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/** Set the high packed mode at 0x22 and record whether either mode equals four. */
void func_002178B0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.highMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/** Return the word at receiver offset 0x10. */
u32 func_00217910(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk10;
}

/** Return the signed halfword at receiver offset 0x18. */
s16 func_00217920(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk18;
}

/** Return the signed halfword at receiver offset 0x1A. */
s16 func_00217930(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk1a;
}

/**
 * @brief Return the floating-point value 0.
 * @param object Receiver or first argument; unused.
 * @return 0.0f.
 */
float func_00217940(void* object)
{
    return 0.0f;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the value.
 */
void LibFloatTrackBase::evaluate(float key, void* output)
{
    *static_cast<float*>(output) = sample(key);
}
#pragma pop

/** Return the word at receiver offset 0x4. */
u32 func_00217980(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

struct Battle2179E0Object
{
    s32 unk00;
};

extern u8 D_15CF50[];

void func_00217A50(void* object0);

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_002179E0(Battle2179E0Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CF50;
        func_00217A50(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/** 32-byte keyframe of FieldFloatQuaternionTrackBase: a key, two extra values and a rotation quaternion at offset 0x10. */
struct FieldFloatQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldFloatQuaternionKey();

    float key;
    float first;
    float second;
    FieldVec4B value;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    }

    keys = 0;
}

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibVectorCurveTrackBase::update_cycle_count(float key)
{
    float first = static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorCurveTrackKey* last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorCurveTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

struct Battle217D00Object
{
    s32 unk00;
};

extern u8 D_15CEC0[];

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00217D00(Battle217D00Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CEC0;
        func_002181B0(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle217D70ObjectBits52
{
    u8 bit0 : 4;
    u8 bit4 : 4;
};

struct Battle217D70ObjectBits53
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle217D70Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x38];
    s32 unk40;
    u8 unk44[0x4];
    s16 unk48;
    s16 unk4a;
    s16 unk4c;
    s16 unk4e;
    s16 unk50;
    union
    {
        u8 unk52;
        Battle217D70ObjectBits52 unk52_bits;
    };
    union
    {
        u8 unk53;
        Battle217D70ObjectBits53 unk53_bits;
    };
};

/**
 * @brief Reset the track to no keys.
 * @param self Track.
 */
void func_00217D70(Battle217D70Object* self)
{
    self->unk04 = 0;
    self->unk52_bits.bit0 = 1;
    self->unk52_bits.bit4 = 1;
    self->unk4a = 0;
    self->unk48 = 0;
    self->unk4c = -1;
    self->unk40 = 0;
    self->unk4e = -1;
    self->unk50 = -1;
    self->unk53_bits.bit0 = 0;
    self->unk53_bits.bit1 = 0;
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibVectorCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
    state.span = last->value.w - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
}

/** Set the low packed mode at 0x52 and record whether either mode equals four. */
void func_00217E50(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.lowMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/** Set the high packed mode at 0x52 and record whether either mode equals four. */
void func_00217EB0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.highMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/** Return the word at receiver offset 0x40. */
u32 func_00217F10(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk40;
}

/** Return the signed halfword at receiver offset 0x48. */
s16 func_00217F20(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk48;
}

/** Return the signed halfword at receiver offset 0x4A. */
s16 func_00217F30(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk4a;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00217F40(void* object)
{
    return 0;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00217F50(void* object)
{
    return 0;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00217F60(void* object)
{
    return 0;
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_00217F70(void* object)
{
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_00217F80(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_30* receiver = static_cast<FloatKeyScanOwner_text_0020D730_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Clear the four words.
 * @param object Object.
 */
void func_00217FD0(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the last-to-first key difference, or zero below two records.
 * @return Difference between the last and first scalar keys, or zero.
 */
float LibVectorCurveTrackBase::get_key_span() const
{
    s32 last_index;
    LibVectorCurveTrackKey* last_entry;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
    return last_entry->value.w - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
        {
            LibVectorCurveTrackKey* entry = static_cast<LibVectorCurveTrackKey*>(key_array) + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibVectorCurveTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibVectorCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibVectorCurveTrackKey* entries = static_cast<LibVectorCurveTrackKey*>(key_array);
    LibVectorCurveTrackKey* last = entries + last_index;
    float first = entries[0].value.w;
    float span = last->value.w - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/** Return the word at receiver offset 0x4. */
u32 func_002181A0(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibVectorCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<LibVectorCurveTrackKey*>(key_array);
    }

    key_array = 0;
}
#pragma pop

struct Battle218200Object
{
    s32 unk00;
};

extern u8 D_15CE30[];

void func_00218520(void* object0);

/**
 * @brief Destroy the object.
 * @param self Object, or null.
 * @param value Free the storage when positive.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00218200(Battle218200Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15CE30;
        func_00218520(self);

        if (self != 0)
        {
            self->unk00 = (s32)D_15C920;
        }

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Reset array storage, counts, packed controls, and cached indices.
 */
void LibFloatCurveTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void LibFloatCurveTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] key_array;
    key_array = new (0) LibFloatCurveTrackKey[count];
    state.key_capacity = count;

    if (!key_array)
    {
        state.key_capacity = 0;
    }
}
#pragma pop

/** Set the low packed mode at 0x2A and record whether either mode equals four. */
void func_002183A0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at2a.lowMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}

/** Set the high packed mode at 0x2A and record whether either mode equals four. */
void func_00218400(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at2a.highMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}

/** Return the word at receiver offset 0x18. */
u32 func_00218460(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk18;
}

/** Return the signed halfword at receiver offset 0x20. */
s16 func_00218470(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk20;
}

/** Return the signed halfword at receiver offset 0x22. */
s16 func_00218480(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk22;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00218490(void* object)
{
    return 0;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_002184A0(void* object)
{
    return 0;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_002184B0(void* object)
{
    return 0;
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_002184C0(void* object)
{
}

/**
 * @brief Return the floating-point value 0.
 * @param object Receiver or first argument; unused.
 * @return 0.0f.
 */
float func_002184D0(void* object)
{
    return 0.0f;
}

struct Battle2184E0Object2
{
    float unk00;
};

class Battle2184E0Object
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

    virtual float func_slot80();

};

/**
 * @brief Get the value of the object's slot 80.
 * @param self Object.
 * @param object Receives the value.
 */
void func_002184E0(Battle2184E0Object* self, Battle2184E0Object2* object)
{
    object->unk00 = self->func_slot80();
}

/** Return the word at receiver offset 0x4. */
u32 func_00218510(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibFloatCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}
#pragma pop

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void func_00218570(BootTrackPool<BootPooledVectorTrack>* pool, BootPooledVectorTrack* track)
{
    pool->free(track);
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void func_002185C0(BootTrackPool<BootPooledVectorCurveTrack>* pool, BootPooledVectorCurveTrack* track)
{
    pool->free(track);
}

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibFloatCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibFloatCurveTrackKey* entries = key_array;
    LibFloatCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/**
 * @brief Find the value stored with the first exactly equal scalar key.
 * @param key Scalar key to find.
 * @return The first matching value, or zero when the key is absent.
 */
float LibFloatCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatCurveTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}

/** Return the key span between the first and last entries. */
float func_00218700(void* object)
{
    const FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_10*>(object);
    s32 count = receiver->count20;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_10* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_10* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_00218750(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_10* receiver = static_cast<FloatKeyScanOwner_text_0020D730_10*>(object);
    s16 count = receiver->count20;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibFloatCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibFloatCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibFloatCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}
#pragma pop

/** @brief Clear the pooled flag and reset the keyframe state. */
FieldHermiteTrackBase::FieldHermiteTrackBase()
{
    pooled = false;
    reset();
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldHermiteVectorTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldHermiteVectorKey*>(keys);
    keys = new (0) FieldHermiteVectorKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

FieldHermiteVectorTrackBase::FieldHermiteVectorTrackBase()
{
    state.pooled = false;
    reset();
}

/** @brief Start empty and outside any pool. */
FieldFloatQuaternionTrackBase::FieldFloatQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibFloatTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    float first = key_array[0].key;
    float span = key_array[last_index].key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Read the value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or zero when no key matches.
 */
float LibFloatTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}
#pragma pop

/** Return the key span between the first and last entries. */
float func_00218AF0(void* object)
{
    const FloatKeyScanOwner_text_0020D730_08* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_08*>(object);
    s32 count = receiver->count18;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_08* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_08* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_00218B40(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_08* receiver = static_cast<FloatKeyScanOwner_text_0020D730_08*>(object);
    s16 count = receiver->count18;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single keyframe through on_set_single_key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 */
void LibSlerpQuaternionTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), key);
}
#pragma pop

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_00218BC0(void* object)
{
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a keyframe through on_insert_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibSlerpQuaternionTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value));
}
#pragma pop

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00218C00(void* object)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace a keyframe through on_replace_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionTrackBase::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, static_cast<const FieldVec4A*>(value));
}
#pragma pop

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00218C40(void* object)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a keyframe through on_append_key.
 * @param value Keyframe value.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionTrackBase::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(static_cast<const FieldVec4A*>(value), key);
}
#pragma pop

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00218C80(void* object)
{
    return 0;
}

/**
 * @brief Use external key storage and cache its key span.
 * @param count Key count.
 * @param keys External keys.
 */
void LibFloatTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    state.external_keys = 1;
    key_array = (LibFloatTrackKey*)keys;
    state.key_capacity = count;
    state.key_count = count;
    state.span = key_array[last_index].key - key_array[0].key;
}

/** @brief Start empty and outside any pool. */
FieldFloatTrackBase::FieldFloatTrackBase()
{
    state.pooled = false;
    reset();
}

class Battle218D50Object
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

};

void func_00218D50(Battle218D50Object* self)
{
    self->func_slot74();
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_00218D80(void* object)
{
}

class Battle218D90Object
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

};

void func_00218D90(Battle218D90Object* self)
{
    self->func_slot70();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00218DC0(void* object)
{
    return 0;
}

class Battle218DD0Object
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

};

void func_00218DD0(Battle218DD0Object* self)
{
    self->func_slot6C();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00218E00(void* object)
{
    return 0;
}

class Battle218E10Object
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

};

void func_00218E10(Battle218E10Object* self)
{
    self->func_slot68();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00218E40(void* object)
{
    return 0;
}

struct Battle218E50ObjectBits33
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle218E50Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x22];
    s16 unk2a;
    u8 unk2c[0x7];
    union
    {
        u8 unk33;
        Battle218E50ObjectBits33 unk33_bits;
    };
};

void operator delete[](void* object);

extern u8 D_218F00[];

s32 func_00142F10(s32 value0, void* object1, void* object2, s32 value3, s32 value4);

/**
 * @brief Replace the keys with a new array of 16-byte keys.
 * @param self Track.
 * @param value Number of keys.
 */
void func_00218E50(Battle218E50Object* self, s32 value)
{
    self->unk33_bits.bit1 = 0;
    s32 value4 = self->unk04;

    if (value4 != 0)
    {
        operator delete[]((void*)(value4 - 0x10));
    }

    self->unk04 = func_00142F10((s32)operator new[](value * 0x10 + 0x10, 0), D_218F00, 0, 0x10, value);
    self->unk2a = value;

    if (self->unk04 == 0)
    {
        self->unk2a = 0;
    }
}

/**
 * @brief Construct a key; there's nothing to set.
 * @param value Key.
 * @return The key.
 */
void* func_00218F00(void* value)
{
    return value;
}

FieldVectorTrackBase::FieldVectorTrackBase()
{
    state.pooled = false;
    reset();
}

/** 32-byte keyframe of FieldSlerpQuaternionTrackBase: a key and a value at offset 0x10. */
struct FieldSlerpQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldSlerpQuaternionKey();

    float key;
    FieldVec4B value;
};

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float FieldSlerpQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    FieldSlerpQuaternionKey* entries = static_cast<FieldSlerpQuaternionKey*>(keys);
    FieldSlerpQuaternionKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldSlerpQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldSlerpQuaternionKey*>(keys)[index].key)
        {
            const FieldSlerpQuaternionKey* entry = static_cast<const FieldSlerpQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/** Return the key span between the first and last entries. */
float func_00219070(void* object)
{
    const FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_20*>(object);
    s32 count = receiver->count38;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_20* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_20* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002190C0(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<FloatKeyScanOwner_text_0020D730_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

class Battle219110Object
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

};

void func_00219110(Battle219110Object* self)
{
    self->func_slot74();
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_00219140(void* object)
{
}

class Battle219150Object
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

};

void func_00219150(Battle219150Object* self)
{
    self->func_slot70();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00219180(void* object)
{
    return 0;
}

class Battle219190Object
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

};

void func_00219190(Battle219190Object* self)
{
    self->func_slot6C();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_002191C0(void* object)
{
    return 0;
}

class Battle2191D0Object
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

};

void func_002191D0(Battle2191D0Object* self)
{
    self->func_slot68();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_00219200(void* object)
{
    return 0;
}

struct Battle219210Object;

struct Battle219210Object2Bits43
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle219210Object2
{
    u8 unk00[0x4];
    Battle219210Object* unk04;
    u8 unk08[0x2C];
    float unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0x7];
    union
    {
        u8 unk43;
        Battle219210Object2Bits43 unk43_bits;
    };
};

struct Battle219210Object3
{
    float unk00;
    u8 unk04[0x1C];
};

struct Battle219210Object
{
    Battle219210Object3 unk00[1];
};

/**
 * @brief Use an external array of keys and set the span from its first and last key.
 * @param self Track.
 * @param value Number of keys.
 * @param object Keys.
 */
void func_00219210(Battle219210Object2* self, s32 value, Battle219210Object* object)
{
    self->unk43_bits.bit1 = 1;
    self->unk04 = object;
    self->unk3a = value;
    self->unk38 = (s16)value;
    Battle219210Object* target = self->unk04;
    self->unk34 = *(float*)((u8*)target + (value - 1) * 32) - target->unk00[0].unk00;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldSlerpQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldSlerpQuaternionKey*>(keys);
    keys = new (0) FieldSlerpQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Construct a key; there's nothing to set.
 * @param value Key.
 * @return The key.
 */
void* func_00219310(void* value)
{
    return value;
}

struct Battle219320ObjectBits43
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle219320Object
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

    u8 unk04[0x3F];
    union
    {
        u8 unk43;
        Battle219320ObjectBits43 unk43_bits;
    };
};

/**
 * @brief Construct the object.
 * @param self Storage.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00219320(Battle219320Object* self)
{
    *(s32*)((u8*)self) = (s32)D_15C920;
    *(s32*)((u8*)self) = (s32)D_15D100;
    self->unk43_bits.bit2 = 0;
    self->func_slot60();
    return self;
}

/** @brief Start empty and outside any pool. */
FieldQuaternionCurveTrackBase::FieldQuaternionCurveTrackBase()
{
    state.pooled = false;
    reset();
}

struct Battle219400ObjectBits23
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 5;
};

class Battle219400Object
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

    u8 unk04[0x1F];
    union
    {
        u8 unk23;
        Battle219400ObjectBits23 unk23_bits;
    };
};

/**
 * @brief Construct the object.
 * @param value Storage.
 * @return The object.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00219400(Battle219400Object* value)
{
    *(s32*)((u8*)value) = (s32)D_15C920;
    *(s32*)((u8*)value) = (s32)D_15D220;
    value->unk23_bits.bit2 = 0;
    value->func_slot60();
    return value;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the incoming tangent.
 * @param second Receives the outgoing tangent.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibFloatCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = key_array[index].key;
    }

    if (value)
    {
        *static_cast<float*>(value) = key_array[index].value;
    }

    if (first)
    {
        *static_cast<float*>(first) = key_array[index].in_tangent;
    }

    if (second)
    {
        *static_cast<float*>(second) = key_array[index].out_tangent;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single entry in the cached entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort value.
 */
void LibFloatCurveTrack::set_single_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.key = key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert three values and their key before an existing entry.
 * @param index Nonnegative insertion index, less than the current entry count.
 * @param key Key associated with the inserted entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if inserted, or zero if storage, index, or remaining capacity is invalid.
 */
s32 LibFloatCurveTrack::insert_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    s32 cursor;

    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibFloatCurveTrackKey* destination = &key_array[cursor];
        LibFloatCurveTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
        destination->in_tangent = source->in_tangent;
        destination->out_tangent = source->out_tangent;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace an indexed three-value entry and update the span for the last entry.
 * @param index Nonnegative entry index, checked against capacity.
 * @param key Key associated with the entry.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return One if stored, or zero if storage is absent or the index is outside capacity.
 */
bool LibFloatCurveTrack::replace_curve_key(s32 index, float key, const float* value, const float* in_tangent, const float* out_tangent)
{
    if (!key_array)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].in_tangent = *in_tangent;
    key_array[index].out_tangent = *out_tangent;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Append three values and their key, updating the span and entry count.
 * @param value Key value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key associated with the new entry.
 * @return One if appended, or zero if storage is absent or capacity is exhausted.
 */
bool LibFloatCurveTrack::append_curve_key(const float* value, const float* in_tangent, const float* out_tangent, float key)
{
    if (!key_array)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].in_tangent = *in_tangent;
    key_array[state.key_count].out_tangent = *out_tangent;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Evaluate the track with cached interpolation, wrapping and endpoint extrapolation.
 * @param key Sort value.
 * @return Evaluated value; updates the cached value and its scaled change.
 */
float LibFloatCurveTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    float result;

    if (!key_array || !state.key_count)
    {
        return 0.0f;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < key_array[0].key) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return key_array[0].value;
    }

    extrapolate = 0;

    if (key < key_array[0].key && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.cycle_count)
        {
            if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
            {
                return key_array[0].value;
            }

            if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
            {
                return key_array[state.key_count - 1].value;
            }
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            LibFloatCurveTrackKey* first = lower >= 0 ? key_array + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < key_array[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                (key < key_array[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                LibFloatCurveTrackKey* entries = key_array;
                curve_segment.set_endpoints(&first->value, &first->out_tangent, &entries[0].value, &entries[0].in_tangent, first->key, entries[upper].key);
            }
            else if (lower < upper)
            {
                LibFloatCurveTrackKey* second = key_array + upper;
                curve_segment.set_endpoints(&first->value, &first->out_tangent, &second->value, &second->in_tangent, first->key, second->key);
            }
            else
            {
                LibFloatCurveTrackKey* second = key_array + last;
                curve_segment.set_endpoints(&first->value, &first->out_tangent, &second->value, &second->in_tangent, first->key, second->key);
            }
        }

        result = curve_segment.interpolate(wrapped_key);

        if (state.cycle_count && ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0)))
        {
            float delta = key_array[state.key_count - 1].value - key_array[0].value;
            result += delta * state.cycle_count;
        }
    }
    else if (wrapped_key < key)
    {
        s32 count = state.key_count;
        LibFloatCurveTrackKey* entries = key_array;
        LibFloatCurveTrackKey* last_entry = entries + (count - 1);
        LibFloatCurveTrackKey* previous_entry = entries + (count - 2);
        float last_key = last_entry->key;
        float previous_key = previous_entry->key;
        float slope = entries[count - 1].in_tangent / (last_key - previous_key);
        result = entries[count - 1].value + slope * (key - last_key);
    }
    else
    {
        LibFloatCurveTrackKey* entries = key_array;
        float first_key = entries[0].key;
        result = entries[0].value + (entries[0].out_tangent / (entries[1].key - first_key)) * (key - first_key);
    }

    value_rate = g_inverse_frame_ticks * (result - last_value);
    last_value = result;
    return result;
}
#pragma pop

/**
 * @brief Store a single keyframe in the cached vectors.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key, stored in the value's fourth component.
 */
void LibVectorCurveTrack::set_single_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.value.w = key;
}

/**
 * @brief Insert a keyframe at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorCurveTrack::insert_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<LibVectorCurveTrackKey*>(key_array)[i] = static_cast<LibVectorCurveTrackKey*>(key_array)[i - 1];
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    state.key_count++;
    return 1;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single keyframe in the cached key and value.
 * @param value Keyframe value.
 * @param key Sort key.
 */
void LibFloatKeyTrack::on_set_single_key(const float* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.key = key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Unused; float keys have no auxiliary values.
 * @param second Unused; float keys have no auxiliary values.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibFloatKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key != 0)
    {
        *key = key_array[index].key;
    }

    if (value != 0)
    {
        *static_cast<float*>(value) = key_array[index].value;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a float entry before an existing index and shift following entries.
 * @param index Nonnegative index less than the current count.
 * @param key Key associated with the entry.
 * @param value Entry value to copy.
 * @return One if inserted, or zero if storage is absent, full, or the index is too large.
 */
s32 LibFloatKeyTrack::on_insert_key(s32 index, float key, const float* value)
{
    s32 cursor;

    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_count)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    for (cursor = state.key_count; cursor > index; cursor--)
    {
        LibFloatTrackKey* destination = &key_array[cursor];
        LibFloatTrackKey* source = &key_array[cursor - 1];
        destination->key = source->key;
        destination->value = source->value;
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace an indexed float entry and update the span when it is the last entry.
 * @param index Nonnegative entry index, checked against capacity.
 * @param key Key associated with the entry.
 * @param value Entry value to copy.
 * @return One if stored, or zero if storage is absent or the index is outside capacity.
 */
bool LibFloatKeyTrack::on_replace_key(s32 index, float key, const float* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a float entry and update the cached key span.
 * @param value Entry value to copy.
 * @param key Key associated with the entry.
 * @return One if appended, or zero if storage is absent or full.
 */
bool LibFloatKeyTrack::on_append_key(const float* value, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

/**
 * @brief Store a single keyframe in the cached key, and use it before the first key.
 * @param value Keyframe value.
 * @param key Sort key, stored in the value's w.
 */
void LibVectorKeyTrack::on_set_single_key(const FieldVec4A* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.value.w = key;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Insert a keyframe at an index, moving the later keys up.
 * @param index Keyframe index.
 * @param key Sort key, stored in the value's w.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorKeyTrack::on_insert_key(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<LibVectorTrackKey*>(key_array)[i] = static_cast<LibVectorTrackKey*>(key_array)[i - 1];
    }

    static_cast<LibVectorTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorTrackKey*>(key_array)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Store a single keyframe in the cached key and value, and use it before the first key.
 * @param value Keyframe value.
 * @param key Sort key.
 */
void LibSlerpQuaternionKeyTrack::on_set_single_key(const FieldVec4A* value, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_value = *value;
    single_key = key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Unused; this track has no auxiliary vectors.
 * @param second Unused; this track has no auxiliary vectors.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibSlerpQuaternionKeyTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = key_array[index].key;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = key_array[index].value;
    }

    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Insert a keyframe at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibSlerpQuaternionKeyTrack::on_insert_key(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        key_array[i] = key_array[i - 1];
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionKeyTrack::on_replace_key(s32 index, float key, const FieldVec4A* value)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    key_array[index].value = *value;
    key_array[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - key_array[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibSlerpQuaternionKeyTrack::on_append_key(const FieldVec4A* value, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    key_array[state.key_count].value = *value;
    key_array[state.key_count].key = key;
    state.span = key - key_array[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/** @brief Reset to a single zero keyframe at key zero, then select the cycle end mode. */
void LibFloatTrack::reset_keys()
{
    float zero = 0.0f;
    on_set_single_key(&zero, 0.0f);
    set_before_mode(LIB_TRACK_END_CYCLE);
}
#pragma pop

#pragma push
#pragma optimization_level 3
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @return Evaluated value.
 */
float LibFloatTrack::sample(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    float result;
    u8 extrapolate;

    if (!key_array || !state.key_count)
    {
        return 0.0f;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < key_array[0].key) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return key_array[0].value;
    }

    if (key < key_array[0].key && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return key_array[0].value;
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return key_array[state.key_count - 1].value;
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        LibFloatTrackKey* first = lower >= 0 ? key_array + lower : &single_key;
        sample_history.reset();
        sample_history.add_sample(first->key, first->value);
        s32 last = state.key_count - 1;
        // Keep a separate index for the upper key to preserve register allocation.
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < key_array[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < key_array[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            LibFloatTrackKey* entries = key_array;
            sample_history.add_sample(entries[upper_index].key, entries[0].value);
        }
        else if (lower < upper_index)
        {
            LibFloatTrackKey* second = key_array + upper_index;
            sample_history.add_sample(second->key, second->value);
        }
        else
        {
            sample_history.add_sample(key_array[last].key, key_array[upper_index].value);
        }
    }

    result = sample_history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
        (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        float delta = key_array[state.key_count - 1].value - key_array[0].value;
        result += delta * state.cycle_count;
    }

    value_rate = (result - last_value) / g_frame_ticks;
    last_value = result;
    return result;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/** @brief Reset to a single zero keyframe at key zero, then select the cycle end mode. */
void LibVectorTrack::reset_keys()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    on_set_single_key(&zero, 0.0f);
    set_before_mode(LIB_TRACK_END_CYCLE);
}
#pragma pop

/** Set the low packed mode at 0x42 and record whether either mode equals four. */
void func_0021A9E0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the low packed mode at 0x52 and record whether either mode equals four. */
void func_0021AA40(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.lowMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/** Set the low packed mode at 0x22 and record whether either mode equals four. */
void func_0021AAA0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldQuaternionHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param value Value to store.
 * @param key Key to store.
 */
void LibLinearFloatHistory::push_sample(const float* value, float key)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_0021AC00(void* object)
{
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_0021AC10(void* object)
{
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_0021AC20(void* object)
{
}

struct Battle21AC30ObjectBits22
{
    u8 bit0 : 4;
    u8 bit4 : 4;
};

struct Battle21AC30ObjectBits23
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21AC30Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x8];
    s32 unk10;
    u8 unk14[0x4];
    s16 unk18;
    s16 unk1a;
    s16 unk1c;
    s16 unk1e;
    s16 unk20;
    union
    {
        u8 unk22;
        Battle21AC30ObjectBits22 unk22_bits;
    };
    union
    {
        u8 unk23;
        Battle21AC30ObjectBits23 unk23_bits;
    };
};

/**
 * @brief Reset the track to no keys.
 * @param self Track.
 */
void func_0021AC30(Battle21AC30Object* self)
{
    self->unk04 = 0;
    self->unk22_bits.bit0 = 1;
    self->unk22_bits.bit4 = 1;
    self->unk1a = 0;
    self->unk18 = 0;
    self->unk1c = -1;
    self->unk10 = 0;
    self->unk1e = -1;
    self->unk20 = -1;
    self->unk23_bits.bit0 = 0;
    self->unk23_bits.bit1 = 0;
}

struct Battle21ACC0ObjectBits23
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21ACC0Object
{
    u8 unk00[0x4];
    s32 unk04;
    u8 unk08[0x12];
    s16 unk1a;
    u8 unk1c[0x7];
    union
    {
        u8 unk23;
        Battle21ACC0ObjectBits23 unk23_bits;
    };
};

/**
 * @brief Replace the keys with a new array of 8-byte keys.
 * @param self Track.
 * @param value Number of keys.
 */
void func_0021ACC0(Battle21ACC0Object* self, s32 value)
{
    self->unk23_bits.bit1 = 0;
    s32 value4 = self->unk04;

    if (value4 != 0)
    {
        operator delete[]((void*)(value4 - 0x10));
    }

    self->unk04 = func_00142F10((s32)operator new[](value * 8 + 0x10, 0), 0, 0, 8, value);
    self->unk1a = value;

    if (self->unk04 == 0)
    {
        self->unk1a = 0;
    }
}

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibQuaternionTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = (float)last->key - (float)key_array[0].key;
}

/** Set the high packed mode at 0x22 and record whether either mode equals four. */
void func_0021ADC0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.highMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/** Return the word at receiver offset 0x10. */
u32 func_0021AE20(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk10;
}

/** Return the signed halfword at receiver offset 0x18. */
s16 func_0021AE30(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk18;
}

/** Return the signed halfword at receiver offset 0x1A. */
s16 func_0021AE40(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk1a;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_0021AE50(void* object)
{
    return 0;
}

/** Partial callback interface with methods at offsets 0x64 through 0x70. */
class FieldCallbackDispatch70
{
public:
    virtual void slot8();

    virtual void slotc();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void slot64();

    virtual void slot68();

    virtual void slot6c();

    virtual void slot70();

    virtual void slot74();

    virtual void slot78();

    virtual float slot7c();
};

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021AE60(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_0021AE90(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021AEA0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_0021AED0(void* object)
{
    return 0;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Insert a keyframe through on_insert_key.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent First auxiliary value.
 * @param out_tangent Second auxiliary value.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibQuaternionTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_0021AF10(void* object)
{
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Store a single keyframe through on_set_single_key.
 * @param value Keyframe rotation.
 * @param in_tangent Unused.
 * @param out_tangent Unused.
 * @param key Sort key.
 */
void LibQuaternionTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), key);
}
#pragma pop

/**
 * @brief Test whether the track has a keyframe at a key.
 * @param key Key to find.
 * @return One when a keyframe sits at the key, otherwise zero.
 */
s32 LibQuaternionTrackBase::has_key(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_array[index].key)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Clear the four words.
 * @param object Object.
 */
void func_0021AFB0(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the span between the first and last keys.
 * @return Key span, or zero when fewer than two keys are stored.
 */
float LibQuaternionTrackBase::get_key_span() const
{
    s32 last_index;
    LibQuaternionTrackKey* last;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last = key_array + last_index;
    return (float)last->key - (float)key_array[0].key;
}

/**
 * @brief Read the result pointer back after the copy.
 * @param out Result pointer.
 */
static inline void reread_result(FieldVec4A*& out)
{
    // TODO: The game reads the result pointer back through its address after the copy and never uses it. Every
    // non-volatile form I tried gets optimised away, so I'm not sure yet what the original wrote here.
    FieldVec4A* volatile* slot = &out;
    (void)*slot;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief LibQuaternionTrackBase's find_key_value (slot 0x7C): find the keyframe with a key and decode its rotation.
 * @param out Receives the rotation, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
void quaternion_track_find_key_value(FieldVec4A* out, LibQuaternionTrackBase* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        LibQuaternionTrackKey* entry = track->key_array + index;

        if (key == entry->key)
        {
            FieldVec4A value;
            vu0_decode_short_quaternion(entry);
            vu0_store_decoded_quaternion(&value);
            *out = value;
            reread_result(out);
            return;
        }
    }

    FieldVec4A* result = out;
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    result->w = 0.0f;
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the rotation.
 */
void LibQuaternionTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionTrackKey* entries = key_array;
    LibQuaternionTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/** Return the word at receiver offset 0x4. */
u32 func_0021B210(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

/**
 * @brief Reset 48-byte record storage, counts, packed controls, and cached indices.
 */
void LibVectorCurveTrackBase::reset_state()
{
    static_cast<LibVectorCurveTrackKey*>(key_array) = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldQuaternionCurveTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    keys = new (0) FieldQuaternionCurveKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibQuaternionCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}

/** Set the high packed mode at 0x52 and record whether either mode equals four. */
void func_0021B3B0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.highMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/** Return the word at receiver offset 0x40. */
u32 func_0021B410(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk40;
}

/** Return the signed halfword at receiver offset 0x48. */
s16 func_0021B420(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk48;
}

/** Return the signed halfword at receiver offset 0x4A. */
s16 func_0021B430(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk4a;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_0021B440(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021B450(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_0021B480(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021B490(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_0021B4C0(void* object)
{
    return 0;
}

class Battle21B4D0Object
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

};

void func_0021B4D0(Battle21B4D0Object* self)
{
    self->func_slot70();
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_0021B500(void* object)
{
}

class Battle21B510Object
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

};

void func_0021B510(Battle21B510Object* self)
{
    self->func_slot74();
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_0021B540(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_30* receiver = static_cast<FloatKeyScanOwner_text_0020D730_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Clear the four words.
 * @param object Object.
 */
void func_0021B590(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Return the last-to-first key difference, or zero below two records.
 * @return Difference between the last and first scalar keys, or zero.
 */
float LibQuaternionCurveTrackBase::get_key_span() const
{
    s32 last_index;
    LibQuaternionCurveTrackKey* last_entry;

    if (state.key_count < 2)
    {
        return 0.0f;
    }

    last_index = state.key_count - 1;
    last_entry = key_array + last_index;
    return last_entry->key - key_array[0].key;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibQuaternionCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibQuaternionCurveTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated value.
 */
void LibQuaternionCurveTrackBase::evaluate(float key, void* output)
{
    *static_cast<FieldVec4B*>(output) = sample(key);
}
#pragma pop

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibQuaternionCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionCurveTrackKey* entries = key_array;
    LibQuaternionCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

/** Return the word at receiver offset 0x4. */
u32 func_0021B760(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

/**
 * @brief Wrap a key across the span and store its signed cycle count.
 * @param key Key position.
 * @return Wrapped key, reflected on odd ping-pong cycles.
 */
float LibFloatTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibFloatTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a position, starting from the cached search index.
 * @param key Key position.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibFloatTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
void FieldFloatQuaternionTrackBase::reset()
{
    keys = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldFloatQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    keys = new (0) FieldFloatQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
    }
}

/** Set the high packed mode at 0x42 and record whether either mode equals four. */
void func_0021BAF0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Return the word at receiver offset 0x30. */
u32 func_0021BB50(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk30;
}

/** Return the signed halfword at receiver offset 0x38. */
s16 func_0021BB60(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk38;
}

/** Return the signed halfword at receiver offset 0x3A. */
s16 func_0021BB70(const void* object)
{
    const HalfwordGetterOwnertext_0020D730* receiver = (const HalfwordGetterOwnertext_0020D730*)object;
    return receiver->unk3a;
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_0021BB80(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021BB90(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_0021BBC0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021BBD0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

/**
 * @brief Get zero.
 * @param object Unused.
 * @return Always zero.
 */
s32 func_0021BC00(void* object)
{
    return 0;
}

class Battle21BC10Object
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

};

void func_0021BC10(Battle21BC10Object* self)
{
    self->func_slot70();
}

/**
 * @brief Do nothing.
 * @param object Unused.
 */
void func_0021BC40(void* object)
{
}

class Battle21BC50Object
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

};

void func_0021BC50(Battle21BC50Object* self)
{
    self->func_slot74();
}

/**
 * @brief Clear the four words.
 * @param object Object.
 */
void func_0021BC80(void* object)
{
    FourWordClearOwnertext_0020D730* receiver = (FourWordClearOwnertext_0020D730*)object;
    receiver->words[0] = 0;
    receiver->words[1] = 0;
    receiver->words[2] = 0;
    receiver->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldFloatQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/** Return the word at receiver offset 0x4. */
u32 func_0021BCF0(const void* object)
{
    const WordGetterOwnertext_0020D730* receiver = (const WordGetterOwnertext_0020D730*)object;
    return receiver->unk04;
}

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x68.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @param key Key the keyframe sits at.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionCurveTrackBase::append_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    return on_append_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x6C.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @return Nonzero when the keyframe was stored.
 */
bool LibQuaternionCurveTrackBase::replace_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_replace_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x70.
 * @param index Key index.
 * @param key Key the keyframe sits at.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibQuaternionCurveTrackBase::insert_key(s32 index, float key, const void* value, const void* in_tangent, const void* out_tangent)
{
    return on_insert_key(index, key, static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent));
}
#pragma pop

#pragma push
#pragma optimization_level 4
#pragma inline_depth(7)
/**
 * @brief Forward to slot 0x74.
 * @param value Key value.
 * @param in_tangent First auxiliary vector.
 * @param out_tangent Second auxiliary vector.
 * @param key Key the keyframe sits at.
 */
void LibQuaternionCurveTrackBase::set_single_key(const void* value, const void* in_tangent, const void* out_tangent, float key)
{
    on_set_single_key(static_cast<const FieldVec4A*>(value), static_cast<const FieldVec4A*>(in_tangent), static_cast<const FieldVec4A*>(out_tangent), key);
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibFloatCurveTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibFloatCurveTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}
#pragma pop

#pragma push
#pragma optimization_level 4
/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibFloatCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}
#pragma pop

class Battle21C000Object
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

};

void func_0021C000(Battle21C000Object* self)
{
    self->func_slot68();
}

class Battle21C030Object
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

};

void func_0021C030(Battle21C030Object* self)
{
    self->func_slot6C();
}

class Battle21C060Object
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

};

void func_0021C060(Battle21C060Object* self)
{
    self->func_slot70();
}

class Battle21C090Object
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

};

void func_0021C090(Battle21C090Object* self)
{
    self->func_slot74();
}

struct Battle21C0C0Object;

struct Battle21C0C0Object2
{
    u8 unk00[0x4];
    Battle21C0C0Object* unk04;
    u8 unk08[0x30];
    s16 unk38;
};

struct Battle21C0C0Object3
{
    float unk00;
    u8 unk04[0x1C];
};

struct Battle21C0C0Object
{
    Battle21C0C0Object3 unk00[1];
};

/**
 * @brief Wrap a position into the span of the keys.
 * @param self Track.
 * @param amount Position.
 * @return The position within the span.
 */
float func_0021C0C0(Battle21C0C0Object2* self, float amount)
{
    Battle21C0C0Object* target = self->unk04;
    float scale2 = *(float*)((u8*)target);
    float scale = *(float*)((u8*)target + (self->unk38 - 1) * 32) - scale2;
    float scale3 = (amount - scale2) / scale;

    if (scale3 < 0.0f)
    {
        scale3 -= 1.0f;
    }

    s32 state = scale3;

    if (state != 0)
    {
        return amount - state * scale;
    }

    return amount;
}

struct Battle21C150Object3;

struct Battle21C150Object2
{
    u8 unk00[0x4];
    Battle21C150Object3* unk04;
    u8 unk08[0x30];
    s16 unk38;
};

struct Battle21C150Object4
{
    float unk00;
    u8 unk04[0xC];
    FieldVec4A unk10;
};

struct Battle21C150Object3
{
    Battle21C150Object4 unk00[1];
};

struct Battle21C150Object
{
    FieldVec4A unk00;
};

/**
 * @brief Get the vector of the key at exactly this position, or a zero vector when there's none.
 * @param self Receives the vector.
 * @param object Track.
 * @param amount Position.
 */
void func_0021C150(Battle21C150Object* self, Battle21C150Object2* object, float amount)
{
    s16 value38 = object->unk38;

    for (s32 i = 0; i < value38; i++)
    {
        if (amount == object->unk04->unk00[i].unk00)
        {
            self->unk00 = object->unk04->unk00[i].unk10;
            return;
        }
    }

    self->unk00.x = 0.0f;
    self->unk00.y = 0.0f;
    self->unk00.z = 0.0f;
    self->unk00.w = 0.0f;
}

/** Return the key span between the first and last entries. */
float func_0021C1B0(void* object)
{
    const FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<const FloatKeyScanOwner_text_0020D730_20*>(object);
    s32 count = receiver->count38;

    if (count < 2)
    {
        return 0.0f;
    }

    const FloatKeyScanEntry_text_0020D730_20* entries = receiver->entries;
    const FloatKeyScanEntry_text_0020D730_20* lastEntry = entries + --count;
    float first = entries[0].key00;
    float last = lastEntry->key00;
    return last - first;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_0021C200(void* object, float key)
{
    FloatKeyScanOwner_text_0020D730_20* receiver = static_cast<FloatKeyScanOwner_text_0020D730_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

struct Battle21C250Object;

struct Battle21C250Object2Bits43
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle21C250Object2
{
    u8 unk00[0x4];
    Battle21C250Object* unk04;
    u8 unk08[0x2C];
    float unk34;
    s16 unk38;
    s16 unk3a;
    u8 unk3c[0x7];
    union
    {
        u8 unk43;
        Battle21C250Object2Bits43 unk43_bits;
    };
};

struct Battle21C250Object3
{
    float unk00;
    u8 unk04[0x1C];
};

struct Battle21C250Object
{
    Battle21C250Object3 unk00[1];
};

/**
 * @brief Use an external array of keys and set the span from its first and last key.
 * @param self Track.
 * @param value Number of keys.
 * @param object Keys.
 */
void func_0021C250(Battle21C250Object2* self, u32 value, Battle21C250Object* object)
{
    self->unk43_bits.bit1 = 1;
    self->unk04 = object;
    self->unk3a = value;
    self->unk38 = value;
    Battle21C250Object* target = self->unk04;
    self->unk34 = *(float*)((u8*)target + (value - 1) * 32) - *(float*)((u8*)target);
}

/**
 * @brief Construct a key; there's nothing to set.
 * @param value Key.
 * @return The key.
 */
void* func_0021C2A0(void* value)
{
    return value;
}

/**
 * @brief Construct a key; there's nothing to set.
 * @param value Key.
 * @return The key.
 */
void* func_0021C2B0(void* value)
{
    return value;
}
