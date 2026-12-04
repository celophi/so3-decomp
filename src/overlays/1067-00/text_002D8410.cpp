#include "include_asm.h"
#include "overlays/1067-00/text_002D8410.h"

s32 FieldClass15B800::get_default_list_kind()
{
    return 4;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D8410", func_001DDB30__16FieldClass15B800FPv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D8410", func_002D84F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D8410", update__16FieldClass15B800Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D8410", func_002D9730);

void FieldClass15B800::func_001DD7B0()
{
    func_002D9730(this);
    lib_object_detach_owner(this);
    delete this;
}

FieldClass15B800::~FieldClass15B800()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D8410", func_002D9990);

void func_002D9F80(FieldState2D9F80* object)
{
    object->unk70_2 = 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002D8410", __ct__16FieldClass15B800Fv);

