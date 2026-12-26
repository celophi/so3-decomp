#ifndef SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_INTERFACE_INPUT_H
#define SO3_OVERLAYS_3253_00_INTERFACE_BATTLE_INTERFACE_INPUT_H

#include "types.h"

struct Battle220840Object;
struct Battle220A60Object2;
struct BattleData_18;
struct BattleState;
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

/**
 * @brief Fill the shared battle state: controllers, the viewport of the display, and the system settings and party
 *        records of the resident data.
 * @param self Battle state.
 * @param app Battle application, which holds the controllers and the display.
 */
void init_battle_data(Battle220A60Object2* self, BattleData_18* app);

/**
 * @brief Construct the shared battle state with the frame time of the current frame.
 * @param self Battle state.
 * @return The battle state.
 */
void* construct_battle_data(BattleState* self);

#endif
