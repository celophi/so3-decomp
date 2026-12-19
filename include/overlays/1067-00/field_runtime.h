#ifndef SO3_OVERLAYS_1067_00_FIELD_RUNTIME_H
#define SO3_OVERLAYS_1067_00_FIELD_RUNTIME_H

#include "types.h"

struct FieldRuntimeSections;
struct FieldRuntimeValues;

/** Resource section containing packed flags and variable words. */
typedef struct FieldRuntimeValues
{
    /**
     * @brief Clear the 32 runtime flags addressed by script keys starting at 0x5000.
     */
    void field_clear_flags_5000();

    u8 unk00[4];
    u8 flags[0x180];
    u8 flags_5000[4];
    u32 global_variables[];
} FieldRuntimeValues;

#endif
