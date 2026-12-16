#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/object_registry.h"
#include "overlays/1067-00/object_slots.h"

/**
 * @brief Update a scalar after a delay and report when its update timer expires.
 * @param state Timers, increment, and active-update flag.
 * @param value Scalar receiving the saved increment on each active call.
 * @return True when the active-update timer has expired.
 */
bool field_update_timed_value(FieldTimedValueState* state, float* value)
{
    if (state->updating)
    {
        state->update_remaining -= g_frame_ticks;

        if (state->update_remaining <= 0.0f)
        {
            return true;
        }

        *value += state->value_step;
    }

    if (!(state->delay_remaining <= 0.0f))
    {
        state->delay_remaining -= g_frame_ticks;

        if (state->delay_remaining <= 0.0f)
        {
            state->updating = 1;

            if (state->update_remaining != 0.0f)
            {
                state->value_step = *value / state->update_remaining;
            }
            else
            {
                state->update_remaining = 0.0f;
            }
        }
    }

    return false;
}

/**
 * @brief Detach and release every occupied object slot.
 * @param owner Slot owner.
 */
void field_clear_object_slots(FieldObjectSlotOwner* owner)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] != 0)
        {
            field_release_slot_object(owner->objects[i]);
            owner->pending_removal[i] = 0;
        }
    }
}

/**
 * @brief Register every occupied object slot with the Lib object list.
 * @param owner Slot owner.
 */
void field_register_object_slots(FieldObjectSlotOwner* owner)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] != 0)
        {
            LibUpdateList& list = lib_object_list_00507c40;
            list.append_node(owner->objects[i], LibUpdateList::DEFAULT_NODE_KIND);
        }
    }
}

/**
 * @brief Detach every occupied object slot from its current list.
 *
 * Keep the stored pointers and removal flags for later registration.
 * @param owner Slot owner.
 */
void field_detach_object_slots(FieldObjectSlotOwner* owner)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] != 0)
        {
            lib_object_detach_owner(owner->objects[i]);
        }
    }
}

/**
 * @brief Mark the first slot containing an object for deferred release.
 *
 * Marking a slot does not detach or release its object.
 * @param owner Slot owner.
 * @param object Object to mark.
 */
void field_request_object_slot_removal(FieldObjectSlotOwner* owner, LibListObject* object)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] == object)
        {
            owner->pending_removal[i] = 1;
            break;
        }
    }
}

/**
 * @brief Store and register an object in the first vacant slot.
 *
 * A full owner leaves the object with the caller.
 * @param owner Slot owner.
 * @param object Object to store and register.
 * @return True if a vacant slot was found; false when all slots are occupied.
 */
bool field_add_object_slot(FieldObjectSlotOwner* owner, LibListObject* object)
{
    for (s32 i = 0; i < FieldObjectSlotOwner::SLOT_COUNT; i++)
    {
        if (owner->objects[i] == 0)
        {
            owner->objects[i] = object;
            LibUpdateList& list = lib_object_list_00507c40;
            list.append_node(object, LibUpdateList::DEFAULT_NODE_KIND);
            owner->pending_removal[i] = 0;
            return true;
        }
    }

    return false;
}

/** @brief Detach and release occupied slots marked for removal. */
void FieldObjectSlotOwner::update()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        if (pending_removal[i] != 0 && objects[i] != 0)
        {
            field_release_slot_object(objects[i]);
            pending_removal[i] = 0;
        }
    }
}

/** @brief Release every stored object and destroy the intrusive owner base. */
FieldObjectSlotOwner::~FieldObjectSlotOwner()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        field_release_slot_object(objects[i]);
    }
}

/** @brief Initialize the intrusive base and clear all slots and removal flags. */
FieldObjectSlotOwner::FieldObjectSlotOwner()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        objects[i] = 0;
        pending_removal[i] = 0;
    }
}
