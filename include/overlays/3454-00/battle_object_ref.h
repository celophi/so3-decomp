#ifndef SO3_OVERLAYS_3454_00_BATTLE_OBJECT_REF_H
#define SO3_OVERLAYS_3454_00_BATTLE_OBJECT_REF_H

#include "types.h"
#include "overlays/3454-00/battle_data.h"

/**
 * @brief Check whether a slot of the object registry still holds the object a reference was made for.
 * @param registry Object registry.
 * @param pool Pool the object was registered in, 0 to 4.
 * @param slot Slot in the pool.
 * @param serial Serial number the slot had.
 * @return One when the slot is in use with the same serial number, zero otherwise.
 */
u8 func_00243D50(void* registry, s32 pool, s32 slot, s32 serial);

/** Reference to a registered battle object that notices when the object is gone. */
template <class T> class BattleObjectRef
{
public:
    /**
     * @brief Check whether the object is still registered.
     * @return True when it is.
     */
    bool is_registered()
    {
        return func_00243D50(D_1B6468->unk18->unkb4, pool, slot, serial);
    }

    /**
     * @brief Get the object, forgetting it first if it is no longer registered.
     * @return Object, or null.
     */
    T* get()
    {
        if (!(func_00243D50(D_1B6468->unk18->unkb4, pool, slot, serial) & 0xFF))
        {
            slot = -1;
            serial = -1;
            pool = -1;
            object = 0;
        }

        return object;
    }

    s32 slot;
    s32 serial;
    s32 pool;
    T* object;
};

/** Handle to a spawned effect. */
template <class T> class BattleEffectHandle
{
public:
    /**
     * @brief Check whether the effect is still registered.
     * @return True when it is.
     */
    bool is_registered()
    {
        return func_00243D50(D_1B6468->unk18->unkb4, pool, slot, serial);
    }

    /** @brief Forget the effect. */
    void clear()
    {
        object = 0;
        pool = -1;
        slot = -1;
        serial = -1;
    }

    /**
     * @brief Let the effect end by itself if it still exists, then forget it.
     * @param step Value for the effect's unk360.
     */
    void release(float step)
    {
        T* effect = object;

        if (effect != 0)
        {
            bool registered = is_registered();

            if (registered)
            {
                effect->unk3a9 = 1;
                effect->unk360 = step;
            }

            clear();
        }
    }

    T* object;
    s16 slot;
    s16 pool;
    s32 serial;
};

#endif
