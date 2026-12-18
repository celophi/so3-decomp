#ifndef SO3_OVERLAYS_LIB_SDK_LIBMPEG_003E6900_H
#define SO3_OVERLAYS_LIB_SDK_LIBMPEG_003E6900_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** A libmpeg decoder callback (sceMpegCallback). */
typedef s32 (*sceMpegCallback)(void* mpeg, void* data, void* user);

/** @brief Initialize the MPEG library (libmpeg). */
void sceMpegInit(void);

/**
 * @brief Create a libmpeg decoder in a work area.
 * @param mpeg libmpeg decoder to set up.
 * @param work Work area.
 * @param size Size of the work area in bytes.
 * @return Nonzero on success.
 */
s32 sceMpegCreate(void* mpeg, u8* work, s32 size);

/**
 * @brief Release a libmpeg decoder.
 * @param mpeg libmpeg decoder.
 * @return Nonzero on success.
 */
s32 sceMpegDelete(void* mpeg);

/**
 * @brief Reset libmpeg's decoder state for a new stream.
 * @param mpeg libmpeg decoder.
 * @return Nonzero on success.
 */
s32 sceMpegReset(void* mpeg);

/**
 * @brief Register a decoder callback of a sceMpegCbType.
 * @param mpeg libmpeg decoder.
 * @param type Callback type.
 * @param callback Callback to run.
 * @param user Value passed to the callback.
 * @return The previous callback.
 */
sceMpegCallback sceMpegAddCallback(void* mpeg, s32 type, sceMpegCallback callback, void* user);

/**
 * @brief Register a callback for one elementary stream of a PSS stream.
 * @param mpeg libmpeg decoder.
 * @param type Stream type.
 * @param channel Stream channel.
 * @param callback Callback to run for the stream's packets.
 * @param data Value passed to the callback.
 * @return Nonzero on success.
 */
s32 sceMpegAddStrCallback(void* mpeg, s32 type, s32 channel, s32 (*callback)(void*, void*, void*), void* data);

/**
 * @brief Demultiplex a PSS stream chunk into libmpeg's ring.
 * @param mpeg libmpeg decoder.
 * @param data Stream data.
 * @param size Bytes of stream data.
 * @param ring Ring buffer.
 * @param ring_size Ring buffer size.
 * @return Bytes consumed.
 */
s32 sceMpegDemuxPssRing(void* mpeg, u8* data, s32 size, u8* ring, s32 ring_size);

/**
 * @brief Decode the next picture.
 * @param mpeg libmpeg decoder.
 * @param image Destination image.
 * @param macroblocks Size of the destination in macroblocks.
 * @return Nonzero on success.
 */
s32 sceMpegGetPicture(void* mpeg, void* image, s32 macroblocks);

/**
 * @brief Abort the picture libmpeg is decoding.
 * @param mpeg libmpeg decoder.
 */
void sceMpegGetPictureAbort(void* mpeg);

/**
 * @brief Tell whether libmpeg has reached the end of the stream.
 * @param mpeg libmpeg decoder.
 * @return Nonzero at the end.
 */
s32 sceMpegIsEnd(void* mpeg);

/**
 * @brief Ask libmpeg whether its reference buffers are empty.
 * @param mpeg libmpeg decoder.
 * @return Nonzero when they are.
 */
s32 sceMpegIsRefBuffEmpty(void* mpeg);

#ifdef __cplusplus
}
#endif

#endif
