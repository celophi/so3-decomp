#include "include_asm.h"
#include "overlays/1070-00/text_002F5880.h"
#include "overlays/1067-00/item_use.h"
#include "main/resident_data.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/item_allocation.h"

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/select_window2", func_00305410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/select_window2", func_003054A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/select_window2", func_003055A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/select_window2", func_003055F0);

void func_00305650(FieldStatus44* object, float first, float second)
{
    object->unk20 = first;
    object->unk24 = second;
    object->unk44 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/select_window2", func_00305670);

void func_003056F0(FieldStatus44* object, u32 unused, u8 value)
{
    object->unk45 = value;
}

float func_00305700(void)
{
    return 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/select_window2", func_00305710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/select_window2", func_00305790);
