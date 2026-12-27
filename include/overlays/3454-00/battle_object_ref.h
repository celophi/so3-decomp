#ifndef SO3_OVERLAYS_3454_00_BATTLE_OBJECT_REF_H
#define SO3_OVERLAYS_3454_00_BATTLE_OBJECT_REF_H

#include "types.h"
#include "overlays/3454-00/battle_data.h"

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
        return g_battle->app->effects->is_loaded(pool, slot, serial);
    }

    /**
     * @brief Get the object, forgetting it first if it is no longer registered.
     * @return Object, or null.
     */
    T* get()
    {
        if (!(g_battle->app->effects->is_loaded(pool, slot, serial) & 0xFF))
        {
            clear();
        }

        return object;
    }

    /** @brief Forget the object. */
    void clear()
    {
        slot = -1;
        serial = -1;
        pool = -1;
        object = 0;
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
        return g_battle->app->effects->is_loaded(pool, slot, serial);
    }

    /** @brief Forget the effect. */
    void clear()
    {
        object = 0;
        pool = -1;
        slot = -1;
        serial = -1;
    }

    /** @brief Start without an effect. */
    void reset()
    {
        object = 0;
        slot = -1;
        pool = -1;
        serial = -1;
    }

    /**
     * @brief Let the effect end by itself if it still exists, then forget it.
     * @param step How much the effect fades each frame.
     */
    void release(float step)
    {
        T* effect = object;

        if (effect != 0)
        {
            bool registered = is_registered();

            if (registered)
            {
                effect->is_fading = 1;
                effect->fade_rate = step;
            }

            clear();
        }
    }

    T* object;
    s16 slot;
    s16 pool;
    s32 serial;
};

/**
 * @brief Check whether the effect of a handle is still there.
 * @param handle Handle of the effect.
 * @return Whether the effect is still registered.
 */
template <class Effect> static inline bool is_effect_live(const BattleEffectHandle<Effect>* handle)
{
    BattleState* battle = g_battle;
    s32 pool = handle->pool;
    s32 slot = handle->slot;
    s32 serial = handle->serial;
    return battle->app->effects->is_loaded(pool, slot, serial);
}

#endif
