#ifndef SO3_OVERLAYS_3253_00_MAGIC_MAGIC_COMMON_H
#define SO3_OVERLAYS_3253_00_MAGIC_MAGIC_COMMON_H

#include "types.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_script.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/effects/effect_global.h"

extern const char D_3E4BC0[];

/**
 * @brief Keep the handle of a sound that an effect has started.
 * @param effect Effect that owns the sound slots.
 * @param index Slot for the sound.
 * @param handle Handle of the playing sound.
 */
static inline void set_magic_sound(BattleEffectOwner& effect, s32 index, s32 handle)
{
    if (effect.sounds != 0)
    {
        if (!(index < effect.sound_count))
        {
            func_115C20(286, D_3E4BC0, 0x18A9F, 0, 0, 0, 0);
        }

        ((s32*)effect.sounds)[index] = handle;
    }
}

/**
 * @brief Set the attack that an effect applies when it hits.
 * @param effect Effect to change.
 * @param kind Kind of the attack.
 * @param index Number of the attack in its kind.
 */
static inline void set_attack(BattleEffect* effect, s32 kind, s32 index)
{
    effect->attack_kind = kind;
    effect->attack_index = index;
}

/**
 * @brief Take the object of a slot off its layer.
 * @param slot Slot to free.
 */
static inline void release_slot(BattleMagicScriptEffect* slot)
{
    battle_remove_effect((Battle2440D0Object3*)(g_battle->app->effects), (s32)slot->pool, (u32)slot->slot);
    slot->effect = 0;
}

#endif
