#ifndef SO3_OVERLAYS_3253_00_SYSTEM_SCREEN_PASS_INLINES_H
#define SO3_OVERLAYS_3253_00_SYSTEM_SCREEN_PASS_INLINES_H

#include "overlays/3454-00/battle_packets.h"

/** @brief Delete both packets. */
inline BattleScreenPass::~BattleScreenPass()
{
    LibPacketBuffer** packet = packets;

    for (s32 index = 0; index < 2; index++, packet++)
    {
        delete *packet;
        *packet = 0;
    }
}

#endif
