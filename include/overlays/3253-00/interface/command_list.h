#ifndef SO3_OVERLAYS_3253_00_INTERFACE_COMMAND_LIST_H
#define SO3_OVERLAYS_3253_00_INTERFACE_COMMAND_LIST_H

#include "types.h"

struct Battle227840Object2;
struct Battle227A40Object2;
struct Battle227B70Object2;
struct Battle227C70Object2;
struct Battle227D40Object2;
struct Battle227E70Number;
struct Battle227E70Packet;
struct Battle227E70Point;
struct Battle228320Object4;
struct Battle228640Object3;
struct Battle228780Object3;
struct Battle2288E0Object;
struct Battle228B60Object2;
class BattleCommandList;

/**
 * @brief Run the animation of one menu command: fade in or out, slide, turn, change of member, or the pulse of the
 *        selected one.
 * @param self Menu command.
 */
void update_command_entry(Battle227840Object2* self);

/**
 * @brief Unfold a menu command again after the member changed, with the blocked mark of the new member.
 * @param self Menu command.
 */
void update_command_change(Battle227A40Object2* self);

/**
 * @brief Move a menu command to its new row when the selection turns.
 * @param self Menu command.
 */
void update_command_turn(Battle227B70Object2* self);

/**
 * @brief Slide a menu command out to the left and fade it out.
 * @param entry Menu command.
 */
void update_command_slide_out(Battle227C70Object2* entry);

/**
 * @brief Slide a menu command in from the right and fade it in.
 * @param self Menu command.
 */
void update_command_slide_in(Battle227D40Object2* self);

/**
 * @brief Write the packet of one menu command: a bar behind the selected one, the images, and the mark on a blocked
 *        one.
 * @param self Menu command.
 * @param packet Packet cursor to advance.
 * @param origin Position of the command list.
 * @param z Depth.
 * @param alpha Opacity of the whole list.
 */
void draw_command_entry(Battle227E70Number* self, Battle227E70Packet* packet, Battle227E70Point* origin, s32 z, float alpha);

/**
 * @brief Run the animation of the menu's command list, then that of its six commands.
 * @param self Command list.
 */
void update_command_list(Battle228320Object4* self);

/**
 * @brief Turn the command list to a new selection.
 * @param list Command list.
 */
void turn_command_list(BattleCommandList* list);

/**
 * @brief Close the command list: the commands slide out one after the other.
 * @param list Command list.
 */
void close_command_list(Battle228640Object3* list);

/**
 * @brief Open the command list: the commands slide in one after the other.
 * @param self Command list.
 */
void open_command_list(Battle228780Object3* self);

/**
 * @brief Draw the visible menu commands, from the last row to the first.
 * @param self Command list.
 * @return Whether anything was drawn.
 */
bool draw_command_list(Battle2288E0Object* self);

/**
 * @brief Set the command list up with the images of its six commands, all hidden.
 * @param self Command list.
 * @return One on success, else zero.
 */
s32 init_command_list(Battle228B60Object2* self);

#endif
