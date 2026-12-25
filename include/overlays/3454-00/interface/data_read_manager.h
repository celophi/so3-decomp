#ifndef SO3_OVERLAYS_3454_00_INTERFACE_DATA_READ_MANAGER_H
#define SO3_OVERLAYS_3454_00_INTERFACE_DATA_READ_MANAGER_H

#include "types.h"

struct Battle2584D0Object3;
class BattleDataReadManager;
struct Battle2587E0Object2;
struct Battle258890Object3;
struct Battle258A30Object3;
struct Battle258B00Object2;
struct Battle258B80Object3;
struct Battle258DB0Object;

/**
 * @brief Queue a file to be read in the background.
 * @return Request number, or -1 if all are used.
 */
s32 queue_file_read(Battle2584D0Object3* value, s32 value2, s32 value3, s32 value4, s32 value5, s32 value6, s32 value7, s32 value8, s32 value9);

/**
 * @brief Choose the file to read next: lowest priority number first, then the oldest.
 * @param self File reader.
 */
void choose_next_file_read(BattleDataReadManager* self);

/**
 * @brief Number the requests from 0 again in their old order, before the serial numbers run out.
 * @param self File reader.
 */
void renumber_file_reads(Battle2587E0Object2* self);

/**
 * @brief Allocate the buffer of the current request if needed and pass the request to the resource queue.
 * @param self File reader.
 * @return 1 if the read has started, otherwise 0.
 */
s32 start_file_read(Battle258890Object3* self);

/**
 * @brief Take the data out of a finished read request and mark the request as unused.
 * @param self File reader.
 * @param index Request number.
 * @return Data, or 0 for a bad number.
 */
s32 take_file_read_data(Battle258A30Object3* self, s32 index);

/**
 * @brief Return the state of a read request.
 * @param self File reader.
 * @return 0 if ready, 1 for a bad number, 2 if unused, 3 if not finished, 4 if there was no memory for it.
 */
s32 get_file_read_state(Battle258B00Object2* self, s32 value);

/**
 * @brief Cancel a read request and free its data. A file that is being read is freed later by the update.
 * @param self File reader.
 * @param index Request number.
 */
void cancel_file_read(Battle258B80Object3* self, s32 index);

/**
 * @brief Free the data of all requests and start again with an empty list.
 * @param self File reader.
 */
void reset_file_reader(Battle258DB0Object* self);

#endif
