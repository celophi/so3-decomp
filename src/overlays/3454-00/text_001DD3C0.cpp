#include "include_asm.h"
#include "overlays/3454-00/text_001DD3C0.h"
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DD3C0);

s32 func_001DD400(void* object)
{
    return 0;
}

class Battle1DD410Object
{
public:
    virtual void func_slot08(s32 value0);
};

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

void func_001DD4C0(void* object)
{
}

void func_001DD4D0(s32 value, s32 value2, s32 value3)
{
    resident_pad_set_vibration_enabled((struct ResidentInputSystem*)g_input_system, value2, value3);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DD4F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DD590);

struct Battle1DD800Object
{
    s32 unk00;
};

extern u8 D_15BC50[];
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];

void operator delete(void* object);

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

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15BC50[];

s32 memset_guess(s32 value0, s32 value1, s32 value2);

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
    memset_guess((s32)self->unk14, 0, 0x88);
    self->unk24 = -1;
    self->unk68 = -1;
    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DDA10);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DDB40);

struct Battle1DE5F0Object
{
    u8 unk00[0x10];
    s32 unk10;
};

extern u8 D_15BE00[];
void func_004D7590(void* object0, s16 value1);
void operator delete(void* object);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DE6C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DEA00);

void func_001DEA00(void* object0);
void func_001DE6C0(void* object0);

void func_001DDB40(void* object0);

void func_001DF060(void* self)
{
    func_001DEA00(self);
    func_001DE6C0(self);
    func_001DDB40(self);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DF0A0);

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

s32 func_001DF0A0(void* object0, s32 value1, s32 value2, void* object3);

s32 func_001DF2F0(Battle1DF2F0Object* self, u32 value, s32 value2)
{
    Battle1DF2F0Object2 data;

    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < value)
    {
        return func_001DF0A0(self, value, value2, &data);
    }

    return func_001DF0A0(self, value, value2, self->unkdc);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DF340);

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

s32 func_001DF340(void* object0, s32 value1, s32 value2, void* object3);

s32 func_001DF530(Battle1DF530Object* self, u32 value, s32 value2)
{
    Battle1DF530Object2 data;

    if (((self->unk08 >> 9) + 0x7F & ~0x7F) < value)
    {
        return func_001DF340(self, value, value2, &data);
    }

    return func_001DF340(self, value, value2, self->unkdc);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DF580);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DF7C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DF930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001DFDF0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E0050);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E0520);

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
extern u8 D_15BE60[];
extern u8 D_15BE50[];
extern u8 D_15BE40[];
void operator delete(void* object);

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

void func_001E0CB0(void* object, const unsigned __int128* value)
{
    QuadwordSetterOwnertext_001DD3C0* receiver = (QuadwordSetterOwnertext_001DD3C0*)object;
    receiver->ready = 1;
    receiver->slots[0] = *value;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E0CD0);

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

extern u8 D_15BE40[];
extern u8 D_15BE50[];
extern u8 D_15BE60[];
extern u8 D_15BE90[];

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

s32 func_00258B00(void* object0, s32 value1);
s32 func_00258A30(void* object0, s32 value1);
void operator delete(void* object);

void func_001E0EF0(Battle1E0EF0Object2* self)
{
    switch (self->unk4dc)
    {
        case 0:
            if (func_00258B00(self->unkd0->unk64, self->unk4d8) != 0)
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E1020);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E1180);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E1320);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E1450);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E1630);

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

void func_001E17F0(s32 value, Battle1E17F0Object2* object, Battle1E17F0Object3* object2)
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E1870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E2240);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E2330);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", lib_character_set_effective_knockback_resistance);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", lib_character_set_effective_knockback_power);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E3020);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E4850);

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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E4FF0);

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

s16 func_001E5900(void* object, s16 value)
{
    s16* fields = (s16*)object;
    fields[1] = value;
    return fields[1];
}

s16 func_001E5910(void* object, s16 value)
{
    s16* fields = (s16*)object;
    fields[0] = value;
    return fields[0];
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E5920);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E5B90);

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
 * @brief Limit luck to zero through 255.
 * @param luck Luck to limit.
 * @return Limited luck.
 */
s32 LibCharacterEquipment::lib_equipment_limit_luck(s32 luck) const
{
    return limit_value(luck, 0, 255);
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

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E7F00);

/** Return the word at receiver offset 0xD58. */
u32 func_001E8DD0(const void* object)
{
    const WordGetterOwnertext_001DD3C0* receiver = (const WordGetterOwnertext_001DD3C0*)object;
    return receiver->unkd58;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E8DE0);

s32 func_001E9500(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E9510);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E96B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001E9F30);

void func_001EA190(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001EA1A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001EAFE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001EB870);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001EBBB0);

void func_001EC6F0(void* object)
{
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001EC700);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001ECB40);

struct Battle1ED070Object
{
    s32 unk00;
    u8 unk04[0xCC];
    s32 unkd0;
};

extern u8 D_15C470[];
extern u8 D_15C4EC[];

void func_001FEE00(void* object0, s32 value1);
void operator delete(void* object);

// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_001ED070(Battle1ED070Object* self, s16 value)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_15C470;
        self->unkd0 = (s32)D_15C4EC;
        func_001FEE00(self, 0);

        if (value > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001ED0E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_001DD3C0", func_001ED230);
