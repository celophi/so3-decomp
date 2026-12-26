#ifndef SO3_OVERLAYS_3253_00_EFFECTS_SPARK_OBJECT_H
#define SO3_OVERLAYS_3253_00_EFFECTS_SPARK_OBJECT_H

#include "types.h"

struct Battle39C3A0Object;
struct Battle39C420Object5;
struct FieldArgumentStore12;
class FieldVec4A;

/**
 * @brief Create the spark part of an effect without a model.
 * @param self Spark effect to work on.
 */
void* func_00395AE0(FieldArgumentStore12* self);

/**
 * @brief Set the motion of new sparks.
 * @param self Spark effect to work on.
 * @param velocity Starting speed.
 * @param acceleration Change of the speed.
 * @param applies_to_all Nonzero to change the sparks that are alive too.
 * TODO: My guess is that the vectors are speed and acceleration, because the second one is halved.
 */
void set_spark_velocity(Battle39C3A0Object* self, FieldVec4A* velocity, void* acceleration, s32 applies_to_all);

/**
 * @brief Emit the sparks that are due in this frame, each with its own start, velocity, size and spin. They start in a random direction or evenly on a circle, and a tail line can follow each of them.
 * @param self Spark model that emits.
 */
void emit_sparks(Battle39C420Object5* self);

/**
 * @brief Emit sparks with the stack on the scratchpad.
 * @param self Spark model that emits.
 */
void emit_sparks_on_scratchpad(void* self);

#endif
