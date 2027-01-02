#ifndef SO3_OVERLAYS_3454_00_BATTLE_EFFECT_MANAGER_H
#define SO3_OVERLAYS_3454_00_BATTLE_EFFECT_MANAGER_H

#include "types.h"
#include "main/main.h"
#include "overlays/lib/grid_bitset.h"

class BattleModelObject;
class LibListObject;

/**
 * Owner of every running battle effect. Each effect has a slot in one of five pools, and a serial number that tells
 * whether the slot has been given to another effect since.
 */
class BattleEffectManager
{
public:
    enum
    {
        POOL_COUNT = 5,
        EFFECT_POOL = 2,
        IMAGE_MODEL_POOL = 3,
        MODEL_EFFECT_POOL = 4
    };

    enum ListKind
    {
        LIST_RENDERER = 0,
        LIST_UPDATE = 1
    };

    /** @brief Start with five empty pools. */
    BattleEffectManager();

    /** @brief Free the tables of the five pools. */
    ~BattleEffectManager();

#ifdef SO3_BATTLE_3253
    /**
     * @brief Count the slots of a pool that are not in use.
     * @param pool Pool, 0 to 4.
     * @return Number of free slots.
     */
    s32 count_free_slots(s32 pool);

    /** @brief When effects are left at the end of a battle, list them with the address that created each until a button is pressed. */
    void check_leaks();
#endif

    /**
     * @brief Attach the effects of a model to its root again, after the root was exchanged.
     * @param model Model that owns the effects.
     */
    void reattach_model_effects(BattleModelObject* model);

    /**
     * @brief Check whether a slot still holds the effect that was put there.
     * @param pool Pool, 0 to 4.
     * @param slot Slot of the effect.
     * @param serial Serial number the effect got.
     * @return Whether the slot is in use and has that serial number.
     */
    u8 is_loaded(s32 pool, s32 slot, s32 serial);

    /**
     * @brief Read the serial number of a slot, to notice later when the slot has been given to another effect.
     * @param pool Pool, 0 to 4.
     * @param slot Slot of the effect.
     * @return Serial number, or -1 for a bad pool or slot.
     */
    s32 get_serial(s32 pool, s32 slot);

    /**
     * @brief Add an effect that outlives a battle, so the debug build's leak check has to ignore it.
     * @param effect Effect.
     * @param list_kind Zero for the renderer's list, else the update list.
     * @param pool Pool, 0 to 4.
     * @return Slot of the effect, or -1.
     */
    s32 add_without_leak_check(void* effect, s32 list_kind, s32 pool);

    /**
     * @brief Put an effect into a pool and into the list that runs it.
     * @param effect Effect.
     * @param list_kind Zero for the renderer's list, else the update list; the image model pool always uses the renderer's.
     * @param pool Pool, 0 to 4.
     * @return Slot of the effect, or -1 when the pool is full or the manager takes no effects.
     */
    s32 add(void* effect, s32 list_kind, s32 pool);

    /**
     * @brief Find a slot of a pool that is not in use.
     * @param pool Pool, 0 to 4.
     * @return Slot, or -1 when the pool is full.
     */
    s32 find_free_slot(s32 pool);

    /**
     * @brief Take an effect out of its pool and delete it. An image model that is still used only loses one use.
     * @param pool Pool, 0 to 4.
     * @param slot Slot of the effect.
     */
    void remove(s32 pool, u32 slot);

    /** @brief Remove the effects of all pools. */
    void remove_all();

    /**
     * @brief Remove every effect of a pool.
     * @param pool Pool, 0 to 4.
     */
    void remove_pool(s32 pool);

    /**
     * @brief Choose where new effects go in the list that runs them.
     * @param value Nonzero to put them at the start, zero to append them.
     */
    void set_inserts_first(u8 value)
    {
        inserts_first = value;
    }

    LibGridBitset used_slots[POOL_COUNT];
    LibListObject** effects[POOL_COUNT];
    s32* serials[POOL_COUNT];
    s32 next_serial;
    u8 is_accepting;
    u8 inserts_first;
#ifdef SO3_BATTLE_3253
    u8 records_caller;
    s32* return_addresses[POOL_COUNT];
    s32 return_address;
#endif
};

#endif
