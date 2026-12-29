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
#include "overlays/lib/link_system.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/text_transform.h"
#include "overlays/1067-00/button_wait.h"
#include "overlays/lib/scene.h"

// TODO: Lib's destructor is out of line elsewhere but inlined here, so it is only inline in this unit.
/** @brief Destroy the array and release both buffers. */
inline LibLinkNodeArray::~LibLinkNodeArray()
{
    delete[] unk24;
    delete[] unk28;
    delete[] unk2c;
}

/** @brief Destroy the link list. */
FieldDelayedLinkList::~FieldDelayedLinkList()
{
}

/** @brief Release the buffer's allocation. */
inline LibLinkNode::~LibLinkNode()
{
    if (links)
    {
        ::operator delete[](reinterpret_cast<u8*>(links) - 0x10);
    }
}

/**
 * @brief Report the list kind.
 * @return Five.
 */
s32 FieldDelayedLinkList::get_default_list_kind()
{
    return 5;
}

/** @brief Count the start delay down, then update the links. */
void FieldDelayedLinkList::update()
{
    float previous = delay;

    if (elapsed())
    {
        if (previous > 0.0f)
        {
            LibLinkNodeArray::reset_links_from_transforms();
        }

        LibLinkNodeArray::update();
    }
}
