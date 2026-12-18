#include "include_asm.h"
#include "overlays/3454-00/text_0023D9F0.h"
#include "types.h"
#include "overlays/lib/link_system.h"

s32 func_00243E90(void* object, void* entry, s32 type, s32 flags);

void func_4486A0(void* object);

void func_448250(void* object);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023D9F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023DAE0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023DF60);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023DFD0);

/** @brief Release the buffer's allocation. */
LibClass173070::~LibClass173070()
{
    if (links)
    {
        ::operator delete[](reinterpret_cast<u8*>(links) - 0x10);
    }
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023E4F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023E580);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023E5D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023E680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023E6F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023E7B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023F670);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023F930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0023FC00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00240760);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00240D80);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00241C20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00242030);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002422C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00242470);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00242570);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00242A20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00242B00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002435C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002439A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00243BA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00243C70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00243D50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00243E00);

s32 func_00243E70(void* object, void* entry, s32 type, s32 flags)
{
    return func_00243E90(object, entry, type, flags);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00243E90);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244040);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002440D0);

void func_00244210(void* object)
{
    func_4486A0((u8*)object + 0x5A4);
    func_448250(object);
}

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244240);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244290);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244340);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002443F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244460);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244680);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002446A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244780);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00244BB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00245030);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002454E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00245610);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002458F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00245E50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002462E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002467F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00247670);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00247A00);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00247B30);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00248220);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002484F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002485E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002488C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00248AA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249180);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002492C0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249480);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249560);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249620);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249640);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002496F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_002497F0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249820);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249AD0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_00249C70);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024A140);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024A5B0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024A850);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024AD50);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024B3A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024B930);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024BFB0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024C1D0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024CBA0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024CE20);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024D4E0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024D7A0);

INCLUDE_ASM("build/overlays/3454-00/asm/nonmatchings/text_0023D9F0", func_0024D940);

