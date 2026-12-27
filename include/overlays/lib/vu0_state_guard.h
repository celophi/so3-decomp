#ifndef SO3_OVERLAYS_LIB_VU0_STATE_GUARD_H
#define SO3_OVERLAYS_LIB_VU0_STATE_GUARD_H

#include "types.h"
#include "vu0.h"

/** Saves every VU0 register while it lives and loads them back when it goes, with vtable D_173BA0 in main data. */
class LibVu0StateGuard
{
public:
    unsigned __int128 registers[31];

    /** @brief Save vf1-vf31. */
    LibVu0StateGuard()
    {
        vu0_save_registers(registers);
    }

    /** @brief Load vf1-vf31 back. */
    virtual ~LibVu0StateGuard();
};

/** @brief Load vf1-vf31 back. */
inline LibVu0StateGuard::~LibVu0StateGuard()
{
    vu0_restore_registers(registers);
}

#endif
