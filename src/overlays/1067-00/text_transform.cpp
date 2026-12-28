#include "include_asm.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"

/** @brief Destroy the object. */
FieldExtraMatrixTransform::~FieldExtraMatrixTransform()
{
}

/**
 * @brief Multiply a transform's combined and base matrices by an extra matrix.
 * @param object Transform to update.
 * @param extra Extra matrix.
 */
static inline void apply_extra_matrix(LibTransform* object, const LibMatrix44Value* extra)
{
    LibMatrix44Value* transform = &object->transform;

    vu0_multiply_matrix(transform, transform, extra);
    vu0_multiply_matrix_vf5_vf8(&object->base_transform);
}

/** @brief Update the object transformation, then apply the enabled extra matrices to the base and combined matrices. */
void FieldExtraMatrixTransform::update_transform_matrix()
{
    u8 was_dirty = matrix_changed;

    LibTransform::update_transform_matrix();

    if (was_dirty == 0 && matrix_changed == 1)
    {
        if (mirror_enabled)
        {
            apply_extra_matrix(this, &mirror_matrix);
        }

        if (look_enabled)
        {
            apply_extra_matrix(this, &look_rotation);
        }
    }
}

/**
 * @brief Build the second extra matrix's rotation from three angles and mark the transform dirty.
 * @param angles Angles in radians about x, y and z.
 */
void FieldExtraMatrixTransform::set_look_rotation(const float* angles)
{
    FieldVec4B quaternion;

    lib_quaternion_from_euler(&quaternion, angles);
    vu0_start_microprogram_720_vf5(&quaternion);
    matrix_row_vector(look_rotation, 3).x = 0.0f;
    matrix_row_vector(look_rotation, 3).y = 0.0f;
    matrix_row_vector(look_rotation, 3).z = 0.0f;
    matrix_row_vector(look_rotation, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&look_rotation);
    look_enabled = 1;
    transform_dirty = 1;
}

/** @brief Initialize the transform and its two extra matrices. */
FieldExtraMatrixTransform::FieldExtraMatrixTransform()
{
    mirror_matrix.set_identity();
    look_rotation.set_identity();
    mirror_enabled = 0;
    look_enabled = 0;
    type_id = 0x4000;
}
