#include "overlays/3454-00/magic/magic_kernel.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/magic/thunder_flare_object.h"
#include "overlays/3454-00/system/battle_app.h"
#include "overlays/3454-00/system/battle_setup.h"

class BattleActor;
class BattleGeneralAttack;
struct BattleIndexedData;

struct BattleIndexedDataBlock;

struct Battle1DF530Object;
struct Battle380530Object4;
class Battle380BC0Object3;
struct Battle381180Object;
struct Battle3B24E0Object6;
struct Battle3B5CC0Object7;

extern u8 D_16BFF0[];

s32 func_0010CAA0(s32 value0);

s32 func_0010CF80();

struct Battle380250Object4Bitsd6
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

struct Battle380250Object4
{
    u8 unk00[0x28];
    float unk28[11];
    BattleActor* unk54;
    s32 unk58;
    u8 unk5c[0x28];
    s32 unk84[8];
    s32 unka4[8];
    s32 unkc4;
    s32 unkc8;
    u8 unkcc[0x4];
    s32 unkd0;
    u8 unkd4;
    u8 unkd5;
    union
    {
    u8 unkd6;
    Battle380250Object4Bitsd6 unkd6_bits;
    };
};

/**
 * @brief Play the voice of the caster during a spell: choose one of the clips in the file, wait for its time, play it and wait for its end.
 * @param self Spell script.
 */
void update_magic_voice(Battle380250Object4* self)
{
    switch (self->unkd4)
    {
    case 0:
        if (self->unkd6_bits.bit5 != 0)
        {
            self->unkd4++;
        }

        break;
    case 1:
        if (self->unkd6_bits.bit4 != 0)
        {
            self->unkd4 = 4;
            break;
        }

        if (self->unkc4 > 0)
        {
            if (self->unkc4 >= 2 && (u16)func_0010CF80() <= 0x2AF8)
            {
                self->unkc8 = func_0010CAA0(self->unkc4 - 1) + 1;
            }
            else
            {
                self->unkc8 = 0;
            }

            s32 spell = self->unkd5;

            if ((u32)(spell - 0x12) <= 4 || spell == 0x1A)
            {
                if ((s32)self->unk54 == self->unk58)
                {
                    self->unkc8 = 0;
                }
            }

            if (self->unkd6_bits.bit6 != 0)
            {
                self->unk28[self->unkc8] = 0.0f;
            }

            self->unkd4++;
        }
        else
        {
            self->unkd4 = 4;
            break;
        }

    case 2:
        if (self->unkd6_bits.bit4 != 0)
        {
            self->unkd4 = 4;
            break;
        }

        if (!(g_battle->status->pause_flags & 0x2B))
        {
            self->unk28[self->unkc8] -= g_battle->frame_ticks;

            if (self->unk28[self->unkc8] <= 0.0f)
            {
                if (g_battle->status->phase == 4)
                {
                    s32 clip_size = self->unk84[self->unkc8];
                    s32 buffer = allocate_low_block((Battle1DF530Object*)(g_battle->app), clip_size, 0x80);

                    if (buffer != 0)
                    {
                        func_00121FE0(0);
                        memcpy((void*)buffer, (void*)self->unka4[self->unkc8], clip_size);
                        self->unkd0 = play_cast_voice(self->unk54, buffer);

                        if (self->unkd0 == -1)
                        {
                            func_00139928(buffer);
                        }
                    }
                    else
                    {
                        self->unkd0 = -1;
                    }
                }
                else
                {
                    self->unkd0 = -1;
                }

                if (self->unkd0 == -1)
                {
                    self->unkd4 = 4;
                    break;
                }

                self->unkd4++;
            }
        }

        break;
    case 3:
        if (func_00110C10(D_1B65F8, self->unkd0) == 0)
        {
            self->unkd4++;
        }

        break;
    }
}

typedef void (Battle380530Object4::*Battle380530Handler)();

extern Battle380530Handler D_3E6720[];

struct Battle380530Object4Bitsd6
{
    u8 bit0 : 2;
    u8 bit2 : 1;
    u8 bit3 : 1;
    u8 bit4 : 1;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle380530Object4
{
    u8 unk00[0x48];
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    u8 unk54[0x80];
    u8 unkd4;
    u8 unkd5;
    union
    {
    u8 unkd6;
    Battle380530Object4Bitsd6 unkd6_bits;
    };
};

/**
 * @brief Update a spell: play the voice, run the handler of the spell and release the file and the sequence once it has ended.
 * @param self Spell script.
 */
void update_magic_script(Battle380530Object4* self)
{
    if (g_battle->status->phase >= 5)
    {
        void* sequencer = (void*)self->unk48;

        if (sequencer != 0)
        {
            schedule_sequencer_release(g_battle->app->sequencers, sequencer, 20);
            self->unk48 = 0;
        }
    }

    update_magic_voice((Battle380250Object4*)self);
    s32 flags = self->unkd6;

    if (self->unkd6_bits.bit4 != 0 && !(flags & 1))
    {
        if (self->unkd6_bits.bit5 == 0 || self->unkd4 >= 4)
        {
            if (self->unkd6_bits.bit3 == 0)
            {
                s32 script_file = self->unk4c;

                if (script_file != 0)
                {
                    func_00139928(script_file);
                    self->unk4c = 0;
                }
            }
            else
            {
                self->unk4c = 0;
                self->unkd6_bits.bit2 = 0;
            }

            self->unk50 = 0;
            void* old_sequencer = (void*)self->unk48;

            if (old_sequencer != 0)
            {
                schedule_sequencer_release(g_battle->app->sequencers, old_sequencer, 3);
                self->unk48 = 0;
            }

            self->unkd6_bits.bit4 = 0;
            self->unkd6_bits.bit5 = 0;
            self->unkd4 = 0;
        }
    }

    if (self->unkd6 & 1)
    {
        s32 index = self->unkd5 - 1;

        if (index >= 0 && (u32)index < 29)
        {
            Battle380530Handler* handler = &D_3E6720[index];

            if (*handler != 0)
            {
                (self->**handler)();
            }
        }
    }
}

// TODO: the listed objects made in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

struct Battle3B24E0Object6;

struct ConstantByteSetterOwnertext_003806E0
{
    u8 unk00[0x1AC];
    u8 unk1ac;
};

struct NestedWordResultOwnertext_003806E0
{
    u8 unk00[0x50];
    u32 unk50;
    u8 unk54[0x40C];
    u32 unk460;
    u32 unk464;
    u8 unk468[0x2C];
    u32 unk494;
};

struct Battle3806E0ObjectBitsd6
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle3806E0Object
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x82];
    union
    {
    u8 unkd6;
    Battle3806E0ObjectBitsd6 unkd6_bits;
    };
};

/**
 * @brief Mark the spell as ended and forget its file index.
 * @param self Spell script.
 */
void end_magic_script(Battle3806E0Object* self)
{
    self->unkd6_bits.bit4 = 1;
    self->unk50 = 0;
}

struct Battle380700ObjectBitsd6
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle380700Object
{
    u8 unk00[0x28];
    float unk28[9];
    s32 unk4c;
    BattleIndexedDataBlock* unk50;
    u8 unk54[0x30];
    s32 unk84[8];
    s32 unka4[8];
    s32 unkc4;
    u8 unkc8[0xE];
    union
    {
    u8 unkd6;
    Battle380700ObjectBitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    u8 unkd8[1];
};

/**
 * @brief Give the script the file of its spell and list the voice clips in it with their delays.
 * @param self Spell script.
 * @param file File of the spell.
 * @param is_borrowed Nonzero if somebody else frees the file.
 * @return One if the file could be used, zero otherwise.
 */
s32 set_magic_script_file(Battle380700Object* self, void* file, s32 is_borrowed)
{
    BattleIndexedData index;

    if (file == 0)
    {
        return 0;
    }

    if (self->unk4c != 0)
    {
        return 0;
    }

    self->unk4c = (s32)file;
    set_indexed_data((CachedDescriptorF2520*)&index, (BattleIndexedDataBlock*)file);

    if (battle_get_indexed_entry(&index, 0) == 0)
    {
        return 0;
    }

    self->unk50 = (BattleIndexedDataBlock*)battle_get_indexed_entry(&index, 0);
    set_indexed_data((CachedDescriptorF2520*)self->unkd8, self->unk50);
    s32 count;
    s32 clip_count = 0;
    self->unkd6_bits.bit3 = is_borrowed;

    count = index.count;

    for (s32 i = 0; i < count; i++)
    {
        s32 key = get_indexed_entry_header(&index, i);

        if ((key & 0xFF00) == 0x7200)
        {
            self->unk28[clip_count] = (float)(u32)(key & 0xFF);
            self->unka4[clip_count] = battle_get_indexed_entry(&index, i);
            s32 clip_end = battle_get_indexed_entry(&index, i + 1);
            self->unk84[clip_count] = clip_end - battle_get_indexed_entry(&index, i);
            clip_count++;
        }
    }

    self->unkc4 = clip_count;
    return 1;
}

struct Battle3808A0Object
{
    s32 unk00;
};

struct Battle3808A0Object3
{
    u8 unk00[0x58];
    u8 unk58[116];
    s32 unkcc;
};

struct Battle3808A0Object2
{
    s32 unk00;
};

/**
 * @brief Set the targets of a spell.
 * @param self Script of the spell.
 * @param count Number of targets. Only the first eleven are used.
 * @param targets Actors to aim at.
 */
void set_script_targets(Battle3808A0Object3* self, s32 count, Battle3808A0Object* targets)
{
    s32 target_count = count;
    Battle3808A0Object* source = targets;

    if (target_count > 0xB)
    {
        target_count = 0xB;
    }

    Battle3808A0Object2* destination = (Battle3808A0Object2*)self->unk58;
    s32 index = 0;

    while (index < target_count)
    {
        destination->unk00 = source->unk00;
        source++;
        destination++;
        index++;
    }

    self->unkcc = target_count;
}

struct Battle380960ObjectBitsd6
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

struct Battle380960Object
{
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkc[0x2];
    s8 unke;
    s8 unkf;
    s32 unk10;
    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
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
    s32 unk44;
    s32 unk48;
    s32 unk4c;
    s32 unk50;
    s32 unk54;
    s32 unk58[11];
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
    s32 unkb4;
    s32 unkb8;
    s32 unkbc;
    s32 unkc0;
    s32 unkc4;
    s32 unkc8;
    s32 unkcc;
    s32 unkd0;
    s8 unkd4;
    s8 unkd5;
    union
    {
    u8 unkd6;
    Battle380960ObjectBitsd6 unkd6_bits;
    };
    u8 unkd7[0x1];
    s32 unkd8;
    s32 unkdc;
    u8 unke0[0x100];
    FieldVec4A unk1e0;
    FieldVec4A unk1f0;
    FieldVec4A unk200;
    FieldVec4A unk210;
    FieldVec4A unk220;
    FieldVec4A unk230;
    FieldVec4A unk240;
    FieldVec4A unk250;
    FieldVec4A unk260;
    FieldVec4A unk270;
    FieldVec4A unk280;
    FieldVec4A unk290;
    FieldVec4A unk2a0;
    FieldVec4A unk2b0;
    FieldVec4A unk2c0;
    FieldVec4A unk2d0;
};

/**
 * @brief Release the effects of the script and set every value back for the next spell.
 * @param self Spell script.
 */
void reset_magic_script(Battle380960Object* self)
{
    self->unk14 = 0;
    self->unk18 = 0;
    self->unk15 = 0;
    self->unk1c = 0;
    self->unk16 = 0;
    self->unk20 = 0;
    self->unk17 = 0;
    self->unk24 = 0;
    FieldVec4A end;
    FieldVec4A start;
    clear_vector((LibVector4*)&end);
    end.w = 1.0f;
    clear_vector((LibVector4*)&start);
    self->unk1e0 = start;
    self->unk260 = end;
    self->unk1f0 = start;
    self->unk270 = end;
    self->unk200 = start;
    self->unk280 = end;
    self->unk210 = start;
    self->unk290 = end;
    self->unk220 = start;
    self->unk2a0 = end;
    self->unk230 = start;
    self->unk2b0 = end;
    self->unk240 = start;
    self->unk2c0 = end;
    self->unk250 = start;
    self->unk2d0 = end;
    release_script_effects((BattleThunderFlareEffect*)self, 1);
    self->unk50 = 0;
    self->unk4c = 0;
    self->unk48 = 0;
    self->unk28 = 0;
    self->unka4 = 0;
    self->unk84 = 0;
    self->unk2c = 0;
    self->unka8 = 0;
    self->unk88 = 0;
    self->unk30 = 0;
    self->unkac = 0;
    self->unk8c = 0;
    self->unk34 = 0;
    self->unkb0 = 0;
    self->unk90 = 0;
    self->unk38 = 0;
    self->unkb4 = 0;
    self->unk94 = 0;
    self->unk3c = 0;
    self->unkb8 = 0;
    self->unk98 = 0;
    self->unk40 = 0;
    self->unkbc = 0;
    self->unk9c = 0;
    self->unk44 = 0;
    self->unkc0 = 0;
    self->unka0 = 0;
    self->unkc4 = 0;
    self->unkc8 = 0;
    self->unk54 = 0;
    self->unkcc = 0;
    self->unkd0 = -1;

    s32* slot = self->unk58;

    for (s32 i = 0; i < 0xB; i++)
    {
        *slot++ = 0;
    }

    self->unkd5 = 0;
    self->unkd4 = 0;
    self->unkd6_bits.bit0 = 0;
    self->unkd6_bits.bit1 = 0;
    self->unkd6_bits.bit2 = 0;
    self->unkd6_bits.bit3 = 0;
    self->unkd6_bits.bit4 = 0;
    self->unkd6_bits.bit5 = 0;
    self->unkd6_bits.bit6 = 0;
    self->unkd6_bits.bit7 = 0;
}

struct Battle380BC0Object2
{
    Battle380BC0Object3* unk00;
    s16 unk04;
    s16 unk06;
};

class Battle380BC0Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();
};

/**
 * @brief Empty the effect list of the script.
 * @param self Spell script.
 * @param releases_effects Nonzero to release the effects first, zero to only clear the list.
 */
void release_script_effects(BattleThunderFlareEffect* self, s32 releases_effects)
{
    Battle380BC0Object2* entry = (Battle380BC0Object2*)&self->section_start;
    void* effect_manager = g_battle->app->effects;

    if (releases_effects != 0)
    {
        s32 index = 0;

        do
        {
            Battle380BC0Object3* effect = entry->unk00;

            if (effect != 0)
            {
                s32 slot = entry->unk04;

                if (slot == -2)
                {
                    if (effect != 0)
                    {
                        lib_object_detach_owner(effect);
                        effect->func_slot10();
                    }
                }
                else if (slot == -3)
                {
                    if (effect != 0)
                    {
                        lib_object_detach_owner(effect);
                        effect->func_slot10();
                    }
                }
                else if (slot != -1)
                {
                    battle_remove_effect((Battle2440D0Object3*)effect_manager, entry->unk06, slot);
                }
                else
                {
                    operator delete(effect);
                    entry->unk00 = 0;
                }

                entry->unk00 = 0;
            }

            entry->unk04 = -1;
            index++;
            entry->unk06 = 0;
            entry++;
        } while (index < 0x20);

        return;
    }

    for (s32 i = 0; i < 0x20; i++)
    {
        entry->unk00 = 0;
        entry->unk04 = -1;
        entry->unk06 = 0;
        entry++;
    }
}

struct Battle380D70ObjectBitsd6
{
    u8 bit0 : 3;
    u8 bit3 : 1;
    u8 bit4 : 4;
};

struct Battle380D70Object
{
    s32 unk00;
    u8 unk04[0x48];
    s32 unk4c;
    u8 unk50[0x86];
    union
    {
    u8 unkd6;
    Battle380D70ObjectBitsd6 unkd6_bits;
    };
};

/**
 * @brief Destroy the script with its effects, and its file unless it is borrowed.
 * @param self Spell script to destroy.
 * @param flags Above zero to free the memory too.
 * @return The script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00380D70(Battle380D70Object* self, s16 flags)
{
    if (self != 0)
    {
        self->unk00 = (s32)D_16BFF0;
        release_script_effects((BattleThunderFlareEffect*)self, 1);

        if (self->unkd6_bits.bit3 == 0)
        {
            s32 script_file = self->unk4c;

            if (script_file != 0)
            {
                free((void*)script_file);
                self->unk4c = 0;
            }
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

        if (flags > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

/**
 * @brief Construct an empty spell script.
 * @param self Spell script to construct.
 * @return The script.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* func_00380E40(Battle380960Object* self)
{
    self->unk0 = (s32)D_15BE40;
    self->unk0 = (s32)D_15BE50;
    self->unk4 = 0;
    self->unk8 = 0;
    self->unk0 = (s32)D_15BE60;
    self->unke = 0;
    self->unkf = 0;
    self->unk10 = 0;
    self->unk0 = (s32)D_16BFF0;
    self->unkd8 = 0;
    self->unkdc = 0;
    release_script_effects((BattleThunderFlareEffect*)self, 0);
    reset_magic_script(self);
    return self;
}
