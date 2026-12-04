#ifndef SO3_OVERLAYS_LIB_TRANSFORM_H
#define SO3_OVERLAYS_LIB_TRANSFORM_H

#include "types.h"
#include "main/dma_queue.h"
#include "gs.h"
#include "ee.h"
#include "main/microcode_loader.h"
#include "main/main.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/display_manager.h"

#ifdef __cplusplus
class LibTransform;
#else
typedef struct LibTransform LibTransform;
#endif

#ifdef __cplusplus

/** Bits of LibTransformOwner::draw_flags. */
enum
{
    /** Don't draw the object. */
    LIB_DRAW_HIDDEN = 0x0001,

    /** Keep the object under the camera: its x and z follow the camera's position every update. */
    LIB_DRAW_FOLLOW_CAMERA = 0x0004,

    /** Set by a level-selection controller on the objects outside its active level. */
    LIB_DRAW_FLAG_0008 = 0x0008,

    LIB_DRAW_FLAG_0010 = 0x0010,

    /** Test the transform chain's combined unk200 factor every update and set LIB_DRAW_FLAG_0040 below one half. */
    LIB_DRAW_FLAG_0020 = 0x0020,

    LIB_DRAW_FLAG_0040 = 0x0040,

    /** Turn the object with the camera about x, y or z. */
    LIB_DRAW_FACE_CAMERA_X = 0x0080,
    LIB_DRAW_FACE_CAMERA_Y = 0x0100,
    LIB_DRAW_FACE_CAMERA_Z = 0x0200,

    LIB_DRAW_FLAG_0400 = 0x0400
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Copy one aligned 16-byte value.
 * @param output Destination value.
 * @param input Source value.
 */
void func_00479090(void* output, const void* input);

/**
 * @brief Set the inherited transform dirty flag.
 * @param object Transform receiver.
 * @param value Dirty flag to store.
 */
void lib_transform_set_dirty(void* object, u8 value);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** Display manager whose current camera objects face by default. */
extern LibDisplayManager* g_display_manager;

/**
 * @brief Multiply the transform's unk200 factor by its parents', climbing parent_transform while bit 0x200 of unk20c
 * is set.
 * @param transform Transform to start from.
 * @return The combined factor.
 */
extern "C" float func_004DA0F0(LibTransform* transform);

/**
 * @brief Invert the transform's transposed matrix into its inverse transform.
 * @param transform Transform whose transposed_transform is up to date.
 */
extern "C" void func_004D9E70(LibTransform* transform);

/**
 * @brief Copy a complete local vector.
 * @param output Destination vector.
 * @param input Source vector.
 */
extern "C" void func_004DA040(LibVector4* output, const LibVector4* input);

/**
 * @brief Return the transform's 16-bit state value.
 * @param object Transform owner.
 * @return Stored state value.
 */
extern "C" u16 func_004DA2B0(const LibTransform* object);

/**
 * @brief Extract the transform's translation column.
 * @param object Transform owner.
 * @return Translation coordinates with homogeneous component one.
 */
extern "C" FieldVec4B func_004DA6F0(const LibTransform* object);

/**
 * @brief Store the local scalar and update its threshold flag.
 * @param object Transform receiver.
 * @param value Local scalar value.
 */
extern "C" void func_004DA050(LibTransform* object, float value);

/**
 * @brief Rebuild the offset matrix from the stored translation, quaternion and scale.
 * @param object Transform whose offset matrix is updated.
 */
extern "C" void lib_rebuild_offset_transform(LibTransform* object);

/**
 * @brief Mark each transform in the parent chain dirty.
 * @param object First transform, or null.
 */
extern "C" void lib_invalidate_transform_chain(LibTransform* object);

/**
 * @brief Turn the joints above a transform so that it reaches toward a target (cyclic coordinate descent).
 * @param end Transform at the end of the chain.
 * @param target Target point, in the same space as the base transforms.
 * @param links Most parent joints to turn per iteration.
 * @param iterations Most passes over the chain.
 * @param include_root Nonzero to also turn the chain's root.
 * @param weight Fraction of each joint's full correction to apply.
 */
extern "C" void lib_solve_ik_chain(LibTransform* end, const LibVector4* target, s32 links, s32 iterations, s32 include_root,
                                   float weight);

/** Transform with local vectors, a cached matrix, and a parent link. */
class LibTransform : public LibTransformOwner
{
public:
    /** @brief Initialize the object and its transform state. */
    LibTransform();

    /** @brief Destroy the object. */
    virtual ~LibTransform();

    /**
     * @brief Read the additional local translation.
     * @return Stored translation vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_translation() const;

    /**
     * @brief Read the additional local rotation.
     * @return Stored quaternion in x, y, z, w order.
     */
    virtual const LibVector4* get_offset_rotation() const;

    /**
     * @brief Read the additional local scale.
     * @return Stored scale vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_scale() const;

    /**
     * @brief Copy local transform state and its inherited state.
     * @param source Transform to copy.
     */
    virtual void copy_offset_transform_state(const LibTransform* source);

    /** @brief Update transform state relative to the current camera. */
    virtual void update();

    /** @brief Update the cached transformation matrices. */
    virtual void update_transform_matrix();

    /**
     * @brief Read the cached combined transformation matrix.
     * @return Pointer to the stored matrix; this call does not update it.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /**
     * @brief Move a world-space position into the transform's local space.
     * @param world Position in world space.
     * @param local Receives the position in local space.
     */
    void to_local(const LibVector4* world, LibVector4* local);

    LibMatrix44Value transform;
    LibMatrix44Value base_transform;
    LibMatrix44Value offset_transform;
    LibMatrix44Value transposed_transform;
    LibMatrix44Value inverse_transform;
    LibVector4 offset_translation;
    LibVector4 offset_rotation;
    LibVector4 offset_scale;
    float unk200;
    float unk204;
    LibTransform* parent_transform;
    u16 unk20c;
    u8 unk20e_0 : 1;
    u8 unk20e_1 : 1;
    u8 unk20e_2 : 1;
    u8 unk20e_3 : 1;
    u8 unk20e_4 : 1;
    u8 unk20e_5_7 : 3;
    u8 unk20f;
};

/**
 * @brief Read the parent's combined matrix, updating the parent first if needed.
 * @param object Transform whose parent is read.
 * @return Parent's base transform, or null without a parent.
 */
static inline const LibMatrix44Value* lib_get_parent_matrix(LibTransform* object)
{
    if (object->parent_transform == 0)
    {
        return 0;
    }

    if (!object->parent_transform->matrix_ready)
    {
        object->parent_transform->update_transform_matrix();

        if (object->parent_transform->unk51)
        {
            object->transform_dirty = 1;
        }
    }

    return &object->parent_transform->base_transform;
}
#endif

#endif
