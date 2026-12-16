#ifndef SO3_OVERLAYS_1067_00_TEXT_0024C4B0_H
#define SO3_OVERLAYS_1067_00_TEXT_0024C4B0_H

#include "types.h"


#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Append an object to the ring buffer at offset 0x220 unless it is full.
 * @param queue Receiver owning the ring buffer.
 * @param object Object to append.
 * @return 1 when the object was appended, 0 when the buffer is full.
 */
s32 func_0024CE10(void* queue, void* object);

/**
 * @brief Append an object to the ring buffer at offset 0x20 unless it is full.
 * @param queue Receiver owning the ring buffer.
 * @param object Object to append, or null.
 * @return 1 when the object was appended or is null, 0 when the buffer is full.
 */
s32 func_0024CE80(void* queue, void* object);

#ifdef __cplusplus
}

#include "overlays/1067-00/text_00207AF0.h"

/** Box with the sphere around it and its half size. */
struct FieldBounds40
{
    /**
     * @brief Copy the corners, the sphere and the half size.
     * @param other Box to copy.
     * @return This box.
     */
    FieldBounds40& operator=(const FieldBounds40& other);

    FieldVec4B min;
    FieldVec4B max;
    FieldVec4B sphere;
    FieldVec4B half_size;
};

/** Channel bounds: the box around the shape and the three spheres stacked inside it. */
struct FieldChannelVolume
{
    /**
     * @brief Copy the box and the spheres.
     * @param other Volume to copy.
     * @return This volume.
     */
    FieldChannelVolume& operator=(const FieldChannelVolume& other)
    {
        bounds = other.bounds;
        spheres[0] = other.spheres[0];
        spheres[1] = other.spheres[1];
        spheres[2] = other.spheres[2];
        return *this;
    }

    FieldBounds40 bounds;
    FieldVec4B spheres[3];
};

/**
 * @brief Set a box's corners, then derive the sphere around it and its half size.
 * @param bounds Box to set.
 * @param min Minimum corner.
 * @param max Maximum corner.
 */
extern "C" void func_0024CA20(FieldBounds40* bounds, const FieldVec4A* min, const FieldVec4A* max);

class FieldClass1535B0;

/**
 * @brief Pose a scene node and all its children at the actor's animation frame.
 * @param object Actor holding the animation at 0x318 and the frame at 0x31C.
 * @param node Node to pose.
 */
extern "C" void func_0024DA50(FieldClass1535B0* object, LibTransform* node);

/**
 * @brief Start or stop the animation on a node and its children.
 * @param object Actor that owns the node.
 * @param node Node to start from.
 * @param stop Nonzero to stop the animation.
 */
extern "C" void func_0024DC50(FieldClass1535B0* object, LibTransform* node, bool stop);

/**
 * Partial 0x140-byte FieldClass154D20 with vtable D_153570 in main data and a
 * FieldClass1515D0 member at offset 0x80. Its constructor is func_0024CB40.
 */
class FieldClass153570 : public FieldClass154D20
{
public:
    /** @brief Set up the embedded single-shape data. */
    FieldClass153570();

    virtual ~FieldClass153570();

    /** @brief Do nothing. */
    virtual void func_0020BDA0();

    /**
     * @brief Copy the source channel.
     * @param other Source channel.
     */
    virtual void func_0020BD00(FieldClass154D20* other);

    /**
     * @brief Store the channel context.
     * @param context Context pointer.
     */
    virtual void func_0020BCF0(void* context);

    /**
     * @brief Return the FieldClass1515D0 member at offset 0x80.
     * @return The member.
     */
    virtual FieldClass1515D0* func_001DDCD0();

    FieldChannelVolume volume;
    FieldClass1515D0 unk80;
    FieldShapeData30 unk90;
    u32 unkC0;
    void* unkC4;
    u8 unkC8;
    u8 unkC9;
    u8 unkCA;
    u8 unkCB;
    s16 unkCC;
    s16 unkCE;
    FieldVec4A unkD0;
    FieldShapeRecord20 unke0[3];
};

extern "C" void func_0024C6E0(FieldClass153570* channel);
#endif

#ifdef __cplusplus
#include "overlays/1067-00/text_001DD3C0.h"

/**
 * Field context release queue: one ring of objects to delete and one ring of objects to release, each with 0x80 slots
 * and a write index that starts one ahead of the read index.
 */
/**
 * View of a release ring entry: FieldClass150F90's first virtual slots, with the slot 0x24 handler taking the word
 * the ring passes it.
 */
// TODO: The ring calls func_00204E40's slot with a zero word, but FieldClass150F90's overrides call their bases
// without one; I don't know the ring's real element type yet.
class FieldReleaseEntry
{
public:
    virtual ~FieldReleaseEntry();

    virtual s32 get_default_list_kind();

    virtual void func_001DD7B0();

    virtual void update();

    virtual void func_001DD410();

    virtual void func_00204210();

    virtual s32 func_00204A10(s32 key);

    /**
     * @brief Release the entry.
     * @param value Always zero from the ring.
     */
    virtual void func_00204E40(s32 value);
};

class FieldClass153590 : public FieldListObject
{
public:
    /** @brief Start both rings empty. */
    FieldClass153590();

    /** @brief Delete and release everything still queued, then destroy the queue. */
    virtual ~FieldClass153590();

    /**
     * @brief Report the queue's list kind.
     * @return Always 8.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release or delete up to six queued objects. */
    virtual void update();

    s32 delete_write;
    s32 delete_read;
    s32 delete_count;
    FieldListObject* deletes[0x80];
    s32 release_write;
    s32 release_read;
    void* releases[0x80];
};

/**
 * @brief Step a ring index, wrapping at the ring size.
 * @param index Current index.
 * @return The next index.
 */
static inline s32 ring_next(s32 index)
{
    s32 next = index + 1;

    if (next >= 0x80)
    {
        next = 0;
    }

    return next;
}

/**
 * @brief Test whether either ring holds an entry.
 * @param rings Queue to test.
 * @return True when the delete or the release ring is not empty.
 */
static inline bool rings_pending(const FieldClass153590* rings)
{
    if (rings->delete_write != ring_next(rings->delete_read))
    {
        return true;
    }

    if (rings->release_write != ring_next(rings->release_read))
    {
        return true;
    }

    return false;
}

/**
 * @brief Release and delete the queued objects: at most six in all when limited, otherwise every one, draining the
 *        resident release queues after each.
 * @param rings Release queue.
 * @param limited Nonzero stops after six objects.
 */
extern "C" void func_0024CC40(FieldClass153590* rings, s32 limited);

#endif

#endif
