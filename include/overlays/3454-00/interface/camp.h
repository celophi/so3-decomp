#ifndef SO3_OVERLAYS_3454_00_INTERFACE_CAMP_H
#define SO3_OVERLAYS_3454_00_INTERFACE_CAMP_H

#include "types.h"

struct Battle220C30Object;
struct Battle221250Object2;
struct Battle2212A0Object;
struct Battle221920Object2;

/**
 * @brief Allocate the texture buffer for changing equipment, from the field heap, the packet heap or the low memory,
 *        whichever has room.
 * @param self Menu control.
 */
void allocate_menu_texture_buffer(Battle220C30Object* self);

/**
 * @brief Let the party escape. The delay of each member grows with the level of the enemies compared to the party,
 *        and slow members need longer.
 * @param self Menu control.
 */
void start_escape(Battle2212A0Object* self);

/**
 * @brief Work out which menu commands each party member can't use now, because of its state, ailments, fury or
 *        skills.
 * @param self Menu control.
 */
void update_blocked_commands(Battle2212A0Object* self);

/**
 * @brief Set up the menu's windows and put them into the update list.
 * @param self Menu control.
 * @param text_slot Resource slot of the battle texts.
 */
void create_menu_windows(Battle221250Object2* self, s32 text_slot);

void* construct_menu_control(Battle221920Object2* self);

#endif
