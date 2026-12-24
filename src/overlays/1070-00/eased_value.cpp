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

extern float D_001B66B4;

void FieldClass172140::func_slot10()
{
    delete this;
}

s32 FieldClass172140::func_slot0c()
{
    return 4;
}

void FieldClass172140::func_00296310(float first, float second, float third)
{
    unk20 = second;
    unk24 = first;
    unk28 = unk20 - unk24;
    unk2c = third;
    unk30 = 0.0f;
    unk34 = 1.0f;
    unk38_0 = 1;
    unk38_1 = 0;
}

void FieldClass172140::func_slot14()
{
    if (unk38_0 && !unk38_1)
    {
        unk30 += D_001B66B4;

        if (!(unk30 < unk2c))
        {
            unk34 = unk20;
            unk38_1 = 1;
        }
        else
        {
            unk34 = unk24 + unk28 * func_002166F0(&curve, unk30 / unk2c);
        }
    }
}
