#include "include_asm.h"
#include "overlays/1067-00/text_002180F0.h"
#include "main/input.h"
#include "main/resident_data.h"
#include "main/utility.h"

s32 func_00217320(FieldScriptObject151D40* object, u32 first, u32 second);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_002180F0);

s32 func_00218190(FieldScriptObject151D40* object, u32 count)
{
    object->unk424 = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_002181A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_00218230);

/**
 * @brief Store the result of the two-word resident-flag check as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_00218D30(FieldScriptObject151D40* object, u32 count)
{
    object->unk424 = func_00217320(object, object->unk548[0], object->unk548[1]);
    return 1;
}

s32 func_00218D70(FieldScriptObject151D40* object, u32 count)
{
    object->unk424 = 1;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_00218D80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021B540);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021B5C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021B640);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021B6C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021B740);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021B790);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021B910);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021B9F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021BD00);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021BD60);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021C140);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021C4C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021C570);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021C800);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021C8B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021CA20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021CAB0);

s32 func_0021CBA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CBF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CC00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_0021CC10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021CC20);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021CC90);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021CD70);

/**
 * @brief Store the input system's elapsed seconds as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CEC0(FieldScriptObject151D40* object, u32 count)
{
    object->unk424 = resident_input_get_seconds(g_input_system);
    return 1;
}

/**
 * @brief Store a random value between the next two script words as the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021CEF0(FieldScriptObject151D40* object, u32 count)
{
    s32 low = *object->unk548++;
    object->unk424 = resident_random_range(low, *object->unk548);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021CF40);

/**
 * @brief Set script variable 0x2000 plus the next word to the following word.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_0021D000(FieldScriptObject151D40* object, u32 count)
{
    s32 key = *object->unk548++;
    func_00217780(object, key + 0x2000, *object->unk548);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002180F0", func_0021D040);
