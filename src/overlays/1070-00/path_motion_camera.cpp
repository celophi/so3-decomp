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
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_spline_controller_h_name[];

extern const char g_spline_controller_h_name_2[];

extern const char g_controllerpool_h_name_3[];

extern const char g_move_camera_controller_cpp_name[];

/**
 * @brief Length of a vector's x, y and z.
 * @param v Vector to measure.
 * @return The length.
 */
static inline float vector_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

FieldPooledHermiteVectorTrack* field_take_hermite_vector_track(LibTrackPool<FieldPooledHermiteVectorTrack>* pool);

extern LibTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;

/** Keyed list node holding three vectors, with vtable D_15B8E0 in main data. */
class FieldMotionKeyNode : public FieldListObject
{
public:
    FieldMotionKeyNode()
    {
    }

    /** @brief Destroy the object. */
    virtual ~FieldMotionKeyNode();

    u8 unk14[0x0C];
    FieldVec4A value;
    FieldVec4A in_tangent;
    FieldVec4A out_tangent;
    float key;
};

/** @brief Destroy the node. */
FieldMotionKeyNode::~FieldMotionKeyNode()
{
}

/**
 * @brief Detach the object and queue it for release.
 */
void FieldListObject::queue_object_release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Forget the keys and the cached segment: no keys, no search position and cycle zero. */
void FieldHermiteVectorTrackBase::reset_cursor()
{
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
}

/**
 * @brief Reset a vector curve track taken from its pool.
 * @param track Track to reset.
 */
static inline void reset_pooled_track(FieldPooledHermiteVectorTrack& track)
{
    track.reset();
}

/**
 * @brief Take a free track like LibTrackPool::allocate, but reset it with the field track's own reset.
 * @param pool Pool to take from.
 * @param file Source file name for the report when there is no free track.
 * @return The track with its state reset, or null when every slot is used.
 */
template <class T> static inline T* take_free_track(LibTrackPool<T>* pool, const char* file)
{
    s32 index = pool->search_index;
    s32 track_count = pool->count;

    if (index >= track_count)
    {
        index = 0;
    }

    for (s32 i = 0; i < track_count; i++)
    {
        if (!((pool->slots.bits[(u32)index >> 6] >> (index & 0x3F)) & 1))
        {
            pool->search_index = index;
            reset_pooled_track(pool->items[index]);
            pool->slots.bits[(u32)index >> 6] |= 1LL << (index & 0x3F);
            return &pool->items[index];
        }

        if (++index >= track_count)
        {
            index = 0;
        }
    }

    debug_report_error(109, file, 0x41, track_count, 0, 0, 0);
    return 0;
}

/**
 * @brief Take a free vector curve track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
FieldPooledHermiteVectorTrack* field_take_hermite_vector_track(LibTrackPool<FieldPooledHermiteVectorTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return take_free_track(pool, g_controllerpool_h_name_3);
}

/**
 * @brief Give the track its timing curve points, duration and length, and start it from the beginning.
 * @param pairs Timing curve points between (0, 0) and (1, 1), kept by reference.
 * @param count Number of points.
 * @param duration Time the motion takes.
 * @param length Track length covered over the duration.
 */
void FieldCameraMotionTrack::set_timing(void* pairs, s32 count, float duration, float length)
{
    this->duration = duration;
    length_scale = length / duration;
    travelled = 0;
    track_key = 0;
    timing_count = count;
    timing_pairs = static_cast<FieldTimingPoint*>(pairs);
}

/** @brief Release the owned vector array and component allocation. */
void FieldCameraMotionTrack::release_timing()
{
    delete timing_curve;
    timing_curve = 0;
    ::operator delete(timing_pairs);
    timing_pairs = 0;
}

/**
 * @brief Build interpolation storage, then append the listed vectors.
 * @param key Running sort value updated for each node.
 */
void FieldCameraMotionTrack::build_track(float* key)
{
    if (timing_curve)
    {
        delete timing_curve;
        timing_curve = 0;
    }

    if (timing_pairs)
    {
        timing_curve = new (142, g_move_camera_controller_cpp_name) FieldComponentCurve;
        s32 capacity;
        FieldComponentCurve* array = timing_curve;

        if (!array)
        {
            debug_report_error(145, g_move_camera_controller_cpp_name, 0xA0DB, 0, 0, 0, 0);
            return;
        }

        if (!array)
        {
            return;
        }

        capacity = timing_count + 2;
        array->count = 0;
        delete[] array->points;
        array->points = 0;
        array->points = new (37, g_spline_controller_h_name_2) FieldVec4B[capacity];

        if (!array->points)
        {
            debug_report_error(40, g_spline_controller_h_name, 0xA11E, 0, 0, 0, 0);
        }

        timing_curve->add_point(0.0f, 0.0f);
        FieldTimingPoint* pair = timing_pairs;

        for (s32 i = 0; i < timing_count; i++, pair++)
        {
            timing_curve->add_point(pair->position, pair->value);
        }

        timing_curve->add_point(1.0f, 1.0f);
        timing_curve->build_spline();
    }

    FieldMotionTrack::build_track(key);
}

/**
 * @brief Sample the track at a position along it.
 * @param position Position along the track.
 * @return Sampled vector, or zero without a track.
 */
FieldVec4A FieldCameraMotionTrack::sample_at_distance(float position)
{
    if (!track)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float target = position * length_scale;
    float span = track->get_span();
    float step = span / duration / 50.0f;

    step = target - travelled >= 0.0f ? step : -step;

    FieldVec4A current = track->evaluate(track_key);
    FieldVec4B previous = current;

    for (;;)
    {
        if (step > 0.0f)
        {
            track_key += step;

            if (!(track_key < span))
            {
                track_key = span - 1e-4f;
                break;
            }

            reinterpret_cast<FieldVec4B&>(current) = track->evaluate(track_key);
            FieldVec4B delta;
            delta = reinterpret_cast<FieldVec4B&>(current) - previous;
            float distance = travelled + vector_length(delta);

            if (!(distance <= target))
            {
                track_key -= step;
                break;
            }

            travelled = distance;
            previous = current;
        }
        else
        {
            track_key += step;

            if (track_key <= 0.0f)
            {
                track_key = 0.0f;
                break;
            }

            reinterpret_cast<FieldVec4B&>(current) = track->evaluate(track_key);
            FieldVec4B delta;
            delta = reinterpret_cast<FieldVec4B&>(current) - previous;
            float distance = travelled - vector_length(delta);

            if (distance < target)
            {
                track_key -= step;
                break;
            }

            travelled = distance;
            previous = current;
        }
    }

    return track->evaluate(track_key);
}

/**
 * @brief Advance by one step or one frame and sample the track.
 * @param output Sampled vector; while stepping it also holds the current position.
 * @param unused Passed on to the base handler.
 * @return True when the motion finished.
 */
bool FieldCameraMotionTrack::advance(FieldVec4B* output, s32 unused)
{
    if (!track)
    {
        return false;
    }

    if (this->approach_steps > 0.0f)
    {
        float key;
        FieldVec4B start;
        track->read_key(0, &key, &start, 0, 0);

        FieldVec4B direction = start - *output;
        direction.w = 1.0f;
        lib_normalize4(&direction.x);
        direction *= approach_step_length * approach_steps;

        *output = start - direction;
        output->w = 1.0f;
        approach_steps -= g_frame_ticks;
        return false;
    }

    bool finished = false;

    if (timing_curve)
    {
        time += g_frame_ticks;

        if (!(time < duration))
        {
            finished = true;
            cycles++;
        }

        float t = timing_curve->evaluate(time / duration);
        *output = sample_at_distance(duration * t);
        output->w = 1.0f;

        if (finished)
        {
            clear();
        }
    }
    else
    {
        finished = FieldMotionTrack::advance(output, unused);
    }

    return finished;
}

/**
 * @brief Subtract a point's x, y and z from a vector in place.
 * @param v Vector to update.
 * @param p Point to subtract.
 * @return A copy of the updated vector.
 */
static inline FieldVec4B subtract_point_xyz(FieldVec4B& v, const float* p)
{
    v.x -= p[0];
    v.y -= p[1];
    v.z -= p[2];
    return v;
}

/**
 * @brief Subtract a point's x, y and z from a vector in place.
 * @param v Vector to update.
 * @param p Point to subtract.
 * @return A copy of the updated vector.
 */
static inline FieldVec4B subtract_point(FieldVec4B& v, const float* p)
{
    subtract_point_xyz(v, p);
    return v;
}

/**
 * @brief Replace the track, then split the distance from the first key to the start into steps.
 * @param first Start position.
 * @param reuse Unused.
 */
void FieldCameraMotionTrack::rebuild(const float* first, s32 reuse)
{
    if (track)
    {
        track->release_track();
        track = 0;
    }

    track = field_take_hermite_vector_track(g_vector_curve_track_pool);

    if (!track)
    {
        return;
    }

    track->reset_cursor();
    track->allocate_keys(node_count + 1);
    time = 0.0f;
    cycles = 0;
    finished = 0;
    track->set_after_mode(repeat_mode);
    end_time = 0.0f;
    build_track(&end_time);

    FieldVec4B start;
    track->read_key(0, 0, &start, 0, 0);
    subtract_point(start, first);
    float length = vector_length(start);

    if (length > length_scale)
    {
        float steps = (s32)(length / length_scale);
        approach_steps = steps;
        approach_step_length = length / steps;
    }
    else
    {
        approach_steps = -1.0f;
    }
}
