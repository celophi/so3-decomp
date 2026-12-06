#include "include_asm.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/text_001DD3C0.h"

/** Partial object whose byte at 0x5F4 is the state its finish callbacks set. */
struct FieldStateOwner5F4
{
    u8 unk00[0x5F4];
    u8 state;
};

/** Finish callback that sets its owner's state from the result, with vtable D_1539B0 in main data. */
class FieldClass1539B0 : public FieldClass1DD400
{
public:
    /**
     * @brief Set the owner's state to 8, 7 or 9 for result 0, 1 or 2.
     * @param arg Result code.
     */
    virtual void func_001DDB30(void* arg);

    FieldStateOwner5F4* owner;
};

/** One-shot finish callback that sets its owner's state to 5, then deletes itself, with vtable D_1539C0 in main data. */
class FieldClass1539C0 : public FieldClass1DD400
{
public:
    /**
     * @brief Set the owner's state to 5, then delete this callback.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    FieldStateOwner5F4* owner;
};

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_002554D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_002555B0);

extern "C" void func_00255660(void* object, const void* matrix, void* context)
{
    ((LibCallbackTransform*)((char*)object + 0x20))->LibCallbackTransform::build_packet(matrix, context);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00255680);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_002556D0);

extern "C" void func_00255800(void* object, const void* matrix, void* context)
{
    ((LibCallbackTransform*)((char*)object + 0x20))->LibCallbackTransform::build_packet(matrix, context);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00255820);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00255AC0);

/**
 * @brief Set the owner's state to 8, 7 or 9 for result 0, 1 or 2.
 * @param arg Result code.
 */
void FieldClass1539B0::func_001DDB30(void* arg)
{
    switch ((s32)arg)
    {
    case 0:
        owner->state = 8;
        break;
    case 1:
        owner->state = 7;
        break;
    case 2:
        owner->state = 9;
        break;
    }
}

/**
 * @brief Set the owner's state to 5, then delete this callback.
 * @param arg Unused.
 */
void FieldClass1539C0::func_001DDB30(void* arg)
{
    owner->state = 5;
    delete this;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00255C70);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00255CC0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00255D20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00255F00);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00255F70);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00255FE0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00256C20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257060);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257120);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257170);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_002571C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257230);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257470);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257500);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257580);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257660);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_002576F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257710);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257720);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257730);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002554D0", func_00257740);
