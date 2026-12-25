#ifndef SO3_OVERLAYS_3454_00_BATTLE_ACTOR_INLINES_H
#define SO3_OVERLAYS_3454_00_BATTLE_ACTOR_INLINES_H

#include "overlays/3454-00/battle_objects.h"
#include "overlays/3454-00/text_001ED3E0.h"
#include "sdk/main/libc_guess_0013A4C0.h"

/**
 * @brief Make a reference refer to nothing.
 * @param ref Reference to clear.
 */
template <class T> static inline void clear_ref(BattleObjectRef<T>& ref)
{
    ref.slot = -1;
    ref.serial = -1;
    ref.pool = -1;
    ref.object = 0;
}

inline BattleClass16A380::BattleClass16A380()
{
    clear_ref(unk2f90);
    unk2f90.object = 0;
    unk2fa0 = 0;
    unk2fd0 = 0;
    unk2fd4 = 0.0f;
}

inline BattleClass16A230::BattleClass16A230()
{
    unk2f94 = -1;
    unk2f98 = -1;
    unk2f9c = -1;
    unk2fa0 = 0;
    unk2fa0 = 0;
    unk2fa4 = 0;
    unk2fa8 = 0;
    unk2fd8 = 0;
    unk2fdc = 0.0f;
}

inline BattleClass169D60::BattleClass169D60()
{
    func_001F5ED0((RecordF5C*)&unk2f90);
    func_001F5EB0((RecordF5C*)&unk2fa0);

    func_001F5EA0((RecordF5C*)&unk2f90, 0);
    func_001F5E90((RecordF5C*)&unk2fa0, 0);
}

inline BattleClass169C10::BattleClass169C10()
{
    func_001F5ED0((RecordF5C*)&unk2f98);
    func_001F5ED0((RecordF5C*)&unk2fa8);
    func_001F5EB0((RecordF5C*)&unk2fb8);

    func_001F5E60((StateF5E60*)this);
}

inline BattleClass169AC0::BattleClass169AC0()
{
    func_001F5ED0((RecordF5C*)&unk2f94);
    func_001F5EB0((RecordF5C*)&unk2fa4);

    unk2f90 = 0;
    func_001F5EA0((RecordF5C*)&unk2f94, 0);
    func_001F5E90((RecordF5C*)&unk2fa4, 0);
}

inline BattleClass16A8C0::BattleClass16A8C0()
{
}

inline BattleClass16AA10::BattleClass16AA10()
{
}

inline BattleClass169970::BattleClass169970()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
}

inline BattleClass1696D0::BattleClass1696D0()
{
}

inline BattleClass169820::BattleClass169820()
{
    unk2f94 = 0;
    unk2f98 = 0;
}

inline BattleClass169430::BattleClass169430()
{
    unk2fa8 = 0;
    unk2fa4 = 0;
    unk2fa0 = 0;
}

inline BattleClass169040::BattleClass169040()
{
    clear_ref(unk2f98);
    unk2f94 = 0;
    unk2f98.object = 0;
}

inline BattleClass1692E0::BattleClass1692E0()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass169580::BattleClass169580()
{
    func_001F5ED0((RecordF5C*)&unk2f94);
    func_001F5EB0((RecordF5C*)&unk2fa4);

    unk2f90 = 0;
    func_001F5EA0((RecordF5C*)&unk2f94, 0);
    func_001F5E90((RecordF5C*)&unk2fa4, 0);
}

inline BattleClass169190::BattleClass169190()
{
    clear_ref(unk2f98);
    unk2f94 = 0;
    unk2f98.object = 0;
}

inline BattleClass16A4D0::BattleClass16A4D0()
{
}

inline BattleClass168EF0::BattleClass168EF0()
{
    unk2f90 = 0;
}

inline BattleClass1689B0::BattleClass1689B0()
{
}

inline BattleClass168B00::BattleClass168B00()
{
    clear_ref(unk2fa0);
    unk2fa0.object = 0;
    unk2fb0 = -1;
}

inline BattleClass168290::BattleClass168290()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass168470::BattleClass168470()
{
    unk2fa0 = 0;
    unk2fa4 = 0;
    unk2f98 = 0;
    unk2f9c = 0;
}

inline BattleClass168710::BattleClass168710()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass1685C0::BattleClass1685C0()
{
    unk2f94 = 0;
}

inline BattleClass168860::BattleClass168860()
{
    clear_ref(unk2fa4);
    unk2f98 = 1.0f;
    unk2f9c = 1.0f;
    unk2f94 = 0;
    unk2fb4 = 0;
    unk2fb8 = 0.0f;
    unk2fa4.object = 0;
}

inline BattleClass168DA0::BattleClass168DA0()
{
    clear_ref(unk2f98);
    unk2f98.object = 0;
}

inline BattleClass168140::BattleClass168140()
{
}

inline BattleClass1668D0::BattleClass1668D0()
{
}

inline BattleClass166B70::BattleClass166B70()
{
    func_001F5EB0((RecordF5C*)&unk2f94);

    RecordF5C* slot = (RecordF5C*)unk2fa4;

    do
    {
        func_001F5DF0(slot);
        slot++;
    } while (slot != (RecordF5C*)&unk2fe4[0]);

    func_001F5E90((RecordF5C*)&unk2f94, 0);

    // TODO: the loop only matches through a copy of this; I haven't worked out what the original did.
    BattleClass166B70* self = this;

    for (s32 i = 0; i < 4; i++)
    {
        func_001F5DE0((RecordF5C*)&self->unk2fa4[i], 0);
        self->unk2fe4[i] = 0;
    }
}

inline BattleClass167680::BattleClass167680()
{
    unk2f94 = 0;
}

inline BattleClass1673E0::BattleClass1673E0()
{
    unk2f90 = 0;
}

inline BattleClass166780::BattleClass166780()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);
    func_001F5DD0((RecordF5C*)&unk2fc0);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
    unk2fb4 = 0;
}

inline BattleClass166E10::BattleClass166E10()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);
    func_001F5DD0((RecordF5C*)&unk2fc0);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
}

inline BattleClass166CC0::BattleClass166CC0()
{
    func_001F5EB0((RecordF5C*)&unk2f9c);
    func_001F5DB0((RecordF5C*)&unk2fac);

    unk2f94 = 0;
    unk2f98 = 0;
    func_001F5E90((RecordF5C*)&unk2f9c, 0);
    func_001F5DA0((RecordF5C*)&unk2fac, 0);
}

inline BattleClass167D50::BattleClass167D50()
{
}

inline BattleClass1677D0::BattleClass1677D0()
{
    func_001F5DD0((RecordF5C*)&unk2fa0);
    func_001F5EB0((RecordF5C*)&unk2fb0);
    func_001F5ED0((RecordF5C*)&unk2fc0);

    func_001F5E90((RecordF5C*)&unk2fb0, 0);
    func_001F5EA0((RecordF5C*)&unk2fc0, 0);
    unk2fd0[0] = -1;
    unk2fd0[1] = -1;
}

inline BattleClass167B00::BattleClass167B00()
{
    func_001F5EB0((RecordF5C*)&unk2f94);

    RecordF5C* slot = (RecordF5C*)unk2fa4;

    do
    {
        func_001F5D80(slot);
        slot++;
    } while (slot != (RecordF5C*)&unk2fe4);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5D70((RecordF5C*)&unk2fa4[0], 0);
    func_001F5D70((RecordF5C*)&unk2fa4[1], 0);
    func_001F5D70((RecordF5C*)&unk2fa4[2], 0);
    func_001F5D70((RecordF5C*)&unk2fa4[3], 0);
    unk2fe4 = 0;
}

inline BattleClass167920::BattleClass167920()
{
    unk2f94 = 0;
    unk2f98 = 0;
}

inline BattleClass166A20::BattleClass166A20()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass167140::BattleClass167140()
{
}

inline BattleClass167290::BattleClass167290()
{
    clear_ref(unk2f98);
    unk2f94 = 0;
    unk2f98.object = 0;
    unk2fd8 = 0;
    unk2fdc = 0.0f;
    memset(&unk2fac, 0, 0x2C);
}

inline BattleClass167530::BattleClass167530()
{
    clear_ref(unk2f9c);
    unk2f94 = 0;
    unk2f9c.object = 0;
    unk2fac = 0;
}

inline BattleClass166F60::BattleClass166F60()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
}

inline BattleClass1664E0::BattleClass1664E0()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5EB0((RecordF5C*)&unk2fa4);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5E90((RecordF5C*)&unk2fa4, 0);
    unk2fb4 = -1;
}

inline BattleClass167EA0::BattleClass167EA0()
{
    func_001F5DD0((RecordF5C*)&unk2fa0);
    func_001F5DD0((RecordF5C*)&unk2fb0);
    func_001F5DD0((RecordF5C*)&unk2fc0);
    func_001F5ED0((RecordF5C*)&unk2fd0);

    unk2fe4 = 0;
    func_001F5EA0((RecordF5C*)&unk2fd0, 0);
    unk2fe5 = 0;
    unk2fe8 = 0.0f;
}

inline BattleClass16A770::BattleClass16A770()
{
    clear_ref(unk2f90);
    unk2f90.object = 0;
}

inline BattleClass16A620::BattleClass16A620()
{
    unk2f90 = 0;
    unk2f94 = 0;
    unk2f98 = 0;
}

inline BattleClass16A0E0::BattleClass16A0E0()
{
    clear_ref(unk2fa0);
    unk2fa0.object = 0;
}

inline BattleClass169F20::BattleClass169F20()
{
    func_001F5ED0((RecordF5C*)&unk2f90);
    func_001F5EB0((RecordF5C*)&unk2fa0);

    func_001F5EA0((RecordF5C*)&unk2f90, 0);
    func_001F5E90((RecordF5C*)&unk2fa0, 0);
    unk2fb0 = 0;
    unk2fb4[0] = -1;
    unk2fb4[1] = -1;
}

inline BattleClass165C70::BattleClass165C70()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
    unk2fb4 = 0;
}

inline BattleClass165400::BattleClass165400()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass166390::BattleClass166390()
{
    func_001F5ED0((RecordF5C*)&unk2f94);
    func_001F5EB0((RecordF5C*)&unk2fa4);

    func_001F5EA0((RecordF5C*)&unk2f94, 0);
    func_001F5E90((RecordF5C*)&unk2fa4, 0);
}

inline BattleClass166240::BattleClass166240()
{
}

inline BattleClass1660F0::BattleClass1660F0()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass1652B0::BattleClass1652B0()
{
    func_001F5EB0((RecordF5C*)&unk2f90);
    func_001F5E40((RecordF5C*)&unk2fa0);
    func_001F5DD0((RecordF5C*)&unk2fc0);
    func_001F5DD0((RecordF5C*)&unk2fe0);
    func_001F5DD0((RecordF5C*)&unk2ff0);

    func_001F5E90((RecordF5C*)&unk2f90, 0);
    func_001F5E30((RecordF5C*)&unk2fa0, 0);
    unk3000[0] = -1;
    unk3000[1] = -1;
    unk2fb0 = 0;
    unk2fb4 = 0;
    unk2fb8 = 0;
}

inline BattleClass1655E0::BattleClass1655E0()
{
    unk2f94 = 0;
}

inline BattleClass1659D0::BattleClass1659D0()
{
    func_001F5ED0((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);

    func_001F5EA0((RecordF5C*)&unk2f94, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
    unk2fb8 = 0;
    unk2fbc = 0.0f;
    unk2fb4 = -1;
}

inline BattleClass165730::BattleClass165730()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
    unk2fd0 = 0;
    unk2fe8 = -1;
}

inline BattleClass165B20::BattleClass165B20()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
    unk2fb4 = -1;
}

inline BattleClass165DC0::BattleClass165DC0()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass165160::BattleClass165160()
{
    clear_ref(unk2f90);
    unk2f90.object = 0;
}

inline BattleClass165FA0::BattleClass165FA0()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5D50((RecordF5C*)&unk2fa4);
    func_001F5ED0((RecordF5C*)&unk2fb4);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5D40((RecordF5C*)&unk2fa4, 0);
    func_001F5EA0((RecordF5C*)&unk2fb4, 0);
    unk2fc4 = 0;
    unk2fc8 = 0;
    unk2fcc = 0.0f;
}

inline BattleClass165880::BattleClass165880()
{
    func_001F5DD0((RecordF5C*)&unk2fa0);
    func_001F5DD0((RecordF5C*)&unk2fb0);
    func_001F5DD0((RecordF5C*)&unk2fc0);
    func_001F5EB0((RecordF5C*)&unk2fdc);
    func_001F5D30((RecordF5C*)&unk2ff0);
    func_001F5DD0((RecordF5C*)&unk3000);

    unk2fd8 = 0;
    func_001F5E90((RecordF5C*)&unk2fdc, 0);
}

inline BattleClass164480::BattleClass164480()
{
    unk2f94 = 0;
}

inline BattleClass168C50::BattleClass168C50()
{
}

inline BattleClass164870::BattleClass164870()
{
    func_001F5D10((RecordF5C*)&unk2f94);
    func_001F5D10((RecordF5C*)&unk2fa4);
    func_001F5EB0((RecordF5C*)&unk2fb4);

    func_001F5D00((RecordF5C*)&unk2f94, 0);
    func_001F5D00((RecordF5C*)&unk2fa4, 0);
    func_001F5E90((RecordF5C*)&unk2fb4, 0);
    unk2fe4 = 0.0f;
    unk2fe8 = 0.0f;
    unk2fec[0] = -1;
    unk2fec[1] = -1;
    unk2fc4 = 0;
    unk2fd4 = 0;
    unk2fc8[0] = 0;
    unk2fd8 = 0;
    unk2fc8[1] = 0;
    unk2fdc = 0;
    unk2fc8[2] = 0;
    unk2fe0 = 0;
}

inline BattleClass1649C0::BattleClass1649C0()
{
    clear_ref(unk2f98);
    unk2f98.object = 0;
    unk2f94 = 0.0f;
}

inline BattleClass164C60::BattleClass164C60()
{
    clear_ref(unk2f98);
    unk2f94 = 0;
    unk2f98.object = 0;
}

inline BattleClass164E60::BattleClass164E60()
{
    unk2f94[0] = 0;
    unk2f94[1] = 0;
    unk2f94[2] = 0;
    unk2fa0 = 0.0f;
}

inline BattleClass164B10::BattleClass164B10()
{
    clear_ref(unk2fa0);
    unk2f94 = 0;
    unk2f98 = 0;
    unk2f9c = 0;
    unk2fa0.object = 0;
    unk2fb4 = -1;
    unk2fb0 = 0;
}

inline BattleClass164720::BattleClass164720()
{
    func_001F5ED0((RecordF5C*)&unk2fc4);
    func_001F5EB0((RecordF5C*)&unk2fd4);

    unk2f94 = 0;
    func_001F5EA0((RecordF5C*)&unk2fc4, 0);
    func_001F5E90((RecordF5C*)&unk2fd4, 0);
}

inline BattleClass1645D0::BattleClass1645D0()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass164FB0::BattleClass164FB0()
{
    clear_ref(unk2fa0);
    unk2fa0.object = 0;
    memset(&unk2fb0, 0, sizeof(unk2fb0));
}

inline BattleClass16B7C0::BattleClass16B7C0()
{
    func_001F5ED0((RecordF5C*)&unk2f94);
    func_001F5EB0((RecordF5C*)&unk2fa4);

    RecordF5C* slot = (RecordF5C*)unk2fc0;

    do
    {
        func_001F5ED0(slot);
        slot++;
    } while (slot != (RecordF5C*)&unk2ff0);

    func_001F5EA0((RecordF5C*)&unk2f94, 0);
    func_001F5E90((RecordF5C*)&unk2fa4, 0);
    unk2ff4 = 0;
    unk2ff8 = 0.0f;

    // TODO: the loop only matches through a copy of this; I haven't worked out what the original did.
    BattleClass16B7C0* self = this;

    for (s32 i = 0; i < 3; i++)
    {
        func_001F5EA0((RecordF5C*)&self->unk2fc0[i], 0);
    }
}

inline BattleClass16B5E0::BattleClass16B5E0()
{
    func_001F5ED0((RecordF5C*)&unk2f9c);
    func_001F5EB0((RecordF5C*)&unk2fac);

    unk2f90 = 0;
    unk2f94 = 0;
    unk2f98 = 0;
    func_001F5EA0((RecordF5C*)&unk2f9c, 0);
    func_001F5E90((RecordF5C*)&unk2fac, 0);
}

inline BattleClass16B490::BattleClass16B490()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
    unk2fa4 = 0;
    unk2fa8 = 1.0f;
    unk2fac = 1.0f;
    unk2fb8 = 0;
    unk2fe9 = 0;
}

inline BattleClass16B340::BattleClass16B340()
{
    func_001F5ED0((RecordF5C*)&unk2f94);
    func_001F5D10((RecordF5C*)&unk2fa4);
    func_001F5EB0((RecordF5C*)&unk2fb4);
    func_001F5DD0((RecordF5C*)&unk2fd0);

    unk2fc4 = 0;
    func_001F5EA0((RecordF5C*)&unk2f94, 0);
    func_001F5D00((RecordF5C*)&unk2fa4, 0);
    func_001F5E90((RecordF5C*)&unk2fb4, 0);
    unk2fc8 = 0;
    unk2fcc = 0;
}

inline BattleClass16AE00::BattleClass16AE00()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass164330::BattleClass164330()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5EB0((RecordF5C*)&unk2fa4);
    func_001F5DD0((RecordF5C*)&unk2fc0);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5E90((RecordF5C*)&unk2fa4, 0);
    unk2fd0 = -1;
    unk2fd4 = 0;
}

inline BattleClass1641E0::BattleClass1641E0()
{
    RecordF5C* slot = (RecordF5C*)unk2f9c;

    do
    {
        func_001F5EB0(slot);
        slot++;
    } while (slot != (RecordF5C*)&unk2fcc[0]);

    func_001F5DF0((RecordF5C*)&unk2ff8);
    func_001F5ED0((RecordF5C*)&unk3008);
    func_001F5D10((RecordF5C*)&unk3018);

    func_001F5E90((RecordF5C*)&unk2f9c[0], 0);
    func_001F5E90((RecordF5C*)&unk2f9c[1], 0);
    func_001F5E90((RecordF5C*)&unk2f9c[2], 0);
    func_001F5DE0((RecordF5C*)&unk2ff8, 0);
    func_001F5EA0((RecordF5C*)&unk3008, 0);
    func_001F5D00((RecordF5C*)&unk3018, 0);
    unk3028 = -1;
    unk3030 = 0;
    unk302c = 0;
}

inline BattleClass16B0A0::BattleClass16B0A0()
{
    func_001F5EB0((RecordF5C*)&unk2f94);

    unk2fc8 = 0;
    func_001F5E90((RecordF5C*)&unk2f94, 0);
    unk2fc4 = 0;
    unk2fa4[0] = 0.0f;
    unk2fa4[1] = 0.0f;
    unk2fb8 = 0;
    unk2fbc = 1.0f;
    unk2fb4 = 0.0f;
}

inline BattleClass16ACB0::BattleClass16ACB0()
{
    clear_ref(unk2f90);
    unk2f90.object = 0;
    unk2fa0 = -1;
}

inline BattleClass16AF50::BattleClass16AF50()
{
    func_001F5EB0((RecordF5C*)&unk2fa4);
    func_001F5ED0((RecordF5C*)&unk2fb4);
    func_001F5DD0((RecordF5C*)&unk2fd0);
    func_001F5DD0((RecordF5C*)&unk2fe0);

    unk2f94[0] = 0;
    unk2f94[1] = 0;
    func_001F5E90((RecordF5C*)&unk2fa4, 0);
    func_001F5EA0((RecordF5C*)&unk2fb4, 0);
    unk2fa0 = -1;
}

inline BattleClass164090::BattleClass164090()
{
    clear_ref(unk2fa8);
    unk2f98 = 0;
    unk2f9c = 0;
    unk2fa0 = 0;
    unk2fa4 = 0;
    unk2fa8.object = 0;
}

inline BattleClass163F40::BattleClass163F40()
{
    func_001F5D10((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);

    func_001F5D00((RecordF5C*)&unk2f94, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
    unk2fb4 = 0;
    unk2fb8 = 0.0f;
}

inline BattleClass163DF0::BattleClass163DF0()
{
    unk2f94 = -1;
    unk2f98 = -1;
    unk2f9c = -1;
    unk2fa0 = 0;
    unk2fa0 = 0;
    unk2fa4 = 0;
    unk2fa8 = 0.0f;
    unk2fac = 0.0f;
    unk2fb0 = 1.0f;
    unk2fb4 = 0.0f;
}

inline BattleClass163CA0::BattleClass163CA0()
{
    unk2f94 = 0;
    unk2fa0 = 0;
    unk2fa4 = 0;
    unk2fa8 = 0;
}

inline BattleClass163B50::BattleClass163B50()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);
    func_001F5EB0((RecordF5C*)&unk30a8);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5E90((RecordF5C*)&unk30a8, 0);
    unk30b8 = 0;
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
    unk2fb4 = 0;
    unk30cc = 0;
    unk30c4 = 0;

    for (s32 i = 0; i < 2; i++)
    {
        for (s32 j = 0; j < 12; j++)
        {
            unk2fb8[i][j] = 0;
        }
    }

    for (s32 i = 0; i < 12; i++)
    {
        unk3018[i] = 0.0f;
        unk3048[i] = 0.0f;
        unk3078[i] = 0.0f;
    }

    for (s32 i = 0; i < 3; i++)
    {
        unk30d0[i] = 0;
        unk30dc[i] = 0;
        unk30e8[i] = 0.0f;
        unk30f4[i] = 0.0f;
    }
}

inline BattleClass163990::BattleClass163990()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
    unk2fb8 = 0;
    unk2fc0 = 0;
    unk2fdc = 0;
    unk2fc4[0] = 0;
    unk2fc4[1] = 0;
    unk2fc4[2] = 0;
    unk2fd0[0] = 0;
    unk2fd0[1] = 0;
    unk2fd0[2] = 0;
}

inline BattleClass163840::BattleClass163840()
{
    func_001F5ED0((RecordF5C*)&unk2f94);
    func_001F5EB0((RecordF5C*)&unk2fa4);
    func_001F5DF0((RecordF5C*)&unk2fb4);
    func_001F5D10((RecordF5C*)&unk2fc4);

    func_001F5EA0((RecordF5C*)&unk2f94, 0);
    func_001F5E90((RecordF5C*)&unk2fa4, 0);
    func_001F5DE0((RecordF5C*)&unk2fb4, 0);
    func_001F5D00((RecordF5C*)&unk2fc4, 0);
    unk2fd4 = 0;
    unk2fd8 = 0;
}

inline BattleClass163240::BattleClass163240()
{
    func_001F5ED0((RecordF5C*)&unk2f94);
    func_001F5EB0((RecordF5C*)&unk2fa4);
    func_001F5EB0((RecordF5C*)&unk2fd4);
    func_001F5DD0((RecordF5C*)&unk2ff0);

    func_001F5EA0((RecordF5C*)&unk2f94, 0);
    func_001F5E90((RecordF5C*)&unk2fa4, 0);
    unk2fcc = 1.0f;
    unk2fd0 = 1.0f;
    func_001F5E90((RecordF5C*)&unk2fd4, 0);
    unk2fe4 = 0;
    unk2fe8 = 0;
    unk3000 = 0.0f;
    unk3004 = 0;
}

inline BattleClass163570::BattleClass163570()
{
    func_001F5EB0((RecordF5C*)&unk2fb0);

    unk2f94[0] = 0.0f;
    unk2f94[1] = 0.0f;
    unk2f9c = 0.0f;
    unk2fa0 = 0.0f;
    unk2fa4 = 0;
    unk2fa8 = 0;
    unk2fac = 0;
    func_001F5E90((RecordF5C*)&unk2fb0, 0);
    unk2fc0 = 0;
    unk2fc4 = 0;
}

inline BattleClass163420::BattleClass163420()
{
    func_001F5ED0((RecordF5C*)&unk2f90);
    func_001F5EB0((RecordF5C*)&unk2fa0);

    RecordF5C* slot = (RecordF5C*)unk2fb0;

    do
    {
        func_001F5CE0(slot);
        slot++;
    } while (slot != (RecordF5C*)unk2fd0);

    func_001F5EA0((RecordF5C*)&unk2f90, 0);
    func_001F5E90((RecordF5C*)&unk2fa0, 0);
    func_001F5CD0((RecordF5C*)unk2fb0, 0);
    func_001F5CD0((RecordF5C*)unk2fb0 + 1, 0);
    unk2fd0[0] = 0;
    unk2fd0[1] = 0;
    unk2fd8 = 0;
    unk2fe0 = 0;
    unk3030 = 0;

    for (s32 i = 0; i < 11; i++)
    {
        unk2fe4[i] = 0.0f;
    }

    unk3010 = 0;
    unk2fdc = 0.0f;
    unk3018 = 0.05f;
    unk3020 = 0.1f;
    unk301c = 0.0f;
    unk3024 = 0.0f;
    unk3028 = -1;
    unk302c = 0;
    unk3035 = 1;
    unk3037 = 0;
    unk3038 = 0;
}

inline BattleClass1630F0::BattleClass1630F0()
{
    clear_ref(unk2f94);
    unk2f94.object = 0;
}

inline BattleClass162FA0::BattleClass162FA0()
{
    clear_ref(unk2f90);
    unk2f90.object = 0;
}

inline BattleClass162E50::BattleClass162E50()
{
    func_001F5EB0((RecordF5C*)&unk2f94);
    func_001F5ED0((RecordF5C*)&unk2fa4);

    func_001F5E90((RecordF5C*)&unk2f94, 0);
    func_001F5EA0((RecordF5C*)&unk2fa4, 0);
}

inline BattleClass16AB60::BattleClass16AB60()
{
}

inline BattleClass167FF0::BattleClass167FF0()
{
    RecordF5C* slot = (RecordF5C*)unk2f94;

    do
    {
        func_001F5ED0(slot);
        slot++;
    } while (slot != (RecordF5C*)&unk2fc4);

    func_001F5EB0((RecordF5C*)&unk2fc4);
    func_001F5E40((RecordF5C*)&unk2fd4);

    func_001F5E90((RecordF5C*)&unk2fc4, 0);
    func_001F5E30((RecordF5C*)&unk2fd4, 0);
    func_001F5EA0((RecordF5C*)&unk2f94[0], 0);
    func_001F5EA0((RecordF5C*)&unk2f94[1], 0);
    func_001F5EA0((RecordF5C*)&unk2f94[2], 0);
    unk2fe4 = 0;
    unk2fe8 = 0;
    unk2fec = 0;
    unk2ff8[0] = -1;
    unk2ff8[1] = -1;
    unk2ff8[2] = -1;
    func_001F5E10((StateF5E10*)this);
}

inline BattleClass166630::BattleClass166630()
{
    RecordF5C* slot = (RecordF5C*)unk2f98;

    do
    {
        func_001F5EB0(slot);
        slot++;
    } while (slot != (RecordF5C*)&unk2fc8);

    func_001F5EB0((RecordF5C*)&unk2fc8);

    func_001F5E90((RecordF5C*)&unk2f98[0], 0);
    func_001F5E90((RecordF5C*)&unk2f98[1], 0);
    func_001F5E90((RecordF5C*)&unk2f98[2], 0);
    func_001F5E90((RecordF5C*)&unk2fc8, 0);
    unk2fd8 = 0;
    unk2f94 = 0;
    unk2fe0[0] = -1;
    unk2fe0[1] = -1;
    unk2fe8 = 0;
}

inline BattleClass16B1F0::BattleClass16B1F0()
{
    // TODO: the loop only matches through a copy of this; I haven't worked out what the original did.
    BattleClass16B1F0* self = this;

    RecordF5C* slot = (RecordF5C*)self->unk2fa0;

    do
    {
        func_001F5DD0(slot);
        slot++;
    } while (slot != (RecordF5C*)&self->unk2ff0);

    func_001F5EB0((RecordF5C*)&unk2ff0);
    func_001F5ED0((RecordF5C*)&unk3000);
    func_001F5ED0((RecordF5C*)&unk3010);
    func_001F5E90((RecordF5C*)&unk2ff0, 0);
    func_001F5EA0((RecordF5C*)&unk3000, 0);
    func_001F5EA0((RecordF5C*)&unk3010, 0);
}

inline BattleClass1636F0::BattleClass1636F0()
{
    RecordF5C* slot = (RecordF5C*)unk2f98;

    do
    {
        func_001F5DF0(slot);
        slot++;
    } while (slot != (RecordF5C*)&unk2fd8);

    func_001F5ED0((RecordF5C*)&unk2fd8);

    unk2f94 = 0;
    func_001F5DE0((RecordF5C*)&unk2f98[0], 0);
    func_001F5DE0((RecordF5C*)&unk2f98[1], 0);
    func_001F5DE0((RecordF5C*)&unk2f98[2], 0);
    func_001F5DE0((RecordF5C*)&unk2f98[3], 0);
    unk2fe8 = 0;
    func_001F5EA0((RecordF5C*)&unk2fd8, 0);
    unk2fec = 0;
    unk2ff0 = 0.0f;
}

#endif
