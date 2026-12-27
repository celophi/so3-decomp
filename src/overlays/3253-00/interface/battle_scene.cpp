#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/lib/scene.h"

extern u8 D_1589E0[];
extern u8 D_15D3E0[];
extern u8 D_158A98[];
extern u8 D_158AA8[];
extern u8 D_158AC0[];
extern u8 D_15D4D0[];
extern u8 D_158B78[];
extern u8 D_158B88[];
extern u8 D_158BA0[];
extern u8 D_15D5C0[];
extern u8 D_158C48[];
extern u8 D_15D660[];
extern u8 D_158CE8[];
extern u8 D_15D700[];
extern u8 D_15E490[];
extern u8 D_159B3C[];
extern u8 D_15E590[];
extern u8 D_159C2C[];
extern u8 D_173050[];
extern s32 D_1B6464;
extern s32 D_1B6554;
extern u8 D_1B6560;

s32 func_0044CDE0(void* object0);

struct Battle23DFD0Object
{
    s32 unk00;
    u8 unk04[0x6A];
    s16 unk6c;
    u8 unk6e[0x1A0];
    u8 unk210[64];
    s8 unk250;
    u8 unk251[0xF];
};

struct Battle23DFD0Object9
{
    u8 unk00[0xB0];
    u8 unkb0;
    u8 unkb1;
    u8 unkb2;
};

struct Battle23DFD0Object2
{
    s32 unk00;
    u8 unk04[0x20C];
    s32 unk210;
    u8 unk214[0x28C];
};

struct Battle23DFD0Object3
{
    s32 unk00;
    u8 unk04[0x20C];
    s32 unk210;
    u8 unk214[0x28C];
    s8 unk4a0;
    u8 unk4a1[0xF];
};

struct Battle23DFD0Object4Bits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle23DFD0Object4
{
    s32 unk00;
    u8 unk04[0x599];
    union
    {
        u8 unk59d;
        Battle23DFD0Object4Bits59d unk59d_bits;
    };
    u8 unk59e[0x2];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x540];
};

struct Battle23DFD0Object5Bits59d
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 6;
};

struct Battle23DFD0Object5
{
    s32 unk00;
    u8 unk04[0x599];
    union
    {
        u8 unk59d;
        Battle23DFD0Object5Bits59d unk59d_bits;
    };
    u8 unk59e[0x2];
    s32 unk5a0;
    u8 unk5a4[0x4];
    s32 unk5a8;
    s32 unk5ac;
    u8 unk5b0[0x540];
    s8 unkaf0;
    u8 unkaf1[0xF];
};

struct Battle23DFD0Object6
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    u8 unk0c[0x2];
    s8 unk0e;
    u8 unk0f;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    u8 unk18[0x2];
    s8 unk1a;
    u8 unk1b;
    s32 unk1c;
    u8 unk20[0x4];
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    u8 unk34[0xC];
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4c;
};

struct Battle23DFD0Object7Bits798
{
    u8 bit0 : 1;
    u8 bit1 : 7;
};

struct Battle23DFD0Object7
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x154];
    union
    {
        u8 unk798;
        Battle23DFD0Object7Bits798 unk798_bits;
    };
    u8 unk799[0x87];
    s32 unk820;
    s32 unk824;
    s32 unk828;
    s32 unk82c;
    s32 unk830;
    s32 unk834;
    s32 unk838;
    s32 unk83c;
    s32 unk840;
    u8 unk844[0xC];
};

struct Battle23DFD0Object8
{
    s32 unk00;
    u8 unk04[0x63C];
    s32 unk640;
    u8 unk644[0x1DC];
};

struct Battle23DFD0ObjectInit : Battle23DFD0Object
{
    Battle23DFD0ObjectInit()
    {
        func_004DD1F0(this);
    }

    ~Battle23DFD0ObjectInit();
};

struct Battle23DFD0ObjectMade : Battle23DFD0ObjectInit
{
    Battle23DFD0ObjectMade()
    {
        unk00 = (s32)D_15D700;
        ((LibMatrix44Value*)unk210)->set_identity();
        unk250 = 0;
        unk6c = 0x4000;
    }
};

struct Battle23DFD0Object6Init2 : Battle23DFD0Object6
{
    Battle23DFD0Object6Init2()
    {
    }

    ~Battle23DFD0Object6Init2();
};

struct Battle23DFD0Object6Made2 : Battle23DFD0Object6Init2
{
    Battle23DFD0Object6Made2()
    {
        unk00 = (s32)D_1575F0;
        unk00 = (s32)D_157600;
        unk04 = 0;
        unk08 = 0;
        unk00 = (s32)D_157610;
        unk0e = 0;
        unk0f = 0;
        unk10 = 0;
        unk00 = (s32)D_173050;
        unk14 = 0;
        unk16 = 0;
        unk1a = 0;
        unk24 = 0;
        unk28 = 0;
        unk2c = 0;
        unk30 = 0;
        unk40 = 0;
        unk44 = 0;
        unk48 = 0;
        unk4c = 0;
        unk1c = D_1B6554;
        unk1b = D_1B6560;
        unk0f |= 4;
        unk00 = (s32)D_1589E0;
    }
};

struct Battle23DFD0Object7Init3 : Battle23DFD0Object7
{
    Battle23DFD0Object7Init3()
    {
        func_004D6E90(this);
    }

    ~Battle23DFD0Object7Init3();
};

struct Battle23DFD0Object7Made3 : Battle23DFD0Object7Init3
{
    Battle23DFD0Object7Made3()
    {
        unk00 = (s32)D_15E590;
        unk640 = (s32)D_159C2C;
        unk798_bits.bit0 = 1;
        unk820 = D_1B6464;
        unk824 = 0;
        unk828 = 0;
        unk82c = 0;
        unk830 = 0;
        unk834 = 0;
        unk838 = 0;
        unk83c = 0;
        unk840 = 0;
    }
};

struct Battle23DFD0Object8Init4 : Battle23DFD0Object8
{
    Battle23DFD0Object8Init4()
    {
        func_004D6E90(this);
    }

    ~Battle23DFD0Object8Init4();
};

struct Battle23DFD0Object8Made4 : Battle23DFD0Object8Init4
{
    Battle23DFD0Object8Made4()
    {
        unk00 = (s32)D_15E490;
        unk640 = (s32)D_159B3C;
    }
};

struct Battle23DFD0Object2Init : Battle23DFD0Object2
{
    static void* operator new(u32 size, s32 line, const char* file);

    static void operator delete(void*, s32, const char*)
    {
    }

    Battle23DFD0Object2Init()
    {
        func_0044CDE0(this);
    }

    ~Battle23DFD0Object2Init();
};

struct Battle23DFD0Object2Made : Battle23DFD0Object2Init
{
    Battle23DFD0Object2Made()
    {
        unk00 = (s32)D_15D660;
        unk210 = (s32)D_158CE8;
    }
};

struct Battle23DFD0Object3Init : Battle23DFD0Object3
{
    static void* operator new(u32 size, s32 line, const char* file);

    static void operator delete(void*, s32, const char*)
    {
    }

    Battle23DFD0Object3Init()
    {
        func_0044CDE0(this);
    }

    ~Battle23DFD0Object3Init();
};

struct Battle23DFD0Object3Made : Battle23DFD0Object3Init
{
    Battle23DFD0Object3Made()
    {
        unk00 = (s32)D_15D5C0;
        unk210 = (s32)D_158C48;
        unk4a0 = 0;
    }
};

struct Battle23DFD0Object4Init : Battle23DFD0Object4
{
    static void* operator new(u32 size, s32 line, const char* file);

    static void operator delete(void*, s32, const char*)
    {
    }

    Battle23DFD0Object4Init()
    {
        func_00466BE0(this);
    }

    ~Battle23DFD0Object4Init();
};

struct Battle23DFD0Object4Made : Battle23DFD0Object4Init
{
    Battle23DFD0Object4Made()
    {
        unk00 = (s32)D_15D4D0;
        unk5a0 = (s32)D_158B78;
        unk5a8 = (s32)D_158B88;
        unk5ac = (s32)D_158BA0;
        unk59d_bits.bit1 = 1;
        unk59d_bits.bit0 = 1;
    }
};

struct Battle23DFD0Object5Init : Battle23DFD0Object5
{
    static void* operator new(u32 size, s32 line, const char* file);

    static void operator delete(void*, s32, const char*)
    {
    }

    Battle23DFD0Object5Init()
    {
        func_00466BE0(this);
    }

    ~Battle23DFD0Object5Init();
};

struct Battle23DFD0Object5Made : Battle23DFD0Object5Init
{
    Battle23DFD0Object5Made()
    {
        unk00 = (s32)D_15D3E0;
        unk5a0 = (s32)D_158A98;
        unk5a8 = (s32)D_158AA8;
        unk5ac = (s32)D_158AC0;
        unk59d_bits.bit1 = 1;
        unk59d_bits.bit0 = 1;
        unkaf0 = 0;
    }
};

/**
 * @brief Create the object that a scene asks for. Emitters and image models come in versions that stop while the battle is paused.
 * @param self Scene.
 * @param kind Kind of object.
 * @return The object, or null.
 */
void* create_battle_scene_object(Battle23DFD0Object9* self, u8 kind)
{
    switch (kind)
    {
    case 0:
        return new (37, g_ssf_handler_btl_cpp_name) Battle23DFD0ObjectMade;
    case 0x11:
        if (self->unkb0 == 0)
        {
            return new (40, g_ssf_handler_btl_cpp_name) Battle23DFD0Object2Made;
        }

        return new (42, g_ssf_handler_btl_cpp_name) Battle23DFD0Object3Made;
    case 0x12:
        if (self->unkb0 == 0)
        {
            return new (45, g_ssf_handler_btl_cpp_name) Battle23DFD0Object4Made;
        }

        return new (47, g_ssf_handler_btl_cpp_name) Battle23DFD0Object5Made;
    case 0x24:
        return new (49, g_ssf_handler_btl_cpp_name) Battle23DFD0Object6Made2;
    case 2:
        if (self->unkb1 != 0)
        {
            return new (52, g_ssf_handler_btl_cpp_name) Battle23DFD0Object7Made3;
        }

        if (self->unkb2 != 0)
        {
            return new (54, g_ssf_handler_btl_cpp_name) Battle23DFD0Object8Made4;
        }

        return new (56, g_ssf_handler_btl_cpp_name) LibModel;
    default:
        return ((LibScene*)self)->LibScene::create_object(kind);
    }
}

/** @brief Release the buffer's allocation. */
LibLinkNode::~LibLinkNode()
{
    if (links)
    {
        ::operator delete[](reinterpret_cast<u8*>(links) - 0x10);
    }
}
