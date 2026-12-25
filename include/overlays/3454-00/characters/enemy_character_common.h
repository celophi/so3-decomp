#ifndef SO3_OVERLAYS_3454_00_CHARACTERS_ENEMY_CHARACTER_COMMON_H
#define SO3_OVERLAYS_3454_00_CHARACTERS_ENEMY_CHARACTER_COMMON_H

#include "types.h"

struct Battle27B1F0Object3;
struct Battle27B1F0Object4;
struct Battle27B1F0Object5;
struct Battle27B490Object5;
struct Battle27B490Object6;
struct Battle27B490Object7;
struct Battle27B490Object8;
struct Battle27B490Object9;
struct Battle27B870Object10;
struct Battle27B870Object5;
struct Battle27B870Object6;
struct Battle27B870Object7;
struct Battle27B870Object8;
struct Battle27B870Object9;
struct Battle27BD10Object3;
struct Battle27BD10Object4;
struct Battle27BD10Object5;
struct Battle27BD10Object6;
struct Battle27BF90Object6;
struct Battle27BF90Object7;
struct Battle27BF90Object8;
struct Battle27BF90Object9;
struct Battle27C2A0Object4;
struct Battle27C2A0Object5;
struct Battle27C2A0Object6;
struct Battle27C2A0Object7;
class Battle27C5C0Object;
class Battle27C5C0Object2;
class BattleEnemyActor;
class FieldVec4A;

/**
 * @brief Shoot a projectile from an enemy.
 * @param self Enemy that shoots.
 * @param record Effect record of the projectile.
 * @param settings Settings of the projectile.
 * @param position Place to start from.
 * @param rotation Direction to fly in.
 * @param hit_kind Kind of the hit.
 * @param handle Receives the effect slot and the projectile, or null.
 * @return Projectile, or 0 if it could not be created.
 */
s32 shoot_enemy_projectile(BattleEnemyActor* self, s32 record, Battle27B1F0Object3* settings, void* position, Battle27B1F0Object4* rotation, u8 hit_kind, Battle27B1F0Object5* handle);

/**
 * @brief Shoot a projectile with a model at the target of an enemy.
 * @param self Enemy that shoots.
 * @param files Indices of the model, motion, data and effect in the records of the enemy.
 * @param hit_value Value stored in the hit data of the projectile.
 * @param position Place it starts from.
 * @param rotation Rotation, or null.
 * @param velocity Velocity.
 * @param handle Receives the slot, serial number, list and address of the projectile, or null.
 * @return Projectile, or null if it could not be created.
 * TODO: My guess is that hit_value is the time the projectile lives.
 */
s32 battle_enemy_create_flight(Battle27B490Object5* self, Battle27B490Object6* files, float hit_value, Battle27B490Object7* position, Battle27B490Object8* rotation, const FieldVec4A* velocity, Battle27B490Object9* handle);

/**
 * @brief Shoot a projectile made of a model effect at the target of an enemy.
 *
 * The effect index can carry a flag, and then the effect already exists and is only attached.
 *
 * @param self Enemy that shoots.
 * @param files Indices of the model, data and effect in the records of the enemy.
 * @param hit_value Value stored in the hit data of the projectile.
 * @param position Place it starts from.
 * @param rotation Rotation, or null.
 * @param velocity Velocity.
 * @param handle Receives the slot, serial number, list and address of the projectile, or null.
 * @return Projectile, or null if it could not be created.
 * TODO: My guess is that hit_value is the time the projectile lives.
 */
s32 battle_enemy_create_flight_model(Battle27B870Object5* self, Battle27B870Object6* files, float hit_value, Battle27B870Object7* position, Battle27B870Object8* rotation, Battle27B870Object9* velocity, Battle27B870Object10* handle);

/**
 * @brief Create a model effect for an enemy and place it.
 * @param self Enemy that owns the effect.
 * @param records Records of the effect.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the effect slot and the effect, or null.
 * @param duration Time it lasts; zero and less pick other modes.
 * @return Effect, or null if it could not be created.
 */
void* create_enemy_model_effect(BattleEnemyActor* self, Battle27BD10Object3* records, Battle27BD10Object4* position, Battle27BD10Object5* rotation, s32 parent, Battle27BD10Object6* handle, float duration);

/**
 * @brief Create a model effect for an enemy that hits its target.
 *
 * The hit window takes its frames, interval and sound from the current action of the enemy.
 *
 * @param self Enemy that attacks.
 * @param files Indices of the model, motion and data in the records of the enemy.
 * @param hit_kind Kind of the hit window, or 0 for none.
 * @param position Position, or null.
 * @param rotation Rotation, or null.
 * @param parent Model it hangs on, or 0.
 * @param handle Receives the slot, serial number, list and address of the effect, or null.
 * @param unused Unused.
 * @return Effect, or null if it could not be created.
 */
void* battle_enemy_create_attack(BattleEnemyActor* self, Battle27BF90Object6* files, s32 hit_kind, Battle27BF90Object7* position, Battle27BF90Object8* rotation, s32 parent, Battle27BF90Object9* handle, float unused);

void* create_enemy_effect(BattleEnemyActor* self, s32 record, Battle27C2A0Object4* position, Battle27C2A0Object5* rotation, Battle27C2A0Object6* scale, s32 parent, Battle27C2A0Object7* handle);

/**
 * @brief Create an effect from a record of an enemy without placing it.
 * @param enemy Enemy that owns the record.
 * @param record Effect record.
 * @return Effect, or null if it could not be created.
 */
void* create_unplaced_enemy_effect(void* enemy, s32 record);

/**
 * @brief Get the direction from one model node to another.
 * @param self Unused.
 * @param from First node.
 * @param to Second node.
 * @param direction Receives the direction.
 * @return Always 0.
 */
s32 get_direction_between_nodes(void* self, Battle27C5C0Object* from, Battle27C5C0Object2* to, FieldVec4A* direction);

#endif
