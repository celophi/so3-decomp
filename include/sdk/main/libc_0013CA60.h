#ifndef SO3_SDK_MAIN_LIBC_0013CA60_H
#define SO3_SDK_MAIN_LIBC_0013CA60_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Count the bytes in a null-terminated string (newlib strlen).
 * @param string The string.
 * @return Its length, not counting the terminator.
 */
u32 strlen(const char* string);

/**
 * @brief Compare at most count bytes of two null-terminated strings (newlib strncmp).
 * @param first First string.
 * @param second Second string.
 * @param count Most bytes to compare.
 * @return Zero when equal, otherwise the sign of the first difference.
 */
s32 strncmp(const char* first, const char* second, u32 count);

#ifdef __cplusplus
}
#endif

#endif
