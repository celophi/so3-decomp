#ifndef SO3_OVERLAYS_3454_00_SYSTEM_SYSTEM_INIT_H
#define SO3_OVERLAYS_3454_00_SYSTEM_SYSTEM_INIT_H

#include "types.h"

struct Battle1DF7C0Object5;
struct Battle1DF930Object13;
struct Battle1DFDF0Object;
struct Battle1E0050Object2;
struct Battle1E0520Object16;
struct Battle1E0E20Object3;

/**
 * @brief Load the system messages, then create the disc error panel and the object that sets the battle up.
 * @param self System setup.
 */
void start_battle_setup(Battle1DF7C0Object5* self);

/**
 * @brief Give the packet heap its memory, trying up to eight layouts of one to four blocks, and give the field's
 *        heap a block of its own. When no layout fits, the battle runs without a packet heap.
 * @param self System setup.
 */
void create_packet_heap(Battle1DF930Object13* self);

/**
 * @brief Copy the battle files that are already loaded into the packet heap, about one megabyte per call.
 * @param self System setup.
 * @return Whether all files are copied or the heap has taken as much as it may.
 */
u8 move_files_to_packet_heap(Battle1DFDF0Object* self);

/**
 * @brief Move the battle files that are already loaded out of the way: first all to low memory, then all to high
 *        memory, about one megabyte per call. This leaves the free memory in one piece.
 * @param self System setup.
 * @return Whether all files have been moved.
 */
bool compact_loaded_files(Battle1E0050Object2* self);

/**
 * @brief Set up the renderer and the scene camera, then create the managers that the battle app holds and the three
 *        layers of the HUD.
 * @param self System setup.
 */
void create_battle_managers(Battle1E0520Object16* self);

void* construct_system_setup(Battle1E0E20Object3* self, s32 app);

#endif
