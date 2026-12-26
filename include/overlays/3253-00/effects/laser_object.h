#ifndef SO3_OVERLAYS_3253_00_EFFECTS_LASER_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_LASER_OBJECT_H

#include "types.h"

struct Battle3A5550Object3;
struct Battle3A5C30Object2;
struct Battle3A5C30Object3;
struct Battle3A5C30Object4;
struct FieldArgumentStore12;

/**
 * @brief Construct a laser emitter without a model.
 * @param self Emitter to construct.
 * @return The emitter.
 */
void* func_0039ECA0(FieldArgumentStore12* self);

/**
 * @brief Put all points of a new laser trail on its start position.
 * @param self Grid that owns the trail.
 * @param index Trail to start.
 */
void start_laser_trail(Battle3A5550Object3* self, s32 index);

/**
 * @brief Emit one laser trail that starts at a position and turns toward a goal.
 * @param self Laser model that emits.
 * @param position Where the trail starts.
 * @param goal Place the trail turns to.
 */
void emit_laser_trail(Battle3A5C30Object2* self, Battle3A5C30Object3* position, Battle3A5C30Object4* goal);

#endif
