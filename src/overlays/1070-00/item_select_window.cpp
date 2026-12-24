#include "include_asm.h"
#include "overlays/1070-00/text_00315E30.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/lib/object_registry.h"
#include "overlays/1067-00/credits.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/workshop.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/shop.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/status_window.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/field_runtime.h"

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_select_window", func_0031A330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_select_window", func_0031A3C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_select_window", func_0031A4C0);

void func_0031A5F0(FieldFloatPairState20* object, float first, float second)
{
    object->first = first;
    object->second = second;
    object->initialized = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_select_window", func_0031A610);

void func_0031A6D0(FieldByteState45* object, void* unused, u8 value)
{
    object->unk45 = value;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_select_window", func_0031A6E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/item_select_window", func_0031A770);
