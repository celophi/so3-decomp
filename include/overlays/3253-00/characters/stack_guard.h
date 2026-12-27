#ifndef SO3_OVERLAYS_3253_00_CHARACTERS_STACK_GUARD_H
#define SO3_OVERLAYS_3253_00_CHARACTERS_STACK_GUARD_H

#include "types.h"
#include "main/system.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/characters/debug_reports.h"

#define SCRATCHPAD_STACK_GUARD 0x537064537440636B
#define SCRATCHPAD_STACK_GUARD_ADDRESS 0x70000100
#define ERROR_SCRATCHPAD_STACK_OVERFLOW 0x186D8

/**
 * @brief Put the mark a stack in the scratchpad must not reach; as characters it reads "SpdSt@ck".
 * @param guard Address of the mark.
 * @param mark Value of the mark.
 */
static inline void set_scratchpad_guard(u64* guard, u64 mark)
{
    *guard = mark;
}

/**
 * @brief Report an error if the stack in the scratchpad grew over the mark.
 * @param guard Address of the mark.
 * @param mark Value of the mark.
 * @param line Source line of the report.
 * @param file Source file name.
 * @param id Number of the function that ran on the scratchpad.
 */
static inline void check_scratchpad_guard(u64* guard, u64 mark, s32 line, const char* file, s32 id)
{
    if (*guard != mark)
    {
        debug_report_error(line, file, ERROR_SCRATCHPAD_STACK_OVERFLOW, id, 0, 0, 0);
        debug_show_errors(g_display);
    }
}

#endif
