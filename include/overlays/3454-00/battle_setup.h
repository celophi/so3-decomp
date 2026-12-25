#ifndef SO3_OVERLAY_3454_BATTLE_SETUP_H
#define SO3_OVERLAY_3454_BATTLE_SETUP_H

#include "types.h"
#include "overlays/lib/clip_region.h"

/** Shows the message for a disc that cannot be read. */
class BattleDiscError : public LibListObject
{
public:
    virtual ~BattleDiscError();

    /** @brief Watch the drive and show or hide the message. */
    virtual void update();

    u8 step[0x28];
};

/** Creates the objects of the battle system, one step per frame. */
class BattleSystemSetup : public LibListObject
{
public:
    virtual ~BattleSystemSetup();

    /** @brief Run the next step of the setup. */
    virtual void update();

    u8 step[0x30];
};

/** Loads and places everything a battle needs, one step per frame. */
class BattleSetup : public LibListObject
{
public:
    virtual ~BattleSetup();

    /** @brief Run the next step of the setup. */
    virtual void update();

    u8 unk14[0x4CC];
};

#endif
