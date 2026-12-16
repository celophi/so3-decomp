#include "include_asm.h"
#include "overlays/1067-00/text_transform.h"
#include "vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/vector_inlines.h"

/** @brief Destroy the object. */
FieldClass15B270::~FieldClass15B270()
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
void FieldClass15B270::update_transform_matrix()
{
    u8 was_dirty = unk51;

    LibTransform::update_transform_matrix();

    if (was_dirty == 0 && unk51 == 1)
    {
        if (unk290_0)
        {
            apply_extra_matrix(this, &unk210);
        }

        if (unk290_1)
        {
            apply_extra_matrix(this, &unk250);
        }
    }
}

/**
 * @brief Build the second extra matrix's rotation from three angles and mark the transform dirty.
 * @param object Transform to update.
 * @param angles Angles in radians about x, y and z.
 */
extern "C" void func_002D68F0(FieldClass15B270* object, const float* angles)
{
    FieldVec4B quaternion;

    lib_quaternion_from_euler(&quaternion, angles);
    vu0_start_microprogram_720_vf5(&quaternion);
    matrix_row_vector(object->unk250, 3).x = 0.0f;
    matrix_row_vector(object->unk250, 3).y = 0.0f;
    matrix_row_vector(object->unk250, 3).z = 0.0f;
    matrix_row_vector(object->unk250, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&object->unk250);
    object->unk290_1 = 1;
    object->transform_dirty = 1;
}

/** @brief Initialize the transform and its two extra matrices. */
FieldClass15B270::FieldClass15B270()
{
    unk210.set_identity();
    unk250.set_identity();
    unk290_0 = 0;
    unk290_1 = 0;
    type_id = 0x4000;
}
