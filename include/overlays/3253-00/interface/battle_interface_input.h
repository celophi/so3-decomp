#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_INTERFACE_INPUT_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_INTERFACE_INPUT_H

#include "types.h"

struct Battle220840Object;
struct BattleState;
class BattleApp;
struct BattleState;
class FieldVec4A;

/**
 * @brief Play a voice of the announcer, when the bank is loaded and battle voices are on.
 * @param self Battle state.
 * @param sound_id Voice.
 * @return Sound handle, or -1.
 */
s32 play_announcer_voice(Battle220840Object* self, s32 sound_id);

/**
 * @brief Check whether a position is outside of the picture or far from the camera.
 * @param battle Battle state.
 * @param position Position.
 * @return One when the position is not visible, else zero.
 */
s32 is_off_screen(BattleState* battle, const FieldVec4A* position);

#endif
