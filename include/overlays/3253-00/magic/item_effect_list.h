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
 * @brief Play the effect that belongs to a message about an item.
 * @param self Object that plays item effects.
 * @param message Message to show.
 * @param target Actor that is changed.
 * @param source Actor that used the item.
 * @param plays_effect Nonzero to play the effect.
 * @param notifies Nonzero to show the message too.
 */
void show_item_result(BattleItemEffectPlayer* self, s32 message, BattleActor* target, BattleActor* source, s32 plays_effect, s32 notifies);

void show_item_found(BattleItemEffectPlayer* self, BattleActor* actor);

/**
 * @brief Change the HP and MP of the target by a share of their maximum.
 * @param self Item effect player.
 * @param hp_percent Percent of the maximum HP, negative to take them away.
 * @param mp_percent Percent of the maximum MP, negative to take them away.
 */
void change_hp_mp_by_percent(BattleItemEffectPlayer* self, s32 hp_percent, s32 mp_percent);

/**
 * @brief Fill the fury of the target. With the given chance the target also loses half of its HP.
 * @param self Item effect player.
 * @param hp_loss_chance Chance in percent to lose half of the HP.
 */
void refill_fury(BattleItemEffectPlayer* self, u32 hp_loss_chance);

/**
 * @brief Change the HP and MP of the target, play the matching sound and count a loss for the trophies.
 * @param self Item effect player.
 * @param hp_change HP to add, negative for damage.
 * @param mp_change MP to add, negative for damage.
 */
void change_hp_mp(BattleItemEffectPlayer* self, s32 hp_change, s32 mp_change);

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
            start_pad_motor_fade(g_battle->pads, 0, 1, 0xFF, 0, 10);
        }

        BattleActor* actor = self->target;

        if (actor->record->stat_limit_type == 0)
        {
            play_damage_voice(actor, damage);
        }
    }
}

/**
 * @brief Apply the effect of an item to an actor: HP and MP, cures, revival, protection, status changes or an instant defeat.
 * @param self Item effect player.
 * @param effect_id Number of the item effect.
 * @param target Actor that is changed.
 * @param source Actor that used the item.
 */
void apply_item_effect(BattleItemEffectPlayer* self, s32 effect_id, BattleActor* target, void* source);

#endif
