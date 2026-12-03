#ifndef SO3_OVERLAYS_LIB_COLOR_TINT_VU0_H
#define SO3_OVERLAYS_LIB_COLOR_TINT_VU0_H

/**
 * @brief Spread a packed RGBA color to one word per channel, ready for vu0_start_color_tint.
 *
 * The game widens through t0 here, so I've hard-coded it.
 * @param color Packed color, red in the low byte.
 * @return The four channels, one per word.
 * @see The EE Core Instruction Set Manual (PEXTLB, PEXTLH); LibClass174D50::func_slot10 in Lib.
 */
static inline unsigned __int128 vu0_widen_color(u32 color)
{
    // TODO: This is MMI-only asm feeding vf1; check whether the original folded it into the VU0 helpers.
    unsigned __int128 wide;
    asm __volatile__("pextlb $t0, $zero, %1\n"
                     "pextlh %0, $zero, $t0" : "=r"(wide) : "r"(color) : "$t0");
    return wide;
}

/**
 * @brief Put a widened color in vf1 and start the microprogram at 0x7E0, which tints it by the color in vf2.
 * @param wide Color from vu0_widen_color.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6); LibClass174D50::func_slot10 in Lib.
 */
static inline void vu0_start_color_tint(unsigned __int128 wide)
{
    asm __volatile__("qmtc2.ni %0, $vf1\n"
                     "nop\n"
                     "vcallms 0x7E0" : : "r"(wide) : "memory");
}

/**
 * @brief Wait for the running microprogram and read vf1.
 * @return The tinted color, one channel per word.
 * @see vu0_start_color_tint.
 */
static inline unsigned __int128 vu0_read_color_tint(void)
{
    unsigned __int128 tinted;
    asm __volatile__("qmfc2.i %0, $vf1" : "=r"(tinted) : : "memory");
    return tinted;
}

/**
 * @brief Pack a color read by vu0_read_color_tint back into one 32-bit RGBA word.
 *
 * The game packs through t0 here, so I've hard-coded it. PPACH then PPACB keep the low byte of each channel.
 * @param tinted Color, one channel per word.
 * @return The packed color.
 * @see The EE Core Instruction Set Manual (PPACH, PPACB); vu0_blend_color.
 */
static inline u32 vu0_pack_color(unsigned __int128 tinted)
{
    // TODO: This is MMI-only asm reading vf1's result; check whether the original folded it into the VU0 helpers.
    u32 color;
    asm __volatile__("ppach $t0, $zero, %1\n"
                     "ppacb %0, $zero, $t0" : "=r"(color) : "r"(tinted) : "$t0");
    return color;
}

#endif
