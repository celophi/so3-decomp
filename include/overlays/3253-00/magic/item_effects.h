#ifndef SO3_OVERLAYS_3253_00_MAGIC_ITEM_EFFECTS_H
#define SO3_OVERLAYS_3253_00_MAGIC_ITEM_EFFECTS_H

#include "types.h"

struct Battle3779E0Object;
class BattleMagicScript;

/**
 * @brief Try out the item effects with the second pad. While a button is held, the digits of a message number can be changed; otherwise
 * three other buttons play the message.
 * @param self Item effect player.
 */
void func_0036AEB0(BattleMagicScript* self);

/**
 * @brief Make the index of the file with the item effects.
 * @param self Item effect player.
 * @param file File to index.
 */
void set_item_effect_data(Battle3779E0Object* self, void* file);

#endif
