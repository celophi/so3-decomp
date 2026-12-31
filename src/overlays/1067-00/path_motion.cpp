#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/NPCCharacter.h"
#include "overlays/1067-00/path_motion.h"

extern LibTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;

extern LibTrackPool<FieldPooledHermiteTrack>* g_float_curve_track_pool;

FieldPooledHermiteTrack* field_take_hermite_track(LibTrackPool<FieldPooledHermiteTrack>* pool);

FieldPooledHermiteVectorTrack* field_take_hermite_vector_track(LibTrackPool<FieldPooledHermiteVectorTrack>* pool);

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

// TODO: Mirrors FieldVec4B's subtract and -= for a float pointer; both discarded copies need the two levels.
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

/** @brief Rebuild both tracks from the saved keys, then free the saved keys. */
void FieldActorMotionTrack::restore_keys()
{
    if (!keys_saved)
    {
        return;
    }

    keys_saved = 0;

    if (!saved_keys)
    {
        return;
    }

    track = field_take_hermite_vector_track(g_vector_curve_track_pool);

    if (!track)
    {
        return;
    }

    track->reset_cursor();
    track->allocate_keys(saved_key_count);
    speed_track = field_take_hermite_track(g_float_curve_track_pool);

    if (!speed_track)
    {
        return;
    }

    speed_track->reset_cursor();
    speed_track->allocate_keys(saved_key_count);

    for (s32 i = 0; i < saved_key_count; i++)
    {
        FieldSavedMotionKey* saved = &saved_keys[i];
        track->append_key(reinterpret_cast<const FieldVec4A*>(&saved->value), reinterpret_cast<const FieldVec4A*>(&saved->in_tangent),
                             reinterpret_cast<const FieldVec4A*>(&saved->out_tangent), saved->key);
        speed_track->append_float_curve_key(saved->key, saved->speed, 1.0f, 1.0f);
    }

    delete[] saved_keys;
    saved_keys = 0;
}

/**
 * @brief Save both tracks' keys, then release both tracks.
 * @param position Owner position; unused.
 */
void FieldActorMotionTrack::save_keys(const FieldVec4A* position)
{
    if (keys_saved)
    {
        return;
    }

    release_nodes();
    delete[] saved_keys;
    saved_keys = 0;

    if (!track)
    {
        return;
    }

    s16 count = track->get_key_count();

    if (count > 0)
    {
        keys_saved = 1;
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
        saved_keys = new (0) FieldSavedMotionKey[count];
        resident_exchange_allocation_heap(heap);

        if (saved_keys)
        {
            for (s32 i = 0; i < count; i++)
            {
                float key;
                float scalar;
                FieldVec4B value;
                FieldVec4B first;
                FieldVec4B second;
                track->read_key(i, &key, &value, &first, &second);
                FieldSavedMotionKey* saved = &saved_keys[i];
                value.w = 1.0f;
                saved->value.set(value);
                saved->in_tangent.set(first);
                saved->out_tangent.set(second);
                saved->key = key;
                speed_track->read_key(i, &key, &scalar, 0, 0);
                saved->speed = scalar;
            }

            time += g_frame_ticks;
        }
        else
        {
            count = 0;
        }
    }

    saved_key_count = count;

    if (track)
    {
        track->release_track();
        track = 0;
    }

    if (speed_track)
    {
        speed_track->release_track();
        speed_track = 0;
    }
}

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
                    FieldMotionKeyNode* nodes = new (0) FieldMotionKeyNode[remaining];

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

/** @brief Destroy the node. */
FieldMotionKeyNode::~FieldMotionKeyNode()
{
}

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

// TODO: The game reads the frame step before the track time in both of these, which only these helpers give me.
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
        scale *= 2.5f * (TRACK_WALK_SPEED * seconds);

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
                    time -= 0.01f;
                    target = track->evaluate(end_time);
                    finished = true;
                    cycles++;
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
 * @return The track with its state reset, or null when every slot is used.
 */
template <class T> static inline T* take_free_track(LibTrackPool<T>* pool)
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

    return take_free_track(pool);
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

    return take_free_track(pool);
}

/**
 * @brief Give the track its timing curve points, duration and length, and start it from the beginning.
 * @param points Timing curve points between (0, 0) and (1, 1); the track frees them.
 * @param count Number of points.
 * @param duration Time the motion takes.
 * @param length Track length covered over the duration.
 */
void FieldCameraMotionTrack::set_timing(FieldTimingPoint* points, s32 count, float duration, float length)
{
    this->duration = duration;
    length_scale = length / duration;
    travelled = 0;
    track_key = 0;
    timing_point_count = count;
    timing_points = points;
}

/** @brief Free the timing curve and its points. */
void FieldCameraMotionTrack::release_timing()
{
    delete timing_curve;
    timing_curve = 0;
    ::operator delete(timing_points);
    timing_points = 0;
}

/**
 * @brief Rebuild the timing curve from the timing points, framed by (0, 0) and (1, 1), then build the track.
 * @param key Running sort value, updated for each node.
 */
void FieldCameraMotionTrack::build_track(float* key)
{
    if (timing_curve)
    {
        delete timing_curve;
        timing_curve = 0;
    }

    if (timing_points)
    {
        timing_curve = new(0) FieldComponentCurve;

        if (!timing_curve)
        {
            return;
        }

        timing_curve->allocate_points(timing_point_count + 2);
        timing_curve->add_point(0.0f, 0.0f);
        FieldTimingPoint* point = timing_points;

        for (s32 i = 0; i < timing_point_count; i++, point++)
        {
            timing_curve->add_point(point->position, point->value);
        }

        timing_curve->add_point(1.0f, 1.0f);
        timing_curve->build_spline();
    }

    FieldMotionTrack::build_track(key);
}

// TODO: The game samples straight into a vector that it then assigns and subtracts like a FieldVec4B; I think the two
// vector classes were one type originally, so the casts stand in for that.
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

/**
 * @brief Advance the track time by one frame and sample the track.
 * @param output Sampled vector.
 * @param unused Unused; callers pass 0.
 * @return One when there is no track or a one-shot track finished, otherwise zero.
 */
bool FieldMotionTrack::advance(FieldVec4B* output, s32 unused)
{
    if (!track)
    {
        return true;
    }

    bool finished = false;

    if (this->finished)
    {
        time -= g_frame_ticks;

        if (time <= 0.0f)
        {
            time += 1.0f;
            this->finished = 0;
            cycles++;
        }
    }
    else
    {
        time += g_frame_ticks;

        if (!(time < end_time))
        {
            switch (repeat_mode)
            {
            case LIB_TRACK_END_EXTEND_SEGMENT:
                finished = true;
                time = end_time - 0.1f;
                cycles++;
                break;
            case LIB_TRACK_END_CYCLE_TO_FIRST:
                time -= end_time;
                cycles++;
                break;
            case LIB_TRACK_END_PING_PONG:
                time -= g_frame_ticks;
                this->finished = 1;
                cycles++;
                break;
            }
        }
    }

    *output = track->evaluate(time);

    if (finished)
    {
        clear();
    }

    return finished;
}

/**
 * @brief Append the listed vectors to the track and release their nodes.
 * @param key Running sort value updated for each node.
 */
void FieldMotionTrack::build_track(float* key)
{
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        FieldMotionKeyNode* entry = static_cast<FieldMotionKeyNode*>(node);
        *key += entry->key;
        track->append_key(&entry->value, &entry->in_tangent, &entry->out_tangent, *key);
        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/**
 * @brief Replace the track using the supplied initial component.
 * @param first Initial first component.
 * @param reuse Nonzero allows derived handlers to reuse existing track data.
 */
void FieldMotionTrack::rebuild(const float* first, s32 reuse)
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
    build_track(&end_time);
    time = 0.0f;
    cycles = 0;
    finished = 0;
    track->set_after_mode(repeat_mode);
}

/**
 * @brief Append a key to the list that build_track builds the track from.
 * @param position Point the track passes through.
 * @param in_tangent Direction the track arrives with.
 * @param out_tangent Direction the track leaves with.
 * @param key Frames from the previous key; for an actor, its move speed.
 */
void FieldMotionTrack::append(const FieldVec4A* position, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    FieldMotionKeyNode* node = new (0) FieldMotionKeyNode;
    node->value = *position;
    node->in_tangent = *in_tangent;
    node->out_tangent = *out_tangent;
    node->key = key;
    append_node(node, -1);
}

/** @brief Clear the listed nodes and release the owned track. */
void FieldMotionTrack::clear()
{
    release_nodes();

    if (track)
    {
        track->release_track();
        track = 0;
    }
}

/** @brief Release the owned track, then destroy the list. */
FieldMotionTrack::~FieldMotionTrack()
{
    clear();
}
