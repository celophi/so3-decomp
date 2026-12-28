#ifndef SO3_OVERLAYS_LIB_UV_SCROLL_VU0_H
#define SO3_OVERLAYS_LIB_UV_SCROLL_VU0_H

/**
 * @brief Spread a packed pair of 16-bit texture coordinates into vf1 and start the microprogram at 0x7C0, which
 *        scrolls them by the offset in vf2.
 *
 * The game always widens into t0 here, so I've hard-coded it.
 * @param uv Packed coordinates, u in the low halfword.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6) and the EE Core Instruction Set Manual
 *      (PEXTLH); LibUvOffsetEntry::func_slot10 in Lib.
 */
static inline void vu0_start_uv_scroll(u32 uv)
{
    asm __volatile__("pextlh $t0, $zero, %0\n"
                     "qmtc2.ni $t0, $vf1\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0x7C0" : : "r"(uv) : "$t0", "memory");
}

/**
 * @brief Store the running program's vf1, then start the microprogram at 0x7C0 on the next coordinates.
 *
 * The game always reads into t0 and t1 here, so I've hard-coded them.
 * @param uv Next packed coordinates.
 * @param result 16-byte aligned destination of the previous scrolled coordinates.
 * @see vu0_start_uv_scroll.
 */
static inline void vu0_restart_uv_scroll(u32 uv, void* result)
{
    asm __volatile__("pextlh $t0, $zero, %0\n"
                     "cfc2.i $t1, $vi0\n"
                     "sqc2 $vf1, 0x0(%1)\n"
                     "qmtc2.ni $t0, $vf1\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0x7C0" : : "r"(uv), "r"(result) : "$t0", "$t1", "memory");
}

/**
 * @brief Wait for the running microprogram and store vf1.
 * @param result 16-byte aligned destination.
 * @see vu0_start_uv_scroll.
 */
static inline void vu0_wait_store_vf1(void* result)
{
    asm __volatile__("cfc2.i $t1, $vi0\n"
                     "sqc2 $vf1, 0x0(%0)" : : "r"(result) : "$t1", "memory");
}

#endif
