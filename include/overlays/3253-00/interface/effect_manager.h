#ifndef SO3_OVERLAYS_3253_00_INTERFACE_EFFECT_MANAGER_H
#define SO3_OVERLAYS_3253_00_INTERFACE_EFFECT_MANAGER_H

#include "types.h"

struct Battle243C70Object2;
struct Battle243C70Object3;
struct Battle243E00Object2;
struct Battle243E90Object3;
struct Battle244040Object3;
struct Battle2440D0Object3;
struct Battle244290Object2;
struct BattleEffectManager;
struct Battle244680Object;

/**
 * @brief Attach the effects of a model to its root again, after the root was exchanged.
 * @param self Effect manager.
 * @param model Model that owns the effects.
 */
void reattach_model_effects(Battle243C70Object2* self, Battle243C70Object3* model);

/**
 * @brief Read the serial number of a slot, to notice later when the slot has been given to another effect.
 * @param self Effect manager.
 * @param pool Pool, 0 to 4.
 * @param slot Slot of the effect.
 * @return Serial number, or -1 for a bad pool or slot.
 */
s32 battle_get_effect_serial(Battle243E00Object2* self, s32 pool, s32 slot);

/**
 * @brief Pass an effect on to battle_add_effect.
 * @param manager Effect manager.
 * @param effect Effect.
 * @param list_kind Zero for the renderer's list, else the update list.
 * @param pool Pool, 0 to 4.
 * @return Slot of the effect, or -1.
 */
s32 battle_add_effect_entry(void* manager, void* effect, s32 list_kind, s32 pool);

/**
 * @brief Put an effect into a pool and into the list that runs it.
 * @param self Effect manager.
 * @param object Effect.
 * @param list_kind Zero for the renderer's list, else the update list; pool 3 always uses the renderer's.
 * @param pool Pool, 0 to 4.
 * @return Slot of the effect, or -1 when the pool is full or the manager takes no effects.
 */
s32 battle_add_effect(Battle243E90Object3* self, void* object, s32 list_kind, s32 pool);

/**
 * @brief Find a slot of a pool that is not in use.
 * @param self Effect manager.
 * @param pool_index Pool, 0 to 4.
 * @return Slot, or -1 when the pool is full.
 */
s32 find_free_effect_slot(Battle244040Object3* self, s32 pool_index);

/**
 * @brief Take an effect out of its pool and delete it. An effect of pool 3 that is still used only loses one use.
 * @param self Effect manager.
 * @param pool_index Pool, 0 to 4.
 * @param slot Slot of the effect.
 */
void battle_remove_effect(Battle2440D0Object3* self, s32 pool_index, u32 slot);

/**
 * @brief Remove the effects of all pools.
 * @param self Effect manager.
 */
void battle_remove_all_effects(void* self);

/**
 * @brief Remove every effect of a pool.
 * @param self Effect manager.
 * @param pool_index Pool, 0 to 4.
 */
void battle_remove_pool_effects(Battle244290Object2* self, s32 pool_index);

/**
 * @brief Destroy the effect manager with the tables of its five pools.
 * @param self Effect manager, may be null.
 * @param delete_flag Above zero to free the memory as well.
 * @return The effect manager.
 */
void* destroy_effect_manager(BattleEffectManager* self, s16 delete_flag);

/**
 * @brief Count the slots of a pool that are not in use.
 * @param self Effect manager.
 * @param pool Pool, 0 to 4.
 * @return Number of free slots.
 */
s32 count_free_effect_slots(Battle243E90Object3* self, s32 pool);

/**
 * @brief When effects are left at the end of a battle, list them with the address that created each until a button is pressed.
 * @param self Effect manager.
 */
void check_effect_leaks(Battle243E90Object3* self);

/**
 * @brief Construct a slot mask without storage.
 * @param self Slot mask.
 * @return The slot mask.
 */
void* construct_slot_mask(Battle244680Object* self);

#endif
