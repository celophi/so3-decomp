#include "include_asm.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_0024DE80.h"

/** Partial holder of a field target. */
struct FieldTargetHolderE0
{
    u8 unk00[0xE0];
    FieldOwner24E860* target;
};

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", __dt__16FieldClass153A80Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", run__16FieldClass153A80Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00257A50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00257B60);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", update__16FieldClass153CB0Fv);

/** @brief Delete the object through its virtual destructor. */
void FieldClass153CB0::func_001DD7B0()
{
    delete this;
}

FieldClass153CB0::~FieldClass153CB0()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258080);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258170);

/**
 * @brief Test the first flag of the held target's state object.
 * @param holder Target holder.
 * @return One when the target and its state object exist and the flag is set.
 */
extern "C" s32 func_002582F0(FieldTargetHolderE0* holder)
{
    FieldOwner24E860* target = holder->target;

    if (target == 0)
    {
        return 0;
    }

    return func_0024E830(target);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258320);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258400);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_002584E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_002585C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258680);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258750);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_001DDB30__16FieldClass153CD0FPv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258860);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258980);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258AC0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258C90);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258EA0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258F30);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00258F80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00259040);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00259170);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00259270__16FieldClass153CD0FPC10FieldVec4BP14LibClass172000);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_002595F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00259670);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00259700__16FieldClass153CD0FPvUiUcPv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_0025A070);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_0025B800);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_0025B8C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_0025B9C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_0025BC00);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_0025D400);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", update__16FieldClass153CD0Fv);
