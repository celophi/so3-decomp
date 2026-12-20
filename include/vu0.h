#ifndef SO3_VU0_H
#define SO3_VU0_H

#include "types.h"

/**
 * @brief Write the squared length of a vector's xyz part to out.x.
 * @param v 16-byte aligned source vector.
 * @param out 16-byte aligned destination.
 * @see njScalor in Code Veronica X (https://github.com/AshfordFamily/recvx-decomp,
 *      src/ps2/veronica/prog/ps2_NaMatrix.c), without its square root.
 */
static inline void vu0_length_squared_xyz(const void* v, void* out)
{
    asm __volatile__(
        "lqc2      $vf24, 0(%0)\n"
        "vmul.xyz  $vf24, $vf24, $vf24\n"
        "vaddw.xyz $vf25, $vf0, $vf0w\n"
        "vadday.x  $ACC, $vf24, $vf24y\n"
        "vmaddz.x  $vf24, $vf25, $vf24z\n"
        "sqc2      $vf24, 0(%1)\n"
        :
        : "r"(v), "r"(out)
        : "memory");
}

/**
 * @brief Store the dot product of the first three components of two vectors in x of the destination.
 * @param output Aligned destination.
 * @param left Aligned first vector.
 * @param right Aligned second vector.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); update__16FieldClass1556F0Fv and
 *      func_0020C360 in 1067-00.
 */
static inline void vu0_dot_xyz(void* output, const void* left, const void* right)
{
    asm __volatile__(
        "lqc2       $vf1, 0x0(%0)\n"
        "lqc2       $vf2, 0x0(%1)\n"
        "vmul.xyz   $vf3, $vf1, $vf2\n"
        "vaddy.x    $vf1, $vf3, $vf3y\n"
        "vaddz.x    $vf1, $vf1, $vf3z\n"
        "sqc2       $vf1, 0x0(%2)\n"
        :
        : "r"(left), "r"(right), "r"(output)
        : "memory");
}

/**
 * @brief Store the cross product of the first three components of two vectors; the destination's w is left alone.
 * @param output Aligned destination.
 * @param left Aligned first vector.
 * @param right Aligned second vector.
 * @see VOPMULA/VOPMSUB in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); func_0023E610 in 1067-00.
 */
static inline void vu0_cross_xyz(void* output, const void* left, const void* right)
{
    asm __volatile__(
        "lqc2        $vf1, 0x0(%0)\n"
        "lqc2        $vf2, 0x0(%1)\n"
        "vopmula.xyz $ACC, $vf1, $vf2\n"
        "vopmsub.xyz $vf3, $vf2, $vf1\n"
        "sqc2        $vf3, 0x0(%2)\n"
        :
        : "r"(left), "r"(right), "r"(output)
        : "memory");
}

/**
 * @brief Write the length of a vector's xyz part to out.x.
 *
 * The source operand has to come first to get the original register order.
 * @param out 16-byte aligned destination.
 * @param v 16-byte aligned source vector.
 * @see njScalor in Code Veronica X (https://github.com/AshfordFamily/recvx-decomp,
 *      src/ps2/veronica/prog/ps2_NaMatrix.c).
 */
static inline void vu0_length_xyz(void* out, const void* v)
{
    asm __volatile__(
        "lqc2      $vf24, 0(%0)\n"
        "vmul.xyz  $vf24, $vf24, $vf24\n"
        "vaddw.xyz $vf25, $vf0, $vf0w\n"
        "vadday.x  $ACC, $vf24, $vf24y\n"
        "vmaddz.x  $vf24, $vf25, $vf24z\n"
        "vsqrt     $Q, $vf24x\n"
        "vwaitq\n"
        "vaddq.x   $vf24, $vf0, $Q\n"
        "sqc2      $vf24, 0(%1)\n"
        :
        : "r"(v), "r"(out)
        : "memory");
}

/**
 * @brief Multiply two vectors component by component.
 * @param out 16-byte aligned destination.
 * @param left 16-byte aligned vector.
 * @param right 16-byte aligned vector.
 * @see Vu0MulVectorXYZW in Fatal Frame (https://github.com/Mikompilation/Himuro,
 *      src/graphics/graph3d/libsg.h).
 */
static inline void vu0_multiply_xyzw(void* out, const void* left, const void* right)
{
    asm __volatile__(
        "lqc2      $vf12, 0(%0)\n"
        "lqc2      $vf13, 0(%1)\n"
        "vmul.xyzw $vf12, $vf12, $vf13\n"
        "sqc2      $vf12, 0(%2)\n"
        :
        : "r"(left), "r"(right), "r"(out)
        : "memory");
}

/**
 * @brief Multiply two vectors component by component, with the right factor as the first asm operand.
 * @param out 16-byte aligned destination.
 * @param left 16-byte aligned vector.
 * @param right 16-byte aligned vector.
 * @see vu0_multiply_xyzw; func_004A59D0 in Lib.
 */
static inline void vu0_multiply_xyzw_right_first(void* out, const void* left, const void* right)
{
    // TODO: Same as vu0_multiply_xyzw, but the operand order changes which registers the addresses get; check
    // whether the original had two helpers.
    asm __volatile__(
        "lqc2      $vf12, 0(%1)\n"
        "lqc2      $vf13, 0(%0)\n"
        "vmul.xyzw $vf12, $vf12, $vf13\n"
        "sqc2      $vf12, 0(%2)\n"
        :
        : "r"(right), "r"(left), "r"(out)
        : "memory");
}

/**
 * @brief Multiply two vectors component by component in vf1 and vf2.
 * @param out 16-byte aligned destination.
 * @param left 16-byte aligned vector.
 * @param right 16-byte aligned vector.
 * @see vu0_multiply_xyzw; func_004A59D0 in Lib.
 */
static inline void vu0_multiply_xyzw_vf1(void* out, const void* left, const void* right)
{
    asm __volatile__(
        "lqc2      $vf1, 0(%0)\n"
        "lqc2      $vf2, 0(%1)\n"
        "vmul.xyzw $vf1, $vf1, $vf2\n"
        "sqc2      $vf1, 0(%2)\n"
        :
        : "r"(left), "r"(right), "r"(out)
        : "memory");
}

/**
 * @brief Load a 4x4 matrix into vf1-vf4.
 *
 * Callers then run Lib's lib_transform_vector_loaded once per vector.
 * @param matrix 16-byte aligned matrix.
 * @see shMulMatrix in Silent Hill 2 (https://github.com/dreamingmoths/memory-of-alessa,
 *      SH2_common/sh_vu0.c).
 */
static inline void vu0_load_matrix(const void* matrix)
{
    asm __volatile__(
        "lqc2      $vf1, 0x0(%0)\n"
        "lqc2      $vf2, 0x10(%0)\n"
        "lqc2      $vf3, 0x20(%0)\n"
        "lqc2      $vf4, 0x30(%0)\n"
        :
        : "r"(matrix)
        : "memory");
}

/**
 * @brief Load a vector into vf1.
 *
 * This is separate from vu0_extend_bounds_vf1 because the game loads vf1 early
 * and extends the bounds later.
 * @param vector 16-byte aligned vector.
 * @see parappa2 also keeps values in VU registers between asm statements
 *      (https://github.com/parappadev/parappa2, src/prlib/model.cpp).
 */
static inline void vu0_load_vf1(const void* vector)
{
    asm __volatile__("lqc2 $vf1, 0(%0)" : : "r"(vector) : "memory");
}

/**
 * @brief Load a vector into vf15 for vu0_dot_rows_vf15.
 * @param vector 16-byte aligned vector.
 * @see lib_transform_vector_loaded and lib_transform_vector in Lib.
 */
static inline void vu0_load_vf15(const void* vector)
{
    asm __volatile__("lqc2 $vf15, 0x0(%0)" : : "r"(vector) : "memory");
}

/**
 * @brief Dot each matrix row in vf1-vf4 with the vector in vf15 and store the four results.
 *
 * vf6 is set to (1, 1, 1) so the multiply-adds sum the products; the result
 * is built in vf5.
 * @param result 16-byte aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf).
 * @see lib_transform_vector_loaded and lib_transform_vector in Lib; about 120 more copies in Lib and the field and battle modules.
 */
static inline void vu0_dot_rows_vf15(void* result)
{
    asm __volatile__("vaddw.xyz   $vf6, $vf0, $vf0w\n"
                     "vmul.xyzw   $vf11, $vf1, $vf15\n"
                     "vmul.xyzw   $vf12, $vf2, $vf15\n"
                     "vmul.xyzw   $vf13, $vf3, $vf15\n"
                     "vmul.xyzw   $vf14, $vf4, $vf15\n"
                     "vadday.x    $ACC, $vf11, $vf11y\n"
                     "vmaddaz.x   $ACC, $vf6, $vf11z\n"
                     "vmaddw.x    $vf5, $vf6, $vf11w\n"
                     "vaddax.y    $ACC, $vf12, $vf12x\n"
                     "vmaddaz.y   $ACC, $vf6, $vf12z\n"
                     "vmaddw.y    $vf5, $vf6, $vf12w\n"
                     "vadday.z    $ACC, $vf13, $vf13y\n"
                     "vmaddax.z   $ACC, $vf6, $vf13x\n"
                     "vmaddw.z    $vf5, $vf6, $vf13w\n"
                     "vadday.w    $ACC, $vf14, $vf14y\n"
                     "vmaddaz.w   $ACC, $vf0, $vf14z\n"
                     "vmaddx.w    $vf5, $vf0, $vf14x\n"
                     "sqc2        $vf5, 0x0(%0)" : : "r"(result) : "memory");
}

/**
 * @brief Dot each row of a matrix with a vector and store the four results.
 *
 * Like vu0_dot_rows_vf15, but the rows are loaded into vf11-vf14 and multiplied in place, and the ones go
 * in vf31.
 * @param matrix 16-byte aligned 4x4 matrix rows.
 * @param vector 16-byte aligned vector.
 * @param result 16-byte aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf).
 * @see LibPacketTransform::get_bounding_sphere in Lib; about 120 copies in Lib and the field and battle modules.
 */
static inline void vu0_dot_matrix_rows(const void* matrix, const void* vector, void* result)
{
    asm __volatile__("lqc2        $vf15, 0x0(%1)\n"
                     "lqc2        $vf11, 0x0(%0)\n"
                     "lqc2        $vf12, 0x10(%0)\n"
                     "lqc2        $vf13, 0x20(%0)\n"
                     "lqc2        $vf14, 0x30(%0)\n"
                     "vaddw.xyz   $vf31, $vf0, $vf0w\n"
                     "vmul.xyzw   $vf11, $vf11, $vf15\n"
                     "vmul.xyzw   $vf12, $vf12, $vf15\n"
                     "vmul.xyzw   $vf13, $vf13, $vf15\n"
                     "vmul.xyzw   $vf14, $vf14, $vf15\n"
                     "vadday.x    $ACC, $vf11, $vf11y\n"
                     "vmaddaz.x   $ACC, $vf31, $vf11z\n"
                     "vmaddw.x    $vf5, $vf31, $vf11w\n"
                     "vaddax.y    $ACC, $vf12, $vf12x\n"
                     "vmaddaz.y   $ACC, $vf31, $vf12z\n"
                     "vmaddw.y    $vf5, $vf31, $vf12w\n"
                     "vadday.z    $ACC, $vf13, $vf13y\n"
                     "vmaddax.z   $ACC, $vf31, $vf13x\n"
                     "vmaddw.z    $vf5, $vf31, $vf13w\n"
                     "vadday.w    $ACC, $vf14, $vf14y\n"
                     "vmaddaz.w   $ACC, $vf0, $vf14z\n"
                     "vmaddx.w    $vf5, $vf0, $vf14x\n"
                     "sqc2        $vf5, 0x0(%2)" : : "r"(matrix), "r"(vector), "r"(result) : "memory");
}

/**
 * @brief Grow the vf26 (min) and vf27 (max) bounds to include vf1.
 * @see Area 51 builds bounding boxes the same way (https://github.com/ProjectDreamland/area51,
 *      Support/CollisionMgr/PolyCache.cpp).
 */
static inline void vu0_extend_bounds_vf1(void)
{
    asm __volatile__("vmini.xyz $vf26, $vf26, $vf1\n"
                     "vmax.xyz $vf27, $vf27, $vf1");
}

/**
 * @brief Load a bounding box into vf1 (min) and vf2 (max) so later asm statements can grow it.
 * @param min 16-byte aligned minimum corner.
 * @param max 16-byte aligned maximum corner.
 * @see func_0023DB10 in 1067-00.
 */
static inline void vu0_load_bounds_vf1_vf2(const void* min, const void* max)
{
    asm __volatile__("lqc2 $vf1, 0(%0)\n"
                     "lqc2 $vf2, 0(%1)" : : "r"(min), "r"(max) : "memory");
}

/**
 * @brief Grow the vf1 (min) and vf2 (max) bounds to include a point.
 * @param point 16-byte aligned point.
 * @see func_0023DB10 in 1067-00.
 */
static inline void vu0_extend_bounds_vf1_vf2(const void* point)
{
    asm __volatile__("lqc2 $vf3, 0(%0)\n"
                     "vmini.xyz $vf1, $vf1, $vf3\n"
                     "vmax.xyz $vf2, $vf2, $vf3" : : "r"(point) : "memory");
}

/**
 * @brief Grow the vf1 (min) and vf2 (max) bounds to include a box given by its centre and half size.
 * @param centre 16-byte aligned box centre.
 * @param extent 16-byte aligned half size on each axis.
 * @see func_0023DB10 in 1067-00.
 */
static inline void vu0_extend_bounds_vf1_vf2_box(const void* centre, const void* extent)
{
    asm __volatile__("lqc2 $vf3, 0(%0)\n"
                     "lqc2 $vf4, 0(%1)\n"
                     "vsub.xyz $vf5, $vf3, $vf4\n"
                     "vmini.xyz $vf1, $vf1, $vf5\n"
                     "vadd.xyz $vf5, $vf3, $vf4\n"
                     "vmax.xyz $vf2, $vf2, $vf5" : : "r"(centre), "r"(extent) : "memory");
}

/**
 * @brief Store the vf1 (min) and vf2 (max) bounds.
 * @param min 16-byte aligned destination for the minimum corner.
 * @param max 16-byte aligned destination for the maximum corner.
 * @see func_0023DB10 in 1067-00.
 */
static inline void vu0_store_bounds_vf1_vf2(void* min, void* max)
{
    asm __volatile__("sqc2 $vf1, 0(%0)\n"
                     "sqc2 $vf2, 0(%1)" : : "r"(min), "r"(max) : "memory");
}

/**
 * @brief Multiply a vector by a 4x4 matrix.
 *
 * All four components are used, so set w to one for a point.
 * @param matrix 16-byte aligned matrix.
 * @param vector 16-byte aligned vector.
 * @param out 16-byte aligned destination.
 * @see sceVu0ApplyMatrix in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf).
 */
static inline void vu0_apply_matrix(const void* matrix, const void* vector, void* out)
{
    asm __volatile__(
        "lqc2      $vf5, 0x0(%1)\n"
        "lqc2      $vf1, 0x0(%0)\n"
        "lqc2      $vf2, 0x10(%0)\n"
        "lqc2      $vf3, 0x20(%0)\n"
        "lqc2      $vf4, 0x30(%0)\n"
        "vmulax.xyzw $ACC, $vf1, $vf5x\n"
        "vmadday.xyzw $ACC, $vf2, $vf5y\n"
        "vmaddaz.xyzw $ACC, $vf3, $vf5z\n"
        "vmaddw.xyzw $vf5, $vf4, $vf5w\n"
        "sqc2      $vf5, 0x0(%2)\n"
        :
        : "r"(matrix), "r"(vector), "r"(out)
        : "memory");
}

/**
 * @brief vu0_apply_matrix with the vector's address taken first, which the colouring of some callers needs.
 * @param matrix 16-byte aligned matrix.
 * @param vector 16-byte aligned vector.
 * @param out 16-byte aligned destination.
 * @see sceVu0ApplyMatrix in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); LibImageModel::update
 *      in Lib.
 */
static inline void vu0_apply_matrix_vector_first(const void* matrix, const void* vector, void* out)
{
    asm __volatile__(
        "lqc2      $vf5, 0x0(%0)\n"
        "lqc2      $vf1, 0x0(%1)\n"
        "lqc2      $vf2, 0x10(%1)\n"
        "lqc2      $vf3, 0x20(%1)\n"
        "lqc2      $vf4, 0x30(%1)\n"
        "vmulax.xyzw $ACC, $vf1, $vf5x\n"
        "vmadday.xyzw $ACC, $vf2, $vf5y\n"
        "vmaddaz.xyzw $ACC, $vf3, $vf5z\n"
        "vmaddw.xyzw $vf5, $vf4, $vf5w\n"
        "sqc2      $vf5, 0x0(%2)\n"
        :
        : "r"(vector), "r"(matrix), "r"(out)
        : "memory");
}

/**
 * @brief Load a vector into vf5 and start microprogram 0.
 *
 * TODO: Work out what program 0 does. So far I've only seen it give a screen position.
 *
 * It won't match without the two nops. Sony's manual says they aren't needed,
 * so I think they were just in the original helper.
 * @param vector 16-byte aligned vector.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 */
static inline void vu0_start_microprogram_vf5(const void* vector)
{
    asm __volatile__("lqc2 $vf5, 0(%0)\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0" : : "r"(vector) : "memory");
}

/**
 * @brief Load a vector into vf5 and start the microprogram at 0x670.
 *
 * The program normalizes the quaternion and leaves it in vf6. Lib starts it
 * from 16 places, all with this one nop.
 * @param vector 16-byte aligned vector.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 */
static inline void vu0_start_microprogram_670_vf5(const void* vector)
{
    asm __volatile__("lqc2 $vf5, 0(%0)\n"
                     "nop\n"
                     "vcallms 0x670" : : "r"(vector) : "memory");
}

/**
 * @brief Load a vector into vf5 and start the microprogram at 0x1B0.
 *
 * Lib's level-selection controller runs it on its position right after
 * vu0_start_microprogram_1f0_vf5_vf8 has loaded the camera's view matrix, then
 * reads the view-space position back from vf6. That's the only site I've
 * found, and it has two nops like the 0x1F0 start.
 * @param vector 16-byte aligned vector.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 * @see LibLodController::update in Lib.
 */
static inline void vu0_start_microprogram_1b0_vf5(const void* vector)
{
    asm __volatile__("lqc2 $vf5, 0(%0)\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0x1B0" : : "r"(vector) : "memory");
}

/**
 * @brief Load two matrices into vf1-vf4 and vf5-vf8 and start the microprogram at 0x250.
 *
 * The program leaves the product of the two in vf1-vf4.
 * @param left 16-byte aligned left factor.
 * @param right 16-byte aligned right factor.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 * @see lib_multiply_matrices in Lib.
 */
static inline void vu0_start_microprogram_250_vf1_vf8(const void* left, const void* right)
{
    asm __volatile__("lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "lqc2 $vf5, 0x0(%1)\n"
                     "lqc2 $vf6, 0x10(%1)\n"
                     "lqc2 $vf7, 0x20(%1)\n"
                     "lqc2 $vf8, 0x30(%1)\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0x250" : : "r"(left), "r"(right) : "memory");
}

/**
 * @brief Load a matrix into vf1-vf4 and start the microprogram at 0x2D0.
 *
 * The program leaves its result matrix in vf1-vf4. I haven't worked out what
 * it computes yet; about 50 places in Lib and the field modules run it.
 * @param matrix 16-byte aligned matrix.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 * @see func_004CF580 in Lib; func_0020A9D0 in 1067-00.
 */
static inline void vu0_start_microprogram_2d0_vf1_vf4(const void* matrix)
{
    asm __volatile__("lqc2 $vf1, 0x0(%0)\n"
                     "lqc2 $vf2, 0x10(%0)\n"
                     "lqc2 $vf3, 0x20(%0)\n"
                     "lqc2 $vf4, 0x30(%0)\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0x2D0" : : "r"(matrix) : "memory");
}

/**
 * @brief Load a quaternion into vf5 and start the microprogram at 0x720.
 *
 * The program leaves the quaternion's rotation matrix in vf8-vf11. Every site
 * has this one nop.
 * @param quaternion 16-byte aligned quaternion.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 * @see lib_quaternion_to_matrix in Lib; func_0020A9D0 in 1067-00.
 */
static inline void vu0_start_microprogram_720_vf5(const void* quaternion)
{
    asm __volatile__("lqc2 $vf5, 0x0(%0)\n"
                     "nop\n"
                     "vcallms 0x720" : : "r"(quaternion) : "memory");
}

/**
 * @brief Store vf1-vf4 as a matrix.
 * @param matrix 16-byte aligned destination.
 * @see vu0_start_microprogram_250_vf1_vf8 and vu0_start_microprogram_2d0_vf1_vf4.
 */
static inline void vu0_store_vf1_vf4(void* matrix)
{
    asm __volatile__("sqc2 $vf1, 0x0(%0)\n"
                     "sqc2 $vf2, 0x10(%0)\n"
                     "sqc2 $vf3, 0x20(%0)\n"
                     "sqc2 $vf4, 0x30(%0)" : : "r"(matrix) : "memory");
}

/**
 * @brief Store vf8-vf11 as a matrix.
 * @param matrix 16-byte aligned destination.
 * @see vu0_start_microprogram_720_vf5.
 */
static inline void vu0_store_vf8_vf11(void* matrix)
{
    asm __volatile__("sqc2 $vf8, 0x0(%0)\n"
                     "sqc2 $vf9, 0x10(%0)\n"
                     "sqc2 $vf10, 0x20(%0)\n"
                     "sqc2 $vf11, 0x30(%0)" : : "r"(matrix) : "memory");
}

/**
 * @brief Load a matrix into vf5-vf8 and start the microprogram at 0x1F0.
 *
 * Lib loads the camera's view-projection matrix this way before it uses
 * microprogram 0 for screen positions, so I think 0x1F0 keeps the matrix for
 * program 0. Every site has the same two nops.
 * @param matrix 16-byte aligned matrix.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 * @see func_004D3780, lib_renderer_cull_objects, LibUpdateListObject::update (0x4DB190), func_0044A5F0, func_004D5870, build_clip_geometry and
 *      LibCamera::update_projection in Lib, func_0020E9B0, resolve_field_object_display_position and
 *      build_movie_frame_packet in 1067-00, and func_00230A20 and func_00288830 in 1070-00.
 */
static inline void vu0_start_microprogram_1f0_vf5_vf8(const void* matrix)
{
    asm __volatile__("lqc2 $vf5, 0x0(%0)\n"
                     "lqc2 $vf6, 0x10(%0)\n"
                     "lqc2 $vf7, 0x20(%0)\n"
                     "lqc2 $vf8, 0x30(%0)\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0x1F0" : : "r"(matrix) : "memory");
}

/**
 * @brief Copy vf1-vf4 into vf20-vf23.
 *
 * Lib's renderer does this right after vu0_start_microprogram_1f0_vf5_vf8, so I
 * think the sphere test at 0xB60 reads the view-projection matrix from vf20-vf23.
 * @see func_004D3780 and lib_renderer_cull_objects in Lib.
 */
static inline void vu0_copy_vf1_vf4_to_vf20_vf23(void)
{
    asm __volatile__("vmove.xyzw $vf20, $vf1\n"
                     "vmove.xyzw $vf21, $vf2\n"
                     "vmove.xyzw $vf22, $vf3\n"
                     "vmove.xyzw $vf23, $vf4" : : : "memory");
}

/**
 * @brief Load a matrix into vf24-vf27.
 * @param matrix 16-byte aligned matrix.
 * @see vu0_copy_vf1_vf4_to_vf20_vf23.
 */
static inline void vu0_load_vf24_vf27(const void* matrix)
{
    asm __volatile__("lqc2 $vf24, 0x0(%0)\n"
                     "lqc2 $vf25, 0x10(%0)\n"
                     "lqc2 $vf26, 0x20(%0)\n"
                     "lqc2 $vf27, 0x30(%0)" : : "r"(matrix) : "memory");
}

/**
 * @brief Load a bounding sphere into vf5 and start the microprogram at 0xB60.
 *
 * Lib's renderer reads vi2 afterwards (vu0_read_vi2) and only keeps the object
 * when it's zero, so I think this is the view test for the sphere.
 * @param sphere 16-byte aligned centre (xyz) and radius (w).
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 * @see func_004D3780 and lib_renderer_cull_objects in Lib.
 */
static inline void vu0_start_microprogram_b60_vf5(const void* sphere)
{
    asm __volatile__("lqc2 $vf5, 0x0(%0)\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0xB60" : : "r"(sphere) : "memory");
}

/**
 * @brief Load a vector into vf5 and start the microprogram at 0x188.
 *
 * Lib runs it on each mesh part's centre after vu0_start_microprogram_1f0_vf5_vf8
 * and sorts the parts by the z it leaves in vf6, so I think it's the point
 * transform for program 0's matrix.
 * TODO: Work out what else program 0x188 leaves in vf6.
 * @param vector 16-byte aligned vector.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 * @see func_004A4710 in Lib.
 */
static inline void vu0_start_microprogram_188_vf5(const void* vector)
{
    asm __volatile__("lqc2 $vf5, 0x0(%0)\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0x188" : : "r"(vector) : "memory");
}

/**
 * @brief Read vi2, waiting for the running microprogram first.
 * @return The register's value.
 * @see vu0_start_microprogram_b60_vf5.
 */
static inline s32 vu0_read_vi2(void)
{
    s32 value;
    asm __volatile__("cfc2.i %0, $vi2" : "=r"(value) : : "memory");
    return value;
}

/**
 * @brief Run microprogram 0 on a vector in place, from vf1 to vf3.
 *
 * Main calls this once, right after loading boot's microcode, so it's a
 * different program 0 from the one vu0_start_microprogram_vf5 starts.
 * @param vector 16-byte aligned vector.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6).
 */
static inline void vu0_run_microprogram_vf1_vf3(void* vector)
{
    asm __volatile__("lqc2 $vf1, 0(%0)\n"
                     "nop\n"
                     "nop\n"
                     "vcallms 0\n"
                     "nop\n"
                     "nop\n"
                     "cfc2.i $t1, $vi0\n"
                     "sqc2 $vf3, 0(%0)" : : "r"(vector) : "$t1", "memory");
}

/**
 * @brief Wait for the running microprogram to finish.
 *
 * The game always reads into t1 here, so I've hard-coded it.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf).
 */
static inline void vu0_wait_microprogram(void)
{
    asm __volatile__("cfc2.i $t1, $vi0" : : : "$t1", "memory");
}

/**
 * @brief Load a matrix's first three rows into vf12-vf14 and start the microprogram at 0x7F0.
 *
 * The program leaves the scale of each row in vf6 (x, y and z). Lib compares it
 * with one to tell an unscaled matrix from a scaled one.
 * @param matrix 16-byte aligned matrix.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf, 5.4.6). Lib starts it the same way in
 *      update_inverse and load_shape_pair, and 1067-00 in sphere_touches_record.
 */
static inline void vu0_start_microprogram_7f0_rows(const void* matrix)
{
    asm __volatile__("lqc2 $vf12, 0x0(%0)\n"
                     "lqc2 $vf13, 0x10(%0)\n"
                     "lqc2 $vf14, 0x20(%0)\n"
                     "nop\n"
                     "vcallms 0x7F0" : : "r"(matrix) : "memory");
}

/**
 * @brief Turn the row scales the microprogram at 0x7F0 left in vf6 into their distance from one.
 *
 * Read the result with vu0_read_vf6.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf). Lib's update_inverse uses it to tell an
 *      unscaled transform from a scaled one.
 */
static inline void vu0_scale_error_vf6(void)
{
    asm __volatile__("vsubw.xyz  $vf6, $vf6, $vf0w\n"
                     "vabs.xyz   $vf6, $vf6");
}

/**
 * @brief Store vf12.
 * @param output Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf). Lib's vector blends and its shape tree test at
 *      0x45D140 store their results this way.
 */
static inline void vu0_store_vf12(void* output)
{
    asm __volatile__(
        "sqc2       $vf12, 0x0(%0)\n"
        :
        : "r"(output)
        : "memory");
}

/**
 * @brief Store vf30.
 * @param output Aligned destination.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf). Lib's box point test (vu0_box_point_local in
 *      0x45E240) and 1067-00's triangle overlap test (triangles_overlap) store their results this way.
 */
static inline void vu0_store_vf30(void* output)
{
    asm __volatile__("sqc2 $vf30, 0x0(%0)\n" : : "r"(output) : "memory");
}

/**
 * @brief Store vf6, where microprogram 0 leaves its result.
 * @param result 16-byte aligned destination.
 * @see vu0_start_microprogram_vf5.
 */
static inline void vu0_read_vf6(void* result)
{
    asm __volatile__("sqc2 $vf6, 0(%0)" : : "r"(result) : "memory");
}

/**
 * @brief Start decoding a rotation stored as three signed halfwords.
 *
 * Unpacks x, y and z, then starts the square root for w. The same code turns
 * up all over the game with the same registers, so I think it was a shared
 * macro.
 *
 * TODO: The integer half is asm because I couldn't get MWCC to build a 128-bit
 * value in C. I want to look at this again.
 * @param packed Three signed halfwords: x, y and z.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf). Lib has
 *      another copy at 0x42A4E0.
 */
static inline void vu0_decode_short_quaternion(const void* packed)
{
    asm __volatile__(
        "lh        $8, 0(%0)\n"
        "ori       $15, $0, 0xffff\n"
        "lh        $9, 2(%0)\n"
        "dsll      $15, $15, 16\n"
        "lh        $10, 4(%0)\n"
        "ori       $15, $15, 0xffff\n"
        "dsll32    $9, $9, 0\n"
        "pcpyld    $10, $10, $0\n"
        "and       $8, $8, $15\n"
        "or        $8, $8, $9\n"
        "daddu     $10, $8, $0\n"
        "qmtc2.ni  $10, $vf1\n"
        "vitof15.xyz $vf1, $vf1\n"
        "vmul.xyz  $vf3, $vf1, $vf1\n"
        "vaddw.xyz $vf31, $vf0, $vf0w\n"
        "vaddaw.x  $ACC, $vf0, $vf0w\n"
        "vmsuba.x  $ACC, $vf31, $vf3\n"
        "vmsubay.x $ACC, $vf31, $vf3y\n"
        "vmsubz.x  $vf5, $vf31, $vf3z\n"
        "vsqrt     $Q, $vf5x\n"
        :
        : "r"(packed)
        : "$8", "$9", "$10", "$15");
}

/**
 * @brief Finish vu0_decode_short_quaternion and store the rotation.
 * @param out 16-byte aligned destination.
 * @see vu0_decode_short_quaternion.
 */
static inline void vu0_store_decoded_quaternion(void* out)
{
    asm __volatile__(
        "vwaitq\n"
        "vmulq.w   $vf1, $vf0, $Q\n"
        "sqc2      $vf1, 0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Start decoding two rotations stored as three signed halfwords each.
 *
 * vu0_decode_short_quaternion for two keys at once: the first goes to vf1 and the second to vf2, and the square
 * root for the first w is started.
 * @param first Three signed halfwords: x, y and z.
 * @param second Three signed halfwords: x, y and z.
 * @see vu0_decode_short_quaternion; LibPooledQuaternionTrack's sample in Lib (0x4ADC60).
 */
static inline void vu0_decode_short_quaternion_pair(const void* first, const void* second)
{
    asm __volatile__(
        "lh        $8, 0(%0)\n"
        "ori       $15, $0, 0xffff\n"
        "lh        $9, 2(%0)\n"
        "dsll      $15, $15, 16\n"
        "lh        $10, 4(%0)\n"
        "ori       $15, $15, 0xffff\n"
        "lh        $11, 0(%1)\n"
        "dsll32    $9, $9, 0\n"
        "lh        $12, 2(%1)\n"
        "pcpyld    $10, $10, $0\n"
        "lh        $13, 4(%1)\n"
        "dsll32    $12, $12, 0\n"
        "pcpyld    $13, $13, $0\n"
        "and       $8, $8, $15\n"
        "and       $11, $11, $15\n"
        "or        $8, $8, $9\n"
        "or        $11, $11, $12\n"
        "daddu     $10, $8, $0\n"
        "daddu     $13, $11, $0\n"
        "qmtc2.ni  $10, $vf1\n"
        "qmtc2.ni  $13, $vf2\n"
        "vitof15.xyz $vf1, $vf1\n"
        "vitof15.xyz $vf2, $vf2\n"
        "vmul.xyz  $vf3, $vf1, $vf1\n"
        "vmul.xyz  $vf4, $vf2, $vf2\n"
        "vaddw.xyz $vf31, $vf0, $vf0w\n"
        "vaddaw.x  $ACC, $vf0, $vf0w\n"
        "vmsuba.x  $ACC, $vf31, $vf3\n"
        "vmsubay.x $ACC, $vf31, $vf3y\n"
        "vmsubz.x  $vf5, $vf31, $vf3z\n"
        "vaddaw.x  $ACC, $vf0, $vf0w\n"
        "vmsuba.x  $ACC, $vf31, $vf4\n"
        "vmsubay.x $ACC, $vf31, $vf4y\n"
        "vsqrt     $Q, $vf5x\n"
        "vmsubz.x  $vf6, $vf31, $vf4z\n"
        :
        : "r"(first), "r"(second)
        : "$8", "$9", "$10", "$11", "$12", "$13", "$15");
}

/**
 * @brief Finish vu0_decode_short_quaternion_pair and store both rotations.
 * @param first 16-byte aligned destination of the first rotation.
 * @param second 16-byte aligned destination of the second rotation.
 * @see vu0_decode_short_quaternion_pair.
 */
static inline void vu0_store_decoded_quaternion_pair(void* first, void* second)
{
    asm __volatile__(
        "vwaitq\n"
        "vmulq.w   $vf1, $vf0, $Q\n"
        "vnop\n"
        "vsqrt     $Q, $vf6x\n"
        "sqc2      $vf1, 0(%0)\n"
        "vwaitq\n"
        "vmulq.w   $vf2, $vf0, $Q\n"
        "sqc2      $vf2, 0(%1)\n"
        :
        : "r"(first), "r"(second)
        : "memory");
}

/**
 * @brief vu0_store_decoded_quaternion_pair with one more vnop before the second square root, as the
 *        extrapolating branches have it.
 * @param first 16-byte aligned destination of the first rotation.
 * @param second 16-byte aligned destination of the second rotation.
 * @see vu0_decode_short_quaternion_pair.
 */
static inline void vu0_store_decoded_quaternion_pair_padded(void* first, void* second)
{
    asm __volatile__(
        "vwaitq\n"
        "vmulq.w   $vf1, $vf0, $Q\n"
        "vnop\n"
        "vnop\n"
        "vsqrt     $Q, $vf6x\n"
        "sqc2      $vf1, 0(%0)\n"
        "vwaitq\n"
        "vmulq.w   $vf2, $vf0, $Q\n"
        "sqc2      $vf2, 0(%1)\n"
        :
        : "r"(first), "r"(second)
        : "memory");
}

/**
 * @brief Finish vu0_decode_short_quaternion_pair and store the first rotation minus the second.
 * @param out 16-byte aligned destination.
 * @see vu0_decode_short_quaternion_pair.
 */
static inline void vu0_store_decoded_quaternion_difference(void* out)
{
    asm __volatile__(
        "vwaitq\n"
        "vmulq.w   $vf1, $vf0, $Q\n"
        "vnop\n"
        "vsqrt     $Q, $vf6x\n"
        "vwaitq\n"
        "vmulq.w   $vf2, $vf0, $Q\n"
        "vsub.xyzw $vf1, $vf1, $vf2\n"
        "sqc2      $vf1, 0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Finish the first rotation of vu0_decode_short_quaternion_pair, store it and start the second square root.
 * @param out 16-byte aligned destination of the first rotation.
 * @see vu0_decode_short_quaternion_pair; LibPooledQuaternionTrack's sample_once in Lib (0x4AD860).
 */
static inline void vu0_store_decoded_quaternion_first(void* out)
{
    asm __volatile__(
        "vwaitq\n"
        "vmulq.w   $vf1, $vf0, $Q\n"
        "vnop\n"
        "vnop\n"
        "vsqrt     $Q, $vf6x\n"
        "sqc2      $vf1, 0(%0)\n"
        :
        : "r"(out)
        : "memory");
}

/**
 * @brief Finish the second rotation of vu0_decode_short_quaternion_pair, leaving it in vf2.
 * @see vu0_store_decoded_quaternion_first.
 */
static inline void vu0_finish_decoded_quaternion_second()
{
    asm __volatile__(
        "vwaitq\n"
        "vmulq.w   $vf2, $vf0, $Q\n");
}

/**
 * @brief Store the second rotation vu0_finish_decoded_quaternion_second left in vf2.
 * @param out 16-byte aligned destination.
 * @see vu0_finish_decoded_quaternion_second.
 */
static inline void vu0_store_decoded_quaternion_second(void* out)
{
    asm __volatile__("sqc2 $vf2, 0(%0)" : : "r"(out) : "memory");
}

/**
 * @brief Seed VU0's random number register R from a word.
 * @param seed Seed word, moved into vf31 first.
 * @see VRINIT and VRGET in the EE Core Instruction Set Manual (VU0 macro mode); lib's VIF0 channel constructor
 *      (0x4D9AF0).
 */
static inline void vu0_random_seed(u32 seed)
{
    asm __volatile__(
        "qmtc2.ni  %0, $vf31\n"
        "vrinit    $R, $vf31x\n"
        "vrget.x   $vf31, $R\n"
        :
        : "r"(seed));
}

/**
 * @brief Step VU0's random number register R and read it as a float.
 * @return Random value from 1 up to 2.
 * @see VRNEXT in the EE Core Instruction Set Manual (VU0 macro mode); Lib's particle scripts (func_00445950,
 *      func_0049ED80) jitter their vectors with it.
 */
static inline float vu0_random_next()
{
    float value;
    asm __volatile__(
        "vrnext.x  $vf31, $R\n"
        "qmfc2.i   %0, $vf31\n"
        : "=r"(value));
    return value;
}

/**
 * @brief Save vf1-vf31 to a 31-quadword block.
 * @param registers Aligned block of 31 quadwords.
 * @see Lib's LibVu0StateGuard (the particle colliders at 0x43BEA0 / 0x43C0C0 keep VU0 state around their callbacks).
 */
static inline void vu0_save_registers(void* registers)
{
    asm __volatile__(
        "sqc2 $vf1, 0x0(%0)\n"
        "sqc2 $vf2, 0x10(%0)\n"
        "sqc2 $vf3, 0x20(%0)\n"
        "sqc2 $vf4, 0x30(%0)\n"
        "sqc2 $vf5, 0x40(%0)\n"
        "sqc2 $vf6, 0x50(%0)\n"
        "sqc2 $vf7, 0x60(%0)\n"
        "sqc2 $vf8, 0x70(%0)\n"
        "sqc2 $vf9, 0x80(%0)\n"
        "sqc2 $vf10, 0x90(%0)\n"
        "sqc2 $vf11, 0xA0(%0)\n"
        "sqc2 $vf12, 0xB0(%0)\n"
        "sqc2 $vf13, 0xC0(%0)\n"
        "sqc2 $vf14, 0xD0(%0)\n"
        "sqc2 $vf15, 0xE0(%0)\n"
        "sqc2 $vf16, 0xF0(%0)\n"
        "sqc2 $vf17, 0x100(%0)\n"
        "sqc2 $vf18, 0x110(%0)\n"
        "sqc2 $vf19, 0x120(%0)\n"
        "sqc2 $vf20, 0x130(%0)\n"
        "sqc2 $vf21, 0x140(%0)\n"
        "sqc2 $vf22, 0x150(%0)\n"
        "sqc2 $vf23, 0x160(%0)\n"
        "sqc2 $vf24, 0x170(%0)\n"
        "sqc2 $vf25, 0x180(%0)\n"
        "sqc2 $vf26, 0x190(%0)\n"
        "sqc2 $vf27, 0x1A0(%0)\n"
        "sqc2 $vf28, 0x1B0(%0)\n"
        "sqc2 $vf29, 0x1C0(%0)\n"
        "sqc2 $vf30, 0x1D0(%0)\n"
        "sqc2 $vf31, 0x1E0(%0)\n"
        :
        : "r"(registers)
        : "memory");
}

/**
 * @brief Load vf1-vf31 back from a block vu0_save_registers filled.
 * @param registers Aligned block of 31 quadwords.
 * @see Lib's LibVu0StateGuard (the particle colliders at 0x43BEA0 / 0x43C0C0 keep VU0 state around their callbacks).
 */
static inline void vu0_restore_registers(const void* registers)
{
    asm __volatile__(
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf2, 0x10(%0)\n"
        "lqc2 $vf3, 0x20(%0)\n"
        "lqc2 $vf4, 0x30(%0)\n"
        "lqc2 $vf5, 0x40(%0)\n"
        "lqc2 $vf6, 0x50(%0)\n"
        "lqc2 $vf7, 0x60(%0)\n"
        "lqc2 $vf8, 0x70(%0)\n"
        "lqc2 $vf9, 0x80(%0)\n"
        "lqc2 $vf10, 0x90(%0)\n"
        "lqc2 $vf11, 0xA0(%0)\n"
        "lqc2 $vf12, 0xB0(%0)\n"
        "lqc2 $vf13, 0xC0(%0)\n"
        "lqc2 $vf14, 0xD0(%0)\n"
        "lqc2 $vf15, 0xE0(%0)\n"
        "lqc2 $vf16, 0xF0(%0)\n"
        "lqc2 $vf17, 0x100(%0)\n"
        "lqc2 $vf18, 0x110(%0)\n"
        "lqc2 $vf19, 0x120(%0)\n"
        "lqc2 $vf20, 0x130(%0)\n"
        "lqc2 $vf21, 0x140(%0)\n"
        "lqc2 $vf22, 0x150(%0)\n"
        "lqc2 $vf23, 0x160(%0)\n"
        "lqc2 $vf24, 0x170(%0)\n"
        "lqc2 $vf25, 0x180(%0)\n"
        "lqc2 $vf26, 0x190(%0)\n"
        "lqc2 $vf27, 0x1A0(%0)\n"
        "lqc2 $vf28, 0x1B0(%0)\n"
        "lqc2 $vf29, 0x1C0(%0)\n"
        "lqc2 $vf30, 0x1D0(%0)\n"
        "lqc2 $vf31, 0x1E0(%0)\n"
        :
        : "r"(registers)
        : "memory");
}

/**
 * @brief Save vf5 and vf26-vf31 (the registers a particle pass keeps live) to a seven-quadword block.
 * @param registers Aligned block of seven quadwords.
 * @see Lib's particle ground test at 0x441530, which calls back into the ground in the middle of a pass.
 */
static inline void vu0_save_particle_registers(void* registers)
{
    asm __volatile__(
        "sqc2 $vf5, 0x0(%0)\n"
        "sqc2 $vf26, 0x10(%0)\n"
        "sqc2 $vf27, 0x20(%0)\n"
        "sqc2 $vf28, 0x30(%0)\n"
        "sqc2 $vf29, 0x40(%0)\n"
        "sqc2 $vf30, 0x50(%0)\n"
        "sqc2 $vf31, 0x60(%0)\n"
        :
        : "r"(registers)
        : "memory");
}

/**
 * @brief Load vf5 and vf26-vf31 back from a block vu0_save_particle_registers filled.
 * @param registers Aligned block of seven quadwords.
 * @see Lib's particle ground test at 0x441530, which calls back into the ground in the middle of a pass.
 */
static inline void vu0_restore_particle_registers(const void* registers)
{
    asm __volatile__(
        "lqc2 $vf5, 0x0(%0)\n"
        "lqc2 $vf26, 0x10(%0)\n"
        "lqc2 $vf27, 0x20(%0)\n"
        "lqc2 $vf28, 0x30(%0)\n"
        "lqc2 $vf29, 0x40(%0)\n"
        "lqc2 $vf30, 0x50(%0)\n"
        "lqc2 $vf31, 0x60(%0)\n"
        :
        : "r"(registers)
        : "memory");
}

#endif
