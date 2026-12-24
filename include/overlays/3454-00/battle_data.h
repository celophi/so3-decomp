#ifndef SO3_OVERLAYS_3454_00_BATTLE_DATA_H
#define SO3_OVERLAYS_3454_00_BATTLE_DATA_H

#include "types.h"
#include "overlays/lib/vector.h"

/** Object at 0x18, then 0x114, then 0x4 of the shared battle state. */
struct BattleData_18_114_4
{
    u8 unk00[0x543];
    union
    {
        u8 unk543;
        struct
        {
            u8 bit0 : 5;
            u8 bit5 : 1;
            u8 bit6 : 2;
        } unk543_bits;
    };
};

/** Object at 0x18, then 0x18, then 0x74 of the shared battle state. */
struct BattleData_18_18_74
{
    u8 unk00[0x10];
    void* unk10;
    u8 unk14[0x4C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x3A];
    u8 unk55e;
    u8 unk55f[0x139];
    float unk698;
    u8 unk69c[0x4EC];
    void* unkb88;
};

/** Object at 0x18, then 0x6C, then 0x78 of the shared battle state. */
struct BattleData_18_6c_78
{
    u8 unk00[0x50];
    s32 unk50;
    u8 unk54[0x124];
    s32 unk178;
    u8 unk17c[0xC];
    void* unk188;
    u8 unk18c[0x8];
    void* unk194;
    u8 unk198[0xC];
    s32 unk1a4;
    s32 unk1a8;
    u8 unk1ac[0x8];
    float unk1b4;
    float unk1b8;
    float unk1bc;
    float unk1c0;
};

/** Object at 0x18, then 0x70, then 0x78 of the shared battle state. */
struct BattleData_18_70_78
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0x10];
    FieldVec4A unk20;
    u8 unk30[0x30];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x4D6];
    union
    {
        u8 unk542;
        struct
        {
            u8 bit0 : 5;
            u8 bit5 : 1;
            u8 bit6 : 2;
        } unk542_bits;
    };
    u8 unk543[0x2];
    union
    {
        u8 unk545;
        struct
        {
            u8 bit0 : 5;
            u8 bit5 : 1;
            u8 bit6 : 2;
        } unk545_bits;
    };
    u8 unk546[0x10];
    u8 unk556;
    u8 unk557[0x7];
    u8 unk55e;
    u8 unk55f[0x105];
    float unk664;
    u8 unk668[0x30];
    float unk698;
    u8 unk69c[0x10];
    float unk6ac;
    u8 unk6b0[0x4C];
    float unk6fc;
    float unk700;
    float unk704;
    float unk708;
    float unk70c;
    float unk710;
    u8 unk714[0x470];
    void* unkb84;
};

/** Object at 0x18, then 0x70, then 0x7C of the shared battle state. */
struct BattleData_18_70_7c
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4EE];
    u8 unk55e;
};

/** Object at 0x18, then 0x78, then 0x148 of the shared battle state. */
struct BattleData_18_78_148
{
    u8 unk00[0x58];
    void* unk58;
    u8 unk5c[0x45C];
    u8 unk4b8;
};

/** Object at 0x18, then 0x78, then 0x40 of the shared battle state. */
struct BattleData_18_78_40
{
    u8 unk00[0x534];
    u8 unk534;
};

/** Object at 0x18, then 0x8C, then 0x20 of the shared battle state. */
struct BattleData_18_8c_20
{
    u8 unk00[0x13A1];
    u8 unk13a1;
};

/** Object at 0x18, then 0xC0, then 0x4 of the shared battle state. */
struct BattleData_18_c0_4
{
    u8 unk00[0x14];
    s32 unk14;
};

/** Object at 0x18, then 0xE4, then 0x0 of the shared battle state. */
struct BattleData_18_e4_0
{
    u8 unk00[0x220];
    void* unk220;
};

/** Object at 0x68, then 0x8C, then 0x4 of the shared battle state. */
struct BattleData_68_8c_4
{
    u16 unk00;
    u8 unk02[0x2];
    u16 unk04;
    u8 unk06[0x2];
    u16 unk08;
    u16 unk0a;
    u8 unk0c[0x4];
    u16 unk10;
    u8 unk12[0x6];
    u16 unk18;
    u8 unk1a[0xA6];
    u16 unkc0;
    u8 unkc2[0x2E];
    u16 unkf0;
    u8 unkf2[0x6];
    u16 unkf8;
    u8 unkfa[0x26];
    u16 unk120;
    u8 unk122[0x6];
    u16 unk128;
    u8 unk12a[0xB6];
    u16 unk1e0;
    u8 unk1e2[0x6];
    u16 unk1e8;
    u8 unk1ea[0x6];
    u16 unk1f0;
    u8 unk1f2[0x1E];
    u16 unk210;
    u8 unk212[0x1CE];
    u16 unk3e0;
    u8 unk3e2[0x6];
    u16 unk3e8;
    u8 unk3ea[0x6];
    u16 unk3f0;
    u8 unk3f2[0x6];
    u16 unk3f8;
    u8 unk3fa[0x36];
    u16 unk430;
    u8 unk432[0x6];
    u16 unk438;
    u8 unk43a[0x6];
    u16 unk440;
    u8 unk442[0x6];
    u16 unk448;
    u8 unk44a[0x6];
    u16 unk450;
    u8 unk452[0x6];
    u16 unk458;
    u8 unk45a[0xB6];
    u16 unk510;
    u8 unk512[0x6];
    u16 unk518;
    u8 unk51a[0x6];
    u16 unk520;
    u8 unk522[0x6];
    u16 unk528;
    u8 unk52a[0x5E];
    u16 unk588;
    u8 unk58a[0xE];
    u16 unk598;
    u8 unk59a[0xE];
    u16 unk5a8;
};

/** Object at 0x18, then 0x108 of the shared battle state. */
struct BattleData_18_108
{
    u8 unk00[0x16];
    u8 unk16;
    u8 unk17[0x1];
    u16 unk18;
    u8 unk1a[0x3];
    u8 unk1d;
};

/** Object at 0x18, then 0x114 of the shared battle state. */
struct BattleData_18_114
{
    void* unk00;
    BattleData_18_114_4* unk04;
    s32 unk08;
};

/** Object at 0x18, then 0x118 of the shared battle state. */
struct BattleData_18_118
{
    u8 unk00[0x553];
    u8 unk553;
    u8 unk554[0x634];
    void* unkb88;
    u8 unkb8c[0x1C4];
    s32 unkd50;
};

/** Object at 0x18, then 0x14 of the shared battle state. */
struct BattleData_18_14
{
    u8 unk00[0x3C6C];
    s16 unk3c6c;
    s16 unk3c6e;
    u8 unk3c70[0x1FC];
    s8 unk3e6c;
    u8 unk3e6d[0x3];
    float unk3e70;
};

/** Object at 0x18, then 0x18 of the shared battle state. */
struct BattleData_18_18
{
    u8 unk00[0x74];
    BattleData_18_18_74* unk74;
    u8 unk78[0x38];
    s32 unkb0;
    u8 unkb4[0x28];
    s32 unkdc;
    s32 unke0;
    u8 unke4[0x10];
    union
    {
        u8 unkf4;
        struct
        {
            u8 bit0 : 1;
            u8 bit1 : 1;
            u8 bit2 : 1;
            u8 bit3 : 1;
            u8 bit4 : 1;
            u8 bit5 : 3;
        } unkf4_bits;
    };
};

/** Object at 0x18, then 0x68 of the shared battle state. */
struct BattleData_18_68
{
    u8 unk00[0x10];
    s32 unk10;
    void* unk14;
    u8 unk18[0xD8];
    s32 unkf0;
};

/** Object at 0x18, then 0x6C of the shared battle state. */
struct BattleData_18_6c
{
    u8 unk00[0x78];
    BattleData_18_6c_78* unk78;
};

/** Object at 0x18, then 0x70 of the shared battle state. */
struct BattleData_18_70
{
    u8 unk00[0x78];
    BattleData_18_70_78* unk78;
    BattleData_18_70_7c* unk7c;
    u8 unk80[0xB4];
    s32 unk134;
    s32 unk138;
};

/** Object at 0x18, then 0x78 of the shared battle state. */
struct BattleData_18_78
{
    u8 unk00[0x40];
    BattleData_18_78_40* unk40;
    u8 unk44[0x8];
    float unk4c;
    float unk50;
    u8 unk54[0x4];
    s32 unk58;
    u8 unk5c[0xEC];
    BattleData_18_78_148* unk148;
    u8 unk14c[0x30];
    float unk17c;
    float unk180;
    u8 unk184[0x54];
    s32 unk1d8;
    u8 unk1dc[0x2B];
    s8 unk207;
};

/** Object at 0x18, then 0x80 of the shared battle state. */
struct BattleData_18_80
{
    u8 unk00[0x11C];
    void* unk11c;
    s8 unk120;
    s8 unk121;
};

/** Object at 0x18, then 0x8C of the shared battle state. */
struct BattleData_18_8c
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x7];
    s32 unk1c;
    BattleData_18_8c_20* unk20;
};

/** Object at 0x18, then 0x90 of the shared battle state. */
struct BattleData_18_90
{
    u8 unk00[0xF];
    u8 unk0f;
    u8 unk10[0xF4];
    s8 unk104;
};

/** Object at 0x18, then 0x94 of the shared battle state. */
struct BattleData_18_94
{
    u8 unk00[0x2594];
    float unk2594;
    union
    {
        u8 unk2598;
        struct
        {
            u8 bit0 : 1;
            u8 bit1 : 7;
        } unk2598_bits;
    };
};

/** Object at 0x18, then 0x98 of the shared battle state. */
struct BattleData_18_98
{
    u8 unk00[0xE0];
    u8 unke0;
    u8 unke1[0x6F];
    s8 unk150;
};

/** Object at 0x18, then 0x9C of the shared battle state. */
struct BattleData_18_9c
{
    u8 unk00[0xE0];
    u8 unke0;
    u8 unke1[0x3B];
    s8 unk11c;
};

/** Object at 0x18, then 0xAC of the shared battle state. */
struct BattleData_18_ac
{
    s32 unk00;
    u8 unk04[0x68];
    s16 unk6c;
    u8 unk6e[0x4A];
    float unkb8;
    u8 unkbc[0x14];
    s32 unkd0;
    u8 unkd4[0x49C];
    s32 unk570;
};

/** Object at 0x18, then 0xB4 of the shared battle state. */
struct BattleData_18_b4
{
    u8 unk00[0x90];
    s8 unk90;
    s8 unk91;
    u8 unk92[0x169];
    s8 unk1fb;
};

/** Object at 0x18, then 0xC0 of the shared battle state. */
struct BattleData_18_c0
{
    s32 unk00;
    BattleData_18_c0_4* unk04;
};

/** Object at 0x18, then 0xE4 of the shared battle state. */
struct BattleData_18_e4
{
    BattleData_18_e4_0* unk00;
};

/** Object at 0x18, then 0xE8 of the shared battle state. */
struct BattleData_18_e8
{
    u8 unk00[0x8];
    s8 unk08;
};

/** Object at 0x18, then 0xFC of the shared battle state. */
struct BattleData_18_fc
{
    u8 unk00[0xE8];
    u8 unke8;
};

/** Object at 0x68, then 0x84 of the shared battle state. */
struct BattleData_68_84
{
    u8 unk00[0x6];
    u16 unk06;
    u8 unk08[0x1D8];
    s32 unk1e0;
    u8 unk1e4[0x34];
    s32 unk218;
};

/** Object at 0x68, then 0x8C of the shared battle state. */
struct BattleData_68_8c
{
    u8 unk00[0x4];
    BattleData_68_8c_4* unk04;
};

/** Object at 0x68, then 0x90 of the shared battle state. */
struct BattleData_68_90
{
    u8 unk00[0x4];
    s32 unk04;
};

/** Object at 0x68, then 0x94 of the shared battle state. */
struct BattleData_68_94
{
    u8 unk00[0x4];
    s32 unk04;
};

/** Object at 0x68, then 0xF0 of the shared battle state. */
struct BattleData_68_f0
{
    u8 unk00[0x14];
    u8 unk14;
    u8 unk15[0x1];
    s8 unk16;
    u8 unk17[0x5];
    void* unk1c;
    u8 unk20[0x4];
    s32 unk24;
    s32 unk28;
    u8 unk2c[0x5C];
    s32 unk88;
    u8 unk8c[0xC8];
    s32 unk154;
    s32 unk158;
};

/** Object at 0x70, then 0xB84 of the shared battle state. */
struct BattleData_70_b84
{
    s16 unk00;
};

/** Object at 0x0 of the shared battle state. */
struct BattleData_0
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x4];
    s32 unk1c;
    u8 unk20[0x4];
    s32 unk24;
    u8 unk28[0xC];
    s32 unk34;
    u8 unk38[0x1C];
    u8 unk54;
    u8 unk55[0x3];
    s32 unk58;
    u8 unk5c[0xC];
    s32 unk68;
};

/** Object at 0x10 of the shared battle state. */
struct BattleData_10
{
    s32 unk00;
    s32 unk04;
};

/** Object at 0x18 of the shared battle state. */
struct BattleData_18
{
    s32 unk00;
    s32 unk04;
    u8 unk08;
    s8 unk09;
    u8 unk0a[0xA];
    BattleData_18_14* unk14;
    BattleData_18_18* unk18;
    u8 unk1c[0x44];
    void* unk60;
    void* unk64;
    BattleData_18_68* unk68;
    BattleData_18_6c* unk6c;
    BattleData_18_70* unk70;
    u8 unk74[0x4];
    BattleData_18_78* unk78;
    u8 unk7c[0x4];
    BattleData_18_80* unk80;
    u8 unk84[0x8];
    BattleData_18_8c* unk8c;
    BattleData_18_90* unk90;
    BattleData_18_94* unk94;
    BattleData_18_98* unk98;
    BattleData_18_9c* unk9c;
    s32 unka0;
    void* unka4;
    u8 unka8[0x4];
    BattleData_18_ac* unkac;
    u8 unkb0[0x4];
    BattleData_18_b4* unkb4;
    void* unkb8;
    s32 unkbc;
    BattleData_18_c0* unkc0;
    u8 unkc4[0x4];
    void* unkc8;
    void* unkcc;
    s32 unkd0;
    u8 unkd4[0xC];
    s32 unke0;
    BattleData_18_e4* unke4;
    BattleData_18_e8* unke8;
    u8 unkec[0x4];
    void* unkf0;
    void* unkf4;
    u8 unkf8[0x4];
    BattleData_18_fc* unkfc;
    s32 unk100;
    u8 unk104[0x4];
    BattleData_18_108* unk108;
    u8 unk10c[0x4];
    void* unk110;
    BattleData_18_114* unk114;
    BattleData_18_118* unk118;
    u8 unk11c[0xB0];
    s32 unk1cc;
    u8 unk1d0[0x10];
    s32 unk1e0;
    union
    {
        u8 unk1e4;
        struct
        {
            u8 bit0 : 3;
            u8 bit3 : 1;
            u8 bit4 : 4;
        } unk1e4_bits;
    };
};

/** Object at 0x4 of the shared battle state. */
struct BattleData_4
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 unk0a;
    u16 unk0c;
    u16 unk0e;
    u8 unk10[0x10];
    u8 unk20;
    u8 unk21[0x3];
    union
    {
        u8 unk24;
        struct
        {
            u8 bit0 : 2;
            u8 bit2 : 2;
            u8 bit4 : 1;
            u8 bit5 : 1;
            u8 bit6 : 1;
            u8 bit7 : 1;
        } unk24_bits;
    };
    union
    {
        u8 unk25;
        struct
        {
            u8 bit0 : 1;
            u8 bit1 : 1;
            u8 bit2 : 6;
        } unk25_bits;
    };
    u8 unk26;
    u8 unk27;
    u8 unk28;
    u8 unk29[0xB];
    s32 unk34;
    u8 unk38[0x6C];
    u16 unka4;
    u16 unka6;
    u8 unka8[0x2C];
    u8 unkd4;
    u8 unkd5[0xAF];
    u16 unk184;
    u8 unk186;
};

/** Object at 0x68 of the shared battle state. */
struct BattleData_68
{
    u8 unk00;
    u8 unk01;
    u8 unk02;
    union
    {
        u8 unk03;
        struct
        {
            u8 bit0 : 1;
            u8 bit1 : 1;
            u8 bit2 : 1;
            u8 bit3 : 1;
            u8 bit4 : 1;
            u8 bit5 : 1;
            u8 bit6 : 2;
        } unk03_bits;
    };
    u8 unk04;
    u8 unk05;
    u8 unk06[0x1];
    union
    {
        u8 unk07;
        struct
        {
            u8 bit0 : 3;
            u8 bit3 : 3;
            u8 bit6 : 1;
            u8 bit7 : 1;
        } unk07_bits;
    };
    union
    {
        u8 unk08;
        struct
        {
            u8 bit0 : 1;
            u8 bit1 : 1;
            u8 bit2 : 1;
            u8 bit3 : 1;
            u8 bit4 : 1;
            u8 bit5 : 1;
            u8 bit6 : 1;
            u8 bit7 : 1;
        } unk08_bits;
    };
    union
    {
        u8 unk09;
        struct
        {
            u8 bit0 : 1;
            u8 bit1 : 1;
            u8 bit2 : 1;
            u8 bit3 : 1;
            u8 bit4 : 1;
            u8 bit5 : 1;
            u8 bit6 : 2;
        } unk09_bits;
    };
    u8 unk0a;
    u8 unk0b[0x1];
    s16 unk0c;
    s16 unk0e;
    s16 unk10;
    s16 unk12;
    u8 unk14[0x40];
    u16 unk54;
    s16 unk56;
    s16 unk58;
    u16 unk5a;
    s16 unk5c;
    s16 unk5e;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u16 unk66;
    u16 unk68;
    s16 unk6a;
    s16 unk6c;
    s16 unk6e;
    s16 unk70;
    u8 unk72[0x2];
    s32 unk74;
    s32 unk78;
    s32 unk7c;
    void* unk80;
    BattleData_68_84* unk84;
    s32 unk88;
    BattleData_68_8c* unk8c;
    BattleData_68_90* unk90;
    BattleData_68_94* unk94;
    void* unk98;
    s32 unk9c;
    s32 unka0;
    float unka4;
    s32 unka8;
    float unkac;
    float unkb0;
    float unkb4;
    float unkb8;
    float unkbc;
    u8 unkc0[0x20];
    s32 unke0;
    s32 unke4;
    s32 unke8;
    s32 unkec;
    BattleData_68_f0* unkf0;
    s32 unkf4;
    s32 unkf8;
    s32 unkfc;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10c;
    s32 unk110;
    void* unk114;
};

/** Object at 0x70 of the shared battle state. */
struct BattleData_70
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x2F];
    u8 unk553;
    u8 unk554[0x144];
    float unk698;
    u8 unk69c[0x4E8];
    BattleData_70_b84* unkb84;
};

/** Shared battle state, as far as its fields are known. */
struct BattleData
{
    BattleData_0* unk00;
    BattleData_4* unk04;
    void* unk08;
    void* unk0c;
    BattleData_10* unk10;
    void* unk14;
    BattleData_18* unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    union
    {
        u8 unk2c;
        struct
        {
            u8 bit0 : 1;
            u8 bit1 : 1;
            u8 bit2 : 1;
            u8 bit3 : 1;
            u8 bit4 : 1;
            u8 bit5 : 1;
            u8 bit6 : 1;
            u8 bit7 : 1;
        } unk2c_bits;
    };
    union
    {
        u8 unk2d;
        struct
        {
            u8 bit0 : 1;
            u8 bit1 : 1;
            u8 bit2 : 1;
            u8 bit3 : 2;
            u8 bit5 : 2;
            u8 bit7 : 1;
        } unk2d_bits;
    };
    s8 unk2e;
    u8 unk2f;
    s8 unk30;
    s8 unk31;
    s8 unk32;
    u8 unk33[0xD];
    float unk40;
    float unk44;
    float unk48;
    float unk4c;
    float unk50;
    float unk54;
    float unk58;
    float unk5c;
    float unk60;
    s32 unk64;
    BattleData_68* unk68;
    s32 unk6c;
    BattleData_70* unk70;
    void* unk74;

    /**
     * @brief Read the object at 0x18 of the battle state.
     * @return The object.
     */
    BattleData_18* get_unk18() const
    {
        return unk18;
    }

    /**
     * @brief Read the object at 0x68 of the battle state.
     * @return The object.
     */
    BattleData_68* get_unk68() const
    {
        return unk68;
    }
};

extern BattleData* D_1B6468;

#endif
