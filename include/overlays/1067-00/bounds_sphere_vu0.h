#ifndef SO3_OVERLAYS_1067_00_BOUNDS_SPHERE_VU0_H
#define SO3_OVERLAYS_1067_00_BOUNDS_SPHERE_VU0_H

/**
 * @brief Store the sphere around a box: its centre in x, y and z and the length of its scaled half diagonal in w.
 * @param sphere Aligned vector receiving the sphere.
 * @param min Aligned box minimum.
 * @param max Aligned box maximum.
 * @param scale Aligned vector whose x scales the sum and difference of the corners (0.5 for the centre).
 * @see vrsqrt in Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); FieldBoxBounds::set_box in 1067-00.
 */
static inline void vu0_bounds_sphere(void* sphere, const void* min, const void* max, const void* scale)
{
    asm __volatile__(
        "lqc2       $vf27, 0x0(%0)\n"
        "lqc2       $vf28, 0x0(%1)\n"
        "lqc2       $vf29, 0x0(%2)\n"
        "vadd.xyz   $vf31, $vf29, $vf28\n"
        "vsub.xyz   $vf30, $vf29, $vf28\n"
        "vmulx.xyz  $vf31, $vf31, $vf27x\n"
        "vmulx.xyz  $vf30, $vf30, $vf27x\n"
        "vmul.xyz   $vf28, $vf30, $vf30\n"
        "vmulax.w   $ACC, $vf0, $vf28x\n"
        "vmadday.w  $ACC, $vf0, $vf28y\n"
        "vmaddz.w   $vf29, $vf0, $vf28z\n"
        "vrsqrt     $Q, $vf0w, $vf29w\n"
        "vwaitq\n"
        "vmulq.w    $vf31, $vf29, $Q\n"
        "sqc2       $vf31, 0x0(%3)\n"
        :
        : "r"(scale), "r"(min), "r"(max), "r"(sphere)
        : "memory");
}

#endif
