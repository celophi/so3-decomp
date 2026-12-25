#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_BATTLE_FIELD_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_BATTLE_FIELD_H

#include "types.h"

class Battle265080Object;
struct Battle265100Object3;
struct Battle2651E0Object3;
struct Battle265590Object2;
struct Battle265660Object3;
struct Battle2656C0Object3;
struct Battle265780Object5;
struct Battle2658E0Object;
struct Battle2658E0Object5;
struct Battle265A50Object5;
struct Battle265BD0Object5;
class Battle265BD0Object6;
struct Battle265F20Object4;
struct Battle266080Object2;
class BattleStage;
struct BattleStageHolder;
class FieldVec4A;

/**
 * @brief Fade out the background sounds of the stage and free their emitters.
 * @param self Stage.
 */
void stop_stage_sounds(Battle265100Object3* self);

/**
 * @brief Update the model of the battle field and fade its brightness.
 * @param self Battle field.
 */
void update_battle_field(Battle2651E0Object3* self);

/**
 * @brief Ask for a dark battle field, or take the request back.
 *
 * The field gets bright again once every request has been taken back.
 *
 * @param self Battle field.
 * @param is_dimmed Nonzero to darken it.
 */
void set_field_dimmed(BattleStage* self, s8 is_dimmed);

/**
 * @brief Find the footstep sound for the ground at a position.
 * @param self Stage.
 * @param position Position on the ground.
 * @return Sound of the first area that holds the position, or the default sound of the stage.
 */
s32 get_footstep_sound(Battle265590Object2* self, FieldVec4A* position);

/**
 * @brief Read the height of the ground at a position.
 * @param self Stage.
 * @param position Position to test.
 * @param height Receives the height, or 0 without a height grid.
 * @return 1 if the position lies on the height grid, otherwise 0.
 */
u8 battle_sample_ground_height(BattleStage* self, void* position, Battle265660Object3* height);

/**
 * @brief Take the limits of the stage from the two marker nodes of its model.
 * @param self Stage.
 */
void read_stage_limits(Battle2656C0Object3* self);

/**
 * @brief Collect the parts of the stage model that can bend and those that can move up and down.
 * @param self Stage.
 */
void collect_moving_stage_parts(Battle265780Object5* self);

/**
 * @brief Create the emitters for the background sounds of the stage and start the sounds.
 * @param self Stage.
 * @param sound_data Number of sounds, then position, volume, sound and pitch of each.
 */
void start_stage_sounds(Battle2658E0Object5* self, Battle2658E0Object* sound_data);

/**
 * @brief Find the highest and the lowest point of the ground.
 *
 * The y axis points down, so the highest point has the smallest value.
 *
 * @param self Stage.
 */
void measure_stage_heights(Battle265A50Object5* self);

/**
 * @brief Build the stage from its file: model, ground collision, height grid, motion, sounds and limits.
 * @param self Stage.
 * @param file Loaded stage file.
 * @param display Display the stage is drawn on.
 * @param update_list Update list for the model.
 * @param lights Lights of the scene.
 * @param display_manager Display manager.
 * @param renderer Renderer the parts are added to.
 */
void func_00265BD0(Battle265BD0Object5* self, s32 file, s32 display, s32 update_list, s32 lights, s32 display_manager, Battle265BD0Object6* renderer);

void* destroy_battle_field(Battle265F20Object4* self, s16 should_free);

s32 construct_battle_height_grid(Battle266080Object2* self);

/**
 * @brief Destroy the current stage.
 * @param self Stage holder.
 */
void destroy_current_stage(BattleStageHolder* self);

/**
 * @brief Add the stage to the update list of the holder and remember it as the current one.
 * @param self Stage holder.
 * @param stage New stage.
 */
void set_current_stage(Battle265080Object* self, s32 stage);

/**
 * @brief Construct a stage holder without a stage.
 * @param memory Object to construct.
 * @return The object.
 */
void* construct_stage_holder(void* memory);

#endif
