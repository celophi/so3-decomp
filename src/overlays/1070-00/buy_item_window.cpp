#include "include_asm.h"
#include "overlays/1070-00/text_00305890.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/memory_card.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/system_settings.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/input.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_runtime.h"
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

struct FieldSharedStatus261
{
    u8 unk00[0x45];
    u8 unk45;
    u8 unk46[0x103];
    u8 unk149;
    u8 unk14a[0x117];
    u8 unk261;
};

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buy_item_window", func_00309BD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buy_item_window", func_00309C60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buy_item_window", func_00309E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buy_item_window", func_00309ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buy_item_window", func_00309F40);

void func_0030A0B0(FieldSharedStatus261* object, u32 unused, u8 value)
{
    object->unk45 = value;
    object->unk149 = value;
    object->unk261 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buy_item_window", func_0030A0C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/buy_item_window", func_0030A170);
