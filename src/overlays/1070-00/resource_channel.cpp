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
#include "overlays/1070-00/debug_lines.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_atr_manager_cpp_name[];

FieldShapeResource* FieldShapeChannel::get_shape()
{
    return this;
}

/** @brief Create the lines around the channel's shapes under the resident heap, hidden, and add them to the debug display. */
void FieldShapeChannel::create_shape_lines()
{
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->resident_heap);
    shape_lines = new (27, g_atr_manager_cpp_name) LibShapeLines(get_shape());

    if (shape_lines)
    {
        g_field_context_ref->context->debug_state->display->append_node(shape_lines, -1);
        shape_lines->visible = false;
    }

    resident_exchange_allocation_heap(heap);
}

/** @brief Release the shape lines, then destroy the inherited storage. */
FieldShapeChannel::~FieldShapeChannel()
{
    if (shape_lines)
    {
        shape_lines->release();
        shape_lines = 0;
    }
}

/** @brief Free the resource copy, then destroy the inherited storage. */
FieldBlobShapeChannel::~FieldBlobShapeChannel()
{
    if (blob_copy)
    {
        ::operator delete(blob_copy);
        blob_copy = 0;
    }
}

/** @brief Show the shape lines while their debug option is on, creating them first once there is shape data. */
void FieldBlobShapeChannel::update_channel()
{
    if (shape_lines)
    {
        shape_lines->visible = (shape_line_options() & 0x100) != 0;
    }
    else if (data)
    {
        create_shape_lines();
    }
}

/** Header of a shape resource blob; size is the whole blob in bytes. */
struct FieldShapeBlobHeader
{
    u32 unk00;
    u32 size;
};

/**
 * @brief Copy another channel's resource blob into new aligned storage and bind it.
 * @param other Source channel.
 */
void FieldBlobShapeChannel::copy_channel(FieldShapeChannel* other)
{
    u8* data = static_cast<FieldBlobShapeChannel*>(other)->source_blob;

    source_blob = data;

    FieldShapeBlobHeader* blob = reinterpret_cast<FieldShapeBlobHeader*>(RESIDENT_ALIGN_RESOURCE(data));

    blob_copy = static_cast<u8*>(lib_memalign(RESIDENT_RESOURCE_ALIGNMENT, blob->size));

    if (blob_copy)
    {
        memcpy(reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)), blob, blob->size);
        bind_shape_resource(this, reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)));
    }
}

/**
 * @brief Copy a resource blob into new aligned storage and bind it to the channel.
 * @param data Resource blob, aligned up to 0x80 bytes before use.
 * @return The bind result, or zero when the storage cannot be allocated.
 */
s32 FieldBlobShapeChannel::bind_blob(u8* data)
{
    source_blob = data;

    FieldShapeBlobHeader* blob = reinterpret_cast<FieldShapeBlobHeader*>(RESIDENT_ALIGN_RESOURCE(data));

    blob_copy = static_cast<u8*>(lib_memalign(RESIDENT_RESOURCE_ALIGNMENT, blob->size));

    if (!blob_copy)
    {
        return 0;
    }

    memcpy(reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)), blob, blob->size);
    return bind_shape_resource(this, reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)));
}
