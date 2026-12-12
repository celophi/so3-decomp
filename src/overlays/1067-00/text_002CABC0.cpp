#include "include_asm.h"
#include "overlays/1067-00/text_002CABC0.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_class_155780.h"
#include "overlays/1067-00/field_class_153400.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix_vu0.h"
#include "vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/field_class_1553b0.h"
#include "overlays/1067-00/text_00272360.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_0027E520.h"
#include "overlays/1067-00/text_0027D380.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "main/sound.h"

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
    u8 unk00[0x4C4];
    char name[1];
};

struct FieldFlags1C
{
    u8 pad[0x1C];
    u32 flags;
};

/** Named actor with vtable D_15A6B0 in main data. Partial. */
class FieldClass15A6B0 : public FieldClass15AC40
{
public:
    /** @brief Destroy the actor. */
    virtual ~FieldClass15A6B0();

    LibMatrix44Value unk4e0;
    FieldClass152430* unk520;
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
extern "C" s32 func_002CABC0(FieldClass15A6B0* object, FieldClass152430* current, LibTransform* transform, const char* name,
                             float first, float duration, u32 mask)
{
    strncpy_guess(object->unk4c4, name, 0x10);
    object->unk4c4[16] = 0;
    object->unk520 = current;
    object->unk524 = transform;
    FieldNameGroup** group = reinterpret_cast<FieldNameGroup**>(current->unkA8);
    FieldNameEntry* record = func_002CB9D0(reinterpret_cast<FieldNameOwner*>(object), group);

    if (transform == 0 || record == 0)
    {
        return 0;
    }

    LibMatrix44Value inverse;
    vu0_start_microprogram_2d0_vf1_vf4(static_cast<LibTransform*>(current->unk80)->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&inverse);
    vu0_multiply_matrix_output_first(&object->unk4e0, lib_get_parent_matrix(transform), &inverse);
    object->unk20.x = matrix_row_vector(transform->base_transform, 0).w;
    object->unk20.y = matrix_row_vector(transform->base_transform, 1).w;
    object->unk20.z = matrix_row_vector(transform->base_transform, 2).w;
    // TODO: The game stores w twice; my guess is a translation helper that sets it, followed by an explicit w.
    object->unk20.w = 1.0f;
    object->unk20.w = 1.0f;
    lib_matrix_to_quaternion(reinterpret_cast<FieldVec4B*>(&object->unk30), transform->get_transform_matrix());
    lib_normalize_quaternion(reinterpret_cast<FieldVec4B*>(&object->unk30));
    object->unk40 = *reinterpret_cast<const FieldVec4A*>(&transform->scale);
    transform->parent_transform = 0;
    transform->update_transform_matrix();
    object->func_002485B0(transform, record, *group, first);
    func_002CB100(reinterpret_cast<FieldStateCB100*>(object), mask);
    return 1;
}

/** Partial FieldClass154E20 object with vtable D_1565A0 in main data, tracked by g_field_class_1565a0. */
class FieldClass1565A0 : public FieldClass154E20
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

/** Partial FieldClass154E20 object with vtable D_1563C0 in main data, tracked by g_field_class_1563c0. */
class FieldClass1563C0 : public FieldClass154E20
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

/** Partial FieldClass154E20 object with vtable D_156C40 in main data. */
class FieldClass156C40 : public FieldClass154E20
{
public:
    /** @brief Use key 3 and clear the word at 0x28. */
    FieldClass156C40()
    {
        key = 3;
        unk28 = 0;
    }

    virtual ~FieldClass156C40()
    {
    }

    /** @brief Run the base update, then slot 0x20 while bit 2 is set. */
    virtual void update();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
     * @param target Linked image model.
     */
    virtual void func_slot1c(LibObject1751A0* target);

    /** @brief Do nothing. */
    virtual void func_slot20();

    /** @brief Create the grid for this object. */
    virtual void func_slot30();

    u32 unk28;
};

/** Partial FieldClass156C40 with vtable D_155F70 in main data, tracked by D_001B6454. */
class FieldClass155F70 : public FieldClass156C40
{
public:
    /** @brief Clear D_001B6454 if it refers to this object, then destroy the object. */
    virtual ~FieldClass155F70();

    /** @brief Run the FieldClass156C40 update. */
    virtual void update();
};

/** Partial FieldClass154E20 object with vtable D_155F30 in main data, tracked by g_field_class_155f30. */
class FieldClass155F30 : public FieldClass154E20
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
class FieldClass155D60 : public FieldClass1553B0
{
public:
    /** @brief Start with no image object, offset 0x18 at 3 and box extents of 100000. */
    FieldClass155D60();

    /** @brief Release the image object and clear the held-object pointer if it refers to this object. */
    virtual ~FieldClass155D60();

    u8 unk20[0x240];
};

extern "C" void* D_001B6454;

/**
 * @brief Create and register the field's singleton effect objects that don't exist yet.
 * @return Always one.
 */
s32 func_002CAE30(void)
{
    if (g_field_class_1565a0 == 0)
    {
        FieldClass1565A0* object = new FieldClass1565A0;

        if (object != 0)
        {
            g_field_class_1565a0 = object;
            static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(object, -1);
        }
    }

    if (g_field_class_1563c0 == 0)
    {
        FieldClass1563C0* object = new FieldClass1563C0;

        if (object != 0)
        {
            g_field_class_1563c0 = object;
            static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(object, -1);
        }
    }

    if (D_001B6454 == 0)
    {
        FieldClass155F70* object = new FieldClass155F70;

        if (object != 0)
        {
            D_001B6454 = object;
            static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(object, -1);
        }
    }

    if (g_field_class_155f30 == 0)
    {
        FieldClass155F30* object = new FieldClass155F30;

        if (object != 0)
        {
            g_field_class_155f30 = object;
            static_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->append_node(object, -1);
        }
    }

    if (D_001B645C == 0)
    {
        FieldClass155D60* object = new FieldClass155D60;

        if (object != 0)
        {
            D_001B645C = reinterpret_cast<FieldHeldObject20*>(object);
            g_field_context_ref->context->unk4c->append_node(object, -1);
        }
    }

    return 1;
}

void func_002CB100(FieldStateCB100* object, u32 mask)
{
    object->mask = mask;

    if (mask & 1)
    {
        object->unk4b5_2 = 0;
    }

    if (mask & 2)
    {
        object->unk4b5_0 = 0;
    }

    if (mask & 4)
    {
        object->unk4b5_5 = 1;
    }

    if (mask & 0x10)
    {
        object->unk4b5_6 = 1;
    }

    if (mask & 0x100)
    {
        object->unk4b6_2 = 1;
    }
}

extern "C" void func_002CB5B0(FieldFlags1C* object, u32 flags);

/** @brief Point offset 0x50 at the embedded Lib object. */
inline FieldClass152740::FieldClass152740()
{
    unk50 = &unk60;
}

/** @brief Set flag bit 4 and clear the owner's actor ID. */
inline FieldClass155810::FieldClass155810()
{
    func_002CB5B0(reinterpret_cast<FieldFlags1C*>(this), 0x10);
    unk270 = -1;
}

// TODO: The game calls the base constructor out of line for the sound but inlines its whole chain for the echo; only
// bottom-up inlining gives me both.
#pragma push
#pragma inline_bottom_up on
extern "C" void func_002CB1D0(FieldClass15AC40* actor, const FieldVec4A* position, float strength)
{
    if (strength < 50000.0f)
    {
        return;
    }

    if (actor->unk4d5 >= 4)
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

    if (actor->unk4c0 & 0x40)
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

    func_0027A9D0(sound, -1, position, id, volume, 0, 0);
    sound->unk270 = actor->unk70;
    reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    actor->unk4d5++;

    if (actor->unk4c0 & 0x20)
    {
        FieldClass152740* echo = new (0) FieldClass152740;

        if (echo != 0)
        {
            func_0027A9D0(echo, -1, position, step + 0x1E0, volume, 0, 0);
            reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(echo, -1);
        }
    }
}
#pragma pop

extern "C" void func_002CB5B0(FieldFlags1C* object, u32 flags) { object->flags |= flags; }


extern "C" void func_0027F3E0(void* effects, const FieldVec4B* origin, const FieldVec4B* direction, s32 count);

extern "C" void func_0027FF50(void* effects, const FieldVec4A* origin, const FieldVec4B* direction, s32 count, bool flag);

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
void FieldClass15AC40::func_0023D390(const FieldVec4A* position, const FieldVec4A* vector)
{
    float strength = vector_length(vector);
    func_002CB1D0(this, position, strength);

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

            func_0027FF50(g_field_class_1565a0, position, &direction, count, (unk4c0 & 0x20) ? true : false);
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

            func_0027F3E0(g_field_class_1563c0, &offset, &direction, count);
        }
    }
}

FieldNameEntry* func_002CB9D0(FieldNameOwner* object, FieldNameGroup** group_ptr)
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

        if (strcmp(buffer, object->name) == 0)
        {
            return entry;
        }
    }

    return 0;
}

s32 FieldClass15ACF0::get_default_list_kind()
{
    return 9;
}

void FieldClass15ACF0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

u32 func_002CBAE0()
{
    return ((resident_get_resource_size(g_resource_archive, 0xD7E) + 0x7FF) & ~0x7FF)
        + ((resident_get_resource_size(g_resource_archive, 0xD7F) + 0x7FF) & ~0x7FF);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_002CABC0", update__16FieldClass15ACF0Fv);

void FieldClass15AD20::func_001DDB30(void* arg)
{
    done = 1;
}

void FieldClass15ACF0::func_001DDB30(void* arg)
{
    stop_requested = 1;
}

FieldClass15ACF0::~FieldClass15ACF0()
{
}

/**
 * @brief Stop the field music unless it is already the battle's track or the flags keep it.
 * @param track Battle music track.
 * @param flags Battle flags.
 */
static inline void fade_field_music(s16 track, u32 flags)
{
    ResidentContextObject58* music = g_field_context_ref->context->unk58;

    if (music->unk1b4 != -1 && track != music->unk1b4 && !(flags & 0x200))
    {
        func_0027CB50(reinterpret_cast<FieldClass1557B0*>(music), -1, 180, 0);
    }
}

/**
 * @brief Set up a battle start: reset the field's effects, pick the battle resources and fade the field music.
 * @param position Unused.
 * @param id Battle id.
 * @param formation Enemy formation.
 * @param level Battle level.
 * @param flags Battle flags; bit 9 keeps the field music playing.
 */
FieldClass15ACF0::FieldClass15ACF0(const LibVector4* position, s32 id, u8 formation, s32 level, u32 flags)
{
    receiver.done = false;
    this->id = id;
    this->formation = formation;
    this->level = level;
    this->flags = flags;
    unk39_0 = false;
    stop_requested = false;
    resources_missing = false;
    unk39_3 = false;
    unk20 = 0;
    unk34 = 0;
    unk30 = 0;

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 5)
    {
        context->wait_skip_count = 5;
    }

    g_field_context_ref->context->unkdd.unk4 = 1;
    ResidentContextB0* info = &g_field_context_ref->context->unkb0;

    if (info->unk02 != -1)
    {
        reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->func_00217AD0(0, 0, 0);
    }

    s32 i;
    FieldClass1516A0* field = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);

    for (i = 0; i < 8; i++)
    {
        if (field->effects.objects[i])
        {
            field->effects.objects[i]->func_001DD7B0();
            field->effects.objects[i] = 0;
        }
    }

    if (field->unk5c4)
    {
        field->unk5c4->func_001DD7B0();
        field->unk5c4 = 0;
    }

    FieldClass150DB0* saved = new FieldClass150DB0;
    saved->context74 = g_field_context_ref->context->unk74;
    FieldBattleResourcePreloader* preloader =
        static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->unk1c);

    if (!preloader)
    {
        resources_missing = true;
    }
    else
    {
        preloader->set_resource_selection(id, level, formation, preloader->unk7d5, preloader->include_optional_resource);

        if (preloader->current_request > 0 && !preloader->requests->buffer_address())
        {
            resources_missing = true;
        }
        else
        {
            receiver.done = true;
        }
    }

    func_0027C180(g_field_context_ref->context->unk58, 100.0f, 10.0f);
    s16 track = g_field_context_ref->context->unka8 == -1 ? 0x37 : g_field_context_ref->context->unka8;
    ResidentContextObject58* music = g_field_context_ref->context->unk58;

    switch (info->unk00)
    {
    case -2:
        fade_field_music(track, flags);
        music->unk1bc = -1;
        break;
    case -1:
        if (music->unk1b4 >= 0)
        {
            resident_sound_flush_command_18(g_sound);
        }

        music->unk1b8 = music->unk1b4;
        fade_field_music(track, flags);
        break;
    default:
        music->unk1bc = info->unk00;
        fade_field_music(track, flags);
        break;
    }
}
