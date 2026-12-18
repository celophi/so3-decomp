#include "include_asm.h"
#include "overlays/1067-00/hit_effects.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/grid_effect.h"

struct FieldNameEntry
{
    u8 unk00[0x0C];
    s16 name_index;
    u8 unk0E[0x12];
};

struct FieldNameGroup
{
    u8 unk00[2];
    s16 count;
    u8 unk04[4];
    const u8* names;
};

struct FieldNameOwner
{
    /**
     * @brief Find a record whose name matches the receiver's name.
     * @param group_ptr Pointer to the record group.
     * @return Matching record, or null if none matches.
     */
    FieldNameEntry* func_002CB9D0(FieldNameGroup** group_ptr);

    u8 unk00[0x4C4];
    char name[1];
};

struct FieldFlags1C
{
    /**
     * @brief Set flag bits in the word at offset 0x1C.
     * @param flags Bits to set.
     */
    void func_002CB5B0(u32 flags);

    u8 pad[0x1C];
    u32 flags;
};

/** Named actor with vtable D_15A6B0 in main data. Partial. */
class FieldClass15A6B0 : public FieldNamedActorBase
{
public:
    /** @brief Destroy the actor. */
    virtual ~FieldClass15A6B0();

    LibMatrix44Value unk4e0;
    FieldActor* unk520;
    LibTransform* unk524;
};

/**
 * @brief Bind a named actor to a transform: keep the transform's matrix relative to the current object, copy its
 * position, rotation and scale, detach it from its parent, then run the actor's bind handler and apply the mask.
 * @param object Actor to bind.
 * @param current Current field object, whose transform the relative matrix is taken against.
 * @param transform Transform to bind.
 * @param name Actor name, up to 16 characters.
 * @param first Passed to the bind handler.
 * @param duration Unused.
 * @param mask Setting mask.
 * @return One when bound, or zero without a transform or a record matching the name.
 */
s32 func_002CABC0(FieldClass15A6B0* object, FieldActor* current, LibTransform* transform, const char* name,
                             float first, float duration, u32 mask)
{
    strncpy_guess(object->unk4c4, name, 0x10);
    object->unk4c4[16] = 0;
    object->unk520 = current;
    object->unk524 = transform;
    FieldNameGroup** group = reinterpret_cast<FieldNameGroup**>(current->shape_channel);
    FieldNameEntry* record = reinterpret_cast<FieldNameOwner*>(object)->func_002CB9D0(group);

    if (transform == 0 || record == 0)
    {
        return 0;
    }

    LibMatrix44Value inverse;
    vu0_start_microprogram_2d0_vf1_vf4(static_cast<LibTransform*>(current->transform)->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&inverse);
    vu0_multiply_matrix_output_first(&object->unk4e0, lib_get_parent_matrix(transform), &inverse);
    object->position.x = matrix_row_vector(transform->base_transform, 0).w;
    object->position.y = matrix_row_vector(transform->base_transform, 1).w;
    object->position.z = matrix_row_vector(transform->base_transform, 2).w;
    // TODO: The game stores w twice; my guess is a translation helper that sets it, followed by an explicit w.
    object->position.w = 1.0f;
    object->position.w = 1.0f;
    lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&object->rotation), transform->get_transform_matrix());
    lib_normalize_quaternion(reinterpret_cast<FieldVec4B*>(&object->rotation));
    object->scale = *reinterpret_cast<const FieldVec4A*>(&transform->scale);
    transform->parent_transform = 0;
    transform->update_transform_matrix();
    object->bind_source(transform, record, *group, first);
    reinterpret_cast<FieldStateCB100*>(object)->func_002CB100(mask);
    return 1;
}

/** Partial FieldParticleEffect object with vtable D_1565A0 in main data, tracked by g_field_class_1565a0. */
class FieldClass1565A0 : public FieldParticleEffect
{
public:
    /** @brief Use key 4. */
    FieldClass1565A0()
    {
        key = 4;
    }

    /** @brief Clear g_field_class_1565a0 if it refers to this object, then destroy the object. */
    virtual ~FieldClass1565A0();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** Partial FieldParticleEffect object with vtable D_1563C0 in main data, tracked by g_field_class_1563c0. */
class FieldClass1563C0 : public FieldParticleEffect
{
public:
    /** @brief Use key 5. */
    FieldClass1563C0()
    {
        key = 5;
    }

    /** @brief Clear g_field_class_1563c0 if it refers to this object, then destroy the object. */
    virtual ~FieldClass1563C0();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** Partial FieldParticleEffect object with vtable D_155F30 in main data, tracked by g_field_class_155f30. */
class FieldClass155F30 : public FieldParticleEffect
{
public:
    /** @brief Use key 6. */
    FieldClass155F30()
    {
        key = 6;
    }

    /** @brief Clear g_field_class_155f30 if it refers to this object, then destroy the object. */
    virtual ~FieldClass155F30();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 3.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    /** @brief Run the base update. */
    virtual void update();
};

/** Partial field object with vtable D_155D60 in main data, holding an image object and a hit box transform. */
class FieldClass155D60 : public FieldController
{
public:
    /** @brief Start with no image object, offset 0x18 at 3 and box extents of 100000. */
    FieldClass155D60();

    /** @brief Release the image object and clear the held-object pointer if it refers to this object. */
    virtual ~FieldClass155D60();

    u8 unk20[0x240];
};

/**
 * @brief Create and register the field's singleton effect objects that don't exist yet.
 * @return Always one.
 */
s32 create_singleton_effects(void)
{
    if (g_field_class_1565a0 == 0)
    {
        FieldClass1565A0* object = new FieldClass1565A0;

        if (object != 0)
        {
            g_field_class_1565a0 = object;
            static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(object, -1);
        }
    }

    if (g_field_class_1563c0 == 0)
    {
        FieldClass1563C0* object = new FieldClass1563C0;

        if (object != 0)
        {
            g_field_class_1563c0 = object;
            static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(object, -1);
        }
    }

    if (g_spark_effect == 0)
    {
        FieldSparkEffect* object = new FieldSparkEffect;

        if (object != 0)
        {
            g_spark_effect = object;
            static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(object, -1);
        }
    }

    if (g_field_class_155f30 == 0)
    {
        FieldClass155F30* object = new FieldClass155F30;

        if (object != 0)
        {
            g_field_class_155f30 = object;
            static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(object, -1);
        }
    }

    if (D_001B645C == 0)
    {
        FieldClass155D60* object = new FieldClass155D60;

        if (object != 0)
        {
            D_001B645C = reinterpret_cast<FieldHeldObject20*>(object);
            g_field_context_ref->context->context_loaders->append_node(object, -1);
        }
    }

    return 1;
}

void FieldStateCB100::func_002CB100(u32 mask)
{
    this->mask = mask;

    if (mask & 1)
    {
        unk4b5_2 = 0;
    }

    if (mask & 2)
    {
        unk4b5_0 = 0;
    }

    if (mask & 4)
    {
        unk4b5_5 = 1;
    }

    if (mask & 0x10)
    {
        unk4b5_6 = 1;
    }

    if (mask & 0x100)
    {
        unk4b6_2 = 1;
    }
}

/** @brief Set flag bit 4 and clear the owner's actor ID. */
inline FieldClass155810::FieldClass155810()
{
    reinterpret_cast<FieldFlags1C*>(this)->func_002CB5B0(0x10);
    unk270 = -1;
}

// TODO: The game calls the base constructor out of line for the sound but inlines its whole chain for the echo; only
// bottom-up inlining gives me both.
#pragma push
#pragma inline_bottom_up on
void FieldNamedActorBase::func_002CB1D0(const FieldVec4A* position, float strength)
{
    if (strength < 50000.0f)
    {
        return;
    }

    if (unk4d5 >= 4)
    {
        return;
    }

    FieldClass155810* sound = new (0) FieldClass155810;

    if (sound == 0)
    {
        return;
    }

    strength = strength >= 450000.0f ? 449999.0f : strength;

    u32 step = (u32)((strength - 50000.0f) / 100000.0f);
    u32 id;

    if (unk4c0 & 0x40)
    {
        if (step > 1)
        {
            id = step + 0x254;
        }
        else
        {
            id = step + 0x258;
        }
    }
    else
    {
        id = step + 0x254;
    }

    s32 volume = (s32)(1e-5f * (64.0f * (strength - 50000.0f - 100000.0f * step))) + 0x3F;

    if (volume > 0x7F)
    {
        volume = 0x7F;
    }

    sound->place_sound(-1, position, id, volume, 0, 0);
    sound->unk270 = object_id;
    reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(sound, -1);
    unk4d5++;

    if (unk4c0 & 0x20)
    {
        FieldClass152740* echo = new (0) FieldClass152740;

        if (echo != 0)
        {
            echo->place_sound(-1, position, step + 0x1E0, volume, 0, 0);
            reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->append_node(echo, -1);
        }
    }
}
#pragma pop

void FieldFlags1C::func_002CB5B0(u32 flags)
{ this->flags |= flags; }

/**
 * @brief Read a vector's length through the VU0 helper.
 * @param vector Vector to measure.
 * @return Length of its x, y and z.
 */
static inline float vector_length(const FieldVec4A* vector)
{
    FieldVec4A length;

    vu0_length_xyz(&length, vector);
    return length.x;
}

/**
 * @brief Play the hit sound, then start the spark and dust effects for a strong enough hit.
 * @param position Hit position.
 * @param vector Hit vector.
 */
void FieldNamedActorBase::func_0023D390(const FieldVec4A* position, const FieldVec4A* vector)
{
    float strength = vector_length(vector);
    func_002CB1D0(position, strength);

    if (g_field_class_1565a0)
    {
        s32 count = (s32)(1e-5f * strength);

        if (count > 0)
        {
            if (count > 12)
            {
                count = 12;
            }

            FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(vector);
            direction.w = 1.0f;
            func_004CF640(&direction.x);

            const FieldVec4A& centre = reinterpret_cast<const FieldVec4A&>(unk44c[0x14]);
            FieldVec4B offset;
            offset.x = position->x - centre.x;
            offset.y = position->y - centre.y;
            offset.z = position->z - centre.z;
            offset.w = 1.0f;
            func_004CF640(&offset.x);

            vu0_add_scaled_xyz_output_last(&direction, &offset, &direction, 0.25f);

            if (count > 8)
            {
                count = 8;
            }

            static_cast<FieldParticleEffect*>(g_field_class_1565a0)
                ->scatter_cells(position, &reinterpret_cast<const FieldVec4A&>(direction), count, (unk4c0 & 0x20) ? true : false);
        }
    }

    if (g_field_class_1563c0)
    {
        s32 count = (s32)(5e-6f * strength);

        if (count == 0 && !(strength <= 75000.0f))
        {
            count = 1;
        }

        if (count > 0)
        {
            FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(vector);
            direction.w = 1.0f;
            func_004CF640(&direction.x);

            const FieldVec4A& centre = reinterpret_cast<const FieldVec4A&>(unk44c[0x14]);
            FieldVec4B offset;
            offset.x = position->x - centre.x;
            offset.y = position->y - centre.y;
            offset.z = position->z - centre.z;
            offset.w = 1.0f;
            func_004CF640(&offset.x);

            direction.x += offset.x;
            direction.y = 0.0f;
            direction.z += offset.z;
            // TODO: Writing w back keeps the game's reload and store of it; probably an element-wise copy originally.
            direction.w = direction.w;

            offset.set(*reinterpret_cast<const FieldVec4B*>(position));
            offset.y -= 12.0f;

            if (count > 6)
            {
                count = 6;
            }

            static_cast<FieldParticleEffect*>(g_field_class_1563c0)->launch_cells(&offset, &direction, count);
        }
    }
}

FieldNameEntry* FieldNameOwner::func_002CB9D0(FieldNameGroup** group_ptr)
{
    FieldNameEntry* entry;
    FieldNameGroup* group = *group_ptr;
    entry = (FieldNameEntry*)((u8*)group + 0x30);
    char buffer[17];

    for (s32 index = 0; index < group->count; index++, entry++)
    {
        const char* source = (const char*)(group->names + entry->name_index * 0x14 + 4);
        strncpy_guess(buffer, source, 16);
        buffer[16] = 0;

        if (strcmp(buffer, name) == 0)
        {
            return entry;
        }
    }

    return 0;
}
