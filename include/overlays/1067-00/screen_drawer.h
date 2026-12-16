#ifndef SO3_OVERLAYS_1067_00_SCREEN_DRAWER_H
#define SO3_OVERLAYS_1067_00_SCREEN_DRAWER_H

#include "types.h"

#ifdef __cplusplus
class FieldClass159AA0;
class LibCameraContext;
#else
typedef struct FieldClass159AA0 FieldClass159AA0;
typedef struct LibCameraContext LibCameraContext;
#endif

#ifdef __cplusplus

/** Owner of a display context whose byte at 0x09 reports readiness, with vtable D_159AA0 in main data. */
class FieldClass159AA0
{
public:
    LibCameraContext* display;
    u32 unk04;
    u8 unk08;
    u8 unk09;
    u32 unk0c;

    /** @brief Start with no display and every state clear. */
    FieldClass159AA0();

    /** @brief Delete the display. */
    virtual ~FieldClass159AA0();
};
#endif

#endif
