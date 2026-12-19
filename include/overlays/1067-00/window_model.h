#ifndef SO3_OVERLAYS_1067_00_WINDOW_MODEL_H
#define SO3_OVERLAYS_1067_00_WINDOW_MODEL_H

#include "types.h"
#include "overlays/1067-00/status_window.h"

/** View of a model window's orbit switch and orbit settings. */
typedef struct FieldFloatState5C
{
    u8 unk00[0x5C];
    u8 orbiting;
    u8 unk5D[7];
    float orbit[5];
} FieldFloatState5C;

/**
 * @brief Start orbiting the preview camera around the window's model.
 * @param object Model window.
 * @param speed Orbit speed in radians per second.
 * @param distance Camera distance from the model.
 * @param pitch Vertical view angle.
 * @param side Sideways offset of the look-at point.
 * @param height Vertical offset of the look-at point.
 */
void start_model_orbit(FieldFloatState5C* object, float speed, float distance, float pitch, float side, float height);

/**
 * @brief Attach the window's preview camera to the resident display manager.
 * @param object Model window containing the camera.
 */
void field_attach_model_display(FieldStatus14* object);

/**
 * @brief Replace the model preview camera with a copy of the source camera.
 * @param object Model window containing the camera.
 * @param source Camera supplying the view and projection state.
 */
void field_replace_model_camera(FieldStatus14* object, void* source);

/**
 * @brief Allocate an aligned buffer and request a model resource for an idle window.
 * @param object Model window receiving the resource.
 * @param key Resident resource key.
 * @return One when the request is accepted, or zero when busy, allocation fails or submission fails.
 */
s32 field_request_model_resource(FieldStatus14* object, s32 key);

/**
 * @brief Cancel pending model requests or restore and release an attached preview camera.
 * @param object Model window.
 */
void field_cancel_model_request(FieldStatus14* object);

/**
 * @brief Return whether the model window is idle.
 * @param object Model window.
 * @return Nonzero when no model is loading, shown or being released.
 */
s32 is_model_idle(const FieldStatus14* object);

/**
 * @brief Allocate aligned buffers and request two model resources for an idle window.
 * @param object Model window receiving the resources.
 * @param first_key Resident resource key of the first resource.
 * @param second_key Resident resource key of the second resource.
 * @return One when both requests are accepted, or zero when busy, an allocation fails or a submission fails.
 */
s32 field_request_model_resources(FieldStatus14* object, s32 first_key, s32 second_key);

#endif
