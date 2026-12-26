#ifndef SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MAIN_H
#define SO3_OVERLAYS_3253_00_SYSTEM_DEBUG_MAIN_H

#include "types.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/lib/clip_region.h"

extern const char D_3DF840[];

/** Debug menu of the older build, with vtable D_157750 in main data; only its size is known here. */
class BattleDebugMenu : public LibListObject
{
public:
    /** @brief Create the menu's packet and select the first line. */
    BattleDebugMenu();

    /** @brief Destroy the menu's packet and buffers. */
    virtual ~BattleDebugMenu();

    u8 unk14[0x5C];
};

/** Object that opens the debug menu, with vtable D_157770 in main data. */
class BattleDebugMain : public LibListObject
{
public:
    /** @brief Create the debug menu and add it to the update list. */
    BattleDebugMain();

    /** @brief Destroy the object. */
    virtual ~BattleDebugMain();

    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    s32 unk30;
    s32 unk34;
    BattleDebugMenu* menu;
    u8 unk3c;
    u8 unk3d;
    u8 unk3e[2];
};

inline BattleDebugMain::BattleDebugMain()
{
    menu = new (46, D_3DF840) BattleDebugMenu;
    g_update_list->append_node(menu, -1);
    unk3c = 0;
    unk3d = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2c = 0;
    unk30 = 0;
    unk34 = 0;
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
