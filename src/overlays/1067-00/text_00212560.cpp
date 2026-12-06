#include "include_asm.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/lib/panel.h"
#include "main/utility.h"

typedef struct FieldAttached217CE0
{
    u8 unk00[0xCD];
    u8 flag;
} FieldAttached217CE0;

struct FieldObject217CE0
{
    u8 unk00[0x554];
    FieldAttached217CE0* slots[16];
    FieldAttached217CE0* special;
};

extern "C" u32 D_001B65B4;

/**
 * @brief Set the command flag from the next script word when its low nibble is below two, otherwise store the flag as
 * the script result.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_00212560(FieldScriptObject151D40* object, u32 count)
{
    s32 word = *object->unk548;

    if ((word & 0xF) < 2)
    {
        reinterpret_cast<FieldClass151D40*>(object)->func_slot3B8(word);
    }
    else
    {
        object->unk424 = object->unk4C8_0;
    }

    return 1;
}

void func_002125C0(FieldScriptObject151D40* object, u32 value)
{
    object->unk4C8_0 = (value & 1) != 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00212560", func_002125E0);

s32 func_002127C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002127D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00212560", func_002127E0);

/**
 * @brief Create the script's FieldClass157040 once, add it to the update list and give it the next two script words.
 * @param object Script command receiver.
 * @param count Number of command operand words.
 * @return Always 1.
 */
s32 func_002129A0(FieldScriptObject151D40* object, u32 count)
{
    FieldClass1516A0* script = reinterpret_cast<FieldClass1516A0*>(object);

    if (script->unk5cc)
    {
        return 1;
    }

    script->unk5cc = (LibListObject*)new (0) FieldClass157040;

    if (!script->unk5cc)
    {
        object->unk14 = 1.0f;
        return 1;
    }

    g_update_list->append_node(script->unk5cc, -1);
    s32 first = *object->unk548++;
    func_0028DF10((FieldClass157040*)script->unk5cc, first, *object->unk548);
    object->unk14 = 2.0f;
    return 1;
}

s32 func_00212A50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212A60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212A70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212A80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212A90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212AF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212B90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212BF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212C90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212CF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212D90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212DF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212E90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212ED0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212EF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F00(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F10(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F20(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F30(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F40(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F50(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F60(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F70(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F80(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212F90(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FA0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FB0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FC0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FD0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FE0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00212FF0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213000(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213010(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213020(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213030(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213040(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213050(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213060(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213070(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213080(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213090(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002130A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002130B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002130C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002130D0(FieldScriptObject151D40* object, u32 count)
{
    D_001B65B4 = *object->unk548;
    return 1;
}

s32 func_002130F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213100(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213110(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213120(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213130(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213140(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213150(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213160(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213170(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213180(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213190(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002131F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213200(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213210(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213220(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213230(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213240(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213250(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213260(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213270(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213280(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213290(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002132F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213300(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213310(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213320(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213330(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213340(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213350(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213360(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213370(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213380(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213390(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002133F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213400(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213410(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213420(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213430(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213440(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213450(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213460(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213470(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213480(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213490(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002134F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213500(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213510(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213520(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213530(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213540(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213550(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213560(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213570(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213580(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213590(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135E0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002135F0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213600(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213610(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213620(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213630(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213640(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213650(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213660(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213670(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213680(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_00213690(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002136A0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002136B0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002136C0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

s32 func_002136D0(FieldScriptObject151D40* object, u32 count)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00212560", func_002136E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00212560", func_00217320);

FieldScriptRecord217590* func_00217590(FieldScriptObject151D40* object, s32 key)
{
    FieldScriptRecord217590* record;
    u32 offset;
    FieldScriptData217590* data;

    data = object->unk544;
    offset = data->unk08;

    if (offset == 0)
    {
        return 0;
    }

    record = (FieldScriptRecord217590*)((u8*)data + offset);

    if (key == -1)
    {
        return record;
    }

    if (record->unk00 != -1)
    {
        do
        {
            if (record->unk00 == key)
            {
                return record;
            }

            record++;
        } while (record->unk00 != -1);
    }

    return 0;
}

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script receiver containing local variable words.
 * @param key Encoded storage selector and index, or 0xFFFF for the current word.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
static inline u32 read_script_value(FieldScriptObject151D40* object, s32 key)
{
    FieldRuntimeValues* values;
    s32 index;

    if (key == 0xFFFF)
    {
        return object->unk424;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & 0xF000)
    {
    case 0:
        return object->unk428[key & 0xFFF];
    case 0x1000:
        return values->unk188[key & 0xFFF];
    case 0x2000:
    case 0x3000:
    case 0x4000:
        index = (key & 0xFFFF) - 0x2000;
        return (values->unk04[index / 8] & (1 << (index % 8))) != 0;
    case 0x5000:
        index = key & 0xFFF;
        return (values->flags_5000[index / 8] & (1 << (index % 8))) != 0;
    default:
        return 0;
    }
}

/**
 * @brief Test the resident state for a key.
 * @param object Resident state receiver.
 * @param key Key tested after conversion to a halfword.
 * @return Nonzero when the key is set.
 */
s32 func_00217600(ResidentContextObject38* object, s32 key)
{
    FieldScriptObject151D40* script = (FieldScriptObject151D40*)object;
    return read_script_value(script, (u16)key + 0x2000) != 0;
}

/**
 * @brief Write a script variable word or packed runtime flag.
 * @param object Script receiver containing local variable words.
 * @param key Encoded storage selector and index, or 0xFFFF for the current word.
 * @param value Value to write; packed flags use its truth value.
 */
void func_00217780(FieldScriptObject151D40* object, s32 key, u32 value)
{
    FieldRuntimeValues* values;
    s32 index;
    s32 flag;

    if (key == 0xFFFF)
    {
        object->unk424 = value;
        return;
    }

    values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    switch (key & 0xF000)
    {
    case 0:
        object->unk428[key & 0xFFF] = value;
        break;
    case 0x1000:
        values->unk188[key & 0xFFF] = value;
        break;
    case 0x2000:
    case 0x3000:
    case 0x4000:
        index = (key & 0xFFFF) - 0x2000;
        values->unk04[index / 8] = (values->unk04[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
        break;
    case 0x5000:
        flag = key & 0xFFF;
        values->flags_5000[flag / 8] = (values->flags_5000[flag / 8] & ~(1 << (flag % 8))) | ((value != 0) << (flag % 8));
        break;
    }
}

/**
 * @brief Read a script variable word or a packed runtime flag.
 * @param object Script receiver containing local variable words.
 * @param key Encoded storage selector and index, or 0xFFFF for the current word.
 * @return Stored word or normalized flag value; zero for an unknown selector.
 */
u32 func_00217920(FieldScriptObject151D40* object, s32 key)
{
    return read_script_value(object, key);
}

/**
 * @brief Find the script's attached object with a key.
 * @param script Script context whose object list is searched.
 * @param key Key stored in the object.
 * @return The object, or null when none has the key.
 */
FieldClass1507A0* func_00217A90(FieldClass151D40* script, s32 key)
{
    LibListSentinel* node = &script->FieldClass1502A0::sentinel;
    LibListSentinel* head = node;

    for (;;)
    {
        node = node->next;

        if (head != node)
        {
            if (key == reinterpret_cast<FieldClass1507A0*>(node)->unk18)
            {
                break;
            }

            continue;
        }

        node = 0;
        break;
    }

    return reinterpret_cast<FieldClass1507A0*>(node);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00212560", func_00217AD0);

void func_00217CE0(FieldObject217CE0* object, u8 value)
{
    s32 i;

    for (i = 0; i < 16; i++)
    {
        FieldAttached217CE0* attached = object->slots[i];

        if (attached != 0)
        {
            attached->flag = value;
        }
    }

    if (object->special != 0)
    {
        object->special->flag = value;
    }
}

/**
 * @brief Destroy the script's attachments and its special attachment.
 * @param script Script context.
 */
static inline void release_attachments(FieldClass151D40* script)
{
    for (s32 i = 0; i < 16; i++)
    {
        if (script->attachments[i])
        {
            static_cast<LibContainer*>(script->attachments[i])->destroy();
            script->attachments[i] = 0;
        }
    }

    if (script->special)
    {
        static_cast<LibContainer*>(script->special)->destroy();
        script->special = 0;
    }
}

/**
 * @brief Destroy the script's attachments and its special attachment.
 * @param script Script context.
 */
void func_00217D20(FieldClass151D40* script)
{
    release_attachments(script);
}

/** @brief Destroy the attachments and the listed objects. */
FieldClass151D40::~FieldClass151D40()
{
    release_attachments(this);
    func_001DD730();
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00212560", update__16FieldClass151D40Fv);

