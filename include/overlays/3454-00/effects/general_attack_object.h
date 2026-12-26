#ifndef SO3_OVERLAYS_3454_00_EFFECTS_GENERAL_ATTACK_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_GENERAL_ATTACK_OBJECT_H

#include "types.h"

struct Battle3C7E70Object3;
struct Battle3C80E0Object2;
struct Battle3C8150Object2;
class BattleGeneralAttack;
struct Battle3C8390Object2;
struct Battle3C8640Object;
struct IndexedRecordTableOwnertext_003C1A40;

/**
 * @brief Apply the current hit window to an actor. The overrides only last for this hit.
 * @param self Attack to work on.
 * @param origin Position the hit comes from.
 * @param point Position of the contact.
 * @param hit_actor Actor that was hit.
 */
void apply_attack_window_hit(Battle3C7E70Object3* self, void* origin, void* point, void* hit_actor);

/**
 * @brief Scale the power of one hit window.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param rate Power rate, one for full power.
 */
void set_attack_window_power_rate(Battle3C80E0Object2* self, s32 index, float rate);

/**
 * @brief Replace the chance to knock the target down for a range of hit windows.
 * @param attack Attack to change.
 * @param first First window.
 * @param last Last window, included.
 * @param chance Chance out of 255.
 */
void set_attack_windows_down_chance(s32 attack, s32 first, s32 last, s32 chance);

/**
 * @brief Use one knockback resistance for every hit window that was added.
 * @param self Attack to work on.
 * @param resistance Knockback resistance.
 */
void set_all_attack_windows_resistance(Battle3C8150Object2* self, s32 resistance);

/**
 * @brief Replace the chance that a hit knocks the target down.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param chance Chance out of 255.
 */
void set_attack_window_down_chance(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 chance);

/**
 * @brief Replace the knockback resistance that the target's record would give.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param resistance Knockback resistance.
 */
void set_attack_window_knockback_resistance(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 resistance);

/**
 * @brief Replace the knockback power that the attacker's record would give.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param power Knockback power.
 */
void set_attack_window_knockback_power(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 power);

/**
 * @brief Replace the hit sound of one hit window.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param sound Sound to play on a hit.
 */
void set_attack_window_sound(IndexedRecordTableOwnertext_003C1A40* self, s32 index, u32 sound);

/**
 * @brief Replace the knockback of one hit window.
 * @param self Attack to work on.
 * @param index Hit window.
 * @param forward Push away from the hit.
 * @param up Push upward.
 */
void set_attack_window_knockback(IndexedRecordTableOwnertext_003C1A40* self, s32 index, float forward, float up);

/**
 * @brief Make the hits of one window of an attack silent.
 * @param attack Attack that owns the windows.
 * @param index Index of the window.
 */
void make_hit_window_silent(IndexedRecordTableOwnertext_003C1A40* attack, s32 index);

/**
 * @brief Turn all ten hit windows on or off.
 * @param self Attack to work on.
 * @param enabled Nonzero to let the windows hit.
 */
void set_attack_windows_enabled(BattleGeneralAttack* self, s8 enabled);

/**
 * @brief Add a window of animation frames in which the attack can hit. Its power rate starts at one.
 * @param self Attack to work on.
 * @param shape_mask Shapes of the attack that are tested, one bit each.
 * @param start_frame First frame that hits.
 * @param end_frame Last frame that hits.
 * @return Index of the window.
 */
s32 add_attack_window(Battle3C8390Object2* self, s32 shape_mask, float start_frame, float end_frame);

/**
 * @brief Load the attack so that it can hit several actors.
 * @param self Attack to work on.
 * @param model_data Model file.
 * @param animation_data Animation file, or zero.
 * @param shape_data Hit shape file, or zero.
 * @param owns_shape_data Nonzero to free the shape file with the attack.
 * @return Whether loading worked.
 */
u8 load_general_attack(Battle3C8640Object* self, void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

/**
 * @brief Create an attack without hit windows.
 * @param object Memory of the new object.
 */
void* func_003C8680(void* object);

#endif
