#ifndef SO3_OVERLAYS_3253_00_EFFECTS_EFFECT_INLINES_H
#define SO3_OVERLAYS_3253_00_EFFECTS_EFFECT_INLINES_H

#include "types.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/battle_debug.h"

/**
 * @brief Note a playing sound in the sound list of an effect.
 * @param sounds The list, or null.
 * @param count Number of slots.
 * @param index Slot to fill; one behind the end is reported as an error.
 * @param sound The sound.
 */
template <class List> static inline void set_effect_sound(List* const& sounds, const s32& count, s32 index, s32 sound)
{
    if (sounds != 0)
    {
        if (index >= count)
        {
            debug_report_error(286, g_base_polygon_object_h_name, 0x18A9F, 0, 0, 0, 0);
        }

        ((s32*)sounds)[index] = sound;
    }
}

#endif
