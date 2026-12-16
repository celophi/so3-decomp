#ifndef SO3_OVERLAYS_1067_00_OBJECT_LISTS_H
#define SO3_OVERLAYS_1067_00_OBJECT_LISTS_H

#include "types.h"
#include "overlays/lib/screen_rect_inlines.h"
#include "main/resident_data.h"
#include "main/object_list.h"

#ifdef __cplusplus
class FieldClass150060;
struct FieldClass1515D0;
class FieldClass152430;
class FieldClass152F00;
struct FieldFlaggedListObject;
struct FieldHeldObject20;
class FieldListObject;
class FieldListOwner94;
class FieldResourceLoadTask;
class FieldResourceLoaderList;
struct FieldVec4A;
class LibTransform;
struct LibUpdateList;
struct ResidentContext;
#else
typedef struct FieldClass150060 FieldClass150060;
typedef struct FieldClass1515D0 FieldClass1515D0;
typedef struct FieldClass152430 FieldClass152430;
typedef struct FieldClass152F00 FieldClass152F00;
typedef struct FieldListObject FieldListObject;
typedef struct FieldListOwner94 FieldListOwner94;
typedef struct FieldResourceLoadTask FieldResourceLoadTask;
typedef struct FieldResourceLoaderList FieldResourceLoaderList;
typedef struct FieldVec4A FieldVec4A;
typedef struct LibTransform LibTransform;
typedef struct LibUpdateList LibUpdateList;
typedef struct ResidentContext ResidentContext;
#endif

/** Partial object linked into a circular list, with flag and state words. */
typedef struct FieldFlaggedListObject
{
    u8 unk00[8];
    struct FieldFlaggedListObject* next;
    u8 unk0c[0x64];
    s32 unk70;
    s32 unk74;
    u32 unk78;
    void* unk7c;
    u8 unk80[0xC];
    u8 unk8c_0_1 : 2;
    u8 unk8c_2 : 1;
    u8 unk8c_3_7 : 5;
    u8 unk8d[0x17B];
    u32 unk208;
} FieldFlaggedListObject;

/** 16-byte entry of the array owned by FieldEntryArrayObject: a sort value followed by three floats. */
typedef struct FieldArrayEntry10
{
#ifdef __cplusplus
    /**
     * @brief Copy the key and three values.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldArrayEntry10& operator=(const FieldArrayEntry10& entry)
    {
        unk00 = entry.unk00;
        unk04 = entry.unk04;
        unk08 = entry.unk08;
        unk0c = entry.unk0c;
        return *this;
    }

#endif
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
} FieldArrayEntry10;

/** Partial object owning a counted array of 16-byte entries, with index, nibble and flag state. */
typedef struct FieldEntryArrayObject
{
    u8 unk00[4];
    FieldArrayEntry10* unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    s32 unk18;
    float unk1c;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 unk2a_0_3 : 4;
    u8 unk2a_4_7 : 4;
    u8 unk2b_0 : 1;
    u8 unk2b_1 : 1;
    u8 unk2b_2 : 1;
    u8 unk2b_3_7 : 5;
    u8 unk2c[0x20];
    u32 unk4c;
    float unk50;
} FieldEntryArrayObject;

/** Partial record of four copied floats, a start/end pair and their cached nonzero span. */
typedef struct FieldFloatSpan1C
{
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
} FieldFloatSpan1C;

/** Partial holder of a shared image object and the hit box it lends it, reached through D_001B645C. */
typedef struct FieldHeldObject20
{
    u8 unk00[0x20];
    ResidentImageObject* unk20;
    u8 unk24[0xC];
    ResidentHitBox unk30;
    s32 unk250;
} FieldHeldObject20;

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
#ifdef __cplusplus
extern "C" {

/** Resident scale used when caching the change in an evaluated keyframe value. */
extern float g_inverse_frame_ticks;

/**
 * @brief Find the segment containing a key, or select endpoint extrapolation.
 * @param object Keyframe track.
 * @param key Sort value.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return Nonzero when the key requires endpoint extrapolation.
 */
u8 func_001E1310(FieldEntryArrayObject* object, float key, s32* lower, s32* upper);

/**
 * @brief Release listed objects, optionally preserving the focus object and clearing its track.
 * @param list Circular list sentinel; traversal also stops at a null link.
 * @param preserve_focus Nonzero to clear the focus object's track instead of releasing the object.
 */
void func_001DEF70(FieldClass150060* list, s32 preserve_focus);
}

#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Call func_00234000 for each listed object whose flag bit 3 is set.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 */
void func_001DEE90(FieldFlaggedListObject* list);

/**
 * @brief Call func_00233620 for each listed object whose flag bit 3 is set.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 */
void func_001DEF00(FieldFlaggedListObject* list);

/**
 * @brief Report the fixed value 0 for this receiver class.
 * @param object Receiver of the virtual call.
 * @return Always 0.
 */
s32 func_001DF2B0(const void* object);

/**
 * @brief Report the fixed value 0 for this receiver class.
 * @param object Receiver of the virtual call.
 * @return Always 0.
 */
s32 func_001DF2C0(const void* object);

/**
 * @brief Report the fixed value 0 for this receiver class.
 * @param object Receiver of the virtual call.
 * @return Always 0.
 */
s32 func_001DF2D0(const void* object);

/**
 * @brief Default virtual handler that performs no work.
 * @param object Receiver of the virtual call.
 */
void func_001DF2F0(void* object);

/**
 * @brief Wrap a key into the entry span, recording the whole number of spans at offset 0x18.
 * @param object Receiver owning the entry array, the span at offset 0x1C and the count at 0x20.
 * @param key Key to wrap.
 * @return key minus the recorded number of spans; mirrored back from the last entry on odd counts
 *         when the low nibble at 0x2A is 3 and the count is negative, or the high nibble is 3 and
 *         the count is positive. key unchanged when the count is zero.
 */
float func_001E1230(FieldEntryArrayObject* object, float key);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {
/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* field_allocate_preload_buffer(FieldListObject* loader, u32 size, s32 mode);
}

#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find a listed object whose flag word shares a bit with the mask and whose word at offset 0x70 matches the key.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 * @param key Value compared with the word at offset 0x70.
 * @param mask Bits tested against the flag word at offset 0x78.
 * @return The first matching object, or null if none matches.
 */
FieldFlaggedListObject* func_001DEE30(FieldFlaggedListObject* list, s32 key, u32 mask);

/**
 * @brief Detach the supplied object and invoke its release handler.
 * @param list First argument; unused by this callee.
 * @param object Object to detach and release.
 */
void func_001DEDF0(void* list, void* object);
#ifdef __cplusplus
}
#endif

#ifndef __cplusplus

/**
 * @brief Update the attached field state.
 * @param object Receiver to update.
 * @param enable Boolean setting to apply.
 * @param update Nonzero to store the setting in the receiver.
 */
void func_00204370(void* object, u8 enable, s32 update);
#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Invoke the receiver's virtual handler at vtable offset 0x20, passing its word at offset 0x74.
 * @param object Receiver of the virtual call.
 */
void func_00227130(void* object);

/**
 * @brief Set two state bits and a float when the receiver allows the update.
 * @param object Receiver with state bytes at offsets 0x6D2 and 0x6D3.
 * @param flag Value stored in bit 7 at offset 0x6D2.
 */
void func_00220150(void* object, s32 flag);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
extern "C" {

/**
 * @brief Poll other loaders in reverse snapshot order until one reports released buffers.
 * @param owner Resource-loader list whose registered nodes are inspected.
 * @param excluded Loader whose buffers must be retained.
 * @return One when a loader reports released buffers, otherwise zero.
 */
u8 field_reclaim_loader_buffers(FieldResourceLoaderList* owner, FieldListObject* excluded);
}

#endif
#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Release the object stored at offset 0x548 through its virtual handler at vtable offset 0x10, then clear the field.
 * @param object Receiver owning the stored object.
 */
void func_00233620(void* object);

/**
 * @brief Create and register the object stored at offset 0x548 when the current state permits it.
 * @param object Receiver owning the stored object.
 */
void func_00234000(void* object);

/**
 * @brief Submit a newly allocated request for the actor when its state bits permit, then update those bits.
 * @param actor Actor whose state bits are checked and updated.
 * @param flag Nonzero to give the request a pseudo-random bit.
 */
void func_002379A0(FieldClass152F00* actor, s32 flag);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Pass the table entries of each listed type-0x8 object to the g_renderer manager.
 *
 * Objects whose func_00204420 check fails or that have no table at offset 0x7C
 * are skipped. At most 32 entries are collected per object.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 */
extern "C" void func_001DD5E0(FieldClass150060* list);

/**
 * @brief Run each listed object's type-specific update.
 *
 * Type-0x400 objects run slot 37 with 1; type-0x20000 objects are detached and
 * released; type-0x20 objects without an object at offset 0x148 copy the vector
 * at offset 0x670 through slot 15. Afterwards the D_001B645C holder, if any,
 * releases its attached object and clears its word at offset 0x250.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 */
extern "C" void func_001DD860(FieldClass150060* list);

/**
 * @brief Update the type-0x2 and type-0x20000 objects in a list through slots 12 and 14.
 *
 * Objects whose word at offset 0x70 has its sign bit set are skipped. With mode
 * 2 or more, each object's own bits 5 and 6 at offset 0x8C select the settings
 * and type-0x10 objects are also passed to func_00220150; otherwise mode and arg
 * are passed to slot 12.
 * @param list Head of a circular object list.
 * @param mode Setting passed to slot 12, or 2 or more to use each object's own settings.
 * @param arg Update argument passed to slot 12 when mode is below 2.
 */
extern "C" void func_001DD9A0(FieldClass150060* list, s8 mode, s32 arg);

/**
 * @brief Test the listed type-0x1 objects other than self with func_0045BD20.
 *
 * Objects with type bit 0x10000 but not 0x200, failing func_00204420, with bit 3
 * at offset 0x204 set, or without an object at offset 0xA8 are skipped.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 * @param self Object to skip; nothing is tested when bit 22 at its offset 0x204 is set.
 * @param arg0 First argument passed to func_0045BD20.
 * @param arg1 Second argument passed to func_0045BD20.
 * @return 1 when a test succeeds, otherwise 0.
 */
extern "C" s32 func_001DDBA0(FieldClass150060* list, FieldClass152430* self, void* arg0, void* arg1);

/**
 * @brief Find the first listed type-0x1 object whose shape passes func_0045F5A0 against the target's shape.
 *
 * Objects equal to the target, with type bit 0x10000 but not 0x200, type-0x10
 * objects with a positive float at offset 0x638, objects failing
 * func_00204420, with bit 3 at offset 0x204 set, or without an object at offset
 * 0xA8 are skipped. When the target is a type-0x20 object with bit 0 at offset
 * 0x69F set, type-0x10 objects are skipped; type-0x20 objects are skipped when
 * their own bit 0 at offset 0x69F is set or the target is a type-0x10 object
 * with a positive float at offset 0x638.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 * @param target In: object whose shape is tested; nothing is tested when bit 22 at its offset 0x204 is set. Out: the object found.
 * @return True when an object is found; it is also stored at the list's offset 0x94.
 */
extern "C" bool func_001DDD30(FieldListOwner94* list, FieldClass152430** target);

/** Resident Lib list that many Field objects insert themselves into. */
extern "C" LibUpdateList* g_update_list;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Call func_002379A0 with a nonzero flag for each listed object whose flag bit 3 is set.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 */
void func_001DD570(FieldFlaggedListObject* list);

/**
 * @brief Clear the word at offset 0x208 for each listed object whose flag bit 1 is set.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 */
void func_001DD6E0(FieldFlaggedListObject* list);

/**
 * @brief Find a listed object with a matching key, bit 2 at offset 0x8C clear and a nonnull pointer at offset 0x7C.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 * @param key Value compared with the word at offset 0x74.
 * @return The first matching object, or null if none matches.
 */
FieldFlaggedListObject* func_001DDF50(FieldFlaggedListObject* list, s32 key);

/**
 * @brief Update the table of every listed object that has one at offset 0x7C.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 * @param flag Nonzero to enable the setting passed to func_004728A0.
 */
void func_001DE400(FieldFlaggedListObject* list, s32 flag);

/**
 * @brief Append listed objects to the field context's queue, all of them or only those with a nonzero word at offset 0x70.
 * @param list Head of a circular object list; traversal stops on return to it or at a null link.
 * @param only_keyed Nonzero to skip objects whose word at offset 0x70 is zero.
 */
void func_001DE470(FieldFlaggedListObject* list, s32 only_keyed);

/**
 * @brief Append an object to the ring buffer at offset 0x220 unless it is full.
 * @param queue Receiver owning the ring buffer.
 * @param object Object to append.
 * @return 1 when the object was appended, 0 when the buffer is full.
 */
s32 func_0024CE10(void* queue, void* object);

extern FieldHeldObject20* D_001B645C;

/**
 * @brief Detach and release the object at offset 0x20 through its virtual handler at vtable offset 0x10, then clear the pointer.
 * @param object Holder of the attached object; nothing happens when the pointer is null.
 */
void func_0027E7D0(FieldHeldObject20* object);
#ifdef __cplusplus
/**
 * @brief Test the two low state bits of the optional target.
 * @param object Receiver holding the optional target.
 * @return True when either bit is set; false when both are clear or the target is absent.
 */
bool func_002B0BC0(FieldFlagOwner2B0BC0* object);

}
#endif

#ifdef __cplusplus

/** Root of the FieldListObject hierarchy, with vtable D_150050 in main data. */
class FieldClass150050
{
public:
    virtual ~FieldClass150050()
    {
    }
};

/** Intermediate base with two list links, with vtable D_150060 in main data. */
class FieldClass150060 : public FieldClass150050
{
public:
    /** @brief Clear the link words. */
    FieldClass150060()
    {
        unk04 = 0;
        unk08 = 0;
    }

    virtual ~FieldClass150060()
    {
    }

    FieldClass150060* unk04;
    FieldClass150060* unk08;
};

/**
 * @brief Field object registered with a Lib intrusive list.
 *
 * The owner points to the Lib list subobject, which can sit inside a larger
 * list object. Registration and node updates use the shared list interface.
 */
class FieldListObject : public FieldClass150060
{
public:
    /** @brief Clear the registration flag, state byte and list owner. */
    FieldListObject()
    {
        is_listed = 0;
        unk0f = 0;
        owner = 0;
    }

    /** @brief Detach from the owning list, then destroy the node. */
    virtual ~FieldListObject()
    {
        lib_object_detach_owner(this);
    }

    /**
     * @brief Report the list kind used when registration requests the default.
     *
     * This is separate from list_kind, which records the kind chosen by the
     * owner. An explicit insertion kind or later kind change can differ.
     * @return Three in the base implementation.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the object through its virtual destructor. */
    virtual void func_001DD7B0();

    /**
     * @brief Advance this registered object's state.
     *
     * Called during the owning list's update pass. The base does no work;
     * overrides can detach this node or queue it for release.
     */
    virtual void update();

    /** @brief Default handler that performs no work. */
    virtual void func_001DD410();

    s16 list_kind;
    u8 is_listed;
    u8 unk0f;
    LibUpdateList* owner;
};

/**
 * Partial base class with two virtual handlers, with vtable D_150000 in main
 * data. Slot 1 is named after its lowest known override (func_001DDB30); its
 * own implementation is func_001DF370.
 */
class FieldClass1DD400
{
public:
    /** @brief Default handler that performs no work. */
    virtual void func_001DD400();

    /**
     * @brief Default handler that performs no work.
     * @param arg Pointer argument; the FieldResourcePreloader state machine passes null and
     *        FieldResourceRequestHandler's override reads its word at offset 0x1C.
     */
    virtual void func_001DDB30(void* arg);
};

// TODO: guessed. Something keeps the FieldClass1DD400 base at 0x90, and an
// 8-byte-aligned intermediate base adds a vtable store the constructor doesn't have.
struct FieldClass14FE30Word8C
{
    u32 unk8c;
};

/** Partial class with bases at offsets 0x78 and 0x90 and a Lib member at 0xA0, with vtable D_14FE30 in main data. */
class FieldClass14FE30 : public LibUpdateList, public FieldListObject, public FieldClass14FE30Word8C, public FieldClass1DD400
{
public:
    static void* operator new(u32 size);

    FieldClass14FE30();

    // TODO: guessed. An inline first virtual makes every unit that needs the
    // vtable emit it, and the game keeps object_lists' thunk copies.
    /** @brief Detach the FieldListObject base and queue it on the resident object queue. */
    virtual void func_001DD7B0();

    /** @brief Detach the member at offset 0xA0, then destroy the object. */
    virtual ~FieldClass14FE30();

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        func_004DB570(object);
    }

    /**
     * @brief Call func_00227130 for each listed object whose flag bit 1 is set.
     * @param arg Unused interface argument.
     */
    virtual void func_001DDB30(void* arg);

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /**
     * @brief Sort the list items by height, then run their per-frame handlers.
     *
     * Items are collected into a temporary array and bubble-sorted from the
     * second entry on by unk464 (type-0x400 objects) or the y component of
     * unk20. Unless the context object at offset 0x8 has a positive float at
     * offset 0x90, live type-0x2 items then run slots 21, 23 and 24; every live
     * item runs slot 13. Nothing happens when bit 7 at context offset 0xDD is set.
     */
    virtual void update_nodes();

    /**
     * @brief Point the context's FieldBattleResourcePreloader at the nearest live type-0x20 list item.
     *
     * Skipped while context flags or the focus object block it. Otherwise runs
     * the per-frame list handler, then finds the type-0x20 item nearest to the
     * context object at offset 0x18 among those with a valid word at offset
     * 0x690. The context's FieldBattleResourcePreloader, created on first use, is updated
     * through set_resource_selection when its settings differ from that item's.
     */
    virtual void update();

    u32 unk94;
    u64 unk98;
    LibTransform unkA0;
};

/** @brief Detach the FieldListObject base and queue it on the resident object queue. */
inline void FieldClass14FE30::func_001DD7B0()
{
    FieldListObject& base = *this;
    lib_object_detach_owner(&base);
    resident_enqueue_object(g_resident_release_queues, static_cast<FieldListObject*>(this));
}

/**
 * @brief Shared lifecycle for resource loaders registered with the field context.
 *
 * Derived loaders advance reads, release request buffers and schedule their
 * own removal. The 24-byte base keeps the load kind and current state; its
 * vtable at 0x150010 leaves the three lifecycle operations pure virtual.
 */
class FieldResourceLoadTask : public FieldListObject
{
public:
    /** @brief Initialize load kind 5 and the idle request state. */
    FieldResourceLoadTask()
    {
        load_kind = 5;
        request_state = 0;
    }

    virtual ~FieldResourceLoadTask()
    {
    }

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and queue it on the resident object queue. */
    virtual void func_001DD7B0();

    /**
     * @brief Advance resource reads or handle a cancellation request.
     * @param cancel_request One requests cancellation; zero advances loading.
     */
    virtual void update_requests(s32 cancel_request) = 0;

    /**
     * @brief Poll cancellation and release request buffers when cleanup can proceed.
     * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
     */
    virtual s32 poll_request_release() = 0;

    /**
     * @brief Cancel pending reads or queue the loader for removal.
     * @return One after queuing the loader for removal, otherwise zero while reads finish.
     */
    virtual s32 request_removal() = 0;

    /**
     * @brief Read the loader kind used when coordinating resource requests.
     * @return The stored load kind.
     */
    virtual u8 get_load_kind();

    u8 load_kind;
    u8 request_state;
};

/** Seven-float interpolation state followed by vtable D_159960. */
class FieldClass159960 : public FieldFloatSpan1C
{
public:
    FieldClass159960();

    /**
     * @brief Copy four coefficients and cache the segment's key range, using 1.0f when the range is empty.
     * @param a First coefficient, stored at offset 0.
     * @param b Second coefficient, stored at offset 8.
     * @param c Third coefficient, stored at offset 4.
     * @param d Fourth coefficient, stored at offset 0xC.
     * @param start First key, stored at offset 0x10.
     * @param end Last key, stored at offset 0x14.
     */
    virtual void func_001E11E0(const float* a, const float* b, const float* c, const float* d, float start, float end);

    /**
     * @brief Evaluate the interpolation state.
     * @param key Sort value.
     * @return Interpolated value.
     */
    virtual float func_002B6DF0(float key) = 0;
};

/** Interpolation state with vtable D_1591D0, installed by the keyframe constructor. */
class FieldClass1591D0 : public FieldClass159960
{
public:
    /**
     * @brief Evaluate the four cached coefficients through the resident interpolation routine.
     * @param key Sort value.
     * @return Interpolated value.
     */
    virtual float func_002B6DF0(float key);
};

/** Root of the keyframe classes, with only a destructor, with vtable D_14FF50 in main data. */
class FieldClass14FF50
{
public:
    virtual ~FieldClass14FF50()
    {
    }
};

/**
 * Partial keyframe base with a counted array of 16-byte entries, with vtable
 * D_150090 in main data. Slots 14, 16 and 30-33 are pure virtual. Slots are
 * named after the first implementation.
 */
class FieldClass150090 : public FieldClass14FF50
{
public:
    /** @brief Clear the pooled flag and reset the keyframe state. */
    FieldClass150090();

    /** @brief Free the entry array, then destroy the object. */
    virtual ~FieldClass150090();

    /**
     * @brief Replace the entry array with count new entries.
     * @param count Number of entries.
     */
    virtual void func_001DFB70(s32 count);

    /**
     * @brief Install an entry array, set both counts, mark the array as installed and cache its span.
     * @param count Number of entries; must be at least one.
     * @param entries Entry array to install.
     */
    virtual void func_001DFF70(s32 count, FieldArrayEntry10* entries);

    /**
     * @brief Store the low nibble at offset 0x2A, then set flag bit 0 at offset 0x2B when either nibble is 4.
     * @param value Value whose low four bits are stored.
     */
    virtual void func_001DFC10(s32 value);

    /**
     * @brief Store the high nibble at offset 0x2A, then set flag bit 0 at offset 0x2B when either nibble is 4.
     * @param value Value whose low four bits are stored.
     */
    virtual void func_001DFC70(s32 value);

    /**
     * @brief Read the signed cycle count at offset 0x18.
     * @return The stored count.
     */
    virtual s32 func_001DFCD0() const;

    /**
     * @brief Append an entry through slot 24.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     * @return The result of slot 24.
     */
    virtual s32 func_001E1470(const float* x, const float* y, const float* z, float key);

    /** @brief Default virtual handler that performs no work. */
    virtual void func_001DF220();

    /**
     * @brief Set an entry through slot 25.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return The result of slot 25.
     */
    virtual s32 func_001E14A0(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Insert an entry through slot 26.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return The result of slot 26.
     */
    virtual s32 func_001E14D0(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Default entry reader that returns zero.
     * @param index Entry index.
     * @param key Receives the sort value, or null.
     * @param x Receives the first component, or null.
     * @param y Receives the second component, or null.
     * @param z Receives the third component, or null.
     * @return Always 0.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, float* x, float* y, float* z) const;

    /**
     * @brief Add an entry through slot 27.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     */
    virtual void func_001E1500(const float* x, const float* y, const float* z, float key);

    /** @brief Default virtual handler that performs no work. */
    virtual void func_001DF300();

    /**
     * @brief Test whether an entry has exactly the given sort value.
     * @param key Sort value to find.
     * @return 1 when a matching entry exists, otherwise 0.
     */
    virtual s32 func_001DFF20(float key) const;

    /**
     * @brief Pure virtual handler slot 14.
     * @param out Receives a value.
     */
    virtual void func_001DFA40(float* out) const = 0;

    /**
     * @brief Wrap a value into the span between the first and last entry sort values.
     * @param value Value to wrap.
     * @return value reduced by a whole number of spans, or value unchanged when that number is zero.
     */
    virtual float func_001DFDE0(float value) const;

    /**
     * @brief Pure virtual handler slot 16.
     * @param out Receives a value.
     */
    virtual void func_001DFA30(float* out) const = 0;

    /**
     * @brief Compute the span between the first and last entry sort values.
     * @return The span, or 0.0f when fewer than two entries exist.
     */
    virtual float func_001DFED0() const;

    /**
     * @brief Store slot 30's value for a sort value.
     * @param key Sort value.
     * @param out Receives the value.
     */
    virtual void func_001DFD50(float key, float* out);

    /**
     * @brief Read the signed entry count at offset 0x20.
     * @return The stored count.
     */
    virtual s16 func_001DFCE0() const;

    /** @brief Delete the object through its virtual destructor. */
    virtual void func_001DF230();

    /**
     * @brief Read the entry array pointer at offset 4.
     * @return The stored entry array, possibly null.
     */
    virtual FieldArrayEntry10* func_001DFD80() const;

    /**
     * @brief Reset the entry array pointer, counters, indices, nibbles and ownership flags.
     */
    virtual void func_001DFAE0();

    /**
     * @brief Read the signed halfword at offset 0x22.
     * @return The stored halfword.
     */
    virtual s16 func_001DFCF0() const;

    /**
     * @brief Default append handler.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     * @return Always 0.
     */
    virtual s32 func_001DFD00(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Default set handler.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return Always 0.
     */
    virtual s32 func_001DFD10(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Default insert handler.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return Always 0.
     */
    virtual s32 func_001DFD20(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Default add handler.
     * @param x First component, or null.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     */
    virtual void func_001DFD30(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Report a fixed zero value for this receiver class.
     * @return Always 0.0f.
     */
    virtual float func_001DFD40() const;

    /**
     * @brief Find the first entry with the requested sort value.
     * @param key Sort value to find.
     * @return The entry's first component, or zero when no entry matches.
     */
    virtual float func_001DFE70(float key);

    /**
     * @brief Pure virtual evaluation slot 30.
     * @param key Sort value.
     * @return The value for key.
     */
    virtual float func_001E0380(float key) = 0;

    /**
     * @brief Pure virtual append slot 31.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @param key Sort value.
     * @return A status value.
     */
    virtual s32 func_001E02C0(const float* x, const float* y, const float* z, float key) = 0;

    /**
     * @brief Pure virtual set slot 32.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @return A status value.
     */
    virtual s32 func_001E0220(s32 index, float key, const float* x, const float* y, const float* z) = 0;

    /**
     * @brief Pure virtual insert slot 33.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @return A status value.
     */
    virtual s32 func_001E0100(s32 index, float key, const float* x, const float* y, const float* z) = 0;

    /** @brief Free the entry array unless bit 1 at offset 0x2B marks it as external. */
    void func_001DFD90();

    FieldArrayEntry10* unk04;
    FieldArrayEntry10 unk08;
    s32 unk18;
    float unk1c;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    u8 unk2a_0_3 : 4;
    u8 unk2a_4_7 : 4;
    u8 unk2b_0 : 1;
    u8 unk2b_1 : 1;
    u8 unk2b_2 : 1;
    u8 unk2b_3_7 : 5;
};

/** Partial three-component keyframe class, with vtable D_14FEB0 in main data. */
class FieldClass14FEB0 : public FieldClass150090
{
public:
    /**
     * @brief Copy one entry's sort value and floats to the optional outputs.
     * @param index Entry index; rejected unless below the halfword at offset 0x22.
     * @param key Optional destination for the sort value.
     * @param x Optional destination for the first float.
     * @param y Optional destination for the second float.
     * @param z Optional destination for the third float.
     * @return 1 when the entry was read, or 0 when the array is null or the index is rejected.
     */
    virtual s32 func_001DF2E0(s32 index, float* key, float* x, float* y, float* z) const;

    /** @brief Clear the cached change and reset the entry array state. */
    virtual void func_001DFAE0();

    /**
     * @brief Evaluate the keyframe track, applying its wrap and extrapolation modes.
     * @param key Sort value.
     * @return Evaluated value; also updates the cached value and scaled change.
     */
    virtual float func_001E0380(float key);

    virtual ~FieldClass14FEB0()
    {
    }

    /**
     * @brief Append an entry, using 0 for a missing second or third component.
     * @param x First component.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     * @return The result of slot 31.
     */
    virtual s32 func_001E1470(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Set an entry, using 0 for a missing second or third component.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return The result of slot 32.
     */
    virtual s32 func_001E14A0(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Insert an entry, using 0 for a missing second or third component.
     * @param index Entry index.
     * @param key Sort value.
     * @param x First component.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @return The result of slot 33.
     */
    virtual s32 func_001E14D0(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Add an entry, using 0 for a missing second or third component.
     * @param x First component.
     * @param y Second component, or null.
     * @param z Third component, or null.
     * @param key Sort value.
     */
    virtual void func_001E1500(const float* x, const float* y, const float* z, float key);

    /** @brief Add an all-zero entry with sort value 0 through slot 11. */
    virtual void func_001DF300();

    /**
     * @brief Virtual handler slot 34.
     * @param x First component.
     * @param y Second component.
     * @param z Third component.
     * @param key Sort value.
     */
    virtual void func_001E0080(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Store the difference between the float at offset 4 of the last and first entries.
     * @param out Destination for the difference; unchanged when the array pointer is null.
     */
    virtual void func_001DFA40(float* out) const;

    /**
     * @brief Copy the float at offset 0x50 to the output.
     * @param out Destination for the float.
     */
    virtual void func_001DFA30(float* out) const;

    /**
     * @brief Append an entry after the active ones and refresh the cached span.
     * @param x First float to store.
     * @param y Second float to store.
     * @param z Third float to store.
     * @param key Sort value to store.
     * @return 1 when the entry was appended, or 0 when the array is null or full.
     */
    virtual s32 func_001E02C0(const float* x, const float* y, const float* z, float key);

    /**
     * @brief Write one entry, refreshing the cached span when it is the last active entry.
     * @param index Entry index; rejected unless below the halfword at offset 0x22.
     * @param key Sort value to store.
     * @param x First float to store.
     * @param y Second float to store.
     * @param z Third float to store.
     * @return 1 when the entry was written, or 0 when the array is null or the index is rejected.
     */
    virtual s32 func_001E0220(s32 index, float key, const float* x, const float* y, const float* z);

    /**
     * @brief Insert an entry before the given active index, shifting later entries up by one.
     * @param index Insertion index; rejected unless below the active count.
     * @param key Sort value to store.
     * @param x First float to store.
     * @param y Second float to store.
     * @param z Third float to store.
     * @return 1 when the entry was inserted, or 0 when the array is null, full or the index is rejected.
     */
    virtual s32 func_001E0100(s32 index, float key, const float* x, const float* y, const float* z);

    FieldClass1591D0 unk2c;
    float unk4c;
    float unk50;
};

/**
 * Partial 28-byte resource request, with vtable D_1530C0 in main data. Its
 * vtable pointer follows its data at offset 0x18.
 */
class FieldResourceRequest
{
public:
    /** @brief Clear request state without releasing storage or changing the capacity. */
    void reset_request()
    {
        file_key = -1;
        buffer_base = 0;
        request_address = 0;
        unk16_0 = 0;
        unk16_1 = 1;
        unk08_0 = 0;
        unk16_2 = 0;
        slot_index = 0;
        kind = 0;
    }

    /** @brief Reset request state with buffer ownership enabled. */
    FieldResourceRequest()
    {
        reset_request();
    }

    u32 byte_capacity;
    u32 buffer_base;
    u8 unk08_0 : 1;
    u8 unk08_1_7 : 7;
    u8 unk09[3];
    s32 file_key;
    u32 request_address;
    u8 slot_index;
    u8 kind;
    u8 unk16_0 : 1;
    u8 unk16_1 : 1;
    u8 unk16_2 : 1;
    u8 unk16_3_7 : 5;
    u8 unk17;

    /** @brief Release the buffer through its virtual handler, then reset the request. */
    void release()
    {
        release_buffer();
        reset_request();
    }

    /**
     * @brief Return the buffer address, aligned to 128 bytes unless bit 0
     *        at offset 8 or bit 2 at offset 0x16 is set.
     * @return The raw or aligned buffer address.
     */
    u32 buffer_address() const
    {
        if (unk08_0 || unk16_2)
        {
            return buffer_base;
        }

        return (buffer_base + 0x7F) & ~0x7F;
    }

    /**
     * @brief Set the record's byte capacity, rounded up to a 2048-byte block.
     * @param capacity Requested capacity in bytes.
     */
    void set_capacity(u32 capacity)
    {
        byte_capacity = (capacity + 0x7FF) & ~0x7FF;
    }

    /**
     * @brief Free the buffer when this request owns it.
     * @return One if the buffer was freed, otherwise zero.
     */
    virtual s32 release_buffer();
};

/**
 * @brief Resource request with completion and cancellation flags for preloading.
 *
 * The 32-byte record retains the base's vtable pointer at offset 0x18.
 */
class FieldPreloadRequest : public FieldResourceRequest
{
public:
    /** @brief Initialize a request with neither completion nor cancellation pending. */
    FieldPreloadRequest();

    /**
     * @brief Clear the preload flags and release the request's buffer.
     * @return The base request's release result.
     */
    virtual s32 release_buffer();

    u8 read_complete : 1;
    u8 cancel_pending : 1;
    u8 unk1c_2_7 : 6;
    u8 unk1d[3];
};

/**
 * @brief Preload a counted array of resources through the resident request queue.
 *
 * The 52-byte object has its completion callback base at offset 0x18.
 * Its primary vtable is at 0x14FFB0; the callback part follows at 0x14FFDC.
 */
class FieldResourcePreloader : public FieldResourceLoadTask, public FieldClass1DD400
{
public:
    /** @brief Clear the record array and state, set the defaults, then reset the records. */
    FieldResourcePreloader();

    /** @brief Free the record array, then destroy the object. */
    virtual ~FieldResourcePreloader();

    /**
     * @brief Advance resource reads or wait for their cancellation and cleanup.
     * @param flag One to request cancellation, zero to continue loading.
     */
    virtual void update_requests(s32 flag);

    /**
     * @brief Poll cancellation and release the requests when cleanup can proceed.
     *
     * State 1 releases every record not flagged by bit 0 at its offset 0x08 and moves to
     * state 10. State 10 only reports. State 9 waits while field_records_blocked() reports
     * a block; otherwise, like any other state, it notes whether a record still has a
     * nonzero buffer address, releases all request_capacity records,
     * and resets the state and current request index.
     * @return 1 if that scan found such a record, otherwise 2 if a record still has a
     *         nonzero buffer address, otherwise 0.
     */
    virtual s32 poll_request_release();

    /**
     * @brief Cancel pending reads or queue the preloader for removal.
     *
     * State 1 cancels reads for records that do not borrow their buffers and
     * enters state 7. States 9 and 10 also enter state 7. That state waits for
     * update_requests to finish the reads and queue removal; other states
     * queue the object immediately through func_001DD7B0.
     * @return One after queuing the preloader for removal, otherwise zero.
     */
    virtual s32 request_removal();

    /**
     * @brief Queue a read into the current request's buffer.
     *
     * A missing buffer leaves the request unchanged. Otherwise keeps the resident
     * queue slot in request_address, enters state 1 and clears callback_ready.
     */
    virtual void start_current_read();

    /** @brief Advance past the completed read and skip requests marked as finished. */
    virtual void advance_requests();

    /** @brief Reset the request records, counts and current index without freeing buffers. */
    virtual void reset_requests();

    /** @brief Release the buffer of every allocated request record. */
    virtual void release_requests();

    /**
     * @brief Flush the cache and mark the current read ready for completion handling.
     * @param arg Unused callback argument.
     */
    virtual void func_001DDB30(void* arg);

    /**
     * @brief Replace the record array with count newly constructed records.
     * @param count Number of records to allocate.
     */
    void allocate_requests(s32 count);

    FieldPreloadRequest* requests;
    u32 unk20;
    s32 request_capacity;
    s32 request_priority;
    u8 unk2c;
    u8 request_count;
    u8 current_request;
    u8 unk2f;
    u8 unk30_0 : 1;
    u8 callback_ready : 1;
    u8 unk30_2_7 : 6;
};

/**
 * Partial list head reached through a listed object's owner pointer at offset
 * 0x10, recording the last object found by func_001DDD30.
 */
class FieldListOwner94 : public FieldClass150060
{
public:
    u8 unk0c[0x88];
    FieldClass150060* unk94;
};
#endif

#endif
