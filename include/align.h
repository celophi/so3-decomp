#ifndef SO3_ALIGN_H
#define SO3_ALIGN_H

#include "types.h"

/** For the few places where calling align_128 changes the compiled code. */
#define ALIGN_128(value) (((value) + 0x7F) & ~0x7F)

/**
 * @brief Round an address or size up to 128 bytes.
 * @param value Address or size.
 * @return Rounded value.
 */
static inline u32 align_128(u32 value)
{
    return ALIGN_128(value);
}

/**
 * @brief Round an address or size up to 128 bytes.
 * @param value Address or size.
 * @return Rounded value.
 */
static inline s32 align_128(s32 value)
{
    return ALIGN_128(value);
}

/**
 * @brief Round a pointer up to 128 bytes.
 * @param pointer Pointer.
 * @return Rounded pointer.
 */
template <class T>
static inline T* align_128(T* pointer)
{
    return reinterpret_cast<T*>(ALIGN_128(reinterpret_cast<u32>(pointer)));
}

#endif
