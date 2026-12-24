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

void func_4781A0(void* object);

extern u8 D_178930[];

struct FieldUpdateObject14
{
    u8 unk00[0x14];
    u32 unk14;
    u8 unk18[0x30];
    s32 unk48;
    u8 unk4c[0x24];
    u8 unk70;
};

struct FieldSharedUpdateState514
{
    u8 unk00[0x514];
    u32 unk514;
    u32 unk518;
};

extern FieldSharedUpdateState514* D_001B65B4;

s32 func_00305C20(void* object)
{
    return 4;
}

void func_00305C30(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00305C40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00305D40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_003068E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00306970);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00306B00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00307780);

/** Receiver fields initialized by func_003077E0. */
struct FieldInitializedState3C077E0
{
    void* vtable;
    u8 unk04[0x38];
    u8 state;
};

/**
 * @brief Initialize the receiver's vtable and state after its helper.
 * @param object Receiver to initialize.
 * @return The initialized receiver.
 */
void* func_003077E0(void* object)
{
    FieldInitializedState3C077E0* state = (FieldInitializedState3C077E0*)object;
    func_4781A0(object);
    state->vtable = D_178930;
    state->state = 15;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00307820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_003078D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00307960);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00308000);

s32 func_003081C0(void* receiver, u32 value)
{
    FieldUpdateObject14* object = (FieldUpdateObject14*)receiver;
    object->unk14 = value;
    FieldSharedUpdateState514* state = D_001B65B4;
    state->unk514 = object->unk14;
    state->unk518 = 1;
    object->unk48 = -1;
    object->unk70 = 0;
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_003081F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00308280);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00308310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_003084E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00308820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00308940);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_003089E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_debugger", func_00308D80);
