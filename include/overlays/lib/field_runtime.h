#ifndef SO3_OVERLAYS_LIB_FIELD_RUNTIME_H
#define SO3_OVERLAYS_LIB_FIELD_RUNTIME_H

#include "types.h"
#include "overlays/lib/render_buffer.h"

/**
 * @brief Append a transform receiver to the runtime display queue.
 * @param runtime Runtime manager.
 * @param object Transform receiver.
 * @return One when queued, or zero if the receiver already has an owner.
 */
s32 lib_queue_display_object(FieldRuntime* runtime, LibTransformOwner* object);

/**
 * @brief Load resource data into an owned runtime slot.
 * @param runtime Runtime manager.
 * @param data Source resource data.
 * @return Loaded slot identifier, or zero when allocation fails.
 */
s32 lib_load_resource_slot(FieldRuntime* runtime, void* data);

/**
 * @brief Put resource data that's already in memory into a free resource slot.
 * @param runtime Owner of the sixteen resource slots.
 * @param data Resource data.
 * @return The slot's identifier, or zero when no slot is free.
 */
s32 lib_bind_resource_slot(FieldRuntime* runtime, void* data);

#ifdef SO3_FIELD_1070
/**
 * @brief Load resource data into a slot as lib_load_resource_slot does; the older Field build uses this one for data
 *        inside a script or another larger block, which isn't aligned. What it does differently isn't clear yet.
 * @param runtime Runtime manager.
 * @param data Source resource data.
 * @return Loaded slot identifier.
 */
s32 func_00460B50(FieldRuntime* runtime, void* data);
#endif

/**
 * @brief Release one slot of the manager's table of 0x50-byte slots at offset 0x14.
 *
 * A slot in use has its object queued on the resident object queue, then is
 * cleared and marked free, and the data cache is flushed.
 * @param manager Slot manager.
 * @param index Slot to release.
 */
void lib_release_resource_slot(void* manager, s32 index);

#endif
