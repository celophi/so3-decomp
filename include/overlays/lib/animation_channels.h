#ifndef SO3_OVERLAYS_LIB_ANIMATION_CHANNELS_H
#define SO3_OVERLAYS_LIB_ANIMATION_CHANNELS_H

#include "types.h"
#include "main/decode.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/animation.h"

#ifdef __cplusplus
extern "C" {

/**
 * @brief Read a target's translation, rotation and scale from its animation channels.
 *
 * A whole-vector channel wins; otherwise up to three per-axis channels fill the components in order, and
 * per-axis rotation angles are converted to a quaternion.
 * @param object Animation object.
 * @param target Bound target to update.
 */
void lib_animation_read_channel_pose(LibAnimation* object, LibAnimationTarget* target);

/**
 * @brief Apply every eligible animation entry at a frame through func_004BD4F0.
 * @param object Animation object.
 * @param frame Requested frame; a negative frame leaves the animation marked as restarting.
 * @param mode Nonzero to stop at the first entry that returns a nonzero status.
 * @return Status of the last applied entry, or 0 when the animation has no entries.
 */
s32 func_004B43C0(LibAnimation* object, float frame, s32 mode);

/**
 * @brief Apply every entry of one target at a frame, when the animation belongs to the current scene.
 * @param object Animation object.
 * @param target Target whose entries to apply.
 * @param frame Requested frame; a negative frame leaves the animation marked as restarting.
 * @param mode Nonzero to stop at the first entry that returns a nonzero status.
 * @return Status of the last applied entry, or 0 when nothing was applied.
 */
s32 func_004B46E0(LibAnimation* object, LibAnimationTarget* target, float frame, s32 mode);

/**
 * @brief Return the floating-point value 0.
 * @param object Receiver or first argument; unused.
 * @return 0.0f.
 */
/**
 * @brief Return the floating-point value 0.
 * @param object Receiver or first argument; unused.
 * @return 0.0f.
 */

/** Return the fixed value 0. */
s32 func_004B3D60(void* object);

/** Return the fixed value 0. */
s32 func_004B3D70(void* object);
    /**
     * @brief Set a morph target's weight, clamped to its shape's range, and mark its owner when it becomes active.
     * @param target Morph target.
     * @param weight New weight.
     */
    void lib_morph_target_set_weight(LibMorphTarget* target, float weight);
}

extern LibLightList* g_light_list;

/**
 * The packed colours some animation entry types write over LibBlendTarget's floats.
 * TODO: Replace with the real target class once it's identified.
 */
struct LibBlendColorTarget
{
    u8 unk00[0x28C];
    u32 unk28c;
    u32 unk290;
    u8 unk294[4];
    u32 unk298;
};

/**
 * Render channel sub-target with four blend weights and a state that func_004B4840 updates.
 * TODO: Replace with the real class (a LibClass1779F0 subclass) once it's identified.
 */
struct LibBlendChannelWeights
{
    u8 unk00[0x18];
    u8 unk18;
    u8 unk19[0x27];
    FieldVec4A weights;
    s32 state;
};
#endif

#endif
