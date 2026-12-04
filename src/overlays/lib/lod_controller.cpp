#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/skin_vu0.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/light_glare.h"
#include "main/resident_data.h"
#include "overlays/lib/model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "ee.h"
#include "clamp.h"
#include "gs.h"
#include "vu0.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/grid_emission.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/morph_vu0.h"
#include "overlays/lib/bounding_sphere_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "main/object_list.h"
#include "overlays/lib/link_vu0.h"
#include "overlays/lib/particle_step_vu0.h"

/**
 * @brief Add three components to a copied vector, preserving the fourth.
 * @param value Vector to copy.
 * @param offset Components to add.
 * @return Offset vector with the original fourth component.
 */
static inline FieldVec4B lib_lod_add_position_offset(const FieldVec4B& value, const FieldVec4A& offset)
{
    FieldVec4B result(value);
    return result.add(offset);
}

/**
 * @brief Forward an aligned vector to the inherited position setter.
 * @param object Controller receiver.
 * @param position New position.
 */
static inline void lib_lod_set_position(LibLodController* object, const FieldVec4B& position)
{
    object->copy_translation(reinterpret_cast<const LibVector4*>(&position));
}

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}

/** @brief Destroy the object. */
LibClass177940::~LibClass177940()
{
}

/**
 * @brief Report the list kind used when registration requests the default.
 * @return Thirteen.
 */
s32 LibClass177940::get_default_list_kind()
{
    return 13;
}

/** @brief Draw the renderer's frame and wait for its packets, between two calls on the resident sound. */
void LibClass177940::update()
{
    renderer->func_004D2C70();
    frame_start_time = TIMER0_COUNT;
    resident_sound_update(resident_system_get_sound(resident_get_system()), 1);
    renderer->func_004D44D0(0);
    resident_sync_gs_path(g_input_system, 0, 0);
    resident_sound_wake_stream(resident_system_get_sound(resident_get_system()));
}

/** @brief Destroy the controller and its inherited transform state. */
LibLodController::~LibLodController()
{
}

/**
 * @brief Return the level-selection controller's kind identifier.
 * @return Kind nine.
 */
s32 LibLodController::get_default_list_kind()
{
    return 9;
}

/**
 * @brief Copy level-selection state and inherited transform state.
 * @param source Source controller.
 */
void LibLodController::copy_state(const LibLodController* source)
{
    s32 index;
    position_offset_applied = source->position_offset_applied;
    object_count = source->object_count;

    for (index = 0; index < LIB_LOD_LEVEL_CAPACITY; index++)
    {
        level_boundaries[index] = source->level_boundaries[index];
        range_minimums[index] = source->range_minimums[index];
        range_maximums[index] = source->range_maximums[index];
    }

    level_count = source->level_count;
    active_level = source->active_level;
    display_manager = source->display_manager;

    for (index = 0; index < LIB_LOD_OBJECT_CAPACITY; index++)
    {
        objects[index] = source->objects[index];
    }

    position_offset = source->position_offset;
    LibTransform::copy_offset_transform_state(source);
}

/** @brief Show the objects of the level the camera distance falls in and hide the previous level's. */
void LibLodController::update()
{
    LibCamera* camera = static_cast<LibCamera*>(static_cast<LibDisplayManager*>(display_manager)->current_display);

    if (camera == 0)
    {
        return;
    }

    LibVector4 view;
    vu0_start_microprogram_1f0_vf5_vf8(&camera->view_matrix);
    vu0_start_microprogram_1b0_vf5(&translation);
    vu0_wait_microprogram();
    vu0_read_vf6(&view);
    float distance;

    if (view.z <= 1.0f)
    {
        distance = 8.0f;
    }
    else
    {
        distance = 640.0f / view.z;
    }

    s32 level = 0;

    for (s32 index = 0; index < level_count; index++)
    {
        if (range_minimums[index] <= distance && !(range_maximums[index] <= distance))
        {
            level = index;
            break;
        }
    }

    if (active_level != level)
    {
        if (active_level >= 0)
        {
            for (s32 index = level_boundaries[active_level]; index < level_boundaries[active_level + 1]; index++)
            {
                if (index >= object_count)
                {
                    break;
                }

                LibTransformOwner* object = static_cast<LibTransformOwner*>(objects[index]);
            object->draw_flags |= LIB_DRAW_FLAG_0008;
            }
        }

        for (s32 index = level_boundaries[level]; index < level_boundaries[level + 1]; index++)
        {
            if (index >= object_count)
            {
                break;
            }

            LibTransformOwner* object = static_cast<LibTransformOwner*>(objects[index]);
            object->draw_flags &= ~LIB_DRAW_FLAG_0008;
        }
    }

    active_level = level;
}

/**
 * @brief Append a handle when the collection has fewer than sixty-four entries.
 * @param collection Destination collection.
 * @param object Handle to append.
 */
void lib_append_entry_handle(LibEntryHandleCollection* collection, void* object)
{
    if (collection->object_count < LIB_LOD_OBJECT_CAPACITY)
    {
        collection->objects[collection->object_count++] = object;
    }
}

/**
 * @brief Store and apply an offset to the controller's position.
 * @param offset Position offset.
 */
void LibLodController::apply_position_offset(const FieldVec4A& offset)
{
    position_offset = offset;
    lib_lod_set_position(this, lib_lod_add_position_offset(*reinterpret_cast<const FieldVec4B*>(&translation), offset));
    position_offset_applied = 1;
}

/** @brief Initialize the controller's offset flag, object count, and selected level. */
LibLodController::LibLodController()
{
    type_id = 6;
    position_offset_applied = 0;
    object_count = 0;
    active_level = -1;
}
