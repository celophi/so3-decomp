#ifndef SO3_OVERLAYS_1067_00_OBJECT_SLOTS_H
#define SO3_OVERLAYS_1067_00_OBJECT_SLOTS_H

#include "types.h"
#include "overlays/1067-00/object_lists.h"

class FieldObjectSlotOwner;
class LibListObject;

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

    /**
     * @brief Detach and release every occupied object slot.
     */
    void field_clear_object_slots();

    /**
     * @brief Register every occupied object slot with the Lib object list.
     */
    void field_register_object_slots();

    /**
     * @brief Detach every occupied object slot from its current list.
     *
     * Keep the stored pointers and removal flags for later registration.
     */
    void field_detach_object_slots();

    /**
     * @brief Mark the first slot containing an object for deferred release.
     *
     * Marking a slot does not detach or release its object.
     * @param object Object to mark.
     */
    void field_request_object_slot_removal(LibListObject* object);

    /**
     * @brief Store and register an object in the first vacant slot.
     *
     * A full owner leaves the object with the caller.
     * @param object Object to store and register.
     * @return True if a vacant slot was found; false when all slots are occupied.
     */
    bool field_add_object_slot(LibListObject* object);

    u8 unk14[4];
    LibListObject* objects[SLOT_COUNT];
    u8 pending_removal[SLOT_COUNT];
};

/**
 * @brief Detach and release an object, then clear the stored pointer.
 * @param object Stored intrusive object pointer.
 */
template <class T>
static inline void field_release_slot_object(T*& object)
{
    if (object != 0)
    {
        lib_object_detach_owner(object);
        object->destroy();
        object = 0;
    }
}

#endif
