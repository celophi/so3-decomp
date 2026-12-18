#ifndef SO3_OVERLAYS_LIB_ANIMATION_BINDING_H
#define SO3_OVERLAYS_LIB_ANIMATION_BINDING_H

#include "types.h"

enum
{
    LIB_ANIMATION_BINDING_CAPACITY = 16
};

/** Partial binding owner with sixteen animation links and their mode bytes. */
typedef struct LibAnimationBindingOwner
{
    /**
     * @brief Set the primary animation link or register a supplemental link in a binding owner.
     * @param animation Animation handle; null clears the primary link when mode is zero.
     * @param mode Zero selects the primary link; otherwise it is stored for a new supplemental link.
     */
    void lib_animation_register_binding(void* animation, s32 mode);

    u8 unk00[0x34];
    void* animation_slots[LIB_ANIMATION_BINDING_CAPACITY];
    u8 unk74[0x2B];
    u8 animation_modes[LIB_ANIMATION_BINDING_CAPACITY];
} LibAnimationBindingOwner;

#endif
