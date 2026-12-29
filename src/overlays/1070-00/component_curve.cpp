#include "include_asm.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_resources.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_spline_controller_cpp_name[];

/**
 * @brief Compute the curve's natural cubic spline coefficients into each point's z.
 *
 * The system is tridiagonal, so one forward pass eliminates the lower diagonal and one backward pass solves it.
 */
void FieldComponentCurve::build_spline()
{
    s32 count = this->count;
    float* widths = new (67, g_spline_controller_cpp_name) float[count * 2];
    float* diagonal = widths + count;

    points[0].z = 0.0f;
    points[count - 1].z = 0.0f;

    for (s32 i = 0; i < count - 1; i++)
    {
        widths[i] = points[i + 1].x - points[i].x;
        diagonal[i + 1] = (points[i + 1].y - points[i].y) / widths[i];
    }

    points[1].z = diagonal[2] - diagonal[1] - widths[0] * points[0].z;
    diagonal[1] = 2.0f * (points[2].x - points[0].x);

    for (s32 i = 1; i < count - 2; i++)
    {
        float ratio = widths[i] / diagonal[i];
        points[i + 1].z = diagonal[i + 2] - diagonal[i + 1] - points[i].z * ratio;
        diagonal[i + 1] = 2.0f * (points[i + 2].x - points[i].x) - widths[i] * ratio;
    }

    points[count - 2].z -= widths[count - 2] * points[count - 1].z;

    for (s32 i = count - 2; i > 0; i--)
    {
        points[i].z = (points[i].z - widths[i] * points[i + 1].z) / diagonal[i];
    }

    delete widths;
}

/**
 * @brief Evaluate the cubic curve using its neighboring stored points.
 * @param position Input position.
 * @return Curve value, or zero when fewer than two points are stored.
 */
float FieldComponentCurve::evaluate(float position)
{
    s32 count = this->count;

    if (count < 2)
    {
        return 0.0f;
    }

    s32 lower = 0;
    s32 upper = count - 1;

    while (lower < upper)
    {
        s32 middle = (s32)((float)(lower + upper) / 2.0f);

        if (points[middle].x < position)
        {
            lower = middle + 1;
        }
        else
        {
            upper = middle;
        }
    }

    if (lower > 0)
    {
        lower--;
    }

    FieldVec4B* point = &points[lower];
    float delta = position - point->x;
    float width = point[1].x - point->x;
    return point->y + delta * ((point[1].y - point->y) / width - width * (2.0f * point->z + point[1].z) +
                              delta * (3.0f * point->z + delta * (point[1].z - point->z) / width));
}

/**
 * @brief Append a component pair to the preallocated curve array.
 * @param first First component.
 * @param second Second component.
 * @return Index of the appended point.
 */
s32 FieldComponentCurve::add_point(float first, float second)
{
    points[count] = FieldVec4A(first, second, 0.0f, 1.0f);
    count++;
    return count - 1;
}
