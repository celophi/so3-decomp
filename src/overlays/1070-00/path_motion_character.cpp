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
#include "overlays/1067-00/item_use.h"
#include "overlays/lib/system_settings.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_move_character_controller_cpp_name[];

extern const char g_controllerpool_h_name_4[];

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

FieldPooledHermiteVectorTrack* field_take_hermite_vector_track(LibTrackPool<FieldPooledHermiteVectorTrack>* pool);

extern LibTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;

/**
 * @brief Replace the track, keeping the keys still ahead of the track time when asked to.
 * @param first Start position.
 * @param reuse Nonzero to carry the keys after the current time over to the new track.
 */
void FieldActorMotionTrack::rebuild(const float* first, s32 reuse)
{
    bool rebuilt = false;

    if (reuse && track)
    {
        s16 count = track->get_key_count();

        if (count > 1)
        {
            if (time < end_time - 1.0f)
            {
                float key;
                FieldVec4B value;
                FieldVec4B tangent_in;
                FieldVec4B tangent_out;
                s16 start;

                for (start = 0; start < count; start++)
                {
                    track->read_key(start, &key, &value, 0, 0);

                    if (!(key < time))
                    {
                        break;
                    }
                }

                s32 i;
                s32 remaining = (s16)(count - start);

                if (remaining > 0)
                {
                    rebuilt = true;
                    FieldMotionKeyNode* nodes = new (134, g_move_character_controller_cpp_name) FieldMotionKeyNode[remaining];

                    if (!nodes)
                    {
                        return;
                    }

                    FieldMotionKeyNode* node = nodes;

                    for (i = start; i < count; i++, node++)
                    {
                        track->read_key(i, &key, &value, &tangent_in, &tangent_out);
                        key -= time;
                        node->value = reinterpret_cast<FieldVec4A&>(value);
                        node->in_tangent = reinterpret_cast<FieldVec4A&>(tangent_in);
                        node->out_tangent = reinterpret_cast<FieldVec4A&>(tangent_out);
                        node->key = key;
                    }

                    end_time = key;

                    if (track)
                    {
                        track->release_track();
                        track = 0;
                    }

                    track = field_take_hermite_vector_track(g_vector_curve_track_pool);

                    if (!track)
                    {
                        delete[] nodes;
                        return;
                    }

                    track->reset_cursor();
                    track->allocate_keys(remaining + (node_count + 1));
                    track->append_key(reinterpret_cast<const FieldVec4A*>(first), 0, 0, 0.0f);

                    for (s32 j = 0; j < remaining; j++)
                    {
                        FieldMotionKeyNode* entry = &nodes[j];

                        if (!(entry->key < 100.0f))
                        {
                            track->append_key(&entry->value, &entry->in_tangent, &entry->out_tangent, entry->key);
                        }
                    }

                    delete[] nodes;
                }
            }
        }
    }

    if (!rebuilt)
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

        LibListSentinel* node = sentinel.next;

        if (!node || &sentinel == node)
        {
            return;
        }

        track->append_key(reinterpret_cast<const FieldVec4A*>(first), 0, 0, 0.0f);
        end_time = 0.0f;
    }

    build_track(&end_time);
    time = 0.0f;
    cycles = 0;
    finished = 0;
    track->set_after_mode(repeat_mode);
}

FieldPooledHermiteTrack* field_take_hermite_track(LibTrackPool<FieldPooledHermiteTrack>* pool);

extern LibTrackPool<FieldPooledHermiteTrack>* g_float_curve_track_pool;

/**
 * @brief Build the scalar track and append the listed vectors.
 * @param key Running sort value, advanced by 100 for each node.
 */
void FieldActorMotionTrack::build_track(float* key)
{
    if (speed_track)
    {
        speed_track->release_track();
    }

    speed_track = field_take_hermite_track(g_float_curve_track_pool);

    if (!speed_track)
    {
        return;
    }

    speed_track->reset_cursor();
    speed_track->allocate_keys(node_count + 1);
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    if (!node || list == node)
    {
        return;
    }

    speed_track->append_float_curve_key(0.0f, static_cast<FieldMotionKeyNode*>(node)->key, 1.0f, 1.0f);

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        FieldMotionKeyNode* entry = static_cast<FieldMotionKeyNode*>(node);
        *key += 100.0f;
        track->append_key(&entry->value, &entry->in_tangent, &entry->out_tangent, *key);
        speed_track->append_float_curve_key(*key, entry->key, 1.0f, 1.0f);
        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/**
 * @brief Advance a track time.
 * @param time Time to update.
 * @param delta Amount to add.
 */
static inline void add_time(float& time, float delta)
{
    time += delta;
}

/**
 * @brief Rewind a track time.
 * @param time Time to update.
 * @param delta Amount to subtract.
 */
static inline void subtract_time(float& time, float delta)
{
    time -= delta;
}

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

/**
 * @brief Copy a vector into an output through its address.
 * @param output Vector to replace.
 * @param value Vector to copy.
 */
static inline void store_vector(FieldVec4B* output, const FieldVec4B& value)
{
    const FieldVec4B* source = &value;
    output->set(*source);
}

/**
 * @brief Step the output toward the track position, advancing the track time while the target is in reach.
 * @param output Current position; replaced by the step to take.
 * @param keep_height Zero to ignore the height difference.
 * @return True when a one-shot track finished.
 */
bool FieldActorMotionTrack::advance(FieldVec4B* output, s32 keep_height)
{
    if (!track || !speed_track)
    {
        store_vector(output, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        return true;
    }

    float ticks = g_frame_ticks;

    if (ticks == 0.0f)
    {
        store_vector(output, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        return false;
    }

    bool finished = false;
    float speed;
    FieldVec4B target;

    for (;;)
    {
        speed = speed_track->evaluate(time);
        target = track->evaluate(time);
        FieldVec4B delta = target;
        delta -= *output;

        if (!keep_height)
        {
            delta.y = 0.0f;
        }

        float distance = vector_length(delta);
        float scale = speed > 1.0f ? speed : 1.0f;
        float factor = move_speed > 0.75f ? move_speed : 0.75f;

        scale *= factor;
        float seconds = g_frame_seconds;
        scale *= 2.5f * (138.8889f * seconds);

        if (!(distance <= scale))
        {
            break;
        }

        if (this->finished)
        {
            subtract_time(time, g_frame_ticks);

            if (time <= 0.0f)
            {
                time += g_frame_ticks;
                this->finished = 0;
                cycles++;
            }
        }
        else
        {
            add_time(time, g_frame_ticks);

            if (!(time < end_time))
            {
                time = end_time;

                if (repeat_mode == LIB_TRACK_END_EXTEND_SEGMENT)
                {
                    target = track->evaluate(end_time);
                    finished = true;
                    cycles++;
                    clear();
                    break;
                }

                if (repeat_mode == LIB_TRACK_END_CYCLE_TO_FIRST)
                {
                    time -= end_time;
                    cycles++;
                }
                else if (repeat_mode == LIB_TRACK_END_PING_PONG)
                {
                    time -= 1.0f;
                    this->finished = 1;
                    cycles++;
                }
            }
        }
    }

    target -= *output;

    if (!keep_height)
    {
        target.y = 0.0f;
    }

    lib_normalize_vector3(&target.x);
    target *= speed;
    output->set(target);
    output->w = 1.0f;
    return finished;
}

/** @brief Forget the keys and the cached segment: no keys, no search position and cycle zero. */
void FieldPooledHermiteTrack::reset_cursor()
{
    key_count = 0;
    search_index = -1;
    cycle_count = 0;
    segment_lower = -1;
    segment_upper = -1;
}

/**
 * @brief Reset a float curve track taken from its pool.
 * @param track Track to reset.
 */
static inline void reset_pooled_track(FieldPooledHermiteTrack& track)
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
 * @brief Take a free float curve track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
FieldPooledHermiteTrack* field_take_hermite_track(LibTrackPool<FieldPooledHermiteTrack>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return take_free_track(pool, g_controllerpool_h_name_4);
}
