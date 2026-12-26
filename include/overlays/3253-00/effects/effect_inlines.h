#ifndef SO3_OVERLAYS_3253_00_EFFECTS_EFFECT_INLINES_H
#define SO3_OVERLAYS_3253_00_EFFECTS_EFFECT_INLINES_H

#include "types.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/battle_debug.h"

/**
 * @brief Allocate a block, recording where the allocation was made.
 * @param size Size in bytes.
 * @param line Source line of the allocation.
 * @param file Source file name.
 * @return The block, or zero when the heap is full.
 */
s32 func_00100E70(u32 size, s32 line, const char* file);

/** One of the four child effects of an effect. */
struct BattleEffectSlot
{
    s32 unk00;
    s32 unk04;
    u8 unk08[0x14];
};

/** @brief Create an effect with the default settings and no model. */
inline BattleEffect::BattleEffect()
{
    unk458[0] = 1;
    unk458[1] = 1;
    has_child_effects = 0;

    for (s32 i = 0; i < 4; i++)
    {
        ((BattleEffectSlot*)&unk3e0)[i].unk00 = 0;
        ((BattleEffectSlot*)&unk3e0)[i].unk04 = 0;
    }
}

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
            func_115C20(286, D_3E4BC0, 0x18A9F, 0, 0, 0, 0);
        }

        ((s32*)sounds)[index] = sound;
    }
}

#endif
