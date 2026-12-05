#ifndef SO3_OVERLAYS_1067_00_TEXT_002AE9E0_H
#define SO3_OVERLAYS_1067_00_TEXT_002AE9E0_H

#include "types.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/1067-00/field_packet.h"

struct ResidentContext;

struct ResidentCheckedRecord;

struct FieldRuntimeValues;

struct FieldClass150C10;

#ifdef __cplusplus
#include "overlays/1067-00/text_001DED80.h"
#include "overlays/1067-00/field_class_1553b0.h"
#include "overlays/1067-00/field_vector4.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/multiline_text.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/model_entries.h"
#include "overlays/lib/object_registry.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/tracks.h"

/** Retained field list whose native allocation is 0x7C bytes. */
class FieldClass159010 : public FieldClass1502A0
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    FieldClass159010()
    {
    }

    /** @brief Release the listed objects and destroy the inherited list. */
    virtual ~FieldClass159010();

    u8 unk78[4];
};


/** Partial fixed pool of tracks with a bitmap of used slots. */
template <class T>
struct FieldTrackPool
{
    /**
     * @brief Take a free track, searching round from the slot handed out last.
     * @return The track with its state reset, or null when every slot is used.
     */
    T* allocate()
    {
        s32 index = unk04;
        s32 track_count = count;

        if (index >= track_count)
        {
            index = 0;
        }

        for (s32 i = 0; i < track_count; i++)
        {
            if (!((used[(u32)index >> 6] >> (index & 0x3F)) & 1))
            {
                unk04 = index;
                reset_pooled_track(items[index]);
                used[(u32)index >> 6] |= 1LL << (index & 0x3F);
                return &items[index];
            }

            if (++index >= track_count)
            {
                index = 0;
            }
        }

        return 0;
    }

    s32 count;
    s32 unk04;
    T* items;
    s32 capacity;
    s32 words;
    u64* used;
    bool external;
};

class FieldClass157AF0;

class FieldClass157E30;

class FieldClass158170;
#endif

/** Shared sequence fields with signed counters, halfword indices, and packed modes. */
typedef struct FieldSequenceTail
{
    s32 cycle_count;
    float span;
    s16 key_count;
    s16 key_capacity;
    s16 search_index;
    s16 segment_lower;
    s16 segment_upper;
    u8 before_mode : 4;
    u8 after_mode : 4;
    u8 extends_segment : 1;
    u8 external_keys : 1;
    u8 pooled : 1;
    u8 unk13_3_7 : 5;
} FieldSequenceTail;

/** Partial state for a delayed, time-limited scalar update. */
typedef struct FieldTimedValueState
{
    float delay_remaining;
    float update_remaining;
    float value_step;
    u8 updating : 1;
    u8 unk0C_1_7 : 7;
} FieldTimedValueState;

#ifdef __cplusplus
/**
 * @brief Own up to 32 objects and release marked slots during list updates.
 *
 * Detaching the objects keeps the slots intact so they can be registered again
 * when a saved field context is reused.
 */
class FieldObjectSlotOwner : public FieldListObject
{
public:
    /**
     * @brief Allocate storage from the active Lib heap or the default allocator.
     * @param size Allocation size in bytes.
     * @return Allocated storage, or null on failure.
     */
    static void* operator new(u32 size);

    enum
    {
        SLOT_COUNT = 32
    };

    /**
     * @brief Release storage allocated for the slot owner.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    /** @brief Clear all object slots and pending-removal flags. */
    FieldObjectSlotOwner();

    /** @brief Release every stored object. */
    virtual ~FieldObjectSlotOwner();

    /** @brief Release objects marked for removal. */
    virtual void update();

    u8 unk14[4];
    LibListObject* objects[SLOT_COUNT];
    u8 pending_removal[SLOT_COUNT];
};

/** Four vertices retained for a fixed interval, then faded from base_alpha. */
struct FieldTimedQuad
{
    /** @brief Start the quad's hold interval at 120 time units. */
    FieldTimedQuad()
    {
        hold_remaining = 120.0f;
    }

    FieldVector4 vertices[4];
    float hold_remaining;
    u8 base_alpha;
    u8 side : 1;
    u8 unk45_1_7 : 7;
};

class LibDrawBuffer;
class LibTransform;

/**
 * @brief Own a fixed pool of timed, fading textured quads.
 *
 * Each record starts with a 120-unit hold. Once the hold expires, its alpha
 * fades until the record is released. Rendering resources are initialized
 * when the controller first updates.
 */
class FieldTimedQuadController : public FieldClass1553B0
{
public:
    enum
    {
        RECORD_COUNT = 100
    };

    /** @brief Initialize the quad pool and unset its rendering resources. */
    FieldTimedQuadController();

    /** @brief Release the quad records. */
    virtual ~FieldTimedQuadController();

    /** @brief Release resources, detach the controller and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Advance the quad lifetimes and render surviving records. */
    virtual void update();

    /** @brief Release the quad records and rendering resources. */
    virtual void func_00272220();

    /** @brief Set the low flag bit on the attached object. */
    virtual void func_00272130();

    /** @brief Clear the low flag bit on the attached object. */
    virtual void func_002721A0();

    /**
     * @brief Accept any source for quad generation.
     * @param actor Actor supplying the vertices.
     * @param source Source record associated with the actor.
     * @return Always one.
     */
    virtual s32 accepts_source(const void* actor, const void* source);

    /**
     * @brief Add a timed quad in the first free record slot.
     *
     * Leave the count unchanged when the pool is full or allocation fails.
     * @param vertices Four aligned vertices to copy.
     * @param side Low bit selects the quad's texture orientation.
     * @param alpha Initial alpha for the hold and fade intervals.
     */
    void add_quad(const FieldVector4* vertices, u8 side, u8 alpha);

    FieldTimedQuad* records[RECORD_COUNT];
    LibDrawBuffer* renderer;
    LibTransform* attached_object;
    s32 texture_index;
    s32 record_count;
    u8 renderer_external : 1;
    u8 unk1C0_1_7 : 7;
};
#endif

#ifdef __cplusplus
/** Partial object with vtable D_159950 in main data; its vtable pointer follows its data at offset 0x1C. */
class FieldClass159950
{
public:
    FieldVec4B unk00;
    s16 sample_count;
    s16 next_index;
    u32 unk14;
    u32 unk18;

    /** @brief Construct the object with its state cleared. */
    FieldClass159950();

    /** @brief Clear the halfwords at offsets 0x10 and 0x12 and the words at 0x14 and 0x18. */
    void func_002B7DA0();

    /** @brief Default handler that performs no work. */
    virtual void func_002BAE60();
};

/** Two-sample quaternion history with vtable D_1599C0 in main data; how it blends is left to the derived class. */
class FieldClass1599C0 : public FieldClass159950
{
public:
    /** @brief Construct the history with its state cleared. */
    FieldClass1599C0();

    /**
     * @brief Blend the two stored quaternions at a key.
     * @param key Evaluation key.
     * @return Blended quaternion.
     */
    virtual FieldVec4B func_slot0c(float key) = 0;

    /**
     * @brief Store a value and key in the two-entry history and count it, up to two.
     * @param key Key to store.
     * @param value Value to store.
     */
    virtual void func_002BAD60(float key, const FieldVec4A* value);

    FieldVec4B values[2];
    float keys[2];
};

/** FieldClass1599C0 that slerps, with vtable D_1781C0 in main data; its methods are lib's. */
class FieldClass1781C0 : public FieldClass1599C0
{
public:
    /** @brief Construct the history with its state cleared. */
    FieldClass1781C0()
    {
    }

    /** @brief Lib's empty slot 8 handler. */
    virtual void func_002BAE60();

    /**
     * @brief Slerp the two stored quaternions at a key.
     * @param key Evaluation key.
     * @return Interpolated quaternion.
     */
    virtual FieldVec4B func_slot0c(float key);

    /**
     * @brief Lib's copy of the history store.
     * @param key Key to store.
     * @param value Value to store.
     */
    virtual void func_002BAD60(float key, const FieldVec4A* value);

    /**
     * @brief Slerp the two stored quaternions at a key and report the blend.
     * @param key Evaluation key.
     * @param blend Receives the blend factor when not null.
     * @return Interpolated quaternion.
     */
    virtual FieldVec4B func_slot14(float key, float* blend);
};

/** Partial object with vtable D_159940 in main data; its vtable pointer follows its data at offset 0x1C. */
class FieldClass159940
{
public:
    FieldVec4B unk00;
    s16 sample_count;
    s16 next_index;
    u32 unk14;
    u32 unk18;

    /** @brief Construct the object with its state cleared. */
    FieldClass159940();

    /** @brief Clear the halfwords at offsets 0x10 and 0x12 and the words at 0x14 and 0x18. */
    void func_002B7E00();

    /** @brief Default handler that performs no work. */
    virtual void func_002BAE70();
};

/** Two-sample vector history with vtable D_1599A0 in main data; how it blends is left to the derived class. */
class FieldClass1599A0 : public FieldClass159940
{
public:
    /** @brief Construct the history with its state cleared. */
    FieldClass1599A0();

    /**
     * @brief Blend the two stored vectors at a key.
     * @param key Evaluation key.
     * @return Blended vector.
     */
    virtual FieldVec4B func_slot0c(float key) = 0;

    /**
     * @brief Store a value and key in the two-entry history and count it, up to two.
     * @param key Key to store.
     * @param value Value to store.
     */
    virtual void func_002B7560(float key, const FieldVec4A* value);

    FieldVec4B values[2];
    float keys[2];
};

/** FieldClass1599A0 that blends xyz linearly, with vtable D_1781E0 in main data; its methods are lib's. */
class FieldClass1781E0 : public FieldClass1599A0
{
public:
    /** @brief Construct the history with its state cleared. */
    FieldClass1781E0()
    {
    }

    /** @brief Lib's empty slot 8 handler. */
    virtual void func_002BAE70();

    /**
     * @brief Blend the two stored vectors' xyz linearly at a key.
     * @param key Evaluation key.
     * @return Blended vector.
     */
    virtual FieldVec4B func_slot0c(float key);
};

/** Partial object with vtable D_159930 in main data; its vtable pointer follows its data at offset 0x10. */
class FieldClass159930
{
public:
    s32 unk00;
    s16 sample_count;
    s16 next_index;
    u32 unk08;
    u32 unk0c;

    /** @brief Construct the object with its state cleared. */
    FieldClass159930();

    /** @brief Clear the halfwords at offsets 4 and 6 and the words at 8 and 0xC. */
    void func_002B7E60();

    /** @brief Default handler that performs no work. */
    virtual void func_002BAE80();
};

/** Two-sample scalar history with vtable D_159980 in main data; how it blends is left to the derived class. */
class FieldClass159980 : public FieldClass159930
{
public:
    /** @brief Construct the object and clear the word at offset 0. */
    FieldClass159980();

    /**
     * @brief Blend the two stored values at a key.
     * @param key Evaluation key.
     * @return Blended value.
     */
    virtual float func_slot0c(float key) const = 0;

    /**
     * @brief Store a value and key in the two-entry history and count it, up to two.
     * @param value Value to store.
     * @param key Key to store.
     */
    virtual void func_002BADE0(const float* value, float key);

    float values[2];
    float keys[2];
};

/** FieldClass159980 that blends linearly, with vtable D_178200 in main data; its methods are lib's. */
class FieldClass178200 : public FieldClass159980
{
public:
    /** @brief Construct the history with its state cleared. */
    FieldClass178200()
    {
    }

    /** @brief Lib's empty slot 8 handler. */
    virtual void func_002BAE80();

    /**
     * @brief Blend the two stored values linearly at a key.
     * @param key Evaluation key.
     * @return Blended value.
     */
    virtual float func_slot0c(float key) const;

    /**
     * @brief Store a key and value in the history.
     * @param key Key to store.
     * @param value Value to store.
     */
    virtual void func_slot14(float key, float value);
};

/**
 * Cubic Hermite segment between two vector keys, with vtable D_159970 in main data. Its vtable
 * pointer follows its data at offset 0x4C; slot 0x0C is pure virtual.
 */
class FieldClass159970
{
public:
    FieldVec4B start_value;
    FieldVec4B end_value;
    FieldVec4B start_tangent;
    FieldVec4B end_tangent;
    float start_key;
    float end_key;
    float key_span;

    FieldClass159970();

    /**
     * @brief Set the segment from the keys, values and tangents at its two ends.
     * @param from_key Key the segment starts at.
     * @param to_key Key the segment ends at.
     * @param from_value Value at the start key.
     * @param from_tangent Tangent at the start key.
     * @param to_value Value at the end key.
     * @param to_tangent Tangent at the end key.
     */
    virtual void func_00239460(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent, const FieldVec4A* to_value,
                               const FieldVec4A* to_tangent);

    /**
     * @brief Evaluate the segment at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4B func_slot0c(float key) = 0;
};

extern "C" {
/**
 * @brief Lib's Hermite segment evaluation.
 * @param segment Segment to evaluate.
 * @param key Evaluation key.
 * @return Value at the key.
 */
FieldVec4B func_4B1640(FieldClass159970* segment, float key);
}

/** FieldClass159970 with vtable D_159080 in main data that evaluates through lib's segment interpolation. */
class FieldClass159080 : public FieldClass159970
{
public:
    /** @brief Construct the segment. */
    FieldClass159080()
    {
    }

    /**
     * @brief Evaluate the segment at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4B func_slot0c(float key);
};

#endif

#ifdef __cplusplus
/**
 * @brief Run shutdown stages zero through three over four object-list updates.
 *
 * Stage two has no cleanup, but still takes an update. The field loop runs
 * stage four after this sequence requests exit.
 */
class FieldShutdownSequence : public FieldListObject
{
public:
    /** @brief Start the shutdown sequence at stage zero. */
    FieldShutdownSequence() : stage(0)
    {
    }

    virtual ~FieldShutdownSequence();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Run the next stage, then request exit and remove the node after stage three. */
    virtual void update();

    s8 stage;
};

/**
 * @brief Keep the display drawing commands updated while alpha blending is enabled.
 *
 * Removal is deferred through the resident release queue. Destruction disables
 * blending and restores the display alpha to one half.
 */
class FieldDisplayBlendNode : public FieldListObject
{
public:
    /** @brief Initialize the retained alpha to three quarters. */
    FieldDisplayBlendNode() : alpha(0.75f)
    {
    }

    /** @brief Disable display blending and restore the default alpha. */
    virtual ~FieldDisplayBlendNode();

    /**
     * @brief Report this object's default list kind.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the node and add it to the resident release queue. */
    virtual void func_001DD7B0();

    /** @brief Rebuild the display drawing commands. */
    virtual void update();

    u8 unk14[4];
    float alpha;
};
#endif

#ifdef __cplusplus
/** 16-byte keyframe of FieldClass159780; the value's fourth component is its key. */
struct FieldTrackKey159780
{
    /** @brief Leave the value uninitialized. */
    FieldTrackKey159780()
    {
    }

    FieldVec4B value;
};

/** 48-byte vector keyframe of FieldClass1595D0: a FieldClass159780 keyframe and its in and out tangents. */
struct FieldTrackKey1595D0 : public FieldTrackKey159780
{
    /** @brief Leave the vectors uninitialized. */
    FieldTrackKey1595D0()
    {
    }

    FieldVec4B in_tangent;
    FieldVec4B out_tangent;
};

/** Partial vector-keyframe base with root table D_1595D0, derived directly from FieldClass14FF50. */
class FieldClass1595D0 : public FieldClass14FF50
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldClass1595D0();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldClass1595D0();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void func_002B9320(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void func_002B8CE0(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002B8D30(s32 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002B8D90(s32 mode);

    /**
     * @brief Return the stored word at offset 0x40.
     * @return Stored word.
     */
    virtual s32 func_002B8DF0() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 func_002BB970(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 func_002BB9A0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 func_002BB9D0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void func_002BBA00(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void func_001DF300();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 func_002B8E60(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void func_002B7CA0(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float func_002B8FE0(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void func_002B7C80(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float func_002B8ED0() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void func_002B8F90(float key, FieldVec4B* output);

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 func_002B8E00() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void func_001DF230();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* func_002B9080();

    /** @brief Reset the sequence fields and set both modes to one. */
    virtual void func_002B8C50();

    virtual s16 func_002B8E10();

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B8E20(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B8E30(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B8E40(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void func_002B8E50(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A func_002B8EB0() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A func_002B8F20(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A func_slot80(float key) = 0;

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B7810(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key) = 0;

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B7960(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second) = 0;

    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B9F50(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second) = 0;

    /**
     * @brief Wrap a key into the key span and record how many spans it was past the first key.
     * @param key Key to wrap.
     * @return Wrapped key, reflected on odd cycles in ping-pong mode.
     */
    float func_002394C0(float key);

    /**
     * @brief Find the keys around a key, starting from the cached search index.
     * @param key Key to place.
     * @param lower Receives the lower key index.
     * @param upper Receives the upper key index.
     * @return One when an end mode extends the first or last segment, otherwise zero.
     */
    u8 func_002395B0(float key, s32* lower, s32* upper);

    void* unk04;
    u8 unk08[8];
    FieldTrackKey1595D0 single_key;
    FieldSequenceTail state;
};

/**
 * Partial FieldClass1595D0 with vtable D_159090 in main data. It caches vectors
 * at offsets 0xB0 and 0xC0; its overrides are not declared yet.
 */
class FieldClass159090 : public FieldClass1595D0
{
public:
    virtual ~FieldClass159090()
    {
    }

    /**
     * @brief Append a keyframe, using zero vectors for missing auxiliary vectors.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 func_002BB970(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Replace an indexed keyframe, using zero vectors for missing auxiliary vectors.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 func_002BB9A0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed keyframe, using zero vectors for missing auxiliary vectors.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 func_002BB9D0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Optional; receives the sort key.
     * @param value Optional; receives the value.
     * @param first Optional; receives the first auxiliary vector.
     * @param second Optional; receives the second auxiliary vector.
     * @return One when the index is within the capacity, otherwise zero.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Store a single keyframe, using zero vectors for missing auxiliary vectors.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void func_002BBA00(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /** @brief Reset to a single zero keyframe at key zero. */
    virtual void func_001DF300();

    /** @brief Clear the cached vector at offset 0xB0 and reset the sequence. */
    virtual void func_002B8C50();

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B7810(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B7960(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B9F50(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the difference.
     */
    virtual void func_002B7CA0(FieldVec4B* output) const;

    /**
     * @brief Return the cached vector at offset 0xC0.
     * @param output Receives the vector.
     */
    virtual void func_002B7C80(FieldVec4B* output) const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A func_slot80(float key);

    /**
     * @brief Store a single keyframe in the cached vectors.
     * @param value Keyframe value.
     * @param first First auxiliary vector.
     * @param second Second auxiliary vector.
     * @param key Key, stored in the value's fourth component.
     */
    virtual void func_002B9EC0(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /** @brief Return the track to its pool. */
    virtual void func_slot94() = 0;

    FieldClass159080 segment;
    FieldVec4B unkB0;
    FieldVec4B unkC0;
};

/** Partial FieldClass159090 with vtable D_159130 in main data, allocated from a pool. */
class FieldClass159130 : public FieldClass159090
{
public:
    /** @brief Construct the track. */
    FieldClass159130();

    virtual ~FieldClass159130();

    /** @brief Return a pooled track to its pool, or delete an ordinary track. */
    virtual void func_001DF230();

    /** @brief Release the keyframe storage and free this track's pool slot. */
    virtual void func_slot94();
};

/**
 * Partial vector-keyframe base with root table D_159780, derived directly from
 * FieldClass14FF50. Its slots mirror FieldClass1595D0's, with 16-byte entries with the key in the fourth component, and sequence state at offset 0x20.
 */
class FieldClass159780 : public FieldClass14FF50
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldClass159780();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldClass159780();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void func_002B9910(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void func_002B8450(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002B84A0(s32 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002B8500(s32 mode);

    /**
     * @brief Return the stored word at offset 0x20.
     * @return Stored word.
     */
    virtual s32 func_002B8560() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 func_002B98D0(const FieldVec4A* value, float key);

    /**
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Replacement status.
     */
    virtual s32 func_002B9890(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Insertion status.
     */
    virtual s32 func_002B9850(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void func_002B9810(const FieldVec4A* value, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void func_001DF300();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 func_002B8590(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void func_002B73D0(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float func_002B8700(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void func_002B7440(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float func_002B8600() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void func_002B86B0(float key, FieldVec4B* output);

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 func_002B8570() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void func_001DF230();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* func_002B8790();

    /** @brief Reset the sequence fields and set both modes to one. */
    virtual void func_002B83C0();

    virtual s16 func_002B8580();

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B9900(const FieldVec4A* value, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B98C0(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B9880(s32 index, float key, const FieldVec4A* value);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void func_002B9840(const FieldVec4A* value, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A func_002B85E0() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A func_002B8650(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A func_slot80(float key) = 0;

    /** @brief Return the track to its pool. */
    virtual void func_slot84() = 0;

    /**
     * @brief Wrap a key into the key span and record how many spans it was past the first key.
     * @param key Key to wrap.
     * @return Wrapped key, reflected on odd cycles in ping-pong mode.
     */
    float func_002B8110(float key);

    /**
     * @brief Find the keys around a key, starting from the cached search index.
     * @param key Key to place.
     * @param lower Receives the lower key index.
     * @param upper Receives the upper key index.
     * @return One when an end mode extends the first or last segment, otherwise zero.
     */
    u8 func_002B81F0(float key, s32* lower, s32* upper);

    void* unk04;
    u8 unk08[8];
    FieldVec4B unk10;
    FieldSequenceTail state;
};

/**
 * Partial FieldClass159780 with vtable D_159270 in main data. It stores the
 * keyframes itself and resets the cached segment indices on each change.
 */
class FieldClass159270 : public FieldClass159780
{
public:
    virtual ~FieldClass159270()
    {
    }

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Optional; receives the sort key.
     * @param value Optional; receives the value.
     * @param first Unused.
     * @param second Unused.
     * @return One when the index is within the capacity, otherwise zero.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B9900(const FieldVec4A* value, float key);

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B98C0(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B9880(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Store a single keyframe in the cached vector.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void func_002B9840(const FieldVec4A* value, float key);
};

/** Partial FieldClass159270 with vtable D_159300 in main data and cached vectors at offsets 0x90 and 0xA0. */
class FieldClass159300 : public FieldClass159270
{
public:
    virtual ~FieldClass159300()
    {
    }

    /** @brief Reset to a single zero keyframe at key zero, then set the lower mode to one. */
    virtual void func_001DF300();

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the difference; unchanged when there are no entries.
     */
    virtual void func_002B73D0(FieldVec4B* output) const;

    /** @brief Clear the cached vector at offset 0x90 and reset the sequence. */
    virtual void func_002B83C0();

    /**
     * @brief Return the cached vector at offset 0xA0.
     * @param output Receives the vector.
     */
    virtual void func_002B7440(FieldVec4B* output) const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A func_slot80(float key);

    FieldClass1781E0 history;
    FieldVec4B unk90;
    FieldVec4B unkA0;
};

/** Partial FieldClass159300 with vtable D_159390 in main data, allocated from a pool. */
class FieldClass159390 : public FieldClass159300
{
public:
    /** @brief Construct the track. */
    FieldClass159390();

    virtual ~FieldClass159390();

    /** @brief Return a pooled track to its pool, or delete an ordinary track. */
    virtual void func_001DF230();

    /** @brief Release the keyframe storage and free this track's pool slot. */
    virtual void func_slot84();
};

/**
 * Partial vector-keyframe base with root table D_159810, derived directly from
 * FieldClass14FF50. Its slots mirror FieldClass1595D0's, with 32-byte entries with the key first, and sequence state at offset 0x30.
 */
class FieldClass159810 : public FieldClass14FF50
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldClass159810();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldClass159810();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void func_002B9D20(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void func_002B9CD0(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002B7FB0(s32 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002B8010(s32 mode);

    /**
     * @brief Return the stored word at offset 0x30.
     * @return Stored word.
     */
    virtual s32 func_002B8070() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 func_002B9C90(const FieldVec4A* value, float key);

    /**
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Replacement status.
     */
    virtual s32 func_002B9C50(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Insertion status.
     */
    virtual s32 func_002B9C10(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void func_002B9BD0(const FieldVec4A* value, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void func_001DF300();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 func_002B9B80(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void func_slot40(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float func_002B9A40(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void func_slot48(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float func_002B9B30() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void func_002B80B0(float key, FieldVec4B* output) const;

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 func_002B8080() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void func_001DF230();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* func_002B8100();

    virtual void func_001E94F0();

    virtual s16 func_001E9380();

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B9CC0(const FieldVec4A* value, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B9C80(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B9C40(s32 index, float key, const FieldVec4A* value);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void func_002B9C00(const FieldVec4A* value, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A func_002B8090() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A func_002B9AD0(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A func_slot80(float key) const = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void func_slot84() = 0;

    void* unk04;
    u8 unk08[8];
    float unk10;
    u8 unk14[0xC];
    FieldVec4B unk20;
    FieldSequenceTail state;
};

/**
 * Partial FieldClass159810 with vtable D_1591E0 in main data. It stores the
 * keyframes itself and resets the cached segment indices on each change.
 */
class FieldClass1591E0 : public FieldClass159810
{
public:
    virtual ~FieldClass1591E0()
    {
    }

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Optional; receives the sort key.
     * @param value Optional; receives the value.
     * @param first Unused.
     * @param second Unused.
     * @return One when the index is within the capacity, otherwise zero.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B9CC0(const FieldVec4A* value, float key);

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B9C80(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B9C40(s32 index, float key, const FieldVec4A* value);

    /**
     * @brief Store a single keyframe in the cached entry.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void func_002B9C00(const FieldVec4A* value, float key);
};

/**
 * Partial vector-keyframe base with root table D_1598A0, derived directly from
 * FieldClass14FF50. Its slots mirror FieldClass1595D0's, with 48-byte entries with the key first, and sequence state at offset 0x40.
 */
class FieldClass1598A0 : public FieldClass14FF50
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldClass1598A0();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldClass1598A0();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void func_002BAF20(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void func_002BAFD0(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002BAD00(s32 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002BB020(s32 mode);

    /**
     * @brief Return the stored word at offset 0x40.
     * @return Stored word.
     */
    virtual s32 func_002BB080() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 func_002BB0C0(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 func_002BB100(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 func_002BB140(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void func_002BB180(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void func_001DF300();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 func_002BB1B0(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void func_slot40(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float func_002BB330(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void func_slot48(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float func_002BB220() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void func_002BB2E0(float key, FieldVec4B* output) const;

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 func_002BB090() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void func_001DF230();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* func_002BB3D0();

    virtual void func_002BAE90();

    virtual s16 func_002BB0A0();

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002BB0B0(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002BB0F0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002BB130(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void func_002BB170(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A func_002BB200() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A func_002BB270(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A func_slot80(float key) const = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void func_slot84() = 0;

    void* unk04;
    u8 unk08[0x38];
    FieldSequenceTail state;
};

/**
 * Partial vector-keyframe base with root table D_159540, derived directly from
 * FieldClass14FF50. Its slots mirror FieldClass1595D0's, with 8-byte compressed entries with a halfword key at offset 6, and sequence state at offset 0x10.
 */
class FieldClass159540 : public FieldClass14FF50
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldClass159540();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldClass159540();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void func_002BBAC0(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void func_002BBB60(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002BAC40(s32 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002BBBC0(s32 mode);

    /**
     * @brief Return the stored word at offset 0x10.
     * @return Stored word.
     */
    virtual s32 func_002BBC20() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 func_002BBC60(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 func_002BBCA0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 func_002BBCE0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void func_002BBD20(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void func_001DF300();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 func_002BBD50(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void func_slot40(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float func_002BBF70(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void func_slot48(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float func_002BBDD0() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void func_002BBF20(float key, FieldVec4B* output) const;

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 func_002BBC30() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void func_001DF230();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* func_002BC010();

    virtual void func_002BBA30();

    virtual s16 func_002BBC40();

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002BBC50(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002BBC90(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002BBCD0(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void func_002BBD10(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A func_002BBDB0() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A func_002BBE30(float key) const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A func_slot80(float key) const = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void func_slot84() = 0;

    void* unk04;
    u8 unk08[0x8];
    FieldSequenceTail state;
};

/**
 * Partial vector-keyframe base with root table D_159660, derived directly from
 * FieldClass14FF50. Its slots mirror FieldClass1595D0's, with 32-byte entries with the key first, and sequence state at offset 0x30.
 */
class FieldClass159660 : public FieldClass14FF50
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldClass159660();

    /**
     * @brief Release the track storage.
     */
    virtual ~FieldClass159660();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void func_002BB6B0(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void func_002BC1B0(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002BACA0(s32 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002BB760(s32 mode);

    /**
     * @brief Return the stored word at offset 0x30.
     * @return Stored word.
     */
    virtual s32 func_002BB7C0() const;

    /**
     * @brief Append a vector keyframe.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 func_002BB800(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default track hook.
     */
    virtual void func_001DF220();

    /**
     * @brief Replace an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Replacement status.
     */
    virtual s32 func_002BB840(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Insert an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @return Insertion status.
     */
    virtual s32 func_002BB880(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Read an indexed vector keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary vector.
     * @param second Receives the second auxiliary vector.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const;

    /**
     * @brief Add a vector keyframe through the track implementation.
     * @param value Keyframe value.
     * @param first Optional first auxiliary vector.
     * @param second Optional second auxiliary vector.
     * @param key Sort key.
     */
    virtual void func_002BB8C0(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Run the default update hook.
     */
    virtual void func_001DF300();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 func_002BC160(float key) const;

    /**
     * @brief Return the difference between the endpoint vectors.
     * @param output Receives the vector difference.
     */
    virtual void func_slot40(FieldVec4B* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float func_002BC020(float key) const;

    /**
     * @brief Return the cached vector.
     * @param output Receives the cached vector.
     */
    virtual void func_slot48(FieldVec4B* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float func_002BC110() const;

    /**
     * @brief Evaluate the vector track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated vector.
     */
    virtual void func_002BB910(float key, FieldVec4B* output) const;

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 func_002BB7D0() const;

    /**
     * @brief Return a pooled track or delete an ordinary track.
     */
    virtual void func_001DF230();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* func_002BB960();

    virtual void func_002BB620();

    virtual s16 func_002BB7E0();

    /**
     * @brief Handle a vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002BB7F0(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002BB830(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /**
     * @brief Handle an indexed vector set with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002BB870(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second);

    /** @brief Handle a vector set with a key; the base implementation ignores it. */
    virtual void func_002BB8B0(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key);

    /**
     * @brief Return a zero vector.
     * @return Zero vector.
     */
    virtual FieldVec4A func_002BB8F0() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual FieldVec4A func_002BC0B0(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated vector.
     */
    virtual FieldVec4A func_slot80(float key) const = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void func_slot84() = 0;

    void* unk04;
    u8 unk08[0x28];
    FieldSequenceTail state;
};

/** 8-byte scalar keyframe of FieldClass1596F0: a key followed by its value. */
struct FieldTrackKey1596F0
{
    /**
     * @brief Copy the key and value.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldTrackKey1596F0& operator=(const FieldTrackKey1596F0& entry)
    {
        key = entry.key;
        value = entry.value;
        return *this;
    }

    float key;
    float value;
};

/**
 * Partial scalar-keyframe base with root table D_1596F0, derived directly from
 * FieldClass14FF50. Its slots mirror FieldClass1595D0's, with 8-byte {key, value}
 * entries and float values; D_159420 derives from it.
 */
class FieldClass1596F0 : public FieldClass14FF50
{
public:
    /** @brief Clear the pooled flag and reset the sequence. */
    FieldClass1596F0();

    /** @brief Release the track storage. */
    virtual ~FieldClass1596F0();

    /**
     * @brief Allocate storage for the requested keyframe count.
     * @param count Requested keyframe count.
     */
    virtual void func_002B88F0(s32 count);

    /**
     * @brief Bind an external keyframe array.
     * @param count Keyframe count.
     * @param entries External keyframe storage.
     */
    virtual void func_002B9750(s32 count, void* entries);

    /**
     * @brief Set the lower mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002B8990(s32 mode);

    /**
     * @brief Set the upper mode nibble.
     * @param mode Mode value.
     */
    virtual void func_002B89F0(s32 mode);

    /**
     * @brief Return the stored word at offset 0x10.
     * @return Stored word.
     */
    virtual s32 func_002B8A50() const;

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Append status.
     */
    virtual s32 func_002B9710(const float* value, float key);

    /** @brief Run the default track hook. */
    virtual void func_001DF220();

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Replacement status.
     */
    virtual s32 func_002B96D0(s32 index, float key, const float* value);

    /**
     * @brief Insert an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Insertion status.
     */
    virtual s32 func_002B9690(s32 index, float key, const float* value);

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Receives the sort key.
     * @param value Receives the value.
     * @param first Receives the first auxiliary value.
     * @param second Receives the second auxiliary value.
     * @return Nonzero when the keyframe is available.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, float* value, float* first, float* second) const;

    /**
     * @brief Add a keyframe through the track implementation.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void func_002B9650(const float* value, float key);

    /** @brief Run the default update hook. */
    virtual void func_001DF300();

    /**
     * @brief Test whether the track contains the supplied key.
     * @param key Key to find.
     * @return Nonzero when the key exists.
     */
    virtual s32 func_002B9600(float key) const;

    /**
     * @brief Return the difference between the endpoint values.
     * @param output Receives the difference.
     */
    virtual void func_002B7480(float* output) const = 0;

    /**
     * @brief Wrap a key into the stored key range.
     * @param key Key to wrap.
     * @return Wrapped key.
     */
    virtual float func_002B94C0(float key) const;

    /**
     * @brief Return the cached value.
     * @param output Receives the cached value.
     */
    virtual void func_002B74B0(float* output) const = 0;

    /**
     * @brief Return the span between the first and last keys.
     * @return Key span, or zero when fewer than two keys are stored.
     */
    virtual float func_002B95B0() const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @param output Receives the evaluated value.
     */
    virtual void func_002B8A90(float key, float* output);

    /**
     * @brief Return the stored keyframe count.
     * @return Keyframe count.
     */
    virtual s16 func_002B8A60() const;

    /** @brief Return a pooled track or delete an ordinary track. */
    virtual void func_001DF230();

    // Slots 0x5C-0x64 in vtable order; only their positions are known.
    virtual void* func_002B8AC0();

    /** @brief Reset the sequence fields and set both modes to one. */
    virtual void func_002B8860();

    virtual s16 func_002B8A70();

    /**
     * @brief Handle a keyframe with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B9740(const float* value, float key);

    /**
     * @brief Handle an indexed keyframe with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B9700(s32 index, float key, const float* value);

    /**
     * @brief Handle an indexed keyframe with a key; the base implementation ignores it.
     * @return Handler result.
     */
    virtual s32 func_002B96C0(s32 index, float key, const float* value);

    /** @brief Handle a keyframe with a key; the base implementation ignores it. */
    virtual void func_002B9680(const float* value, float key);

    /**
     * @brief Return zero.
     * @return Zero.
     */
    virtual float func_002B8A80() const;

    /**
     * @brief Return the value of the keyframe with the supplied key.
     * @param key Key to find.
     * @return Keyframe value, or zero when the key is absent.
     */
    virtual float func_002B9550(float key);

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated value.
     */
    virtual float func_slot80(float key) = 0;

    // Pure virtual slot 0x84; only its position is known.
    virtual void func_slot84() = 0;

    /**
     * @brief Wrap a key into the key span and record how many spans it was past the first key.
     * @param key Key to wrap.
     * @return Wrapped key, reflected on odd cycles in ping-pong mode.
     */
    float func_002BB3E0(float key);

    /**
     * @brief Find the keys around a key, starting from the cached search index.
     * @param key Key to place.
     * @param lower Receives the lower key index.
     * @param upper Receives the upper key index.
     * @return One when an end mode extends the first or last segment, otherwise zero.
     */
    u8 func_002BB4C0(float key, s32* lower, s32* upper);

    FieldTrackKey1596F0* unk04;
    FieldTrackKey1596F0 single_key;
    FieldSequenceTail state;
};

/**
 * Partial FieldClass1596F0 with vtable D_159420 in main data. It stores the
 * keyframes itself and resets the cached segment indices on each change.
 */
class FieldClass159420 : public FieldClass1596F0
{
public:
    virtual ~FieldClass159420()
    {
    }

    /**
     * @brief Read an indexed keyframe.
     * @param index Keyframe index.
     * @param key Optional; receives the sort key.
     * @param value Optional; receives the value.
     * @param first Unused.
     * @param second Unused.
     * @return One when the index is within the capacity, otherwise zero.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, float* value, float* first, float* second) const;

    /**
     * @brief Append a keyframe.
     * @param value Keyframe value.
     * @param key Sort key.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B9740(const float* value, float key);

    /**
     * @brief Replace an indexed keyframe.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B9700(s32 index, float key, const float* value);

    /**
     * @brief Insert a keyframe at an index.
     * @param index Keyframe index.
     * @param key Sort key.
     * @param value Keyframe value.
     * @return Nonzero when the keyframe was stored.
     */
    virtual s32 func_002B96C0(s32 index, float key, const float* value);

    /**
     * @brief Store a single keyframe in the cached key and value.
     * @param value Keyframe value.
     * @param key Sort key.
     */
    virtual void func_002B9680(const float* value, float key);
};

/** Partial FieldClass159420 with vtable D_1594B0 in main data and a cached value at offset 0x4C. */
class FieldClass1594B0 : public FieldClass159420
{
public:
    virtual ~FieldClass1594B0()
    {
    }

    /** @brief Reset to a single zero keyframe at key zero, then set the lower mode to one. */
    virtual void func_001DF300();

    /** @brief Clear the word at offset 0x48 and reset the sequence. */
    virtual void func_002B8860();

    /**
     * @brief Return the difference between the endpoint values.
     * @param output Receives the difference.
     */
    virtual void func_002B7480(float* output) const;

    /**
     * @brief Return the cached value.
     * @param output Receives the cached value.
     */
    virtual void func_002B74B0(float* output) const;

    /**
     * @brief Evaluate the track at a key.
     * @param key Evaluation key.
     * @return Evaluated value.
     */
    virtual float func_slot80(float key);

    FieldClass178200 history;
    float unk48;
    float unk4c;
};
/** Partial FieldClass1594B0 with vtable D_177F70 in main data; its other slots are Lib functions. */
class FieldClass177F70 : public FieldClass1594B0
{
public:
    /** @brief Construct the track. */
    FieldClass177F70();

    virtual ~FieldClass177F70();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void func_slot84();
};

/** Partial FieldClass1591E0 with vtable D_177EE0 in main data; its other slots are Lib functions. */
class FieldClass177EE0 : public FieldClass1591E0
{
public:
    /** @brief Construct the track. */
    FieldClass177EE0();

    virtual ~FieldClass177EE0();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void func_slot40(FieldVec4B* output) const;

    virtual void func_slot48(FieldVec4B* output) const;

    virtual FieldVec4A func_slot80(float key) const;

    virtual void func_slot84();

    FieldClass1781C0 history;
    u8 unkA0[0x20];
};

/** Partial FieldClass1598A0 with vtable D_174440 in main data; its other slots are Lib functions. */
class FieldClass174440 : public FieldClass1598A0
{
public:
    FieldClass174440();

    virtual ~FieldClass174440();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void func_slot40(FieldVec4B* output) const;

    virtual void func_slot48(FieldVec4B* output) const;

    virtual FieldVec4A func_slot80(float key) const;

    virtual void func_slot84();

    u8 unk54[0x3C];
};

/** Partial FieldClass159540 with vtable D_1730F0 in main data; its other slots are Lib functions. */
class FieldClass1730F0 : public FieldClass159540
{
public:
    FieldClass1730F0();

    virtual ~FieldClass1730F0();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void func_slot40(FieldVec4B* output) const;

    virtual void func_slot48(FieldVec4B* output) const;

    virtual FieldVec4A func_slot80(float key) const;

    virtual void func_slot84();

    u8 unk24[8];
};

/** Partial FieldClass159660 with vtable D_177BE0 in main data; its other slots are Lib functions. */
class FieldClass177BE0 : public FieldClass159660
{
public:
    FieldClass177BE0();

    virtual ~FieldClass177BE0();

    // Slots implemented by Lib functions; only their positions are known.
    virtual void func_slot40(FieldVec4B* output) const;

    virtual void func_slot48(FieldVec4B* output) const;

    virtual FieldVec4A func_slot80(float key) const;

    virtual void func_slot84();

    u8 unk44[0x3C];
};

#endif

typedef struct FieldByte60AE9E0 FieldByte60AE9E0;
typedef struct FieldFloat4CAE9E0 FieldFloat4CAE9E0;


/** Partial receiver containing sequence state at offset 0x10. */
typedef struct FieldSequenceState10
{
    u8 unk00[4];
    void* unk04;
    u8 unk08[0x8];
    FieldSequenceTail state;
} FieldSequenceState10;

/** Partial receiver containing sequence state at offset 0x20. */
typedef struct FieldSequenceState20
{
    u8 unk00[4];
    void* unk04;
    u8 unk08[0x18];
    FieldSequenceTail state;
} FieldSequenceState20;

/** Partial receiver containing sequence state at offset 0x40. */
typedef struct FieldSequenceState40
{
    u8 unk00[4];
    void* unk04;
    u8 unk08[0x38];
    FieldSequenceTail state;
} FieldSequenceState40;

/** Partial receiver containing sequence state at offset 0x30. */
typedef struct FieldSequenceState30
{
    u8 unk00[4];
    void* unk04;
    u8 unk08[0x28];
    FieldSequenceTail state;
} FieldSequenceState30;

/** Four words reset together by several sequence callbacks. */
typedef struct FieldResetWords00
{
    u32 words[4];
} FieldResetWords00;

/** Partial target with two state bits at offset 0x34. */
typedef struct FieldFlagTarget2B0BC0
{
    u8 unk00[0x34];
    u8 first : 1;
    u8 second : 1;
    u8 rest : 6;
} FieldFlagTarget2B0BC0;

/** Partial receiver with an optional state target at offset 0x20. */
typedef struct FieldFlagOwner2B0BC0
{
    u8 unk00[0x20];
    FieldFlagTarget2B0BC0* target;
} FieldFlagOwner2B0BC0;

/** Partial receiver with a value array and signed selector. */
typedef struct FieldSampleOwner2B7480
{
    u8 unk00[4];
    float* values;
    u8 unk08[0x10];
    s16 index;
} FieldSampleOwner2B7480;

/** Opaque common callback base with table D_154D50. */
typedef struct FieldObject154D50 FieldObject154D50;
#ifdef __cplusplus
/** Partial sequence receiver containing a vector at offset 0xA0. */
typedef struct FieldSequenceVectorA0
{
    u8 unk00[0xA0];
    FieldVec4A unkA0;
} FieldSequenceVectorA0;

/** Partial sequence receiver containing a vector at offset 0xC0. */
typedef struct FieldSequenceVectorC0
{
    u8 unk00[0xC0];
    FieldVec4A unkC0;
} FieldSequenceVectorC0;
#endif

#ifdef __cplusplus
/** Transform and DMA notification receiver with MAIN tables D_1599E0 and D_159A54. */
class FieldClass1599E0 : public LibCallbackTransform
{
public:
    /** @brief Initialize the transform receiver and clear its three added words. */
    FieldClass1599E0();

    virtual ~FieldClass1599E0();

    /**
     * @brief Report the transform kind.
     * @return Fourteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Queue the receiver for release. */
    virtual void destroy();

    /** @brief Leave the default update state unchanged. */
    virtual void render();

    /**
     * @brief Run the default transform update hook.
     * @param first First state value.
     * @param second Second state value.
     * @param third Third state value.
     */
    virtual void func_0044B100(bool first, bool second, bool third);

    /**
     * @brief Run the default DMA completion hook.
     * @param value Notification value.
     */
    virtual void on_packet_complete(u32 value);

    u32 unkb0;
    u32 unkb4;
    u32 unkb8;
};

/** Partial packet drawer with vtable D_159A70 in main data; its data comes before the vptr. */
class FieldClass159A70
{
public:
    u32 unk00;
    LibContainer* unk04;
    FieldClass1525F0* unk08;
    float unk0c;
    float unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;

    /** @brief Start with no packet, a 96.0 width and a 5.0 height. */
    FieldClass159A70();

    /**
     * @brief Allocate the packet storage.
     * @param size Packet size in quadwords.
     * @return One when the packet was allocated, otherwise zero.
     */
    s32 func_002BC370(s32 size);

    /** @brief Release the packet. */
    virtual ~FieldClass159A70();

    /**
     * @brief Default packet draw hook.
     * @param first Draw flag.
     * @param depth Drawing depth.
     * @param value Additional drawing value.
     */
    virtual void func_002BC4F0(u32 first, u32 depth, float value);
};
#endif

#ifdef __cplusplus
extern "C" {
#endif


#ifdef __cplusplus

/** Release every track and the pool's owned storage. */
void func_002B4620(FieldTrackPool<FieldClass177F70>* pool);

/** Release every track and the pool's owned storage. */
void func_002B4C50(FieldTrackPool<FieldClass159390>* pool);

/** Release every track and the pool's owned storage. */
void func_002B51F0(FieldTrackPool<FieldClass177EE0>* pool);

/** Release every track and the pool's owned storage. */
void func_002B56D0(FieldTrackPool<FieldClass177C70>* pool);

/** Release every track and the pool's owned storage. */
void func_002B5C80(FieldTrackPool<FieldClass159130>* pool);

/** Release every track and the pool's owned storage. */
void func_002B6180(FieldTrackPool<FieldClass177BE0>* pool);

/** Release every track and the pool's owned storage. */
void func_002B6680(FieldTrackPool<FieldClass174440>* pool);

/** Release every track and the pool's owned storage. */
void func_002B6BA0(FieldTrackPool<FieldClass1730F0>* pool);

#endif

/**
 * @brief Store clamped Fol and refresh its checksum when the saved record is valid.
 * @param record Checked resident record.
 * @param fol Fol value to store, limited to zero through 99,999,999.
 */
void field_set_checked_fol(struct ResidentCheckedRecord* record, s32 fol);

/**
 * @brief Clear the 32 runtime flags addressed by script keys starting at 0x5000.
 * @param values Runtime resource section containing the flags.
 */
void field_clear_flags_5000(struct FieldRuntimeValues* values);

/**
 * @brief Run field rendering and object updates until an exit is requested.
 * @param context Field context retaining update, display, and timing state.
 */
void field_run_update_loop(struct ResidentContext* context);

/**
 * @brief Initialize the field context and load its field state.
 * @param context Field context to initialize.
 */
void field_initialize_context(struct ResidentContext* context);

/**
 * @brief Run the selected field shutdown stage.
 * @param context Field context.
 * @param stage Shutdown stage.
 */
void field_run_shutdown_stage(struct ResidentContext* context, s32 stage);

/**
 * @brief Release the current update callback and retain its replacement.
 * @param context Field context owning the callback.
 * @param callback Replacement callback, or null.
 */
void field_set_update_callback(struct ResidentContext* context, struct FieldClass150C10* callback);

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
void field_update_time_step(struct ResidentContext* context, float step);

/**
 * @brief Adjust the update interval after an overrun and retain it briefly.
 * @param context Field context and timing state.
 * @param overrun Positive overrun measure; nonpositive values advance or release the hold.
 */
void field_adjust_time_step(struct ResidentContext* context, s32 overrun);

#ifdef __cplusplus
/**
 * @brief Update a scalar after a delay and report when its update timer expires.
 * @param state Timers, increment, and active-update flag.
 * @param value Scalar receiving the saved increment on each active call.
 * @return True when the active-update timer has expired.
 */
bool field_update_timed_value(FieldTimedValueState* state, float* value);

/**
 * @brief Detach and release every occupied object slot.
 * @param owner Slot owner.
 */
void field_clear_object_slots(FieldObjectSlotOwner* owner);

/**
 * @brief Register every occupied object slot with the Lib object list.
 * @param owner Slot owner.
 */
void field_register_object_slots(FieldObjectSlotOwner* owner);

/**
 * @brief Detach every occupied object slot from its current list.
 *
 * Keep the stored pointers and removal flags for later registration.
 * @param owner Slot owner.
 */
void field_detach_object_slots(FieldObjectSlotOwner* owner);

/**
 * @brief Mark the first slot containing an object for deferred release.
 *
 * Marking a slot does not detach or release its object.
 * @param owner Slot owner.
 * @param object Object to mark.
 */
void field_request_object_slot_removal(FieldObjectSlotOwner* owner, LibListObject* object);

/**
 * @brief Store and register an object in the first vacant slot.
 *
 * A full owner leaves the object with the caller.
 * @param owner Slot owner.
 * @param object Object to store and register.
 * @return True if a vacant slot was found; false when all slots are occupied.
 */
bool field_add_object_slot(FieldObjectSlotOwner* owner, LibListObject* object);
#endif

#ifdef __cplusplus
#endif

/**
 * @brief Store four in the receiver's byte at offset 0x60.
 * @param object Receiver containing the byte.
 */
void func_002B0A80(FieldByte60AE9E0* object);

/**
 * @brief Copy the receiver's float at offset 0x4C to an output location.
 * @param object Receiver containing the float.
 * @param output Destination for the value.
 */
void func_002B74B0(const FieldFloat4CAE9E0* object, float* output);

#ifdef __cplusplus
/**
 * @brief Test the two low state bits of the optional target.
 * @param object Receiver holding the optional target.
 * @return True when either bit is set; false when both are clear or the target is absent.
 */
bool func_002B0BC0(FieldFlagOwner2B0BC0* object);
#endif

/**
 * @brief Write the selected value minus the value at index one when an array exists.
 * @param object Receiver holding the value array and selector.
 * @param output Destination for the difference.
 */
void func_002B7480(FieldSampleOwner2B7480* object, float* output);

/**
 * @brief Clear the receiver's four words.
 * @param object Receiver containing the words.
 */
void func_002B8090(FieldResetWords00* object);

/**
 * @brief Clear the receiver's four words.
 * @param object Receiver containing the words.
 */
void func_002B85E0(FieldResetWords00* object);

/**
 * @brief Clear the receiver's four words.
 * @param object Receiver containing the words.
 */
void func_002B8EB0(FieldResetWords00* object);

/**
 * @brief Clear the receiver's four words.
 * @param object Receiver containing the words.
 */
void func_002BB200(FieldResetWords00* object);

/**
 * @brief Clear the receiver's four words.
 * @param object Receiver containing the words.
 */
void func_002BB8F0(FieldResetWords00* object);

/**
 * @brief Clear the receiver's four words.
 * @param object Receiver containing the words.
 */
void func_002BBDB0(FieldResetWords00* object);

/**
 * @brief Set the lower mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002B84A0(FieldSequenceState20* object, u8 mode);

/**
 * @brief Set the upper mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002B8500(FieldSequenceState20* object, u8 mode);


/**
 * @brief Set the lower mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002B8990(FieldSequenceState10* object, u8 mode);

/**
 * @brief Set the upper mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002B89F0(FieldSequenceState10* object, u8 mode);

/**
 * @brief Set the lower mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002B8D30(FieldSequenceState40* object, u8 mode);

/**
 * @brief Set the upper mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002B8D90(FieldSequenceState40* object, u8 mode);

/**
 * @brief Set the lower mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002BAC40(FieldSequenceState10* object, u8 mode);

/**
 * @brief Set the lower mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002BAD00(FieldSequenceState40* object, u8 mode);

/**
 * @brief Reset the sequence fields and set both modes to one.
 * @param object Receiver containing the sequence state.
 */
void func_002BAE90(FieldSequenceState40* object);

/**
 * @brief Set the upper mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002BB020(FieldSequenceState40* object, u8 mode);

/**
 * @brief Reset the sequence fields and set both modes to one.
 * @param object Receiver containing the sequence state.
 */
void func_002BBA30(FieldSequenceState10* object);

/**
 * @brief Set the upper mode and record whether either mode equals four.
 * @param object Receiver containing the sequence state.
 * @param mode Mode value; only its low four bits are stored.
 */
void func_002BBBC0(FieldSequenceState10* object, u8 mode);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF510(FieldObject154D50* object);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF520(FieldObject154D50* object);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF530(FieldObject154D50* object);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF540(FieldObject154D50* object);

/**
 * @brief Return the default callback value.
 * @param object Callback receiver.
 * @return One.
 */
float func_002AF590(FieldObject154D50* object);

/**
 * @brief Read the signed sequence word.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence word.
 */
s32 func_002B8070(FieldSequenceState30* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002B8080(FieldSequenceState30* object);

/**
 * @brief Read the sequence record pointer.
 * @param object Sequence receiver.
 * @return Current value of the sequence record pointer.
 */
void* func_002B8100(FieldSequenceState30* object);

/**
 * @brief Read the signed sequence word.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence word.
 */
s32 func_002B8560(FieldSequenceState20* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002B8570(FieldSequenceState20* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002B8580(FieldSequenceState20* object);

/**
 * @brief Read the sequence record pointer.
 * @param object Sequence receiver.
 * @return Current value of the sequence record pointer.
 */
void* func_002B8790(FieldSequenceState20* object);

/**
 * @brief Read the signed sequence word.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence word.
 */
s32 func_002B8A50(FieldSequenceState10* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002B8A60(FieldSequenceState10* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002B8A70(FieldSequenceState10* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.0f.
 */
float func_002B8A80(FieldSequenceState10* object);

/**
 * @brief Read the sequence record pointer.
 * @param object Sequence receiver.
 * @return Current value of the sequence record pointer.
 */
void* func_002B8AC0(FieldSequenceState10* object);

/**
 * @brief Read the signed sequence word.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence word.
 */
s32 func_002B8DF0(FieldSequenceState40* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002B8E00(FieldSequenceState40* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002B8E10(FieldSequenceState40* object);

/**
 * @brief Read the sequence record pointer.
 * @param object Sequence receiver.
 * @return Current value of the sequence record pointer.
 */
void* func_002B9080(FieldSequenceState40* object);


#ifdef __cplusplus
/**
 * @brief Copy the receiver's vector to the output.
 * @param object Sequence receiver.
 * @param output Destination vector.
 */
void func_002B7440(FieldSequenceVectorA0* object, FieldVec4B* output);

/**
 * @brief Copy the receiver's vector to the output.
 * @param object Sequence receiver.
 * @param output Destination vector.
 */
void func_002B7C80(FieldSequenceVectorC0* object, FieldVec4B* output);

#endif

/**
 * @brief Read the signed sequence word.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence word.
 */
s32 func_002BB080(FieldSequenceState40* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002BB090(FieldSequenceState40* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002BB0A0(FieldSequenceState40* object);

/**
 * @brief Read the sequence record pointer.
 * @param object Sequence receiver.
 * @return Current value of the sequence record pointer.
 */
void* func_002BB3D0(FieldSequenceState40* object);

/**
 * @brief Read the signed sequence word.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence word.
 */
s32 func_002BB7C0(FieldSequenceState30* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002BB7D0(FieldSequenceState30* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002BB7E0(FieldSequenceState30* object);

/**
 * @brief Read the sequence record pointer.
 * @param object Sequence receiver.
 * @return Current value of the sequence record pointer.
 */
void* func_002BB960(FieldSequenceState30* object);

/**
 * @brief Read the signed sequence word.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence word.
 */
s32 func_002BBC20(FieldSequenceState10* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002BBC30(FieldSequenceState10* object);

/**
 * @brief Read the signed sequence halfword.
 * @param object Sequence receiver.
 * @return Current value of the signed sequence halfword.
 */
s16 func_002BBC40(FieldSequenceState10* object);

/**
 * @brief Read the sequence record pointer.
 * @param object Sequence receiver.
 * @return Current value of the sequence record pointer.
 */
void* func_002BC010(FieldSequenceState10* object);


/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B8E20(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B8E30(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B8E40(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002B8E50(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002B9680(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B96C0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B9700(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B9740(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002B9840(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B9880(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B98C0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B9900(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002B9C00(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B9C40(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B9C80(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002B9CC0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002BB0B0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002BB0F0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002BB130(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002BB170(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002BB7F0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002BB830(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002BB870(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002BB8B0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002BBC50(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002BBC90(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_002BBCD0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002BBD10(void* object);




/**
 * @brief Initialize the field context and run its update loop.
 * @param context Field context to initialize and run.
 */
void field_initialize_and_run(struct ResidentContext* context);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
class FieldContextResourceLoader;

extern "C"
{
    s32 func_002B0D80(ResidentContext* context, s32 flag, u32 address);

    /**
     * @brief Set display alpha blending, creating or removing its update node as needed.
     *
     * Zero detaches the node and queues its removal. The display blend flag and
     * alpha reset when the queued node is destroyed.
     * @param context Field context retaining the blend node.
     * @param alpha Nonzero alpha enables blending; zero requests removal.
     */
    void field_set_display_blend(ResidentContext* context, float alpha);

    /**
     * @brief Append an already loaded resource when a request slot remains.
     * @param loader Resource loader.
     * @param buffer_address Address of the existing resource buffer.
     * @param kind Resource kind stored in the request.
     * @param release_buffer Low bit selects whether to free the buffer when releasing the request.
     */
    void field_append_loaded_resource(FieldContextResourceLoader* loader, u32 buffer_address, u8 kind, u32 release_buffer);
}
#endif

#ifdef __cplusplus
/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B41A0(FieldTrackPool<FieldClass177F70>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B5390(FieldTrackPool<FieldClass177C70>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B6310(FieldTrackPool<FieldClass174440>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B47C0(FieldTrackPool<FieldClass159390>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B4DF0(FieldTrackPool<FieldClass177EE0>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B5870(FieldTrackPool<FieldClass159130>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B5E20(FieldTrackPool<FieldClass177BE0>* pool, s32 count);

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
extern "C" s32 func_002B6820(FieldTrackPool<FieldClass1730F0>* pool, s32 count);

#endif

#endif
