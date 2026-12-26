#ifndef SO3_OVERLAYS_3253_00_MAGIC_ITEM_EFFECT_LIST_H
#define SO3_OVERLAYS_3253_00_MAGIC_ITEM_EFFECT_LIST_H

#include "types.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_script.h"
#include "overlays/3253-00/characters/character_voice.h"
#include "overlays/3253-00/system/battle_app.h"

class BattleItemEffectPlayer;
class BattleActor;
class BattleItemEffectPlayer;

/**
 * @brief Shake the pad of the player who controls the target and play the voice of a hurt character.
 * @param self Item effect player.
 * @param damage HP and MP lost. Below zero only the voice may play.
 */
static inline void react_to_item_damage(BattleItemEffectPlayer* self, s32 damage)
{
    if (damage >= 0)
    {
        if (g_battle->status->controlled_member == self->target->battle_slot)
        {
            g_battle->pads->start_pad_motor_fade(0, 1, 0xFF, 0, 10);
        }

        BattleActor* actor = self->target;

        if (actor->record->stat_limit_type == 0)
        {
            actor->play_damage_voice(damage);
        }
    }
}

#endif
