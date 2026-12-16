#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_delta.h"

/**
 * @brief Divide all four components of a vector by a scalar.
 * @param left Vector to scale.
 * @param right Divisor.
 * @return The scaled vector.
 */
static inline FieldVec4B operator/(const FieldVec4B& left, float right)
{
    FieldVec4B result(left);
    float inverse = 1.0f / right;
    result.x *= inverse;
    result.y *= inverse;
    result.z *= inverse;
    result.w *= inverse;
    return result;
}

/**
 * @brief Apply a shake offset to the field camera, its follow target and the scene lights.
 * @param object Shake effect holding the current offset.
 */
extern "C" void func_002307D0(FieldClass152E90* object)
{
    ResidentContext*& root = g_field_context_ref->context;
    FieldClass152410* camera = static_cast<FieldClass152410*>(root->unk14);
    FieldClass150D00* follow = &camera->unk250;
    FieldVec4B value;
    FieldVec4B light;
    value = reinterpret_cast<const FieldVec4B&>(object->unk30) * 0.2f;
    camera->unk30.unk40 = reinterpret_cast<FieldVec4A&>(value);
    const FieldVec4B& follow_position = reinterpret_cast<const FieldVec4B&>(follow->unk30);
    value = reinterpret_cast<const FieldVec4B&>(camera->unk30.unk30) - follow_position;
    value = reinterpret_cast<const FieldVec4B&>(object->unk30) * 0.4f *
            (40.0f + field_vector_length(reinterpret_cast<const FieldVec4A&>(value))) / 40.0f;
    follow->unk40 = reinterpret_cast<FieldVec4A&>(value);
    light = reinterpret_cast<const FieldVec4B&>(object->unk30) * -0.2f;
    ResidentContext*& context = g_field_context_ref->context;

    if (context->unk08 && context->unk08->current_object)
    {
        static_cast<LibTransform*>(context->unk08->current_object->unk80)
            ->set_translation_vector(reinterpret_cast<LibVector4*>(&light));
    }

    FieldClass14FE30* scene = static_cast<FieldClass14FE30*>(g_field_context_ref->context->unk04);

    if (scene)
    {
        scene->unkA0.set_translation_vector(reinterpret_cast<LibVector4*>(&light));
    }

    object->unk60 = light.y;
}

/**
 * @brief Ramp the strength in (or fade it out and release the object once it reaches zero), pick a new random
 *        offset scaled by the strength every four time units, and drift the second vector towards it.
 */
void FieldClass152E90::update()
{
    float strength;

    if (unk4c != 0.0f && !(unk50 < unk4c))
    {
        unk44 -= 0.1f * g_frame_ticks;

        if (unk44 <= 0.0f)
        {
            lib_object_detach_owner(this);
            func_001DD7B0();
            return;
        }

        strength = unk44;
    }
    else
    {
        unk50 += g_frame_ticks;

        if (unk54 == 0.0f)
        {
            strength = unk44;
        }
        else if (!(unk58 < unk54))
        {
            strength = unk44;
        }
        else
        {
            unk58 += g_frame_ticks;
            strength = unk48 + (unk44 - unk48) * unk58 / unk54;
        }
    }

    unk40 -= unk5c * g_frame_ticks;

    if (unk40 <= 0.0f)
    {
        s32 seed = field_random();
        FieldVec4B target;
        target.x = 0.075f * ((seed & 0xFF) % 20 - 10) * strength;
        target.y = 0.075f * ((seed >> 8 & 0xFF) % 20 - 10) * strength;
        target.z = 0.075f * ((seed >> 16 & 0xFF) % 20 - 10) * strength;
        target -= reinterpret_cast<const FieldVec4B&>(unk30);
        reinterpret_cast<FieldVec4B&>(unk20) = target * (1.0f / (unk40 = 4.0f));
    }

    reinterpret_cast<FieldVec4B&>(unk30) += reinterpret_cast<const FieldVec4B&>(unk20) * unk5c * g_frame_ticks;
    unk30.w = 1.0f;
    func_002307D0(this);
}

/** @brief Clear the second vector, run one last step, then add this object to the resident queue. */
void FieldClass152E90::func_001DD7B0()
{
    unk30 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_002307D0(this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Keep the first value as the previous one, clear the object's state, then set four new values.
 * @param object Object to update.
 * @param first First value.
 * @param second Second value.
 * @param third Third value.
 * @param fourth Fourth value.
 */
extern "C" void func_00230EB0(FieldClass152E90* object, float first, float second, float third, float fourth)
{
    object->unk48 = object->unk44;
    object->reset();
    object->unk44 = first;
    object->unk4c = second;
    object->unk54 = third;
    object->unk5c = fourth;
}

/** @brief Destroy the object. */
FieldClass152E90::~FieldClass152E90()
{
}

/** @brief Clear the queued object's state. */
FieldClass152E90::FieldClass152E90()
{
    unk18 = 5;
    reset();
}
