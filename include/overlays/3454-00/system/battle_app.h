#ifndef SO3_OVERLAYS_3454_00_SYSTEM_BATTLE_APP_H
#define SO3_OVERLAYS_3454_00_SYSTEM_BATTLE_APP_H

#include "types.h"

struct Battle1DD8D0Object;
struct Battle1DDB40Object30;
struct Battle1DE6C0Object5;
struct Battle1DEA00Object12;
struct Battle1DF0A0Object;
struct Battle1DF0A0Object2;
struct Battle1DF2F0Object;
struct Battle1DF340Object;
struct Battle1DF340Object2;
struct Battle1DF530Object;
struct Battle1DF580Object6;
class BattlePads;

/**
 * @brief Allow or forbid a pad to vibrate.
 * @param pads Battle pads; unused.
 * @param port Pad port.
 * @param is_enabled Whether it may vibrate.
 */
void set_pad_vibration_enabled(s32 pads, s32 port, s32 is_enabled);

/**
 * @brief Fade one motor of a pad from one strength to another.
 * @param self Battle pads.
 * @param index Pad.
 * @param motor_index Motor.
 * @param start_level Strength at the start, limited to 0 to 255.
 * @param end_level Strength at the end, limited to 0 to 255.
 * @param duration Duration.
 * @return The pad's new vibration number.
 */
u32 start_pad_motor_fade(BattlePads* self, s32 index, s32 motor_index, s32 start_level, s32 end_level, s32 duration);

void* construct_battle_pads(Battle1DD8D0Object* self);

/**
 * @brief Fill the video memory behind the frame buffers with zeros, 256 KiB at a time.
 * @param self Battle app that allocates the zeros.
 * TODO: My guess is that this only covers the display's own buffers, from the count it reads there.
 */
void clear_video_memory(void* self);

/**
 * @brief Take the battle apart: delete every manager, copy the party's records back, free the memory and start the
 *        next program. A tutorial or versus battle keeps the party as it was before.
 * @param self Battle app.
 */
void end_battle(Battle1DDB40Object30* self);

/**
 * @brief Run the battle's frames until its phase says that it is over. While the battle is paused, the range of
 *        positional sounds shrinks.
 * @param self Battle app.
 */
void run_battle_loop(Battle1DE6C0Object5* self);

/**
 * @brief Clear the battle app, create the pads, the battle state, the field runtime and the camera, and queue the
 *        object that does the rest of the setup. The first objects are created in a random order.
 * @param self Battle app.
 */
void set_up_battle_app(Battle1DEA00Object12* self);

/**
 * @brief Allocate a block at the highest address: take as many blocks as fit, keep the highest and free the rest.
 *        The largest free block is held back during the search.
 * @param self Battle app; holds the heap size.
 * @param size Size in bytes, raised to a minimum.
 * @param alignment Alignment in bytes.
 * @param trial_blocks Table for the trial blocks.
 * @return The block, or zero.
 */
s32 find_high_block(Battle1DF0A0Object2* self, u32 size, s32 alignment, Battle1DF0A0Object* trial_blocks);

/**
 * @brief Allocate a block at the highest address that fits, with a table on the stack for a large size.
 * @param self Battle app.
 * @param size Size in bytes.
 * @param alignment Alignment.
 * @return The block, or zero.
 */
s32 allocate_high_block(Battle1DF2F0Object* self, u32 size, s32 alignment);

/**
 * @brief Allocate a block at the lowest address: take as many blocks as fit, keep the lowest and free the rest.
 * @param self Battle app; holds the heap size.
 * @param size Size in bytes, raised to a minimum.
 * @param alignment Alignment in bytes.
 * @param trial_blocks Table for the trial blocks.
 * @return The block, or zero.
 */
s32 find_low_block(Battle1DF340Object2* self, u32 size, s32 alignment, Battle1DF340Object* trial_blocks);

/**
 * @brief Allocate a block at the lowest address that fits, with a table on the stack for a large size.
 * @param self Battle app.
 * @param size Size in bytes.
 * @param alignment Alignment.
 * @return The block, or zero.
 */
s32 allocate_low_block(Battle1DF530Object* self, u32 size, s32 alignment);

/**
 * @brief Pass the files that were read during the result screen to the next program. Each is first moved to low
 *        memory; all but the first then go to high memory and into the list of loaded files.
 * @param self Battle app.
 * @param outcome Outcome of the battle, stored with the list.
 * @return The first file, which is the program to start.
 */
s32 pass_files_to_next_program(Battle1DF580Object6* self, u8 outcome);

#endif
