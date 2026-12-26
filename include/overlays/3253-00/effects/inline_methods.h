#ifndef SO3_OVERLAYS_3253_00_EFFECTS_INLINE_METHODS_H
#define SO3_OVERLAYS_3253_00_EFFECTS_INLINE_METHODS_H

#include "types.h"
#include "overlays/3454-00/battle_pools.h"

struct Battle3CA1E0Object4;
struct Battle3CA3C0Object;
struct Battle3CA3C0Object3;
struct Battle3CBEB0Object4;
struct Battle3CCF20Grid;
struct Battle3CD610Object2;
struct Battle3CD610Object3;
struct Battle3CD880Object;
struct Battle3CD950Object2;
struct Battle3CED40Grid;
struct Battle3CF430Object3;
struct Battle3CF6A0Object;
struct Battle3D2410Object2;
struct Battle3D3C60Object2;
struct Battle3D44C0Object2;
struct Battle3D5280Object2;
struct Battle3D60E0Object2;
class BattleClass170350;
class BattlePoolCell16DCC8;

/**
 * @brief Emit the particles of a burst from its two emitters at their intervals, and note when both are done.
 * @param self Burst.
 */
void update_particle_burst(Battle3CA1E0Object4* self);

/**
 * @brief Set the particle size of the first two emitters.
 * @param self Effect to work on.
 * @param first_size Size for the first emitter.
 * @param second_size Size for the second emitter.
 */
void set_burst_particle_sizes(BattleClass170350* self, float first_size, float second_size);

/**
 * @brief Add a burst to the list and give it the emitters.
 * @param self Effect to work on.
 * @param burst Burst to add.
 */
void add_burst(Battle3CA3C0Object3* self, Battle3CA3C0Object* burst);

/**
 * @brief Advance the tile animation of one spark.
 *
 * The animation starts over, runs back and forth, or stops at its last frame.
 *
 * @param self Tiled spark grid.
 * @param index Index of the spark.
 * @return Number of the current frame, or zero without an animation.
 */
s32 advance_tiled_spark_frame(Battle3CBEB0Object4* self, s32 index);

/**
 * @brief Pick the spin of a new tiled spark and place all points of its trail.
 * @param self Tiled spark grid.
 * @param index Index of the spark.
 */
void start_tiled_spark_trail(Battle3CCF20Grid* self, s32 index);

/**
 * @brief Let all tiled sparks go on from where they are with a new motion.
 * @param self Tiled spark grid.
 * @param speed Speed on the three axes.
 * @param acceleration Acceleration on the three axes.
 * @param spread Part of the speed that is random, or zero.
 */
void set_tiled_spark_motion(Battle3CD610Object2* self, s32 speed, Battle3CD610Object3* acceleration, float spread);

/**
 * @brief Bend the direction of all tiled sparks by a vector.
 * @param self Tiled spark grid.
 * @param bend Vector to add to each direction.
 */
void bend_tiled_sparks(Battle3CD880Object* self, void* bend);

/**
 * @brief Get the position of a tiled spark.
 * @param self Tiled spark grid.
 * @param index Index of the spark.
 * @return Address of the position.
 */
s32 get_tiled_spark_position(Battle3CD950Object2* self, s32 index);

/**
 * @brief Get the opacity of a tiled spark.
 * @param self Tiled spark grid.
 * @param index Index of the spark.
 * @return Opacity, 1 for full.
 */
float get_tiled_spark_opacity(Battle3CD950Object2* self, s32 index);

/**
 * @brief Pick the spin of a new spark and place all points of its trail.
 * @param self Spark grid.
 * @param index Index of the spark.
 */
void start_spark_trail(Battle3CED40Grid* self, s32 index);

/**
 * @brief Let all sparks go on from where they are with a new motion.
 * @param self Spark grid.
 * @param speed Speed on the three axes.
 * @param acceleration Acceleration on the three axes.
 * @param spread Part of the speed that is random, or zero.
 */
void set_spark_motion(Battle3CD610Object2* self, s32 speed, Battle3CF430Object3* acceleration, float spread);

/**
 * @brief Bend the direction of all sparks by a vector.
 * @param self Spark grid.
 * @param bend Vector to add to each direction.
 */
void bend_sparks(Battle3CF6A0Object* self, void* bend);

/**
 * @brief Advance the pool's live cells into an output batch.
 * @param self Pool.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records.
 * @param preserve_row_vector Nonzero to keep the first row element's vector.
 */
void advance_thunder_grid_output(BattleAnimatedPool<BattlePoolCell16DCC8>* self, s32 capacity, void* output, s32 preserve_row_vector);

void* func_003CEFD0(Battle3D2410Object2* self, s16 delete_flag);

void* func_003CF740(Battle3D3C60Object2* self, s16 delete_flag);

void* func_003CFFB0(Battle3D44C0Object2* self, s16 delete_flag);

void* func_003D0D80(Battle3D5280Object2* self, s16 delete_flag);

void* func_003D1C00(Battle3D60E0Object2* self, s16 delete_flag);

#endif
