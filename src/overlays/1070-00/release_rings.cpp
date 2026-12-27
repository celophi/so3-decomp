#include "include_asm.h"
#include "overlays/1067-00/shape_channel.h"
#include "types.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/field_duration.h"
#include "main/resident_data.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_save.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/string_label.h"
#include "overlays/1067-00/grid_marker.h"
#include "main/system.h"
#include "main/object.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/text_marker.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/draw_widget.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/list_indicator_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "main/sound.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/experience_table.h"
#include "overlays/1067-00/hp_mp_gauge.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/selection_widgets.h"
#include "overlays/lib/character.h"
#include "overlays/lib/marker.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/menu_controller.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/map_object.h"
#include "overlays/1067-00/release_rings.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/palette_blend_channel.h"
#include "angle.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/1067-00/shadow_object.h"
#include "ee.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/track_actor.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "clamp.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/glow.h"
#include "overlays/lib/color_fade.h"
#include "main/entry_table.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/resource_widgets.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/tooltip_frame.h"
#include "gs.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/lib/counted_list.h"

inline FieldGsRegisterTransform::~FieldGsRegisterTransform()
{
}

/**
 * @brief Add the object's GS register writes to a packet; this class adds none.
 * @param packet Packet to append to.
 */
void FieldGsRegisterTransform::add_gs_registers(ResidentPacket* packet)
{
}

/** @brief Release or delete up to six queued objects. */
void FieldReleaseRings::update()
{
    release_queued(1);
}

/**
 * @brief Report the queue's list kind.
 * @return Always 8.
 */
s32 FieldReleaseRings::get_default_list_kind()
{
    return 8;
}

/**
 * @brief Release and delete the queued objects: at most six in all when limited, otherwise every one, draining the
 *        resident release queues after each.
 * @param limited Nonzero stops after six objects.
 */
void FieldReleaseRings::release_queued(s32 limited)
{
    s8 count = 0;

    if (rings_pending(this))
    {
        FlushCache(0);
    }

    for (;;)
    {
        s32 next = ring_next(release_read);

        if (next == release_write)
        {
            break;
        }

        void** slot = &releases[next];
        static_cast<FieldReleaseEntry*>(*slot)->unload(0);
        *slot = 0;
        release_read = next;

        if (limited)
        {
            if (++count >= 6)
            {
                return;
            }
        }
        else
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    }

    for (;;)
    {
        s32 next = ring_next(delete_read);

        if (next == delete_write)
        {
            break;
        }

        FieldListObject** slot = &deletes[next];
        delete *slot;

        *slot = 0;
        delete_read = next;
        delete_count--;

        if (limited)
        {
            if (++count >= 6)
            {
                return;
            }
        }
        else
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    }
}

/**
 * @brief Test whether the release ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool release_full(const FieldReleaseRings* rings)
{
    return rings->release_read == rings->release_write;
}

/**
 * @brief Queue an object to be released.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 field_release_queue_push(void* queue, void* object)
{
    FieldReleaseRings* rings = static_cast<FieldReleaseRings*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (release_full(rings))
    {
        return 0;
    }

    rings->releases[rings->release_write++] = object;

    if (rings->release_write >= RELEASE_RING_SIZE)
    {
        rings->release_write = 0;
    }

    return 1;
}

/**
 * @brief Test whether the delete ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool delete_full(const FieldReleaseRings* rings)
{
    return rings->delete_read == rings->delete_write;
}

/**
 * @brief Queue an object to be deleted.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 append_to_ring(void* queue, void* object)
{
    FieldReleaseRings* rings = static_cast<FieldReleaseRings*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (delete_full(rings))
    {
        return 0;
    }

    rings->deletes[rings->delete_write++] = static_cast<FieldListObject*>(object);

    if (rings->delete_write >= RELEASE_RING_SIZE)
    {
        rings->delete_write = 0;
    }

    rings->delete_count++;
    return 1;
}

/** @brief Delete and release everything still queued, then destroy the queue. */
FieldReleaseRings::~FieldReleaseRings()
{
    release_queued(0);
}

/** @brief Start both rings empty. */
FieldReleaseRings::FieldReleaseRings()
{
    delete_write = 1;
    delete_read = 0;
    release_write = 1;
    release_read = 0;
    delete_count = 0;
}
