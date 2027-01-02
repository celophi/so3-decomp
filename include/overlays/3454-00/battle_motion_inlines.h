#ifndef SO3_OVERLAYS_3454_00_BATTLE_MOTION_INLINES_H
#define SO3_OVERLAYS_3454_00_BATTLE_MOTION_INLINES_H

#include "overlays/1067-00/SupportAutoComplement.h"
#include "overlays/3454-00/battle_motion.h"

/** @brief End the blend from the last motion, if one is running. */
inline void BattleMotion::end_blend()
{
    if (blend != 0)
    {
#ifdef SO3_BATTLE_3253
        blend->restore_saved_entries(blend->animation);
#endif
        delete blend;
        blend = 0;
    }
}

/** @brief Look up the track of every node that has one in this motion. */
inline void BattleMotion::find_tracks()
{
    void** node = channel_nodes;
    LibTrackRoot** channel = channels;

    for (s32 i = 0; i < BATTLE_MOTION_TRACK_COUNT; i++)
    {
        void* id = *node;

        if (id != 0)
        {
            *channel = lib_animation_find_channel(&animation, id, 10, 0);
        }
        else
        {
            *channel = 0;
        }

        channel++;
        node++;
    }
}

#endif
