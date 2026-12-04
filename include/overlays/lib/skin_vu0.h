#ifndef SO3_OVERLAYS_LIB_SKIN_VU0_H
#define SO3_OVERLAYS_LIB_SKIN_VU0_H

/**
 * @brief Load the model's inverse root matrix into vf28-vf31 for the skinning microprogram at 0x898.
 * @param matrix 16-byte aligned matrix.
 * @see Lib's skinning matrix builder at 0x4ABAC0.
 */
static inline void vu0_skin_load_root(const void* matrix)
{
    asm __volatile__(
        "lqc2       $vf28, 0x0(%0)\n"
        "lqc2       $vf29, 0x10(%0)\n"
        "lqc2       $vf30, 0x20(%0)\n"
        "lqc2       $vf31, 0x30(%0)\n"
        :
        : "r"(matrix)
        : "memory");
}

/**
 * @brief Load a bone's matrix into vf9-vf12 and its bind matrix into vf13-vf16.
 * @param bone 16-byte aligned bone matrix.
 * @param bind 16-byte aligned bind matrix.
 * @see vu0_skin_load_root.
 */
static inline void vu0_skin_load_bone(const void* bone, const void* bind)
{
    asm __volatile__(
        "lqc2       $vf9, 0x0(%0)\n"
        "lqc2       $vf10, 0x10(%0)\n"
        "lqc2       $vf11, 0x20(%0)\n"
        "lqc2       $vf12, 0x30(%0)\n"
        "lqc2       $vf13, 0x0(%1)\n"
        "lqc2       $vf14, 0x10(%1)\n"
        "lqc2       $vf15, 0x20(%1)\n"
        "lqc2       $vf16, 0x30(%1)\n"
        :
        : "r"(bone), "r"(bind)
        : "memory");
}

/**
 * @brief Start the skinning microprogram at 0x898 on the loaded bone.
 * @see vu0_skin_load_bone.
 */
static inline void vu0_skin_start(void)
{
    asm __volatile__(
        "nop\n"
        "vcallms    0x898\n");
}

/**
 * @brief Wait for the previous bone's result and store vf1-vf4, with the wait's flags discarded.
 * @param output 16-byte aligned destination matrix.
 * @see vu0_skin_start.
 */
static inline void vu0_skin_store_previous(void* output)
{
    asm __volatile__(
        "cfc2.i     $0, $vi0\n"
        "sqc2       $vf1, 0x0(%0)\n"
        "sqc2       $vf2, 0x10(%0)\n"
        "sqc2       $vf3, 0x20(%0)\n"
        "sqc2       $vf4, 0x30(%0)\n"
        :
        : "r"(output)
        : "memory");
}

/**
 * @brief Wait for the last bone's result and store vf1-vf4.
 * @param output 16-byte aligned destination matrix.
 * @see vu0_skin_start.
 */
static inline void vu0_skin_store_last(void* output)
{
    asm __volatile__(
        "cfc2.i     $9, $vi0\n"
        "sqc2       $vf1, 0x0(%0)\n"
        "sqc2       $vf2, 0x10(%0)\n"
        "sqc2       $vf3, 0x20(%0)\n"
        "sqc2       $vf4, 0x30(%0)\n"
        :
        : "r"(output)
        : "$9", "memory");
}

/**
 * @brief Load a vertex position into vf5 for the vertex skinning microprograms.
 * @param position 16-byte aligned position.
 * @see Sony's EE/VU manual (https://docs.alexrp.com/mips/ee_vu.pdf); LibClass177A80::func_slot10 in Lib.
 */
static inline void vu0_skin_vertex_load_position(const void* position)
{
    asm __volatile__("lqc2 $vf5, 0x0(%0)" : : "r"(position) : "memory");
}

/**
 * @brief Load a vertex value into vf6 for the vertex skinning microprograms.
 * @param value 16-byte aligned value.
 * @see vu0_skin_vertex_load_position.
 */
static inline void vu0_skin_vertex_load_value(const void* value)
{
    asm __volatile__("lqc2 $vf6, 0x0(%0)" : : "r"(value) : "memory");
}

/**
 * @brief Load the position after the given one into vf5.
 * @param position 16-byte aligned position before the one loaded.
 * @see vu0_skin_vertex_load_position.
 */
static inline void vu0_skin_vertex_load_next_position(const void* position)
{
    asm __volatile__("lqc2 $vf5, 0x10(%0)" : : "r"(position) : "memory");
}

/**
 * @brief Load the value after the given one into vf6.
 * @param value 16-byte aligned value before the one loaded.
 * @see vu0_skin_vertex_load_value.
 */
static inline void vu0_skin_vertex_load_next_value(const void* value)
{
    asm __volatile__("lqc2 $vf6, 0x10(%0)" : : "r"(value) : "memory");
}

/**
 * @brief Put a vertex's first bone in vi1.
 * @param bone Bone index.
 * @see vu0_skin_vertex_load_position.
 */
static inline void vu0_skin_vertex_set_bone(u32 bone)
{
    asm __volatile__("ctc2.ni %0, $vi1" : : "r"(bone));
}

/**
 * @brief Wait for the running microprogram, then put the next vertex's first bone in vi1.
 * @param bone Bone index.
 * @see vu0_skin_vertex_load_position.
 */
static inline void vu0_skin_vertex_wait_set_bone(u32 bone)
{
    asm __volatile__("ctc2.i %0, $vi1" : : "r"(bone));
}

/**
 * @brief Start the one-bone microprogram at 0x0.
 * @see vu0_skin_vertex_load_position.
 */
static inline void vu0_skin_vertex_run_one(void)
{
    asm __volatile__("vcallms 0x0");
}

/**
 * @brief vu0_skin_vertex_run_one after a nop.
 * @see vu0_skin_vertex_run_one.
 */
static inline void vu0_skin_vertex_run_one_after_nop(void)
{
    // TODO: The game has one nop here and two before its first one-bone call; it's probably part of the asm.
    asm __volatile__("nop\n"
                     "vcallms 0x0");
}

/**
 * @brief vu0_skin_vertex_run_one after two nops.
 * @see vu0_skin_vertex_run_one.
 */
static inline void vu0_skin_vertex_run_one_after_two_nops(void)
{
    asm __volatile__("nop\n"
                     "nop\n"
                     "vcallms 0x0");
}

/**
 * @brief Read the running microprogram's skinned value from vf31.
 * @return The value.
 * @see vu0_skin_vertex_load_position.
 */
static inline unsigned __int128 vu0_skin_vertex_read_value(void)
{
    unsigned __int128 value;
    asm __volatile__("qmfc2.i %0, $vf31" : "=r"(value));
    return value;
}

/**
 * @brief Store the skinned position from vf30.
 * @param position 16-byte aligned destination.
 * @see vu0_skin_vertex_load_position.
 */
static inline void vu0_skin_vertex_store_position(void* position)
{
    asm __volatile__("sqc2 $vf30, 0x0(%0)" : : "r"(position) : "memory");
}

/**
 * @brief Load a two-bone vertex (two weights, one extra bone) and start the microprogram at 0x58.
 *
 * The game moves the weights and bones through t0-t2, so I've hard-coded them.
 * @param position 16-byte aligned position.
 * @param value 16-byte aligned value.
 * @param weights The vertex's weights.
 * @param bone First bone index.
 * @param bones The vertex's extra bone indices.
 * @see vu0_skin_vertex_load_position.
 */
static inline void vu0_skin_vertex_start_two(const void* position, const void* value, const u32* weights, u32 bone,
                                             const u8* bones)
{
    asm __volatile__("lqc2 $vf5, 0x0(%0)\n"
                     "lqc2 $vf6, 0x0(%1)\n"
                     "lw $8, 0x0(%2)\n"
                     "ctc2.ni %3, $vi1\n"
                     "lw $9, 0x4(%2)\n"
                     "qmtc2.ni $8, $vf7\n"
                     "lb $10, 0x0(%4)\n"
                     "qmtc2.ni $9, $vf8\n"
                     "ctc2.ni $10, $vi2\n"
                     "nop\n"
                     "vcallms 0x58" : : "r"(position), "r"(value), "r"(weights), "r"(bone), "r"(bones)
                     : "$8", "$9", "$10", "memory");
}

/**
 * @brief Load a three-bone vertex (three weights, two extra bones) and start the microprogram at 0x108.
 *
 * The game moves the weights and bones through t0-t4, so I've hard-coded them.
 * @param position 16-byte aligned position.
 * @param value 16-byte aligned value.
 * @param weights The vertex's weights.
 * @param bone First bone index.
 * @param bones The vertex's extra bone indices.
 * @see vu0_skin_vertex_load_position.
 */
static inline void vu0_skin_vertex_start_three(const void* position, const void* value, const u32* weights, u32 bone,
                                               const u8* bones)
{
    asm __volatile__("lqc2 $vf5, 0x0(%0)\n"
                     "lqc2 $vf6, 0x0(%1)\n"
                     "lw $8, 0x0(%2)\n"
                     "ctc2.ni %3, $vi1\n"
                     "lw $9, 0x4(%2)\n"
                     "lb $10, 0x0(%4)\n"
                     "qmtc2.ni $8, $vf7\n"
                     "lb $11, 0x1(%4)\n"
                     "qmtc2.ni $9, $vf8\n"
                     "lw $12, 0x8(%2)\n"
                     "ctc2.ni $10, $vi2\n"
                     "ctc2.ni $11, $vi3\n"
                     "qmtc2.ni $12, $vf9\n"
                     "nop\n"
                     "vcallms 0x108" : : "r"(position), "r"(value), "r"(weights), "r"(bone), "r"(bones)
                     : "$8", "$9", "$10", "$11", "$12", "memory");
}

/**
 * @brief Load a four-bone vertex (four weights, three extra bones) and start the microprogram at 0x200.
 *
 * The game moves the weights and bones through t0-t6, so I've hard-coded them.
 * @param position 16-byte aligned position.
 * @param value 16-byte aligned value.
 * @param weights The vertex's weights.
 * @param bone First bone index.
 * @param bones The vertex's extra bone indices.
 * @see vu0_skin_vertex_load_position.
 */
static inline void vu0_skin_vertex_start_four(const void* position, const void* value, const u32* weights, u32 bone,
                                              const u8* bones)
{
    asm __volatile__("lqc2 $vf5, 0x0(%0)\n"
                     "lqc2 $vf6, 0x0(%1)\n"
                     "lw $8, 0x0(%2)\n"
                     "ctc2.ni %3, $vi1\n"
                     "lw $9, 0x4(%2)\n"
                     "lb $10, 0x0(%4)\n"
                     "qmtc2.ni $8, $vf7\n"
                     "lw $12, 0x8(%2)\n"
                     "qmtc2.ni $9, $vf8\n"
                     "lw $11, 0xC(%2)\n"
                     "ctc2.ni $10, $vi2\n"
                     "lb $13, 0x1(%4)\n"
                     "qmtc2.ni $12, $vf9\n"
                     "lb $14, 0x2(%4)\n"
                     "qmtc2.ni $11, $vf10\n"
                     "ctc2.ni $13, $vi3\n"
                     "ctc2.ni $14, $vi4\n"
                     "nop\n"
                     "vcallms 0x200" : : "r"(position), "r"(value), "r"(weights), "r"(bone), "r"(bones)
                     : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "memory");
}

/**
 * @brief Read the previous vertex's value, store its position, and start the two-bone microprogram on the vertex
 *        after the given one.
 *
 * The game moves the weights and bones through t0-t2, so I've hard-coded them.
 * @param bone The next vertex's first bone index.
 * @param position 16-byte aligned previous position; the next one follows it.
 * @param value 16-byte aligned previous value; the next one follows it.
 * @param weights The next vertex's weights.
 * @param bones The next vertex's extra bone indices.
 * @return The previous vertex's skinned value.
 * @see vu0_skin_vertex_start_two.
 */
static inline unsigned __int128 vu0_skin_vertex_restart_two(u32 bone, void* position, const void* value,
                                                            const u32* weights, const u8* bones)
{
    unsigned __int128 result;
    asm __volatile__("ctc2.i %1, $vi1\n"
                     "lqc2 $vf5, 0x10(%2)\n"
                     "lqc2 $vf6, 0x10(%3)\n"
                     "lw $8, 0x0(%4)\n"
                     "lw $9, 0x4(%4)\n"
                     "lb $10, 0x0(%5)\n"
                     "qmtc2.ni $8, $vf7\n"
                     "qmtc2.ni $9, $vf8\n"
                     "ctc2.ni $10, $vi2\n"
                     "qmfc2.i %0, $vf31\n"
                     "sqc2 $vf30, 0x0(%2)\n"
                     "nop\n"
                     "vcallms 0x58" : "=r"(result) : "r"(bone), "r"(position), "r"(value), "r"(weights), "r"(bones)
                     : "$8", "$9", "$10", "memory");
    return result;
}

/**
 * @brief vu0_skin_vertex_restart_two for a three-bone vertex (microprogram 0x108).
 *
 * The game moves the weights and bones through t0-t4, so I've hard-coded them.
 * @param bone The next vertex's first bone index.
 * @param position 16-byte aligned previous position; the next one follows it.
 * @param value 16-byte aligned previous value; the next one follows it.
 * @param weights The next vertex's weights.
 * @param bones The next vertex's extra bone indices.
 * @return The previous vertex's skinned value.
 * @see vu0_skin_vertex_start_three.
 */
static inline unsigned __int128 vu0_skin_vertex_restart_three(u32 bone, void* position, const void* value,
                                                              const u32* weights, const u8* bones)
{
    unsigned __int128 result;
    asm __volatile__("ctc2.i %1, $vi1\n"
                     "lqc2 $vf5, 0x10(%2)\n"
                     "lqc2 $vf6, 0x10(%3)\n"
                     "lw $8, 0x0(%4)\n"
                     "lw $9, 0x4(%4)\n"
                     "lb $10, 0x0(%5)\n"
                     "qmtc2.ni $8, $vf7\n"
                     "lb $11, 0x1(%5)\n"
                     "qmtc2.ni $9, $vf8\n"
                     "lw $12, 0x8(%4)\n"
                     "ctc2.ni $10, $vi2\n"
                     "ctc2.ni $11, $vi3\n"
                     "qmtc2.ni $12, $vf9\n"
                     "qmfc2.i %0, $vf31\n"
                     "sqc2 $vf30, 0x0(%2)\n"
                     "nop\n"
                     "vcallms 0x108" : "=r"(result) : "r"(bone), "r"(position), "r"(value), "r"(weights), "r"(bones)
                     : "$8", "$9", "$10", "$11", "$12", "memory");
    return result;
}

/**
 * @brief vu0_skin_vertex_restart_two for a four-bone vertex (microprogram 0x200).
 *
 * The game moves the weights and bones through t0-t6, so I've hard-coded them.
 * @param bone The next vertex's first bone index.
 * @param position 16-byte aligned previous position; the next one follows it.
 * @param value 16-byte aligned previous value; the next one follows it.
 * @param weights The next vertex's weights.
 * @param bones The next vertex's extra bone indices.
 * @return The previous vertex's skinned value.
 * @see vu0_skin_vertex_start_four.
 */
static inline unsigned __int128 vu0_skin_vertex_restart_four(u32 bone, void* position, const void* value,
                                                             const u32* weights, const u8* bones)
{
    unsigned __int128 result;
    asm __volatile__("ctc2.i %1, $vi1\n"
                     "lqc2 $vf5, 0x10(%2)\n"
                     "lqc2 $vf6, 0x10(%3)\n"
                     "lw $8, 0x0(%4)\n"
                     "lw $9, 0x4(%4)\n"
                     "lb $10, 0x0(%5)\n"
                     "qmtc2.ni $8, $vf7\n"
                     "lw $12, 0x8(%4)\n"
                     "qmtc2.ni $9, $vf8\n"
                     "lw $11, 0xC(%4)\n"
                     "ctc2.ni $10, $vi2\n"
                     "lb $13, 0x1(%5)\n"
                     "qmtc2.ni $12, $vf9\n"
                     "lb $14, 0x2(%5)\n"
                     "qmtc2.ni $11, $vf10\n"
                     "ctc2.ni $13, $vi3\n"
                     "ctc2.ni $14, $vi4\n"
                     "qmfc2.i %0, $vf31\n"
                     "sqc2 $vf30, 0x0(%2)\n"
                     "nop\n"
                     "vcallms 0x200" : "=r"(result) : "r"(bone), "r"(position), "r"(value), "r"(weights), "r"(bones)
                     : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "memory");
    return result;
}

#endif
