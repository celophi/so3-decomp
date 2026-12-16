#include "include_asm.h"
#include "main/resident_data.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/text_002DBC50.h"
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_002E1870.h"
#include "overlays/1067-00/field_runtime.h"

extern "C" FieldTrackPool<FieldClass159130>* g_vector_curve_track_pool;

extern "C" FieldTrackPool<FieldClass177C70>* g_float_curve_track_pool;

extern "C" FieldClass177C70* func_002DCAB0(FieldTrackPool<FieldClass177C70>* pool);

extern "C" FieldClass159130* func_002DCBD0(FieldTrackPool<FieldClass159130>* pool);

struct FieldReset2DCA70
{
    u8 unused_00[0x40];
    s32 value_40;
    u8 unused_44[4];
    s16 value_48;
    u8 unused_4a[2];
    s16 value_4c;
    s16 value_4e;
    s16 value_50;
};

struct FieldReset2DCA90
{
    u8 unused_00[0x18];
    s32 value_18;
    u8 unused_1c[4];
    s16 value_20;
    u8 unused_22[2];
    s16 value_24;
    s16 value_26;
    s16 value_28;
};

struct FieldFloatState2DCCF0
{
    u8 unused_00[0x90];
    float value_90;
    s32 value_94;
    float value_98;
    s32 value_9c;
    void* value_a0;
    s32 value_a4;
};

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
void FieldClass15B890::func_002DBC50()
{
    if (!unk9e_0)
    {
        return;
    }

    unk9e_0 = 0;

    if (!unk98)
    {
        return;
    }

    unk78 = func_002DCBD0(g_vector_curve_track_pool);

    if (!unk78)
    {
        return;
    }

    func_002DCA70(reinterpret_cast<FieldReset2DCA70*>(unk78));
    unk78->func_002B9320(unk9c);
    unk90 = func_002DCAB0(g_float_curve_track_pool);

    if (!unk90)
    {
        return;
    }

    func_002DCA90(reinterpret_cast<FieldReset2DCA90*>(unk90));
    unk90->func_001DFB70(unk9c);

    for (s32 i = 0; i < unk9c; i++)
    {
        FieldClass15B890Key* saved = &unk98[i];
        unk78->func_002BB970(reinterpret_cast<const FieldVec4A*>(&saved->value), reinterpret_cast<const FieldVec4A*>(&saved->first),
                             reinterpret_cast<const FieldVec4A*>(&saved->second), saved->key);
        unk90->append_float_curve_key(saved->key, saved->scalar, 1.0f, 1.0f);
    }

    delete[] unk98;
    unk98 = 0;
}

/**
 * @brief Save both tracks' keys, then release both tracks.
 * @param position Owner position; unused.
 */
void FieldClass15B890::func_002DBDC0(const FieldVec4A* position)
{
    if (unk9e_0)
    {
        return;
    }

    func_001DD730();
    delete[] unk98;
    unk98 = 0;

    if (!unk78)
    {
        return;
    }

    s16 count = unk78->func_002B8E00();

    if (count > 0)
    {
        unk9e_0 = 1;
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);
        unk98 = new (0) FieldClass15B890Key[count];
        resident_exchange_allocation_heap(heap);

        if (unk98)
        {
            for (s32 i = 0; i < count; i++)
            {
                float key;
                float scalar;
                FieldVec4B value;
                FieldVec4B first;
                FieldVec4B second;
                unk78->func_001DF2E0(i, &key, &value, &first, &second);
                FieldClass15B890Key* saved = &unk98[i];
                value.w = 1.0f;
                saved->value.set(value);
                saved->first.set(first);
                saved->second.set(second);
                saved->key = key;
                unk90->func_001DF2E0(i, &key, &scalar, 0, 0);
                saved->scalar = scalar;
            }

            unk7c += g_frame_ticks;
        }
        else
        {
            count = 0;
        }
    }

    unk9c = count;

    if (unk78)
    {
        unk78->func_001DF230();
        unk78 = 0;
    }

    if (unk90)
    {
        unk90->func_001DF230();
        unk90 = 0;
    }
}

/** Keyed list node holding three vectors, with vtable D_15B8E0 in main data. */
class FieldClass15B8E0 : public FieldListObject
{
public:
    FieldClass15B8E0()
    {
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass15B8E0();

    u8 unk14[0x0C];
    FieldVec4A first;
    FieldVec4A second;
    FieldVec4A third;
    float key;
};

/** @brief Destroy the node. */
FieldClass15B8E0::~FieldClass15B8E0()
{
}

/**
 * @brief Replace the track, keeping the keys still ahead of the track time when asked to.
 * @param first Start position.
 * @param reuse Nonzero to carry the keys after the current time over to the new track.
 */
void FieldClass15B890::func_002DD870(const float* first, s32 reuse)
{
    bool rebuilt = false;

    if (reuse && unk78)
    {
        s16 count = unk78->func_002B8E00();

        if (count > 1)
        {
            if (unk7c < unk80 - 1.0f)
            {
                float key;
                FieldVec4B value;
                FieldVec4B tangent_in;
                FieldVec4B tangent_out;
                s16 start;

                for (start = 0; start < count; start++)
                {
                    unk78->func_001DF2E0(start, &key, &value, 0, 0);

                    if (!(key < unk7c))
                    {
                        break;
                    }
                }

                s32 i;
                s32 remaining = (s16)(count - start);

                if (remaining > 0)
                {
                    rebuilt = true;
                    FieldClass15B8E0* nodes = new (0) FieldClass15B8E0[remaining];

                    if (!nodes)
                    {
                        return;
                    }

                    FieldClass15B8E0* node = nodes;

                    for (i = start; i < count; i++, node++)
                    {
                        unk78->func_001DF2E0(i, &key, &value, &tangent_in, &tangent_out);
                        key -= unk7c;
                        node->first = reinterpret_cast<FieldVec4A&>(value);
                        node->second = reinterpret_cast<FieldVec4A&>(tangent_in);
                        node->third = reinterpret_cast<FieldVec4A&>(tangent_out);
                        node->key = key;
                    }

                    unk80 = key;

                    if (unk78)
                    {
                        unk78->func_001DF230();
                        unk78 = 0;
                    }

                    unk78 = func_002DCBD0(g_vector_curve_track_pool);

                    if (!unk78)
                    {
                        delete[] nodes;
                        return;
                    }

                    func_002DCA70(reinterpret_cast<FieldReset2DCA70*>(unk78));
                    unk78->func_002B9320(remaining + (node_count + 1));
                    unk78->func_002BB970(reinterpret_cast<const FieldVec4A*>(first), 0, 0, 0.0f);

                    for (s32 j = 0; j < remaining; j++)
                    {
                        FieldClass15B8E0* entry = &nodes[j];

                        if (!(entry->key < 100.0f))
                        {
                            unk78->func_002BB970(&entry->first, &entry->second, &entry->third, entry->key);
                        }
                    }

                    delete[] nodes;
                }
            }
        }
    }

    if (!rebuilt)
    {
        if (unk78)
        {
            unk78->func_001DF230();
            unk78 = 0;
        }

        unk78 = func_002DCBD0(g_vector_curve_track_pool);

        if (!unk78)
        {
            return;
        }

        func_002DCA70(reinterpret_cast<FieldReset2DCA70*>(unk78));
        unk78->func_002B9320(node_count + 1);

        LibListSentinel* node = sentinel.next;

        if (!node || &sentinel == node)
        {
            return;
        }

        unk78->func_002BB970(reinterpret_cast<const FieldVec4A*>(first), 0, 0, 0.0f);
        unk80 = 0.0f;
    }

    func_002DD7B0(&unk80);
    unk7c = 0.0f;
    unk84 = 0;
    unk89_0 = 0;
    unk78->func_002B8D90(unk88);
}


/**
 * @brief Build the scalar track and append the listed vectors.
 * @param key Running sort value, advanced by 100 for each node.
 */
void FieldClass15B890::func_002DD7B0(float* key)
{
    if (unk90)
    {
        unk90->func_001DF230();
    }

    unk90 = func_002DCAB0(g_float_curve_track_pool);

    if (!unk90)
    {
        return;
    }

    func_002DCA90(reinterpret_cast<FieldReset2DCA90*>(unk90));
    unk90->func_001DFB70(node_count + 1);
    FieldClass150060* list = reinterpret_cast<FieldClass150060*>(&sentinel);
    FieldClass150060* current;
    FieldClass150060* node = list->unk08;

    if (!node || list == node)
    {
        return;
    }

    unk90->append_float_curve_key(0.0f, static_cast<FieldClass15B8E0*>(node)->key, 1.0f, 1.0f);

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        FieldClass15B8E0* entry = static_cast<FieldClass15B8E0*>(node);
        *key += 100.0f;
        unk78->func_002BB970(&entry->first, &entry->second, &entry->third, *key);
        unk90->append_float_curve_key(*key, entry->key, 1.0f, 1.0f);
        node = node->unk08;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->func_001DD7B0();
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
bool FieldClass15B890::func_002DD5F0(FieldVec4B* output, s32 keep_height)
{
    if (!unk78 || !unk90)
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
        speed = unk90->func_001E0380(unk7c);
        target = unk78->func_slot80(unk7c);
        FieldVec4B delta = target;
        delta -= *output;

        if (!keep_height)
        {
            delta.y = 0.0f;
        }

        float distance = vector_length(delta);
        float scale = speed > 1.0f ? speed : 1.0f;
        float factor = unk94 > 0.75f ? unk94 : 0.75f;

        scale *= factor;
        float seconds = g_frame_seconds;
        scale *= 2.5f * (138.8889f * seconds);

        if (!(distance <= scale))
        {
            break;
        }

        if (unk89_0)
        {
            subtract_time(unk7c, g_frame_ticks);

            if (unk7c <= 0.0f)
            {
                unk7c += g_frame_ticks;
                unk89_0 = 0;
                unk84++;
            }
        }
        else
        {
            add_time(unk7c, g_frame_ticks);

            if (!(unk7c < unk80))
            {
                unk7c = unk80;

                if (unk88 == 4)
                {
                    unk7c -= 0.01f;
                    target = unk78->func_slot80(unk80);
                    finished = true;
                    unk84++;
                    break;
                }

                if (unk88 == 2)
                {
                    unk7c -= unk80;
                    unk84++;
                }
                else if (unk88 == 3)
                {
                    unk7c -= 1.0f;
                    unk89_0 = 1;
                    unk84++;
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
 * @param object Object to release.
 */
void func_002DCA40(FieldListObject* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Reset a vector track's key cursor.
 * @param object Track to reset.
 */
void func_002DCA70(FieldReset2DCA70* object)
{
    object->value_48 = 0;
    object->value_4c = -1;
    object->value_40 = 0;
    object->value_4e = -1;
    object->value_50 = -1;
}

/**
 * @brief Reset a float track's key cursor.
 * @param object Track to reset.
 */
void func_002DCA90(FieldReset2DCA90* object)
{
    object->value_20 = 0;
    object->value_24 = -1;
    object->value_18 = 0;
    object->value_26 = -1;
    object->value_28 = -1;
}

/**
 * @brief Reset a float curve track taken from its pool.
 * @param track Track to reset.
 */
static inline void reset_pooled_track(FieldClass177C70& track)
{
    track.func_001DFAE0();
}

/**
 * @brief Reset a vector curve track taken from its pool.
 * @param track Track to reset.
 */
static inline void reset_pooled_track(FieldClass159130& track)
{
    track.func_002B8C50();
}

// TODO: The pool allocators only match at level 4, like lib's copies; they probably came from a level 4 file.
#pragma push
#pragma optimization_level 4

/**
 * @brief Take a free float curve track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
extern "C" FieldClass177C70* func_002DCAB0(FieldTrackPool<FieldClass177C70>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

/**
 * @brief Take a free vector curve track from a pool.
 * @param pool Pool to take from; may be null.
 * @return The track with its state reset, or null when there is no pool or every slot is used.
 */
extern "C" FieldClass159130* func_002DCBD0(FieldTrackPool<FieldClass159130>* pool)
{
    if (pool == 0)
    {
        return 0;
    }

    return pool->allocate();
}

#pragma pop

/**
 * @brief Store the timing and target values and clear the counters.
 * @param object Receiver to set up.
 * @param value_a0 Pointer stored at 0xA0.
 * @param value_a4 Value stored at 0xA4.
 * @param value_90 Duration.
 * @param value_98 Total, stored per unit of duration.
 */
void func_002DCCF0(FieldFloatState2DCCF0* object, void* value_a0, s32 value_a4, float value_90, float value_98)
{
    object->value_90 = value_90;
    object->value_98 = value_98 / value_90;
    object->value_9c = 0;
    object->value_94 = 0;
    object->value_a4 = value_a4;
    object->value_a0 = value_a0;
}

/** @brief Release the owned vector array and component allocation. */
void FieldClass15B900::func_002DCD20()
{
    delete unk8c;
    unk8c = 0;
    ::operator delete(unkA0);
    unkA0 = 0;
}

/**
 * @brief Build interpolation storage, then append the listed vectors.
 * @param key Running sort value updated for each node.
 */
void FieldClass15B900::func_002DD7B0(float* key)
{
    if (unk8c)
    {
        delete unk8c;
        unk8c = 0;
    }

    if (unkA0)
    {
        unk8c = new(0) FieldClass1514F8;
        s32 capacity;
        FieldClass1514F8* array = unk8c;

        if (!array)
        {
            return;
        }

        capacity = unkA4 + 2;
        array->unk00 = 0;
        delete[] array->unk04;
        array->unk04 = 0;
        array->unk04 = new(0) FieldVec4B[capacity];
        func_00272950(unk8c, 0.0f, 0.0f);
        FieldFloatPair8* pair = unkA0;

        for (s32 i = 0; i < unkA4; i++, pair++)
        {
            func_00272950(unk8c, pair->unk00, pair->unk04);
        }

        func_00272950(unk8c, 1.0f, 1.0f);
        func_002723E0(unk8c);
    }

    FieldClass15B950::func_002DD7B0(key);
}

// TODO: The game samples straight into a vector that it then assigns and subtracts like a FieldVec4B; I think the two
// vector classes were one type originally, so the casts stand in for that.
/**
 * @brief Sample the track at a position along it.
 * @param position Position along the track.
 * @return Sampled vector, or zero without a track.
 */
FieldVec4A FieldClass15B900::func_002DCEF0(float position)
{
    if (!unk78)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    float target = position * unk98;
    float span = unk78->func_002B8ED0();
    float step = span / unk90 / 50.0f;

    step = target - unk9c >= 0.0f ? step : -step;

    FieldVec4A current = unk78->func_slot80(unk94);
    FieldVec4B previous = current;

    for (;;)
    {
        if (step > 0.0f)
        {
            unk94 += step;

            if (!(unk94 < span))
            {
                unk94 = span - 1e-4f;
                break;
            }

            reinterpret_cast<FieldVec4B&>(current) = unk78->func_slot80(unk94);
            FieldVec4B delta;
            delta = reinterpret_cast<FieldVec4B&>(current) - previous;
            float distance = unk9c + vector_length(delta);

            if (!(distance <= target))
            {
                unk94 -= step;
                break;
            }

            unk9c = distance;
            previous = current;
        }
        else
        {
            unk94 += step;

            if (unk94 <= 0.0f)
            {
                unk94 = 0.0f;
                break;
            }

            reinterpret_cast<FieldVec4B&>(current) = unk78->func_slot80(unk94);
            FieldVec4B delta;
            delta = reinterpret_cast<FieldVec4B&>(current) - previous;
            float distance = unk9c - vector_length(delta);

            if (distance < target)
            {
                unk94 -= step;
                break;
            }

            unk9c = distance;
            previous = current;
        }
    }

    return unk78->func_slot80(unk94);
}

/**
 * @brief Advance by one step or one frame and sample the track.
 * @param output Sampled vector; while stepping it also holds the current position.
 * @param unused Passed on to the base handler.
 * @return True when the motion finished.
 */
bool FieldClass15B900::func_002DD5F0(FieldVec4B* output, s32 unused)
{
    if (!unk78)
    {
        return false;
    }

    if (unkA8 > 0.0f)
    {
        float key;
        FieldVec4B start;
        unk78->func_001DF2E0(0, &key, &start, 0, 0);

        FieldVec4B direction = start - *output;
        direction.w = 1.0f;
        func_004CF640(&direction.x);
        direction *= unkAC * unkA8;

        *output = start - direction;
        output->w = 1.0f;
        unkA8 -= g_frame_ticks;
        return false;
    }

    bool finished = false;

    if (unk8c)
    {
        unk7c += g_frame_ticks;

        if (!(unk7c < unk90))
        {
            finished = true;
            unk84++;
        }

        float t = func_00272820(unk8c, unk7c / unk90);
        *output = func_002DCEF0(unk90 * t);
        output->w = 1.0f;

        if (finished)
        {
            func_002DDA70();
        }
    }
    else
    {
        finished = FieldClass15B950::func_002DD5F0(output, unused);
    }

    return finished;
}

/**
 * @brief Replace the track, then split the distance from the first key to the start into steps.
 * @param first Start position.
 * @param reuse Unused.
 */
void FieldClass15B900::func_002DD870(const float* first, s32 reuse)
{
    if (unk78)
    {
        unk78->func_001DF230();
        unk78 = 0;
    }

    unk78 = func_002DCBD0(g_vector_curve_track_pool);

    if (!unk78)
    {
        return;
    }

    func_002DCA70(reinterpret_cast<FieldReset2DCA70*>(unk78));
    unk78->func_002B9320(node_count + 1);
    unk7c = 0.0f;
    unk84 = 0;
    unk89_0 = 0;
    unk78->func_002B8D90(unk88);
    unk80 = 0.0f;
    func_002DD7B0(&unk80);

    FieldVec4B start;
    unk78->func_001DF2E0(0, 0, &start, 0, 0);
    subtract_point(start, first);
    float length = vector_length(start);

    if (length > unk98)
    {
        float steps = (s32)(length / unk98);
        unkA8 = steps;
        unkAC = length / steps;
    }
    else
    {
        unkA8 = -1.0f;
    }
}

/**
 * @brief Advance the track time by one frame and sample the track.
 * @param output Sampled vector.
 * @param unused Unused; callers pass 0.
 * @return One when there is no track or a one-shot track finished, otherwise zero.
 */
bool FieldClass15B950::func_002DD5F0(FieldVec4B* output, s32 unused)
{
    if (!unk78)
    {
        return true;
    }

    bool finished = false;

    if (unk89_0)
    {
        unk7c -= g_frame_ticks;

        if (unk7c <= 0.0f)
        {
            unk7c += 1.0f;
            unk89_0 = 0;
            unk84++;
        }
    }
    else
    {
        unk7c += g_frame_ticks;

        if (!(unk7c < unk80))
        {
            switch (unk88)
            {
            case 4:
                finished = true;
                unk7c = unk80 - 0.1f;
                unk84++;
                break;
            case 2:
                unk7c -= unk80;
                unk84++;
                break;
            case 3:
                unk7c -= g_frame_ticks;
                unk89_0 = 1;
                unk84++;
                break;
            }
        }
    }

    *output = unk78->func_slot80(unk7c);

    if (finished)
    {
        func_002DDA70();
    }

    return finished;
}

/**
 * @brief Append the listed vectors to the track and release their nodes.
 * @param key Running sort value updated for each node.
 */
void FieldClass15B950::func_002DD7B0(float* key)
{
    FieldClass150060* list = reinterpret_cast<FieldClass150060*>(&sentinel);
    FieldClass150060* current;
    FieldClass150060* node = list->unk08;

    for (;;)
    {
        current = node;

        if (!node || list == node)
        {
            break;
        }

        FieldClass15B8E0* entry = static_cast<FieldClass15B8E0*>(node);
        *key += entry->key;
        unk78->func_002BB970(&entry->first, &entry->second, &entry->third, *key);
        node = node->unk08;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->func_001DD7B0();
    }
}

/**
 * @brief Replace the track using the supplied initial component.
 * @param first Initial first component.
 * @param reuse Nonzero allows derived handlers to reuse existing track data.
 */
void FieldClass15B950::func_002DD870(const float* first, s32 reuse)
{
    if (unk78)
    {
        unk78->func_001DF230();
        unk78 = 0;
    }

    unk78 = func_002DCBD0(g_vector_curve_track_pool);

    if (!unk78)
    {
        return;
    }

    func_002DCA70(reinterpret_cast<FieldReset2DCA70*>(unk78));
    unk78->func_002B9320(node_count + 1);

    LibListSentinel* node = sentinel.next;

    if (!node || &sentinel == node)
    {
        return;
    }

    unk78->func_002BB970(reinterpret_cast<const FieldVec4A*>(first), 0, 0, 0.0f);
    unk80 = 0.0f;
    func_002DD7B0(&unk80);
    unk7c = 0.0f;
    unk84 = 0;
    unk89_0 = 0;
    unk78->func_002B8D90(unk88);
}

/**
 * @brief Append a keyed node holding three vectors to the list.
 * @param list List to append to.
 * @param first First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
void func_002DD990(FieldClass15B950* list, const FieldVec4A* first, const FieldVec4A* second, const FieldVec4A* third,
                   float key)
{
    FieldClass15B8E0* node = new (0) FieldClass15B8E0;
    node->first = *first;
    node->second = *second;
    node->third = *third;
    node->key = key;
    list->append_node(node, -1);
}

/** @brief Clear the listed nodes and release the owned track. */
void FieldClass15B950::func_002DDA70()
{
    func_001DD730();

    if (unk78)
    {
        unk78->func_001DF230();
        unk78 = 0;
    }
}

/** @brief Release the owned track, then destroy the list. */
FieldClass15B950::~FieldClass15B950()
{
    func_002DDA70();
}

extern "C" u16 func_0040D930(const ItemCreationAllocationRecord* record, u32 index);

/**
 * @brief Decode a character's flags after validating the flags/experience checksum.
 * @param record Character record.
 * @return Flags, or five for an invalid checksum.
 */
static inline u32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ 0x7DE3F7E3;
}

/**
 * @brief Decode HP after validating its checksum.
 * @param record Character record.
 * @return HP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 checked_hp(LibCharacterRecord* record)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return 0;
    }

    return record->encoded_hp ^ 0x7DE3F7E3;
}

/**
 * @brief Decode maximum HP after validating its checksum.
 * @param record Character record.
 * @return Maximum HP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 checked_max_hp(LibCharacterRecord* record)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return 0;
    }

    return record->encoded_max_hp ^ 0x7DE3F7E3;
}

/**
 * @brief Decode MP after validating its checksum.
 * @param record Character record.
 * @return MP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 checked_mp(LibCharacterRecord* record)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return 0;
    }

    return record->encoded_mp ^ 0x7DE3F7E3;
}

/**
 * @brief Decode maximum MP after validating its checksum.
 * @param record Character record.
 * @return Maximum MP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 checked_max_mp(LibCharacterRecord* record)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return 0;
    }

    return record->encoded_max_mp ^ 0x7DE3F7E3;
}

/**
 * @brief Read the protected Fol amount from the system settings.
 * @param settings System settings.
 * @return Decoded Fol, or zero when the checksum is invalid.
 */
static inline s32 checked_counter(LibSystemSettings* settings)
{
    if (settings->checksum != (u16)lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->unk30 ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Decode a tactical skill state after validating the state checksum.
 * @param equipment Character equipment record.
 * @param index State index.
 * @return State, or zero for an invalid checksum.
 */
static inline s32 equipment_tactical_state(LibCharacterEquipment* equipment, s32 index)
{
    if (equipment->tactical_skill_states_checksum != func_002E18E0(equipment, equipment->encoded_tactical_skill_states, 7))
    {
        return 0;
    }

    return (s8)equipment->encoded_tactical_skill_states[index] ^ 0x77;
}

/**
 * @brief Read which characters an item is for.
 * @param allocation Item.
 * @return One bit per character.
 */
static inline u16 item_character_mask(ItemCreationAllocationRecord* allocation)
{
    return D_001B64F0[func_002E1870(allocation)].equipment_mask;
}

/**
 * @brief Check whether an item is for a character.
 * @param id Character id, from one.
 * @param allocation Item.
 * @return Whether it is.
 */
static inline bool item_fits_character(s32 id, ItemCreationAllocationRecord* allocation)
{
    u16 mask = item_character_mask(allocation);
    return (mask & (1 << (id - 1))) != 0;
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4

/**
 * @brief Check whether a usable item would do anything.
 * @param allocation Item to use.
 * @param index Party position to use it on, or negative for none.
 * @return Whether any of its effects applies.
 */
bool func_002DDB50(ItemCreationAllocationRecord* allocation, s32 index)
{
    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    if (index >= 0 && (records[index].stat_limit_type != 0 || records[index].character_id == 0))
    {
        return 0;
    }

    bool usable = false;

    for (s32 slot = 0; slot < 8; slot++)
    {
        u16 effect = func_0040D930(allocation, slot);

        if (effect != 0)
        {
            switch (effect)
            {

            case 0x1:
            case 0x21:
            case 0x2:
            case 0x22:
            case 0x3:
            case 0x23:
            case 0x4:
            case 0x24:
            case 0x5:
            case 0x25:
            case 0x1B0:
            case 0x1B1:
            case 0x1B2:
            case 0x1B3:
            case 0x129:
            case 0x12A:
            case 0x12B:
            case 0x20F:
            case 0x210:
            case 0x211:
            case 0x212:
            case 0x213:
            case 0x214:
            case 0x215:
            case 0x216:
            case 0x217:
            case 0x218:
            case 0x219:
            case 0x296:
            case 0x297:
            case 0x12F:
                if (!(character_flags(&records[index]) & 5) && checked_hp(&records[index]) != checked_max_hp(&records[index]))
                {
                    usable = true;
                }

                break;
            case 0x2B1:
            case 0x2B2:
            case 0x2B3:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[i]) & 5) &&
                        checked_hp(&records[i]) != checked_max_hp(&records[i]))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x6:
            case 0x26:
            case 0x7:
            case 0x27:
            case 0x8:
            case 0x28:
            case 0x9:
            case 0x29:
            case 0xA:
            case 0x2A:
            case 0x21A:
            case 0x21B:
            case 0x21C:
            case 0x21D:
            case 0x21E:
            case 0x21F:
            case 0x220:
            case 0x221:
            case 0x222:
            case 0x223:
            case 0x224:
                if (!(character_flags(&records[index]) & 5) && checked_mp(&records[index]) != checked_max_mp(&records[index]))
                {
                    usable = true;
                }

                break;
            case 0xB:
            case 0x2B:
            case 0xC:
            case 0x2C:
            case 0xD:
            case 0x2D:
            case 0xE:
            case 0x2E:
            case 0xF:
            case 0x2F:
            case 0x12C:
            case 0x12D:
            case 0x12E:
            case 0x225:
            case 0x226:
            case 0x227:
            case 0x228:
            case 0x229:
            case 0x22A:
            case 0x22B:
            case 0x22C:
                if (!(character_flags(&records[index]) & 5) && checked_hp(&records[index]) != checked_max_hp(&records[index]))
                {
                    usable = true;
                }

                if (!(character_flags(&records[index]) & 5) && checked_mp(&records[index]) != checked_max_mp(&records[index]))
                {
                    usable = true;
                }

                break;
            case 0x10:
            case 0x30:
                if (!(character_flags(&records[index]) & 1) && (character_flags(&records[index]) & 0x8))
                {
                    usable = true;
                }

                break;
            case 0x11:
            case 0x31:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & 1) &&
                        (character_flags(&records[i]) & 0x8))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x12:
            case 0x32:
                if (!(character_flags(&records[index]) & 1) && (character_flags(&records[index]) & 0x2))
                {
                    usable = true;
                }

                break;
            case 0x13:
            case 0x33:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & 1) &&
                        (character_flags(&records[i]) & 0x2))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x14:
            case 0x34:
                if (!(character_flags(&records[index]) & 1) && (character_flags(&records[index]) & 0x4))
                {
                    usable = true;
                }

                break;
            case 0x15:
            case 0x35:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & 1) &&
                        (character_flags(&records[i]) & 0x4))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x16:
            case 0x36:
                if (!(character_flags(&records[index]) & 1) && (character_flags(&records[index]) & 0x20))
                {
                    usable = true;
                }

                break;
            case 0x17:
            case 0x37:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & 1) &&
                        (character_flags(&records[i]) & 0x20))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x18:
            case 0x38:
                if (!(character_flags(&records[index]) & 1) && (character_flags(&records[index]) & 0x40))
                {
                    usable = true;
                }

                break;
            case 0x19:
            case 0x39:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[index]) & 1) &&
                        (character_flags(&records[i]) & 0x40))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x1A:
            case 0x3A:
            case 0x1B:
            case 0x3B:
            case 0x1C:
            case 0x3C:
            case 0x1D:
            case 0x3D:
                if (character_flags(&records[index]) & 1)
                {
                    usable = true;
                }

                break;
            case 0x1E:
            case 0x3E:
            case 0x1F:
            case 0x3F:
            case 0x20:
            case 0x40:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && (character_flags(&records[index]) & 1))
                    {
                        usable = true;
                    }
                }

                break;
            case 0x116:
            case 0x117:
            case 0x118:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[i]) & 5) &&
                        checked_hp(&records[i]) != checked_max_hp(&records[i]))
                    {
                        usable = true;
                    }
                }

                if (usable)
                {
                    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
                    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
                    s32 last = values->unk188[effect - 137];
                    s32 current = checked_counter(settings);

                    usable = last != 0 ? current - last >= 10 : true;
                }

                break;
            case 0x119:
            case 0x11A:
            case 0x11B:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && !(character_flags(&records[i]) & 5) &&
                        checked_mp(&records[i]) != checked_max_mp(&records[i]))
                    {
                        usable = true;
                    }
                }

                if (usable)
                {
                    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
                    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
                    s32 last = values->unk188[effect - 137];
                    s32 current = checked_counter(settings);

                    usable = last != 0 ? current - last >= 10 : true;
                }

                break;
            case 0x11C:
            case 0x11D:
            case 0x11E:
                for (s32 i = 0; i < 8; i++)
                {
                    if (records[i].stat_limit_type == 0 && records[i].character_id != 0 && (character_flags(&records[index]) & 1))
                    {
                        usable = true;
                    }
                }

                if (usable)
                {
                    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
                    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
                    s32 last = values->unk188[effect - 137];
                    s32 current = checked_counter(settings);

                    usable = last != 0 ? current - last >= 10 : true;
                }

                break;
            case 0x1D6:
                if (equipment_tactical_state(&equipment[index], 3) == 0)
                {
                    usable = true;
                }

                break;
            case 0x1D7:
                if (equipment_tactical_state(&equipment[index], 5) == 0)
                {
                    usable = true;
                }

                break;
            case 0x1D8:
                if (equipment_tactical_state(&equipment[index], 6) == 0)
                {
                    usable = true;
                }

                break;
            case 0x1CC:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x88)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1CD:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x89)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1CE:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x8D)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1CF:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x8E)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D0:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x90)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D1:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x91)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D2:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x94)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D3:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x95)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D4:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x98)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D5:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x9A)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1D9:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x25)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DA:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x27)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DB:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x63)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DC:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x69)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DD:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x52)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1DE:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x53)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E0:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x3D)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E1:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x47)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E2:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x48)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E3:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x31)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E4:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x32)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E5:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x5C)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1E6:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x5E)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x2A1:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 32; i++)
                        {
                            found = func_408EA0(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0, 0);

                            if (skill == 0x7)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x2A2:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 32; i++)
                        {
                            found = func_408EA0(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0, 0);

                            if (skill == 0xF)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x2A3:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 32; i++)
                        {
                            found = func_408EA0(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0, 0);

                            if (skill == 0x10)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x17E:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 32; i++)
                        {
                            found = func_408EA0(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0, 0);

                            if (skill == 0x11)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x160:
                if (!(character_flags(&records[index]) & 9))
                {
                    usable = true;
                }

                break;
            case 0x161:
                if (!(character_flags(&records[index]) & 3))
                {
                    usable = true;
                }

                break;
            case 0x162:
                if (!(character_flags(&records[index]) & 5))
                {
                    usable = true;
                }

                break;
            case 0x164:
                if (!(character_flags(&records[index]) & 1))
                {
                    usable = true;
                }

                break;
            case 0x14A:
            case 0x151:
                if (!(character_flags(&records[index]) & 5))
                {
                    usable = true;
                }

                if (checked_max_hp(&records[index]) >= 99999)
                {
                    usable = false;
                }

                break;
            case 0x14B:
            case 0x152:
                if (!(character_flags(&records[index]) & 5))
                {
                    usable = true;
                }

                if (checked_max_mp(&records[index]) >= 99999)
                {
                    usable = false;
                }

                break;
            case 0x14C:
            case 0x153:
                if (!(character_flags(&records[index]) & 5))
                {
                    usable = true;
                }

                if (character_effective_attack(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x14D:
            case 0x154:
                if (!(character_flags(&records[index]) & 5))
                {
                    usable = true;
                }

                if (character_effective_intelligence(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x14E:
            case 0x155:
                if (!(character_flags(&records[index]) & 5))
                {
                    usable = true;
                }

                if (character_defense(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x14F:
            case 0x156:
                if (!(character_flags(&records[index]) & 5))
                {
                    usable = true;
                }

                if (character_effective_hit(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x150:
            case 0x157:
                if (!(character_flags(&records[index]) & 5))
                {
                    usable = true;
                }

                if (character_effective_agility(&records[index]) >= 9999)
                {
                    usable = false;
                }

                break;
            case 0x166:
            case 0x167:
            case 0x168:
            case 0x169:
            case 0x143:
            case 0x135:
            case 0x10A:
            case 0x10B:
            case 0x10C:
            case 0xE7:
            case 0xE8:
            case 0xE9:
            case 0x107:
            case 0x108:
            case 0x109:
                if (!(character_flags(&records[index]) & 5))
                {
                    usable = true;
                }

                break;
            case 0x1DF:
            {
                if (lib_character_id(&records[index]) == 4 && !(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x3C)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                if (lib_character_id(&records[index]) == 10 && !(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x7D)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1B9:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x7B)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1BA:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x6F)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            case 0x1BB:
            {
                if (!(character_flags(&records[index]) & 5))
                {
                    if (item_fits_character(lib_character_id(&records[index]), allocation))
                    {
                        usable = true;
                    }

                    if (usable)
                    {
                        s32 skill;
                        s32 found;

                        for (s32 i = 0; i < 42; i++)
                        {
                            found = func_00408850(&equipment[index], records[index].character_id, i, &skill, 0, 0, 0);

                            if (skill == 0x6B)
                            {
                                break;
                            }
                        }

                        if (found)
                        {
                            usable = false;
                        }
                    }
                }

                break;
            }
            }
        }
    }

    return usable;
}

#pragma pop
