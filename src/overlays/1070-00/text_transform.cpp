#include "include_asm.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene_objects.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/camera_context.h"
#include "main/sound.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/lib/color_fade.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/cequip/cequip.h"
#include "overlays/cstatus/text.h"
#include "overlays/cskill/text.h"
#include "overlays/citem/citem.h"
#include "overlays/cconfig/config_controller.h"
#include "overlays/cmc/cmc.h"
#include "overlays/ctactics/ctactics.h"
#include "overlays/cshop/cshop.h"
#include "overlays/citemcreation/item_creation_state.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/text_marker.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "overlays/1067-00/status_damage.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/lib/depth_of_field.h"
#include "main/sound_set.h"
#include "main/utility.h"
#include "overlays/1067-00/row_containers.h"
#include "overlays/lib/widget_aggregate.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/1067-00/music_loader.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/field_sounds.h"
#include "sdk/main/libkernl_00121940.h"
#include "types.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

/** @brief Destroy the object. */
FieldExtraMatrixTransform::~FieldExtraMatrixTransform()
{
}

/**
 * @brief Multiply a transform's combined and base matrices by an extra matrix.
 * @param object Transform to update.
 * @param extra Extra matrix.
 */
static inline void apply_extra_matrix(LibTransform* object, const LibMatrix44Value* extra)
{
    LibMatrix44Value* transform = &object->transform;

    vu0_multiply_matrix(transform, transform, extra);
    vu0_multiply_matrix_vf5_vf8(&object->base_transform);
}

/** @brief Update the object transformation, then apply the enabled extra matrices to the base and combined matrices. */
void FieldExtraMatrixTransform::update_transform_matrix()
{
    u8 was_dirty = matrix_changed;

    LibTransform::update_transform_matrix();

    if (was_dirty == 0 && matrix_changed == 1)
    {
        if (mirror_enabled)
        {
            apply_extra_matrix(this, &mirror_matrix);
        }

        if (look_enabled)
        {
            apply_extra_matrix(this, &look_rotation);
        }
    }
}

/**
 * @brief Build the second extra matrix's rotation from three angles and mark the transform dirty.
 * @param angles Angles in radians about x, y and z.
 */
void FieldExtraMatrixTransform::set_look_rotation(const float* angles)
{
    FieldVec4B quaternion;

    lib_quaternion_from_euler(&quaternion, angles);
    vu0_start_microprogram_720_vf5(&quaternion);
    matrix_row_vector(look_rotation, 3).x = 0.0f;
    matrix_row_vector(look_rotation, 3).y = 0.0f;
    matrix_row_vector(look_rotation, 3).z = 0.0f;
    matrix_row_vector(look_rotation, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&look_rotation);
    look_enabled = 1;
    transform_dirty = 1;
}

/** @brief Initialize the transform and its two extra matrices. */
FieldExtraMatrixTransform::FieldExtraMatrixTransform()
{
    mirror_matrix.set_identity();
    look_rotation.set_identity();
    mirror_enabled = 0;
    look_enabled = 0;
    type_id = 0x4000;
}
