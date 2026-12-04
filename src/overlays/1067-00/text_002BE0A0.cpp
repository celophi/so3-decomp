#include "include_asm.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_002BE0A0.h"
#include "overlays/1067-00/text_002BEA90.h"


/**
 * @brief Initialize the settings record to its default values.
 * @param settings Settings record to initialize.
 */
extern "C" void func_002BE0A0(LibDrawSettings* settings)
{
    settings->prim = 0xC;
    settings->texture_index = 0;
    settings->blend_mode = 0;
    settings->unk04 = 0;
    settings->unk05 = 0;
    settings->unk06 = 1;
    settings->unk07 = 1;
    settings->unk08 = 1.0f;
    settings->unk0C = 1.0f;
    settings->unk10 = 0.5f;
    settings->unk18 = 0;
    settings->unk19 = 0;
    settings->unk1A = 0;
    settings->unk1B = 0;
    settings->unk1C = 0;
    settings->unk14 = 0.0f;
}

FieldClass159B60::~FieldClass159B60()
{
}

s32 func_002BE180(const FieldObject159B60* object)
{
    return 3;
}

void func_002BE190(FieldObject159B60* object)
{
    object->current = 0;
}

float func_002BE1A0(const FieldObject159B60* object)
{
    return 2500.0f;
}

u8 func_002BE1C0(const FieldObject159B60* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002BE0A0", func_002BE1D0);

void func_002BE410(FieldObject159B60* object)
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002BE0A0", func_002BE420);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002BE0A0", func_002BE600);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002BE0A0", func_002BE900);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002BE0A0", update__16FieldClass159E10Fv);
