#ifndef SO3_OVERLAYS_3253_00_EFFECTS_EFFECT_OWNER_H
#define SO3_OVERLAYS_3253_00_EFFECTS_EFFECT_OWNER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/battle_debug.h"

extern const char g_base_polygon_object_h_name[];

/**
 * @brief Remember a sound that an effect plays.
 * @param effect Effect that plays it.
 * @param index Entry of its sound list.
 * @param sound Handle of the sound.
 */
static inline void set_effect_sound(BattleEffectOwner& effect, s32 index, s32 sound)
{
    if (effect.sounds != 0)
    {
        if (index >= effect.sound_count)
        {
            debug_report_error(286, g_base_polygon_object_h_name, 0x18A9F, 0, 0, 0, 0);
        }

        effect.sounds[index] = sound;
    }
}

/**
 * @brief Run the destructor of BattleEffectOwner, for the destructors of effects that are still written by hand.
 * @param self Effect to work on.
 * @param flags Above zero to free the memory too.
 * @return The effect.
 */
void* destroy_effect_owner(BattleEffectOwner* self, s16 flags);

#endif
