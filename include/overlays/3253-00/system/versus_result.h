#ifndef SO3_OVERLAYS_3253_00_SYSTEM_VERSUS_RESULT_H
#define SO3_OVERLAYS_3253_00_SYSTEM_VERSUS_RESULT_H

#include "types.h"

struct Battle1F6880Object;
struct Battle1F6910Object;
struct Battle1F7220Object4;
class BattleVersusResult;

/**
 * @brief Unpack and upload the texture that the winner's name is drawn from, and mark it as ready a few frames
 *        later. A failed allocation is tried again, up to eight times.
 * @param object Versus result.
 */
void load_versus_result_texture(void* object);

/**
 * @brief Switch the versus result from the end of the fight to the winner, which slides in from the left.
 * @param self Versus result.
 * @param result_kind Zero or one for a winning player, 2 for the other side, 3 for the message without a winner.
 * TODO: My guess is that 3 means a draw.
 */
void show_versus_winner(Battle1F6880Object* self, s32 result_kind);

/**
 * @brief Start showing how a versus battle ended.
 * @param self Versus result.
 * @param result_kind Zero when one side is beaten, one when the time is over.
 */
void start_versus_result(Battle1F6910Object* self, s32 result_kind);

/**
 * @brief Draw one image of the versus result: first plain, then again shifted by six pixels in a second color.
 * @param self Versus result.
 * @param packet_address Packet to add to.
 * @param offset_x Horizontal offset in pixels.
 */
void draw_versus_result_image(BattleVersusResult* self, s32 packet_address, float offset_x);

/**
 * @brief Fill the current packet of the versus result with its image, or with the winner and the word behind it.
 * @param self Versus result.
 */
void build_versus_result_packet(Battle1F7220Object4* self);

/**
 * @brief Create the packets of the versus result and set up their GIF tag.
 * @param self Versus result.
 * @return One, or zero when a packet cannot be created.
 */
s32 set_up_versus_result(BattleVersusResult* self);

#endif
