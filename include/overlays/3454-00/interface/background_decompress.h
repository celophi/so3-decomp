#ifndef SO3_OVERLAYS_3454_00_INTERFACE_BACKGROUND_DECOMPRESS_H
#define SO3_OVERLAYS_3454_00_INTERFACE_BACKGROUND_DECOMPRESS_H

#include "types.h"
#include "overlays/lib/clip_region.h"

struct Battle257A30Object2;
struct Battle257BE0Object3;
struct Battle257D70Object2;

/** Unpacks battle files in the background, with vtable D_15E9E0 in main data. */
class BattleDecompressor : public LibListObject
{
public:
    BattleDecompressor();

    virtual ~BattleDecompressor();

    /** Report the list kind of the background decompressor. */
    virtual s32 get_default_list_kind();

    /** Decode queued files in the time left of the current field. The time is extended when little has been done for ten frames. */
    virtual void update();

    u8 unk14[0x840];
    s32 unk854;
    s32 unk858;
    s32 unk85c;
};

/**
 * @brief Choose the unfinished request to decode next: lowest priority number first, then the oldest.
 * @param self Decompressor.
 */
void choose_next_decompression(Battle257A30Object2* self);

/**
 * @brief Take the data out of a finished request and mark the request as unused.
 * @return Data, or 0 for a bad number.
 */
s32 take_decompressed_data(s32 value, s32 value2);

/**
 * @brief Return the state of a decompression request.
 * @return 0 if ready, 1 for a bad number, 2 if unused, 3 if not finished, 4 if its data is missing.
 */
s32 get_decompression_state(s32 value, s32 value2);

/**
 * @brief Queue data to be decoded in the background.
 * @param self Decompressor.
 * @return Request number, or -1 if all are used.
 */
s32 queue_decompression(Battle257BE0Object3* self, s32 value, s32 value2, s32 value3, s32 value4);

/**
 * @brief Number the requests from 0 again in their old order, before the serial numbers run out.
 * @param self Decompressor.
 */
void renumber_decompressions(Battle257D70Object2* self);

#endif
