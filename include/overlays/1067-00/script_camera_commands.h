#ifndef SO3_OVERLAYS_1067_00_SCRIPT_CAMERA_COMMANDS_H
#define SO3_OVERLAYS_1067_00_SCRIPT_CAMERA_COMMANDS_H

#include "types.h"
#include "overlays/1067-00/script_actor_commands.h"

struct FieldScriptCursorBytes;
struct FieldScriptCursorU32;

/**
 * @brief Set context bounds and optionally select a named entry.
 * @param cursor Float operand cursor followed by the optional name.
 * @param count Number of command operands.
 * @return Always one.
 */
s32 set_camera_depth_range(FieldScriptCursorF32* cursor, u32 count);

/**
 * @brief Pass two float operands to the current resident field object.
 * @param cursor Cursor holding the operands.
 * @return One.
 */
s32 set_camera_sway(FieldScriptCursorF32* cursor);

/**
 * @brief Reset two parts of the current resident field object.
 * @param unused Callback argument; unused.
 * @return One.
 */
s32 restore_camera_view(void* unused);

#endif
