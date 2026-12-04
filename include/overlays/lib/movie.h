#ifndef SO3_OVERLAYS_LIB_MOVIE_H
#define SO3_OVERLAYS_LIB_MOVIE_H

#include "types.h"
#include "main/item_category.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief libmpeg background callback; nothing to do.
 * @param mpeg libmpeg decoder; unused.
 * @param data Callback data; unused.
 * @param user Decoder the callback was registered for; unused.
 * @return Always 1.
 */
s32 func_00415030(void* mpeg, void* data, void* user);

/** Return the fixed integer value 12. */
s32 func_004194F0(void* object);

/**
 * @brief libmpeg error callback; errors are ignored.
 * @param mpeg libmpeg decoder; unused.
 * @param data Callback data; unused.
 * @param user Decoder the callback was registered for; unused.
 * @return Always 0.
 */
s32 func_004152B0(void* mpeg, void* data, void* user);
#ifdef __cplusplus
}
#endif

#endif
