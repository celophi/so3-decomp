#include "include_asm.h"
#include "overlays/1070-00/text_002A4F10.h"
#include "overlays/lib/particle_history.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/lib/grid_cells.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/row_fill.h"
#include "main/resident_data.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/lights.h"
#include "overlays/1067-00/timed_quads.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/render_buffer.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/renderer.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/packet_drawer.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/script_field_commands_inlines.h"

extern u8 D_173E50[];

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** Partial receiver with a state byte at offset 0x60. */
typedef struct FieldState602B4510
{
    u8 unk00[0x60];
    u8 unk60;
} FieldState602B4510;

void func_002B4510(void* object)
{
    FieldState602B4510* state = (FieldState602B4510*)object;
    state->unk60 = 4;
}

s32 func_002B4520(void* object)
{
    return 14;
}

void func_002B4530(void* object)
{
}

void func_002B4540(void* object)
{
    func_121E80(D_001B6620, object);
}

void func_002B4560(void* object)
{
}

void func_002B4570(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/packet_drawer", func_002B4580);

/** @brief Construct the transform with its words cleared. */
FieldPacketDrawerTransform::FieldPacketDrawerTransform()
{
    unkb0 = unkb4 = unkb8 = 0;
    unkb4 = 0;
    unkb8 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/packet_drawer", func_002B4680);

/** @brief Release the packet. */
FieldPacketBuilder::~FieldPacketBuilder()
{
    if (gs_packet != 0)
    {
        delete gs_packet;
        gs_packet = 0;
    }
}

FieldResetState24* func_002B47D0(FieldResetState24* object)
{
    object->unk24 = D_173E50;
    object->unk00 = 0;
    FieldResetState24* result = object;
    object->unk14 = 0;
    object->unk18 = 0;
    object->unk1c = 0;
    object->unk20 = 0;
    object->unk10 = 0;
    object->unk0e = 0;
    object->unk0c = 0;
    object->unk04 = 0;
    object->unk08 = 0;
    return result;
}

void func_002B4810(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/packet_drawer", func_002B4820);
