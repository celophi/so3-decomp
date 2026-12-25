#ifndef SO3_OVERLAYS_3454_00_INTERFACE_FIELD_FORWARD_READ_H
#define SO3_OVERLAYS_3454_00_INTERFACE_FIELD_FORWARD_READ_H

#include "types.h"

struct Battle251450Object3;
struct Battle251590Object3;
struct Battle251B40Object;

/**
 * @brief List the field files that were read in time, so that the field can use them when the battle ends.
 * Files in heaps that are about to go away are copied first.
 * @param self Reader of the field's files.
 */
void hand_over_field_files(Battle251450Object3* self);

/**
 * @brief List the files the field needs next: its overlay and the files the field has asked for.
 * @param self Reader of the field's files.
 */
void list_field_files(Battle251590Object3* self);

/**
 * @brief Find memory for the field's files and read them, without taking memory the battle still needs.
 * @param self Reader of the field's files.
 * @return True once every file is read or given up.
 */
bool read_field_files(Battle251B40Object* self);

#endif
