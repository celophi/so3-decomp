#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_INTERFACE_INPUT_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BATTLE_INTERFACE_INPUT_H

#include "types.h"

struct BattleState;
class BattleApp;
class FieldVec4A;

/** Voices of the announcer, who only speaks in versus battles. */
enum AnnouncerVoice
{
    ANNOUNCER_READY = 0,
    ANNOUNCER_GO = 1,
    ANNOUNCER_TIME = 2,
    ANNOUNCER_DRAW = 3,
    ANNOUNCER_GAME = 4
};

/**
 * @brief Play a voice of the announcer, when the bank is loaded and battle voices are on.
 * @param self Battle state.
 * @param sound_id One of AnnouncerVoice.
 * @return Sound handle, or -1.
 */
s32 play_announcer_voice(BattleState* self, s32 sound_id);

/**
 * @brief Check whether a position is outside of the picture or far from the camera.
 * @param battle Battle state.
 * @param position Position.
 * @return One when the position is not visible, else zero.
 */
s32 is_off_screen(BattleState* battle, const FieldVec4A* position);

#endif
