#ifndef SO3_OVERLAYS_3454_00_SYSTEM_GAME_OVER_H
#define SO3_OVERLAYS_3454_00_SYSTEM_GAME_OVER_H

#include "types.h"

struct Battle209260Object6;
class BattleGameOver;

/**
 * @brief Load the texture of the screen step by step: allocate, decompress, upload, and wait a few updates.
 * @param object Game over screen.
 */
void load_game_over_texture(void* object);

/**
 * @brief Fill the current packet with the four images of the screen.
 * @param self Game over screen.
 */
void draw_game_over_screen(BattleGameOver* self);

/**
 * @brief Mark that the end of the battle goes on after this screen.
 * @param object Game over screen.
 * TODO: My guess is that the mark is a leftover, because nothing here reads it.
 */
void func_00208EA0(void* object);

/**
 * @brief Create the packets and the dark fade behind the screen, and choose the voice line to play.
 * @param self Game over screen.
 * @return One, or zero when a packet could not be allocated.
 */
s32 set_up_game_over_screen(Battle209260Object6* self);

#endif
