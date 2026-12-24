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
#include "overlays/1070-00/text_00305890.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/memory_card.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/lib/battle_setup.h"
#include "main/release_queue.h"
#include "main/input.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "main/archive.h"
#include "main/resource_queue.h"
#include "overlays/lib/field_runtime.h"

struct FieldClampState
{
    u8 unk00[0xcb];
    u8 unkcb;
    u8 unkcc[0x340];
    s32 unk40c;
    s32 unk410;
    s32 unk414;
    s32 unk418;
    u8 unk41c[2];
    u8 unk41e;
    u8 unk41f[3];
    s8 unk422;
    u8 unk423[0xa1];
    s32 unk4c4;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/factor_select_window", func_003057A0);

void func_00305830(FieldClampState* object, u16 value)
{
    s32 span = 7;
    s32 offset = value - 7;
    s32 limit = object->unk40c;

    if (offset < 0)
    {
        span += offset;
        offset = 0;
    }
    else if (offset > limit)
    {
        span += offset - limit;
        offset = limit;
    }

    object->unk410 = offset;
    object->unk41e = span;
    object->unk4c4 = 1;
    object->unkcb = 1;
    object->unk418 = -1;
    object->unk414 = -1;
    object->unk422 = -1;
}

struct FieldSharedStatus149
{
    u8 unk00[0x45];
    u8 unk45;
    u8 unk46[0x103];
    u8 unk149;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/factor_select_window", func_00305890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/factor_select_window", func_003059F0);

void func_00305A50(FieldFloatState20* object, float first, float second)
{
    object->unk20 = first;
    object->unk24 = second;
    object->unk28 = 40.0f;
    object->unk2c = 0.0f;
    object->unk44 = 1;
    object->unk124 = 52.0f + first;
    object->unk128 = second;
    object->unk148 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/factor_select_window", func_00305A90);

void func_00305B70(FieldSharedStatus149* object, u32 unused, u8 value)
{
    object->unk45 = value;
    object->unk149 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/factor_select_window", func_00305B80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/factor_select_window", func_00305C10);
