#ifndef SO3_OVERLAYS_1067_00_WINDOW_MODEL_H
#define SO3_OVERLAYS_1067_00_WINDOW_MODEL_H

#include "types.h"
#include "overlays/1067-00/status_window.h"

/** Partial receiver with an enable byte and five floats at offsets 0x5C-0x74. */
typedef struct FieldFloatState5C
{
    u8 unk00[0x5C];
    u8 enabled;
    u8 unk5D[7];
    float values[5];
} FieldFloatState5C;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enable the receiver and store five float values.
 * @param object Receiver containing the enable byte and values.
 * @param first First value to store.
 * @param second Second value to store.
 * @param third Third value to store.
 * @param fourth Fourth value to store.
 * @param fifth Fifth value to store.
 */
void func_002FD1B0(FieldFloatState5C* object, float first, float second, float third, float fourth, float fifth);

/**
 * @brief Attach the current auxiliary display to its manager.
 * @param object Status window containing the display.
 */
void field_attach_model_display(FieldStatus14* object);

/**
 * @brief Replace the model preview camera with a copy of the source camera.
 * @param object Status window containing the display.
 * @param attached Camera supplying the view and projection state.
 */
void field_replace_model_camera(FieldStatus14* object, void* attached);

/**
 * @brief Request the keyed status resource while the window is idle.
 * @param object Status window receiving the request.
 * @param key Resource key.
 * @return One after a successful request, or zero otherwise.
 */
s32 field_request_model_resource(FieldStatus14* object, s32 key);

/**
 * @brief Advance cancellation state or clear the receiver's associated object.
 * @param object Receiver with a signed status at offset 0x14 and associated resources.
 */
void field_cancel_model_request(FieldStatus14* object);

/**
 * @brief Return whether the receiver's halfword at offset 0x14 is zero.
 * @param object Receiver containing the halfword.
 * @return Nonzero if the halfword is zero.
 */
s32 func_002FD480(const FieldStatus14* object);

/**
 * @brief Switch the window's model to one of its two animation sets.
 * @param object Model window.
 * @param index Animation set, zero or one.
 * @param blend Blend duration from the previous set, or zero to restart without blending.
 * @return Starting frame after the switch, or zero when nothing changed.
 */
float func_002FD640(FieldStatus14* object, s32 index, float blend);

/**
 * @brief Allocate aligned buffers and request two model resources for an idle window.
 * @param object Model window receiving the resources.
 * @param first_key Resident resource key of the first resource.
 * @param second_key Resident resource key of the second resource.
 * @return One when both requests are accepted, or zero when busy, an allocation fails or a submission fails.
 */
s32 func_002FDA70(FieldStatus14* object, s32 first_key, s32 second_key);
#ifdef __cplusplus
}
#endif

#endif
