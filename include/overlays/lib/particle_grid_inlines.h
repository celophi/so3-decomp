#ifndef SO3_OVERLAYS_LIB_PARTICLE_GRID_INLINES_H
#define SO3_OVERLAYS_LIB_PARTICLE_GRID_INLINES_H

#include "overlays/lib/particle_grid.h"

#ifdef __cplusplus
extern "C" {

/** @brief Load vf1-vf31 back. */
inline LibVu0StateGuard::~LibVu0StateGuard()
{
    vu0_restore_registers(registers);
}
}
#endif

#endif
