#include "include_asm.h"
#include "overlays/1070-00/text_00294DA0.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/1070-00/text_002B4F20.h"
#include "ee.h"
#include "vu0.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/particle_history.h"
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
#include "overlays/lib/grid_cells.h"
#include "overlays/lib/lights.h"

/** Observed context prefix containing its control byte at offset 7. */
struct FieldByteState07
{
    u8 unk00[7];
    u8 unk07;
};

/** Bit view of the context control byte at offset 0xDD. */
struct FieldFlagsDD
{
    u8 bits0_5 : 6;
    u8 bit6 : 1;
    u8 bit7 : 1;
};

extern FieldContextRef* D_001B64B0;

void* func_10E3B0();

void* func_101570(void* value);

FieldByteState07* func_101720(void* value, s32 index);

void FieldClass172110::func_slot10()
{
    delete this;
}

s32 FieldClass172110::func_slot0c()
{
    return 4;
}

FieldClass172110::~FieldClass172110()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/button_wait", func_slot0c__16FieldClass172110FPv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/button_wait", func_slot14__16FieldClass172110Fv);

void func_00296190(FieldValueFlagState18* object, s32 value)
{
    object->unk18 = value;
    object->unk25_0 = 0;
    ((FieldFlagsDD*)&D_001B64B0->context->unkdd)->bit6 = 1;
}

FieldClass172110::FieldClass172110()
{
    unk24 = 0;
    unk20 = 60.0f;
    unk25_1 = 0;
    unk25_0 = 0;
    FieldByteState07* state = func_101720(func_101570(func_10E3B0()), 4);
    s32 flags = state->unk07;
    flags &= ~4;
    state->unk07 = flags;
}
