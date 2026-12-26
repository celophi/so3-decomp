#ifndef SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MAIN_H
#define SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MAIN_H

#include "types.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/system/debug_menu.h"
#include "overlays/lib/clip_region.h"

extern const char D_3DF840[];

inline BattleDebugKeys::BattleDebugKeys()
{
    menu = new (46, D_3DF840) BattleDebugMenu;
    g_update_list->append_node(menu, -1);
    is_always_enabled = 0;
    is_timing = 0;
    is_stepping = 0;
    times[0] = 0.0f;
    times[1] = 0.0f;
    times[2] = 0.0f;
    times[3] = 0.0f;
    times[4] = 0.0f;
    times[5] = 0.0f;
    times[6] = 0.0f;
    times[7] = 0.0f;
}

/** Receiver of the keys typed on the debug keyboard, with vtable D_157528 in main data. */
class BattleKeyListener
{
public:
    BattleKeyListener()
    {
    }

    /**
     * @brief Handle a typed key.
     * @param key Key code.
     * @return Zero when the key was taken, otherwise one.
     */
    virtual s32 receive_key(s32 key);
};

/** The last 64 keys typed on the debug keyboard, with vtable D_157630 in main data. */
class BattleTypedKeys : public BattleKeyListener
{
public:
    BattleTypedKeys()
    {
    }

    /**
     * @brief Remember a typed key if it is one of the keys the battle uses.
     * @param key Key code.
     * @return Zero when the key was taken, otherwise one.
     */
    virtual s32 receive_key(s32 key);

    s32 keys[64];
    s32 next_key;
    s32 key_count;
};

/**
 * @brief Find out how large a block could be allocated now, by trying.
 * @param app Battle app; unused.
 * @return Size in bytes.
 */
s32 measure_largest_free_block(void* app);

#endif
