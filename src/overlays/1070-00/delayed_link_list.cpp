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

void func_428520(void* object);

void func_426AD0(void* object);

FieldClass172170::~FieldClass172170()
{
}

FieldClass173568::~FieldClass173568()
{
    if (unk0c)
    {
        func_100CB0(unk0c - 0x10);
    }
}

s32 func_00296570(void* object)
{
    return 5;
}

/**
 * @brief Advance an enabled countdown and report when it reaches zero.
 * @param delay Countdown to advance; a negative value disables it.
 * @return True when the countdown is active and has elapsed.
 */
static inline bool update_delay(float& delay)
{
    if (delay < 0.0f)
    {
        return false;
    }

    if (delay > 0.0f)
    {
        delay -= D_001B66B4;

        if (delay > 0.0f)
        {
            return false;
        }

        delay = 0.0f;
    }

    return true;
}

void func_00296580(FieldDelayState50* object)
{
    float previous = object->delay;

    if (update_delay(object->delay))
    {
        if (previous > 0.0f)
        {
            func_428520(object);
        }

        func_426AD0(object);
    }
}
