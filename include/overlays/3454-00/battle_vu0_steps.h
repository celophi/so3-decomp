#ifndef SO3_OVERLAYS_3454_00_BATTLE_VU0_STEPS_H
#define SO3_OVERLAYS_3454_00_BATTLE_VU0_STEPS_H

#include "types.h"

/*
 * Single steps of battle code that leaves values in VU0 registers between statements. Battle spells whole
 * vector operations this way, with ordinary code between the steps, so no larger helper fits them.
 */

/**
 * @brief Battle VU0 arithmetic on vf1, vf3, starting with vitof15.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); quaternion_track_find_key_value in 3454-00.
 */
static inline void vu0_itof15_xyz_vf1_vf1_mul_xyz_vf3_vf1_vf1()
{
    asm __volatile__(
        "vitof15.xyz $vf1, $vf1\n"
        "vmul.xyz $vf3, $vf1, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf0, vf31, vf3, vf5, starting with vaddaw.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); quaternion_track_find_key_value in 3454-00.
 */
static inline void vu0_battle_step2()
{
    asm __volatile__(
        "vaddaw.x $ACC, $vf0, $vf0w\n"
        "vmsuba.x $ACC, $vf31, $vf3\n"
        "vmsubay.x $ACC, $vf31, $vf3y\n"
        "vmsubz.x $vf5, $vf31, $vf3z\n"
        "vsqrt $Q, $vf5x\n");
}

/**
 * @brief Load vf30 from memory.
 * @param source Aligned source.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_load_vf30(const void* source)
{
    asm __volatile__(
        "lqc2 $vf30, 0x0(%0)\n"
        :
        : "r"(source));
}

/**
 * @brief Load vf31 from memory.
 * @param source Aligned source.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_load_vf31(const void* source)
{
    asm __volatile__(
        "lqc2 $vf31, 0x0(%0)\n"
        :
        : "r"(source));
}

/**
 * @brief Battle VU0 arithmetic on vf31, vf30, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_sub_xyz_vf31_vf31_vf30()
{
    asm __volatile__(
        "vsub.xyz $vf31, $vf31, $vf30\n");
}

/**
 * @brief Store vf31 to memory.
 * @param out Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_store_vf31(void* out)
{
    asm __volatile__(
        "sqc2 $vf31, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Set the x lanes of vf20, vf21, vf22, vf23, vf30.
 * @param value0 New x of vf20.
 * @param value1 New x of vf21.
 * @param value2 New x of vf22.
 * @param value3 New x of vf23.
 * @param value4 New x of vf30.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_set_vf20_vf21_vf22_vf23_vf30(float value0, float value1, float value2, float value3, float value4)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "mfc1 $9, %1\n"
        "mfc1 $10, %2\n"
        "mfc1 $11, %3\n"
        "mfc1 $12, %4\n"
        "qmtc2.ni $8, $vf20\n"
        "qmtc2.ni $9, $vf21\n"
        "qmtc2.ni $10, $vf22\n"
        "qmtc2.ni $11, $vf23\n"
        "qmtc2.ni $12, $vf30\n"
        :
        : "f"(value0), "f"(value1), "f"(value2), "f"(value3), "f"(value4)
        : "$8", "$9", "$10", "$11", "$12");
}

/**
 * @brief Battle VU0 arithmetic on vf20, vf21, starting with vdiv.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_div_q_vf20x_vf21x()
{
    asm __volatile__(
        "vdiv $Q, $vf20x, $vf21x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf31, vf0, starting with vaddq.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_addq_x_vf31_vf0_q()
{
    asm __volatile__(
        "vaddq.x $vf31, $vf0, $Q\n");
}

/**
 * @brief Battle VU0 arithmetic on vf22, vf23, vf6, vf30, starting with cfc2.i.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_battle_step6()
{
    asm __volatile__(
        "cfc2.i $9, $vi0\n"
        "vdiv $Q, $vf22x, $vf23x\n"
        "vsubx.xy $vf6, $vf6, $vf30x\n"
        :
        :
        : "$9");
}

/**
 * @brief Battle VU0 arithmetic on vf31, vf0, vf6, starting with vaddq.y.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); is_off_screen in 3454-00.
 */
static inline void vu0_addq_y_vf31_vf0_q_mul_xy_vf6_vf6_vf31()
{
    asm __volatile__(
        "vaddq.y $vf31, $vf0, $Q\n"
        "vmul.xy $vf6, $vf6, $vf31\n");
}

/**
 * @brief Battle VU0 arithmetic on vf12, vf13, starting with vmul.xyzw.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); lib_update_color_factor in 3454-00.
 */
static inline void vu0_mul_xyzw_vf12_vf12_vf13()
{
    asm __volatile__(
        "vmul.xyzw $vf12, $vf12, $vf13\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf2, vf1, vf4, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); step_path in 3454-00.
 */
static inline void vu0_sub_xyz_vf3_vf2_vf1_abs_xyz_vf4_vf3()
{
    asm __volatile__(
        "vsub.xyz $vf3, $vf2, $vf1\n"
        "vabs.xyz $vf4, $vf3\n");
}

/**
 * @brief Wait for the running VU0 microprogram.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_head_tracking in 3454-00.
 */
static inline void vu0_battle_step10()
{
    asm __volatile__(
        "cfc2.i $9, $vi0\n"
        :
        :
        : "$9");
}

/**
 * @brief Load vf26, vf27, vf28, vf29, vf30 from consecutive quadwords.
 * @param source Aligned source.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_002B1410 in 3454-00.
 */
static inline void vu0_load_vf26_vf27_vf28_vf29_vf30_at_10(const void* source)
{
    asm __volatile__(
        "lqc2 $vf26, 0x10(%0)\n"
        "lqc2 $vf27, 0x20(%0)\n"
        "lqc2 $vf28, 0x30(%0)\n"
        "lqc2 $vf29, 0x40(%0)\n"
        "lqc2 $vf30, 0x50(%0)\n"
        :
        : "r"(source));
}

/**
 * @brief Load vf31 from memory.
 * @param source Aligned source.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_002B1410 in 3454-00.
 */
static inline void vu0_load_vf31_at_60(const void* source)
{
    asm __volatile__(
        "lqc2 $vf31, 0x60(%0)\n"
        :
        : "r"(source));
}

/**
 * @brief Set the x lanes of vf3.
 * @param value New x of vf3.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_strayer_void_skill in 3454-00.
 */
static inline void vu0_set_vf3(float value)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "nop\n"
        "qmtc2.ni $8, $vf3\n"
        :
        : "f"(value)
        : "$8");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf3, vf2, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_strayer_void_skill in 3454-00.
 */
static inline void vu0_mulx_xyz_vf1_vf1_vf3x_sub_xyz_vf2_vf2_vf1()
{
    asm __volatile__(
        "vmulx.xyz $vf1, $vf1, $vf3x\n"
        "vsub.xyz $vf2, $vf2, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf2, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_strayer_void_skill in 3454-00.
 */
static inline void vu0_sub_xyz_vf1_vf2_vf1()
{
    asm __volatile__(
        "vsub.xyz $vf1, $vf2, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_frozen_dagger in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf1_one_maddx_xz_vf1_vf2_vf3x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xz $vf1, $vf2, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, starting with vaddw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_frozen_dagger in 3454-00.
 */
static inline void vu0_addw_xyz_vf1_vf0_one()
{
    asm __volatile__(
        "vaddw.xyz $vf1, $vf0, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_frozen_dagger in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf1_vf2_vf3x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_frozen_dagger in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf1_one_msubx_xz_vf1_vf2_vf3x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmsubx.xz $vf1, $vf2, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf24, vf1, vf2, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_frozen_dagger in 3454-00.
 */
static inline void vu0_sub_xyz_vf24_vf1_vf2_mul_xyz_vf24_vf24_vf24()
{
    asm __volatile__(
        "vsub.xyz $vf24, $vf1, $vf2\n"
        "vmul.xyz $vf24, $vf24, $vf24\n");
}

/**
 * @brief Battle VU0 arithmetic on vf24, vf0, starting with vaddq.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_frozen_dagger in 3454-00.
 */
static inline void vu0_addq_x_vf24_vf0_q()
{
    asm __volatile__(
        "vaddq.x $vf24, $vf0, $Q\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf3, starting with vmulaw.xyzw.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fairy_arts in 3454-00.
 */
static inline void vu0_mulaw_xyzw_acc_vf1_one_msubx_xyz_vf1_vf2_vf3x()
{
    asm __volatile__(
        "vmulaw.xyzw $ACC, $vf1, $vf0w\n"
        "vmsubx.xyz $vf1, $vf2, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf5, vf2, vf3, vf4, starting with vmulaw.xz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); get_departure_point in 3454-00.
 */
static inline void vu0_mulaw_xz_acc_vf1_one_msubx_xz_vf5_vf2_vf3x_subx_y_vf5_vf1_vf4x()
{
    asm __volatile__(
        "vmulaw.xz $ACC, $vf1, $vf0w\n"
        "vmsubx.xz $vf5, $vf2, $vf3x\n"
        "vsubx.y $vf5, $vf1, $vf4x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_heat_whip in 3454-00.
 */
static inline void vu0_sub_xyz_vf2_vf1_vf2()
{
    asm __volatile__(
        "vsub.xyz $vf2, $vf1, $vf2\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, vf1, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleCannonShieldMissile::update_homing in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf2_one_maddx_xyz_vf1_vf1_vf3x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf1, $vf1, $vf3x\n");
}

/**
 * @brief Set the x lanes of vf3, vf4.
 * @param value0 New x of vf3.
 * @param value1 New x of vf4.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); shoot_belial_flight in 3454-00.
 */
static inline void vu0_set_vf3_vf4(float value0, float value1)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "mfc1 $9, %1\n"
        "qmtc2.ni $8, $vf3\n"
        "qmtc2.ni $9, $vf4\n"
        :
        : "f"(value0), "f"(value1)
        : "$8", "$9");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf3, vf2, vf4, starting with vmulax.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); shoot_belial_flight in 3454-00.
 */
static inline void vu0_mulax_xyz_acc_vf1_vf3x_maddx_xyz_vf1_vf2_vf4x()
{
    asm __volatile__(
        "vmulax.xyz $ACC, $vf1, $vf3x\n"
        "vmaddx.xyz $vf1, $vf2, $vf4x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf4, vf6, vf0, starting with vmulax.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_cockatrice_rockfall in 3454-00.
 */
static inline void vu0_mulax_xyz_acc_vf4_vf6x_maddw_xyz_vf4_vf4_one()
{
    asm __volatile__(
        "vmulax.xyz $ACC, $vf4, $vf6x\n"
        "vmaddw.xyz $vf4, $vf4, $vf0w\n");
}

/**
 * @brief Load vf12, vf13, vf14 from consecutive quadwords.
 * @param source Aligned source.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_water_reaper_skill_1 in 3454-00.
 */
static inline void vu0_load_vf12_vf13_vf14_at_10(const void* source)
{
    asm __volatile__(
        "lqc2 $vf12, 0x10(%0)\n"
        "lqc2 $vf13, 0x20(%0)\n"
        "lqc2 $vf14, 0x30(%0)\n"
        :
        : "r"(source));
}

/**
 * @brief Battle VU0 arithmetic on vf11, vf15, vf12, vf13, vf14, vf31, vf5, vf0, starting with vmul.xyzw.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_water_reaper_skill_1 in 3454-00.
 */
static inline void vu0_battle_step25()
{
    asm __volatile__(
        "vmul.xyzw $vf11, $vf11, $vf15\n"
        "vmul.xyzw $vf12, $vf12, $vf15\n"
        "vmul.xyzw $vf13, $vf13, $vf15\n"
        "vmul.xyzw $vf14, $vf14, $vf15\n"
        "vadday.x $ACC, $vf11, $vf11y\n"
        "vmaddaz.x $ACC, $vf31, $vf11z\n"
        "vmaddw.x $vf5, $vf31, $vf11w\n"
        "vaddax.y $ACC, $vf12, $vf12x\n"
        "vmaddaz.y $ACC, $vf31, $vf12z\n"
        "vmaddw.y $vf5, $vf31, $vf12w\n"
        "vadday.z $ACC, $vf13, $vf13y\n"
        "vmaddax.z $ACC, $vf31, $vf13x\n"
        "vmaddw.z $vf5, $vf31, $vf13w\n"
        "vadday.w $ACC, $vf14, $vf14y\n"
        "vmaddaz.w $ACC, $vf0, $vf14z\n"
        "vmaddx.w $vf5, $vf0, $vf14x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf3, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_azazel_attack in 3454-00.
 */
static inline void vu0_add_xyz_vf1_vf1_vf3()
{
    asm __volatile__(
        "vadd.xyz $vf1, $vf1, $vf3\n");
}

/**
 * @brief Set the x lanes of vf2.
 * @param value New x of vf2.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_killer_wasp in 3454-00.
 */
static inline void vu0_set_vf2(float value)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "nop\n"
        "qmtc2.ni $8, $vf2\n"
        :
        : "f"(value)
        : "$8");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf2, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_killer_wasp in 3454-00.
 */
static inline void vu0_mulx_xyz_vf1_vf1_vf2x()
{
    asm __volatile__(
        "vmulx.xyz $vf1, $vf1, $vf2x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, vf1, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); splash_dragon_zombie_attacker in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf2_one_maddx_xyz_vf2_vf1_vf3x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf2, $vf1, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, vf3, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_stag_beetle_skill_1 in 3454-00.
 */
static inline void vu0_add_xyz_vf2_vf1_vf2_sub_xyz_vf1_vf2_vf3()
{
    asm __volatile__(
        "vadd.xyz $vf2, $vf1, $vf2\n"
        "vsub.xyz $vf1, $vf2, $vf3\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf3, starting with vmulaw.xyzw.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); create_earth_pluto_ground_attack in 3454-00.
 */
static inline void vu0_mulaw_xyzw_acc_vf1_one_maddx_xyz_vf1_vf2_vf3x()
{
    asm __volatile__(
        "vmulaw.xyzw $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, vf3, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); move_arc_demon_beside_actor in 3454-00.
 */
static inline void vu0_sub_xyz_vf2_vf1_vf3()
{
    asm __volatile__(
        "vsub.xyz $vf2, $vf1, $vf3\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf1, vf2, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_thunder_flare in 3454-00.
 */
static inline void vu0_sub_xyz_vf3_vf1_vf2()
{
    asm __volatile__(
        "vsub.xyz $vf3, $vf1, $vf2\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf3, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_thunder_flare in 3454-00.
 */
static inline void vu0_sub_xyz_vf1_vf1_vf3()
{
    asm __volatile__(
        "vsub.xyz $vf1, $vf1, $vf3\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf4, vf2, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); create_gremlin_lair_gate in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf4_vf2_vf3x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf4, $vf2, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf4, vf1, vf0, vf2, starting with vmulx.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fire_bolt in 3454-00.
 */
static inline void vu0_mulx_x_vf3_vf3_vf4x_mulaw_xyz_acc_vf1_one_maddx_xyz_vf1_vf2_vf3x()
{
    asm __volatile__(
        "vmulx.x $vf3, $vf3, $vf4x\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n");
}

/**
 * @brief Set the x lanes of vf3, vf4, vf5.
 * @param value0 New x of vf3.
 * @param value1 New x of vf4.
 * @param value2 New x of vf5.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fire_bolt in 3454-00.
 */
static inline void vu0_set_vf3_vf4_vf5(float value0, float value1, float value2)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "mfc1 $9, %1\n"
        "mfc1 $10, %2\n"
        "qmtc2.ni $8, $vf3\n"
        "qmtc2.ni $9, $vf4\n"
        "qmtc2.ni $10, $vf5\n"
        :
        : "f"(value0), "f"(value1), "f"(value2)
        : "$8", "$9", "$10");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf3, vf4, vf5, vf1, vf0, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fire_bolt in 3454-00.
 */
static inline void vu0_battle_step36()
{
    asm __volatile__(
        "vmulx.xyz $vf2, $vf2, $vf3x\n"
        "vmulx.x $vf4, $vf4, $vf5x\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf4x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, vf3, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_fairy_light in 3454-00.
 */
static inline void vu0_add_xyz_vf2_vf2_vf1_mulx_xyz_vf2_vf2_vf3x()
{
    asm __volatile__(
        "vadd.xyz $vf2, $vf2, $vf1\n"
        "vmulx.xyz $vf2, $vf2, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf4, vf0, starting with vaddw.z.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_shock_wave_vertices in 3454-00.
 */
static inline void vu0_addw_z_vf4_vf0_one()
{
    asm __volatile__(
        "vaddw.z $vf4, $vf0, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf4, vf1, vf3, vf0, vf2, starting with vmulx.xy.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_shock_wave_vertices in 3454-00.
 */
static inline void vu0_mulx_xy_vf4_vf1_vf3x_mulaw_xyz_acc_vf1_one_madd_xyz_vf1_vf4_vf2()
{
    asm __volatile__(
        "vmulx.xy $vf4, $vf1, $vf3x\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmadd.xyz $vf1, $vf4, $vf2\n");
}

/**
 * @brief Set the x lanes of vf7, vf8.
 * @param value0 New x of vf7.
 * @param value1 New x of vf8.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_shock_wave_end in 3454-00.
 */
static inline void vu0_set_vf7_vf8(float value0, float value1)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "mfc1 $9, %1\n"
        "qmtc2.ni $8, $vf7\n"
        "qmtc2.ni $9, $vf8\n"
        :
        : "f"(value0), "f"(value1)
        : "$8", "$9");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf7, vf3, vf8, vf4, vf5, vf6, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_shock_wave_end in 3454-00.
 */
static inline void vu0_battle_step40()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddax.xyz $ACC, $vf2, $vf7x\n"
        "vmaddx.xyz $vf1, $vf3, $vf8x\n"
        "vmulaw.xyz $ACC, $vf4, $vf0w\n"
        "vmaddax.xyz $ACC, $vf5, $vf7x\n"
        "vmaddx.xyz $vf4, $vf6, $vf8x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf7, vf1, vf3, vf8, vf5, vf4, vf6, starting with vmulax.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_shock_wave_end in 3454-00.
 */
static inline void vu0_battle_step41()
{
    asm __volatile__(
        "vmulax.xyz $ACC, $vf2, $vf7x\n"
        "vmaddx.xyz $vf1, $vf3, $vf8x\n"
        "vmulax.xyz $ACC, $vf5, $vf7x\n"
        "vmaddx.xyz $vf4, $vf6, $vf8x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf4, vf3, vf5, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_shock_wave in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf1_one_maddax_xyz_acc_vf2_vf4x_maddx_xyz_vf1_vf3_vf5x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddax.xyz $ACC, $vf2, $vf4x\n"
        "vmaddx.xyz $vf1, $vf3, $vf5x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf5, vf3, vf4, vf1, vf0, starting with vmul.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_thunder_strands in 3454-00.
 */
static inline void vu0_mul_x_vf5_vf3_vf4_mulaw_xyz_acc_vf1_one()
{
    asm __volatile__(
        "vmul.x $vf5, $vf3, $vf4\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf2, vf5, starting with vmaddx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_thunder_strands in 3454-00.
 */
static inline void vu0_maddx_xyz_vf1_vf2_vf5x()
{
    asm __volatile__(
        "vmaddx.xyz $vf1, $vf2, $vf5x\n");
}

/**
 * @brief Set the x lanes of vf6.
 * @param value New x of vf6.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_thunder_strands in 3454-00.
 */
static inline void vu0_set_vf6(float value)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "nop\n"
        "qmtc2.ni $8, $vf6\n"
        :
        : "f"(value)
        : "$8");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf6, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_thunder_strands in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf1_vf2_vf6x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf6x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf7, vf8, starting with vdiv.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_thunder_strands in 3454-00.
 */
static inline void vu0_div_q_vf7x_vf8x()
{
    asm __volatile__(
        "vdiv $Q, $vf7x, $vf8x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf11, vf0, vf10, vf1, vf9, starting with vsubq.w.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_thunder_strands in 3454-00.
 */
static inline void vu0_battle_step47()
{
    asm __volatile__(
        "vsubq.w $vf11, $vf0, $Q\n"
        "vmulaq.xyz $ACC, $vf10, $Q\n"
        "vmaddaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddw.xyz $vf1, $vf9, $vf11w\n");
}

/**
 * @brief Set the x lanes of vf30, vf31.
 * @param value0 New x of vf30.
 * @param value1 New x of vf31.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_set_vf30_vf31(float value0, float value1)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "mfc1 $9, %1\n"
        "qmtc2.ni $8, $vf30\n"
        "qmtc2.ni $9, $vf31\n"
        :
        : "f"(value0), "f"(value1)
        : "$8", "$9");
}

/**
 * @brief Battle VU0 arithmetic on vf28, vf0, starting with vaddw.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_addw_x_vf28_vf0_one()
{
    asm __volatile__(
        "vaddw.x $vf28, $vf0, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf28, vf0, starting with vsubw.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_subw_x_vf28_vf0_one()
{
    asm __volatile__(
        "vsubw.x $vf28, $vf0, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf28, vf0, starting with vaddw.y.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_addw_y_vf28_vf0_one()
{
    asm __volatile__(
        "vaddw.y $vf28, $vf0, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf28, vf0, starting with vsubw.y.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_subw_y_vf28_vf0_one()
{
    asm __volatile__(
        "vsubw.y $vf28, $vf0, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf28, vf0, starting with vaddw.z.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_addw_z_vf28_vf0_one()
{
    asm __volatile__(
        "vaddw.z $vf28, $vf0, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf28, vf0, starting with vsubw.z.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_subw_z_vf28_vf0_one()
{
    asm __volatile__(
        "vsubw.z $vf28, $vf0, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf0, vf30, vf29, vf31, starting with vaddax.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_addax_xyz_acc_vf0_vf30x_maddx_xyz_vf30_vf29_vf31x()
{
    asm __volatile__(
        "vaddax.xyz $ACC, $vf0, $vf30x\n"
        "vmaddx.xyz $vf30, $vf29, $vf31x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf30, vf28, starting with vmul.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_mul_xyz_vf30_vf30_vf28()
{
    asm __volatile__(
        "vmul.xyz $vf30, $vf30, $vf28\n");
}

/**
 * @brief Battle VU0 arithmetic on vf30, vf31, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderCell::choose_offset in 3454-00.
 */
static inline void vu0_sub_xyz_vf30_vf30_vf31()
{
    asm __volatile__(
        "vsub.xyz $vf30, $vf30, $vf31\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, vf3, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_mulx_xyz_vf2_vf1_vf3x()
{
    asm __volatile__(
        "vmulx.xyz $vf2, $vf1, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf10, vf3, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_mulx_xyz_vf2_vf10_vf3x()
{
    asm __volatile__(
        "vmulx.xyz $vf2, $vf10, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf0, vf1, starting with vsubw.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_subw_x_vf3_vf0_one_mulx_xyz_vf1_vf1_vf3x()
{
    asm __volatile__(
        "vsubw.x $vf3, $vf0, $vf0w\n"
        "vmulx.xyz $vf1, $vf1, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf2, vf5, vf0, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_add_xyz_vf3_vf2_vf5_mulaw_xyz_acc_vf2_one()
{
    asm __volatile__(
        "vadd.xyz $vf3, $vf2, $vf5\n"
        "vmulaw.xyz $ACC, $vf2, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf4, vf1, vf6, starting with vmaddx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_maddx_xyz_vf4_vf1_vf6x()
{
    asm __volatile__(
        "vmaddx.xyz $vf4, $vf1, $vf6x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf2, vf0, vf4, vf5, starting with vmulw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_mulw_xyz_vf3_vf2_one_mulw_xyz_vf4_vf5_one()
{
    asm __volatile__(
        "vmulw.xyz $vf3, $vf2, $vf0w\n"
        "vmulw.xyz $vf4, $vf5, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf13, vf10, vf12, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_mulx_xyz_vf13_vf10_vf12x()
{
    asm __volatile__(
        "vmulx.xyz $vf13, $vf10, $vf12x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf10, vf11, vf13, starting with vmadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); BattleThunderModel::emit_strands in 3454-00.
 */
static inline void vu0_madd_xyz_vf10_vf11_vf13()
{
    asm __volatile__(
        "vmadd.xyz $vf10, $vf11, $vf13\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, starting with vmul.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_sparks in 3454-00.
 */
static inline void vu0_mul_xyz_vf2_vf1_vf1()
{
    asm __volatile__(
        "vmul.xyz $vf2, $vf1, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf1, vf2, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_sparks in 3454-00.
 */
static inline void vu0_mulx_xyz_vf3_vf1_vf2x()
{
    asm __volatile__(
        "vmulx.xyz $vf3, $vf1, $vf2x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, vf1, starting with vsubw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_sparks in 3454-00.
 */
static inline void vu0_subw_xyz_vf2_vf0_one_mul_xyz_vf1_vf1_vf2()
{
    asm __volatile__(
        "vsubw.xyz $vf2, $vf0, $vf0w\n"
        "vmul.xyz $vf1, $vf1, $vf2\n");
}

/**
 * @brief Set the x lanes of vf3, vf4, vf5, vf2.
 * @param value0 New x of vf3.
 * @param value1 New x of vf4.
 * @param value2 New x of vf5.
 * @param value3 New x of vf2.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_sparks in 3454-00.
 */
static inline void vu0_set_vf3_vf4_vf5_vf2(float value0, float value1, float value2, float value3)
{
    asm __volatile__(
        "mfc1 $9, %0\n"
        "mfc1 $10, %1\n"
        "mfc1 $11, %2\n"
        "mfc1 $8, %3\n"
        "qmtc2.ni $9, $vf3\n"
        "qmtc2.ni $10, $vf4\n"
        "qmtc2.ni $11, $vf5\n"
        "qmtc2.ni $8, $vf2\n"
        :
        : "f"(value0), "f"(value1), "f"(value2), "f"(value3)
        : "$9", "$10", "$11", "$8");
}

/**
 * @brief Battle VU0 arithmetic on vf6, vf0, vf3, vf4, vf5, vf7, vf1, vf8, starting with vaddx.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_sparks in 3454-00.
 */
static inline void vu0_battle_step68()
{
    asm __volatile__(
        "vaddx.x $vf6, $vf0, $vf3x\n"
        "vaddx.y $vf6, $vf0, $vf4x\n"
        "vaddx.z $vf6, $vf0, $vf5x\n"
        "vmul.xyz $vf7, $vf1, $vf6\n"
        "vadd.xyz $vf8, $vf7, $vf7\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddaw.xyz $ACC, $vf7, $vf0w\n"
        "vmsub.xyz $vf1, $vf6, $vf8\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, vf5, vf28, vf1, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_wave in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf5_vf28_vf1()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf28, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, vf5, vf28, vf2, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_wave in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf5_vf28_vf2()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf28, $vf2\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, vf5, vf28, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_wave in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf5_vf28_vf3()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf28, $vf3\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, vf5, vf28, vf4, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_wave in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf5_vf28_vf4()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf28, $vf4\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, vf5, vf29, vf1, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_wave in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf5_vf29_vf1()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf29, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, vf5, vf29, vf2, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_wave in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf5_vf29_vf2()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf29, $vf2\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, vf5, vf29, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_wave in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf5_vf29_vf3()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf29, $vf3\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, vf5, vf29, vf4, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); hit_actors_with_wave in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf5_vf29_vf4()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf5, $vf29, $vf4\n");
}

/**
 * @brief Load vf24 from memory.
 * @param source Aligned source.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_load_vf24(const void* source)
{
    asm __volatile__(
        "lqc2 $vf24, 0x0(%0)\n"
        :
        : "r"(source));
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf24, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_sub_xyz_vf1_vf1_vf24()
{
    asm __volatile__(
        "vsub.xyz $vf1, $vf1, $vf24\n");
}

/**
 * @brief Load vf28 from memory.
 * @param source Aligned source.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_load_vf28(const void* source)
{
    asm __volatile__(
        "lqc2 $vf28, 0x0(%0)\n"
        :
        : "r"(source));
}

/**
 * @brief Load vf25 from memory.
 * @param source Aligned source.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_load_vf25(const void* source)
{
    asm __volatile__(
        "lqc2 $vf25, 0x0(%0)\n"
        :
        : "r"(source));
}

/**
 * @brief Battle VU0 arithmetic on vf28, vf1, vf29, vf2, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_add_xyz_vf28_vf28_vf1_add_xyz_vf29_vf29_vf2()
{
    asm __volatile__(
        "vadd.xyz $vf28, $vf28, $vf1\n"
        "vadd.xyz $vf29, $vf29, $vf2\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf28, starting with vmadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_madd_xyz_vf1_vf28_vf1()
{
    asm __volatile__(
        "vmadd.xyz $vf1, $vf28, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf25, vf0, vf1, vf29, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf25_one_madd_xyz_vf1_vf29_vf1()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf25, $vf0w\n"
        "vmadd.xyz $vf1, $vf29, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf26, vf24, vf27, vf25, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_battle_step82()
{
    asm __volatile__(
        "vsub.xyz $vf26, $vf26, $vf24\n"
        "vsub.xyz $vf27, $vf27, $vf24\n"
        "vmul.xyz $vf26, $vf26, $vf26\n"
        "vmul.xyz $vf27, $vf27, $vf27\n"
        "vadday.x $ACC, $vf26, $vf26y\n"
        "vmaddz.x $vf26, $vf25, $vf26z\n"
        "vsqrt $Q, $vf26x\n"
        "vadday.x $ACC, $vf27, $vf27y\n"
        "vmaddz.x $vf27, $vf25, $vf27z\n");
}

/**
 * @brief Battle VU0 arithmetic on vf26, vf0, vf27, starting with vaddq.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_addq_x_vf26_vf0_q_sqrt_q_vf27x()
{
    asm __volatile__(
        "vaddq.x $vf26, $vf0, $Q\n"
        "vsqrt $Q, $vf27x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf27, vf0, starting with vaddq.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_addq_x_vf27_vf0_q()
{
    asm __volatile__(
        "vaddq.x $vf27, $vf0, $Q\n");
}

/**
 * @brief Store vf27 to memory.
 * @param out Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); draw_waves in 3454-00.
 */
static inline void vu0_store_vf27(void* out)
{
    asm __volatile__(
        "sqc2 $vf27, 0x0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Set the x lanes of vf4.
 * @param value New x of vf4.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_laser_trails in 3454-00.
 */
static inline void vu0_set_vf4(float value)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "nop\n"
        "qmtc2.ni $8, $vf4\n"
        :
        : "f"(value)
        : "$8");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf25, vf3, vf4, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_laser_trails in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf25_vf3_vf4x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf25, $vf3, $vf4x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf24, vf25, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_laser_trails in 3454-00.
 */
static inline void vu0_sub_xyz_vf24_vf24_vf25_mul_xyz_vf24_vf24_vf24()
{
    asm __volatile__(
        "vsub.xyz $vf24, $vf24, $vf25\n"
        "vmul.xyz $vf24, $vf24, $vf24\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf3, vf4, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_laser_trails in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf1_vf3_vf4x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf3, $vf4x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, vf1, starting with vsubw.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003AA510 in 3454-00.
 */
static inline void vu0_subw_x_vf2_vf0_one_mulx_xyz_vf1_vf1_vf2x()
{
    asm __volatile__(
        "vsubw.x $vf2, $vf0, $vf0w\n"
        "vmulx.xyz $vf1, $vf1, $vf2x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, vf3, vf4, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); trace_battle_ray in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf2_one_maddx_xyz_vf2_vf3_vf4x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmaddx.xyz $vf2, $vf3, $vf4x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); trace_battle_ray in 3454-00.
 */
static inline void vu0_sub_xyz_vf2_vf2_vf1_mul_xyz_vf2_vf2_vf2()
{
    asm __volatile__(
        "vsub.xyz $vf2, $vf2, $vf1\n"
        "vmul.xyz $vf2, $vf2, $vf2\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf25, starting with vadday.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); trace_battle_ray in 3454-00.
 */
static inline void vu0_adday_x_acc_vf2_vf2y_maddz_x_vf2_vf25_vf2z_sqrt_q_vf2x()
{
    asm __volatile__(
        "vadday.x $ACC, $vf2, $vf2y\n"
        "vmaddz.x $vf2, $vf25, $vf2z\n"
        "vsqrt $Q, $vf2x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, starting with vaddq.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); trace_battle_ray in 3454-00.
 */
static inline void vu0_addq_x_vf2_vf0_q()
{
    asm __volatile__(
        "vaddq.x $vf2, $vf0, $Q\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf2, vf0, starting with vmulw.y.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); battle_get_angle_to in 3454-00.
 */
static inline void vu0_mulw_y_vf1_vf2_one()
{
    asm __volatile__(
        "vmulw.y $vf1, $vf2, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf31, starting with vmul.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); find_nearest_point in 3454-00.
 */
static inline void vu0_mul_xyz_vf31_vf31_vf31()
{
    asm __volatile__(
        "vmul.xyz $vf31, $vf31, $vf31\n");
}

/**
 * @brief Battle VU0 arithmetic on vf31, vf25, starting with vadday.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); find_nearest_point in 3454-00.
 */
static inline void vu0_adday_x_acc_vf31_vf31y_maddz_x_vf31_vf25_vf31z_sqrt_q_vf31x()
{
    asm __volatile__(
        "vadday.x $ACC, $vf31, $vf31y\n"
        "vmaddz.x $vf31, $vf25, $vf31z\n"
        "vsqrt $Q, $vf31x\n");
}

/**
 * @brief Load vf7, vf8, vf9 from consecutive quadwords.
 * @param source Aligned source.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); set_points_on_ground in 3454-00.
 */
static inline void vu0_load_vf7_vf8_vf9_at_10(const void* source)
{
    asm __volatile__(
        "lqc2 $vf7, 0x10(%0)\n"
        "lqc2 $vf8, 0x20(%0)\n"
        "lqc2 $vf9, 0x30(%0)\n"
        :
        : "r"(source));
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf10, starting with vadd.xz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); set_points_on_ground in 3454-00.
 */
static inline void vu0_add_xz_vf1_vf1_vf10()
{
    asm __volatile__(
        "vadd.xz $vf1, $vf1, $vf10\n");
}

/**
 * @brief Battle VU0 arithmetic on vf11, vf6, vf1, vf12, vf7, vf13, vf8, vf14, vf9, vf31, vf5, vf0, starting with vmul.xyzw.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); set_points_on_ground in 3454-00.
 */
static inline void vu0_battle_step97()
{
    asm __volatile__(
        "vmul.xyzw $vf11, $vf6, $vf1\n"
        "vmul.xyzw $vf12, $vf7, $vf1\n"
        "vmul.xyzw $vf13, $vf8, $vf1\n"
        "vmul.xyzw $vf14, $vf9, $vf1\n"
        "vadday.x $ACC, $vf11, $vf11y\n"
        "vmaddaz.x $ACC, $vf31, $vf11z\n"
        "vmaddw.x $vf5, $vf31, $vf11w\n"
        "vaddax.y $ACC, $vf12, $vf12x\n"
        "vmaddaz.y $ACC, $vf31, $vf12z\n"
        "vmaddw.y $vf5, $vf31, $vf12w\n"
        "vadday.z $ACC, $vf13, $vf13y\n"
        "vmaddax.z $ACC, $vf31, $vf13x\n"
        "vmaddw.z $vf5, $vf31, $vf13w\n"
        "vadday.w $ACC, $vf14, $vf14y\n"
        "vmaddaz.w $ACC, $vf0, $vf14z\n"
        "vmaddx.w $vf5, $vf0, $vf14x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf12, vf13, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); turn_direction_toward in 3454-00.
 */
static inline void vu0_sub_xyz_vf12_vf12_vf13()
{
    asm __volatile__(
        "vsub.xyz $vf12, $vf12, $vf13\n");
}

/**
 * @brief Set the x lanes of vf15.
 * @param value New x of vf15.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); turn_direction_toward in 3454-00.
 */
static inline void vu0_set_vf15(float value)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "nop\n"
        "qmtc2.ni $8, $vf15\n"
        :
        : "f"(value)
        : "$8");
}

/**
 * @brief Battle VU0 arithmetic on vf14, vf15, vf12, vf13, vf16, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); turn_direction_toward in 3454-00.
 */
static inline void vu0_battle_step99()
{
    asm __volatile__(
        "vmulx.xyz $vf14, $vf14, $vf15x\n"
        "vmulw.xyz $vf12, $vf12, $vf13w\n"
        "vsub.xyz $vf16, $vf16, $vf14\n"
        "vadda.xyz $ACC, $vf14, $vf12\n"
        "vmaddz.xyz $vf12, $vf16, $vf13z\n");
}

/**
 * @brief Set the x lanes of vf1.
 * @param value New x of vf1.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); subtract_from_field_heights in 3454-00.
 */
static inline void vu0_set_vf1(float value)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "nop\n"
        "qmtc2.ni $8, $vf1\n"
        :
        : "f"(value)
        : "$8");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf0, vf2, vf1, starting with vmulaw.xyzw.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); subtract_from_field_heights in 3454-00.
 */
static inline void vu0_mulaw_xyzw_acc_vf3_one_msubx_xyzw_vf3_vf2_vf1x()
{
    asm __volatile__(
        "vmulaw.xyzw $ACC, $vf3, $vf0w\n"
        "vmsubx.xyzw $vf3, $vf2, $vf1x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf0, vf2, vf1, starting with vmulaw.xyzw.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); add_to_field_heights in 3454-00.
 */
static inline void vu0_mulaw_xyzw_acc_vf3_one_maddx_xyzw_vf3_vf2_vf1x()
{
    asm __volatile__(
        "vmulaw.xyzw $ACC, $vf3, $vf0w\n"
        "vmaddx.xyzw $vf3, $vf2, $vf1x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf3, vf4, vf1, vf5, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); search_effect_hit in 3454-00.
 */
static inline void vu0_mulx_xyz_vf2_vf2_vf3x_sub_xyz_vf4_vf1_vf2_add_xyz_vf5_vf1_vf2()
{
    asm __volatile__(
        "vmulx.xyz $vf2, $vf2, $vf3x\n"
        "vsub.xyz $vf4, $vf1, $vf2\n"
        "vadd.xyz $vf5, $vf1, $vf2\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, vf1, starting with vsubx.w.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_subx_w_vf2_vf0_vf1x()
{
    asm __volatile__(
        "vsubx.w $vf2, $vf0, $vf1x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf21, vf1, vf20, vf2, starting with vmulax.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_mulax_xyz_acc_vf21_vf1x_maddw_xyz_vf1_vf20_vf2w()
{
    asm __volatile__(
        "vmulax.xyz $ACC, $vf21, $vf1x\n"
        "vmaddw.xyz $vf1, $vf20, $vf2w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf22, vf1, vf21, vf2, starting with vmulax.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_mulax_xyz_acc_vf22_vf1x_maddw_xyz_vf1_vf21_vf2w()
{
    asm __volatile__(
        "vmulax.xyz $ACC, $vf22, $vf1x\n"
        "vmaddw.xyz $vf1, $vf21, $vf2w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf1_one_madd_xyz_vf1_vf2_vf3()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmadd.xyz $vf1, $vf2, $vf3\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, vf25, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_add_xyz_vf2_vf1_vf25()
{
    asm __volatile__(
        "vadd.xyz $vf2, $vf1, $vf25\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf25, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_breath_particles in 3454-00.
 */
static inline void vu0_add_xyz_vf1_vf1_vf25()
{
    asm __volatile__(
        "vadd.xyz $vf1, $vf1, $vf25\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_breath_fade_start in 3454-00.
 */
static inline void vu0_mulx_xyz_vf1_vf0_vf0x()
{
    asm __volatile__(
        "vmulx.xyz $vf1, $vf0, $vf0x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf4, vf1, vf0, vf2, vf25, vf24, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); calculate_breath_fade_start in 3454-00.
 */
static inline void vu0_battle_step110()
{
    asm __volatile__(
        "vadd.xyz $vf3, $vf3, $vf4\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmadd.xyz $vf1, $vf2, $vf3\n"
        "vmulx.xyz $vf25, $vf0, $vf0x\n"
        "vsub.xyz $vf24, $vf1, $vf25\n"
        "vmul.xyz $vf24, $vf24, $vf24\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, starting with vaddw.w.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_breath_particles in 3454-00.
 */
static inline void vu0_addw_w_vf2_vf0_one()
{
    asm __volatile__(
        "vaddw.w $vf2, $vf0, $vf0w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf0, vf1, vf2, starting with vaddaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_breath_particles in 3454-00.
 */
static inline void vu0_addaw_xyz_acc_vf0_one_msubw_xyz_vf1_vf1_vf2w()
{
    asm __volatile__(
        "vaddaw.xyz $ACC, $vf0, $vf0w\n"
        "vmsubw.xyz $vf1, $vf1, $vf2w\n");
}

/**
 * @brief Battle VU0 arithmetic on vf29, vf0, vf1, vf2, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); emit_breath_particles in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf29_one_maddx_xyz_vf1_vf1_vf2x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf29, $vf0w\n"
        "vmaddx.xyz $vf1, $vf1, $vf2x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, vf1, vf3, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003BAFB0 in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf2_one_msubx_xyz_vf2_vf1_vf3x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf2, $vf0w\n"
        "vmsubx.xyz $vf2, $vf1, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf3, vf2, vf4, starting with vmulax.xyzw.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); reset_tail_line_points in 3454-00.
 */
static inline void vu0_mulax_xyzw_acc_vf1_vf3x_maddx_xyzw_vf3_vf2_vf4x()
{
    asm __volatile__(
        "vmulax.xyzw $ACC, $vf1, $vf3x\n"
        "vmaddx.xyzw $vf3, $vf2, $vf4x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, vf2, vf3, vf4, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_003C6D60 in 3454-00.
 */
static inline void vu0_battle_step116()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf3x\n"
        "vmulaw.xyz $ACC, $vf4, $vf0w\n"
        "vmaddx.xyz $vf4, $vf2, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf5, vf3, vf4, vf1, vf0, vf2, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); move_flight in 3454-00.
 */
static inline void vu0_battle_step117()
{
    asm __volatile__(
        "vmulx.xyz $vf5, $vf3, $vf4x\n"
        "vmulaw.xyz $ACC, $vf1, $vf0w\n"
        "vmaddx.xyz $vf1, $vf2, $vf5x\n"
        "vaddy.x $vf3, $vf3, $vf5y\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf0, starting with vaddx.w.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_addx_w_vf2_vf0_vf0x()
{
    asm __volatile__(
        "vaddx.w $vf2, $vf0, $vf0x\n");
}

/**
 * @brief Set the x lanes of vf21, vf22.
 * @param value0 New x of vf21.
 * @param value1 New x of vf22.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_set_vf21_vf22(float value0, float value1)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "mfc1 $9, %1\n"
        "qmtc2.ni $8, $vf21\n"
        "qmtc2.ni $9, $vf22\n"
        :
        : "f"(value0), "f"(value1)
        : "$8", "$9");
}

/**
 * @brief Battle VU0 arithmetic on vf6, vf4, vf21, vf2, vf3, vf22, vf5, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_battle_step119()
{
    asm __volatile__(
        "vmulx.xyz $vf6, $vf4, $vf21x\n"
        "vmulx.xyz $vf2, $vf3, $vf22x\n"
        "vmula.xyz $ACC, $vf6, $vf3\n"
        "vmadd.xyz $vf6, $vf5, $vf2\n"
        "vmul.xyz $vf2, $vf6, $vf6\n"
        "vaddz.y $vf2, $vf2, $vf2z\n"
        "vaddy.x $vf2, $vf2, $vf2y\n");
}

/**
 * @brief Set the x lanes of vf22.
 * @param value New x of vf22.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_set_vf22_b(float value)
{
    asm __volatile__(
        "mfc1 $8, %0\n"
        "nop\n"
        "qmtc2.ni $8, $vf22\n"
        :
        : "f"(value)
        : "$8");
}

/**
 * @brief Battle VU0 arithmetic on vf6, vf3, vf22, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_mulx_xyz_vf6_vf3_vf22x()
{
    asm __volatile__(
        "vmulx.xyz $vf6, $vf3, $vf22x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, vf6, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_add_xyz_vf2_vf1_vf6()
{
    asm __volatile__(
        "vadd.xyz $vf2, $vf1, $vf6\n");
}

/**
 * @brief Battle VU0 arithmetic on vf20, vf22, starting with vmulx.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_mulx_x_vf20_vf22_vf22x()
{
    asm __volatile__(
        "vmulx.x $vf20, $vf22, $vf22x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf8, vf22, vf10, vf9, vf20, starting with vmaddax.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_maddax_xyz_acc_vf8_vf22x_maddx_xyz_vf10_vf9_vf20x()
{
    asm __volatile__(
        "vmaddax.xyz $ACC, $vf8, $vf22x\n"
        "vmaddx.xyz $vf10, $vf9, $vf20x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf1, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_sub_xyz_vf2_vf2_vf1()
{
    asm __volatile__(
        "vsub.xyz $vf2, $vf2, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf2, vf3, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_mulx_xyz_vf2_vf2_vf3x()
{
    asm __volatile__(
        "vmulx.xyz $vf2, $vf2, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf10, vf1, vf2, starting with vmaddx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update_tiled_sparks in 3454-00.
 */
static inline void vu0_maddx_xyz_vf10_vf1_vf2x()
{
    asm __volatile__(
        "vmaddx.xyz $vf10, $vf1, $vf2x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf8, vf0, vf7, vf22, starting with vmulaw.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); start_tiled_spark_trail in 3454-00.
 */
static inline void vu0_mulaw_xyz_acc_vf8_one_maddx_xyz_vf8_vf7_vf22x()
{
    asm __volatile__(
        "vmulaw.xyz $ACC, $vf8, $vf0w\n"
        "vmaddx.xyz $vf8, $vf7, $vf22x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf6, vf4, vf21, vf22, vf3, vf5, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); start_tiled_spark_trail in 3454-00.
 */
static inline void vu0_battle_step128()
{
    asm __volatile__(
        "vmulx.xyz $vf6, $vf4, $vf21x\n"
        "vmulx.xyz $vf22, $vf3, $vf22x\n"
        "vmula.xyz $ACC, $vf6, $vf3\n"
        "vmadd.xyz $vf6, $vf5, $vf22\n");
}

/**
 * @brief Battle VU0 arithmetic on vf4, vf6, starting with vmul.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); start_tiled_spark_trail in 3454-00.
 */
static inline void vu0_mul_xyz_vf4_vf6_vf6_addz_y_vf4_vf4_vf4z_addy_x_vf4_vf4_vf4y()
{
    asm __volatile__(
        "vmul.xyz $vf4, $vf6, $vf6\n"
        "vaddz.y $vf4, $vf4, $vf4z\n"
        "vaddy.x $vf4, $vf4, $vf4y\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf6, starting with vadd.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); start_tiled_spark_trail in 3454-00.
 */
static inline void vu0_add_xyz_vf1_vf1_vf6()
{
    asm __volatile__(
        "vadd.xyz $vf1, $vf1, $vf6\n");
}

/**
 * @brief Battle VU0 arithmetic on vf3, vf1, starting with vmul.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); bend_tiled_sparks in 3454-00.
 */
static inline void vu0_mul_xyz_vf3_vf1_vf1()
{
    asm __volatile__(
        "vmul.xyz $vf3, $vf1, $vf1\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf3, starting with vmulx.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); bend_tiled_sparks in 3454-00.
 */
static inline void vu0_mulx_xyz_vf1_vf1_vf3x()
{
    asm __volatile__(
        "vmulx.xyz $vf1, $vf1, $vf3x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf0, starting with vmulx.w.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); advance_thunder_grid_output in 3454-00.
 */
static inline void vu0_mulx_w_vf1_vf0_vf0x()
{
    asm __volatile__(
        "vmulx.w $vf1, $vf0, $vf0x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf5, vf4, vf2, vf3, vf0, vf10, starting with vmulx.x.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); write_elastic_line_grid_lines in 3454-00.
 */
static inline void vu0_mulx_x_vf5_vf4_vf2x_mulaw_xyz_acc_vf3_one_maddx_xyz_vf5_vf10_vf5x()
{
    asm __volatile__(
        "vmulx.x $vf5, $vf4, $vf2x\n"
        "vmulaw.xyz $ACC, $vf3, $vf0w\n"
        "vmaddx.xyz $vf5, $vf10, $vf5x\n");
}

/**
 * @brief Battle VU0 arithmetic on vf1, vf5, starting with vsub.xyz.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); write_elastic_line_grid_lines in 3454-00.
 */
static inline void vu0_sub_xyz_vf1_vf5_vf1()
{
    asm __volatile__(
        "vsub.xyz $vf1, $vf5, $vf1\n");
}

#endif
