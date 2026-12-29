#include "include_asm.h"
#include "ee.h"
#include "vu0.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/heap_probe.h"
#include "main/resident_data.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/lights.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/eased_value.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/text_transform.h"
#include "overlays/1067-00/button_wait.h"
#include "overlays/lib/scene.h"

/** @brief Delete the object through its virtual destructor. */
void FieldEasedValue::release()
{
    delete this;
}

/**
 * @brief Report the list kind this object goes in.
 * @return Always 4.
 */
s32 FieldEasedValue::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Start a transition.
 * @param start Value at the start of the transition.
 * @param target Value at the end of the transition.
 * @param duration Transition length in frame ticks.
 */
void FieldEasedValue::start(float start, float target, float duration)
{
    this->target = target;
    origin = start;
    range = this->target - origin;
    this->duration = duration;
    elapsed = 0.0f;
    value = 1.0f;
    running = 1;
    finished = 0;
}

/** @brief Advance the transition while it runs, easing the value along the curve. */
void FieldEasedValue::update()
{
    if (running && !finished)
    {
        elapsed += g_frame_ticks;

        if (elapsed >= duration)
        {
            value = target;
            finished = 1;
        }
        else
        {
            value = origin + range * (&curve())->evaluate(elapsed / duration);
        }
    }
}
