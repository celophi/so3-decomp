#include "include_asm.h"
#include "overlays/1067-00/text_0020F9F0.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"


INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_0020F9F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_0020FAE0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_0020FB70);

ItemCreationClass172600::~ItemCreationClass172600()
{
}

ItemCreationClass172870::~ItemCreationClass172870()
{
}

void func_0020FCE0(FieldFlags141C* object)
{
    object->bit1 = 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_0020FD00);

s32 func_0020FDD0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_0020FDE0);

extern "C" void func_4C61F0(void* object);

/**
 * @brief Forward the object to func_4C61F0.
 * @param object Object to forward.
 */
extern "C" void func_0020FE90(void* object)
{
    func_4C61F0(object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_0020FEB0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00210010);

void func_00210140(FieldState6C* object, u16 value)
{
    object->unk6c = value;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00210150);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002101B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002101F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00210230);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002102A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", __dt__16LibMovementStateFv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00210370);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002103D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002105E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00210770);

/**
 * @brief Forward the object to func_4C61F0.
 * @param object Object to forward.
 */
extern "C" void func_002107F0(void* object)
{
    func_4C61F0(object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00210810);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00210BC0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00210D60);

void func_00210DA0(FieldFlags10A1* object)
{
    object->bit2 = 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00210DC0);

LibClass175170::~LibClass175170()
{
}

ItemCreationClass1746A0::~ItemCreationClass1746A0()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002110C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00211120);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002112D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00211440);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002114E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00211520);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002115A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00211600);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00211A90);

s32 func_00211BF0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00211C00);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00211CA0);

FieldClass151C00::~FieldClass151C00()
{
}

extern "C" void func_4DB9E0(void* manager, u32 first, u32 second, u32 third, u32 fourth);

/** @brief Pass the four words to the Lib manager, then detach and delete this object. */
void FieldClass151C00::update()
{
    func_4DB9E0(g_display, unk14, unk18, unk1c, unk20);
    lib_object_detach_owner(this);
    func_001DD7B0();
}

s32 func_00212440(void* object)
{
    return 13;
}

void func_00212450(void* object)
{
}

void func_00212460(FieldFlags107C* object)
{
    object->bit1 = 1;
}

void func_00212480(FieldFlags10A1* object)
{
    object->bit0 = 1;
}

void func_002124A0(FieldFlags10A1* object)
{
    object->bit1 = 1;
}

void func_002124C0(void* object)
{
}

void func_002124D0(void* object)
{
}

void func_002124E0(void* object)
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_002124F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00212500);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00212510);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00212520);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00212530);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00212540);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0020F9F0", func_00212550);
