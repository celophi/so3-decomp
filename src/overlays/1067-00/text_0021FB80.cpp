#include "include_asm.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/field_class_152600.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_0022B490.h"
#include "overlays/1067-00/text_002764D0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_001E6C50.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "overlays/1067-00/field_delta.h"

// TODO: The transitions inline all six Lib base destructors, and so does the unit's ~LibTransformOwner copy.
#pragma inline_depth(6)




typedef struct FieldContextIndex228E0
{
    u8 unk00[0xB8];
    s32 index;
} FieldContextIndex228E0;

struct FieldObject228E0
{
    u8 unk00[0x5C8];
    u8 state;
};

struct FieldObject224E50
{
    u8 unk00[0x14];
    u32 unk14[8];
};

struct FieldObject22CC0
{
    u8 unk00[0x204];
    u32 flags;
};

struct FieldLinked22EF0
{
    u8 unk00[8];
    u8 flags;
};

struct FieldObject22EF0 : public FieldClass150EB0
{
    u8 unk3c0[0x294];
    FieldLinked22EF0* unk654;
};

typedef struct FieldContext10Object22CC0
{
    u8 unk00[0x24];
    u32 value;
} FieldContext10Object22CC0;

typedef struct FieldContext22CC0
{
    u8 unk00[0x10];
    FieldContext10Object22CC0* unk10;
    u8 unk14[0x28];
    struct FieldClass150060* unk3C;
} FieldContext22CC0;


typedef struct FieldOwner29310
{
    u8 unk00[0x5C4];
    void* linked;
} FieldOwner29310;

typedef struct FieldContext29310
{
    u8 unk00[0x38];
    FieldOwner29310* owner;
} FieldContext29310;

extern "C" s32 func_00202310(void* object);

extern "C" void func_4CEE30(float* vector);

extern "C" void func_42AEC0(LibModel* model);

extern "C" void func_42B000(LibModel* model);

/** Partial FieldListObject subclass with vtable D_152320 in main data. */
class FieldClass152320 : public FieldListObject
{
public:
    virtual ~FieldClass152320();

    /**
     * @brief Report this object's default list kind.
     * @return Always 14.
     */
    virtual s32 get_default_list_kind();

    /** @brief Reapply the models' draw setup once while the owner allows it, then clear the request. */
    virtual void update();

    LibModel* models[4];
    FieldClass150F90* owner;
    s8 count;
    u8 pending : 1;
    u8 four_registers : 1;
    u8 unk29_2_7 : 6;
    u8 unk2a[2];
};

FieldClass152320::~FieldClass152320()
{
}

s32 FieldClass152320::get_default_list_kind()
{
    return 14;
}

void FieldClass152320::update()
{
    if (pending && (owner->unk8c_5 ? false : true))
    {
        for (s32 i = 0; i < count; i++)
        {
            if (four_registers)
            {
                func_42AEC0(models[i]);
            }
            else
            {
                func_42B000(models[i]);
            }
        }
    }

    pending = 0;
}

/**
 * @brief Play the owner's stored motion at the given speed, then copy the motion index to the owner.
 * @param arg Pointer to the playback speed.
 */
void FieldClass152340::func_001DDB30(void* arg)
{
    FieldClass152350* actor = owner;
    FieldClass1502E0* motion = actor->unk3a0;

    if (unk0a != -1)
    {
        u16 flags = 4;

        if (unk0c_0)
        {
            flags |= 3;
        }

        float speed = *static_cast<float*>(arg);
        motion->func_001E8E00((unk08 << 16) | actor->unk3ac, flags, speed, speed, 0.0f, 1.0f, -1.0f);
    }

    owner->unk6d0 = unk0a;
}

/**
 * @brief Raise the movement state to 2 (from 0) or 3 once the speed reaches 0.3, unless the actor is held.
 * @param state Movement state word.
 */
void FieldClass152350::func_00203500(s32* state)
{
    if (unk3bb_2)
    {
        return;
    }

    if (*state == 0)
    {
        if (!(unk564 < 0.3f))
        {
            *state = 2;
        }
    }
    else if (!(unk564 < 0.3f))
    {
        *state = 3;
    }
}

/**
 * @brief Run the base handler, then give both attached models the actor's blend mode and color modulation.
 * @param arg Argument passed to the base handler.
 */
void FieldClass152350::func_00204EC0(void* arg)
{
    FieldClass152F00::func_00204EC0(arg);

    LibClass1788B0** models = unk5f0;

    for (s32 i = 0; i < 2; i++)
    {
        if (models[i])
        {
            models[i]->set_blend_mode(unk88);
            models[i]->LibColorModel::set_color_modulation(0, reinterpret_cast<const LibVector4*>(&unk50));
        }
    }
}

/**
 * @brief Set the object's unk50 w to one, then run its slot 0x34 handler with no argument.
 * @param object Field object to reset.
 */
extern "C" void func_0021FE90(FieldClass150F90* object)
{
    object->unk50.w = 1.0f;
    object->func_00204EC0(0);
}

/**
 * @brief Apply the enable state to the scene, re-arming the actor's effect when enabled; the two attached
 * models stay hidden either way.
 * @param enable Whether the actor's scene is enabled.
 */
void FieldClass152350::func_002042A0(u8 enable)
{
    if (!unk7c)
    {
        return;
    }

    if (!enable)
    {
        FieldClass152F00::func_002042A0(enable);
    }
    else if (!unk6d2_6)
    {
        func_00220150(unk6d2_7);
    }

    LibClass1788B0** models = unk5f0;

    for (s32 i = 0; i < 2; i++)
    {
        if (models[i])
        {
            models[i]->draw_flags |= LIB_DRAW_HIDDEN;
        }
    }
}

/**
 * @brief Apply the enable setting, then refresh the attached models and list.
 * @param actor Receiver whose state is updated.
 * @param enable True to enable the receiver.
 * @param update Nonzero to store the setting on the receiver.
 */
extern "C" void func_0021FFA0(FieldClass152350* actor, bool enable, s32 update)
{
    func_00232100(reinterpret_cast<FieldObject2320D0*>(actor), enable, update);

    if (enable)
    {
        if (!actor->unk6d2_6)
        {
            actor->func_00220150(actor->unk6d2_7);
        }

        if (actor->unk7c)
        {
            for (LibTransformOwner* entry = static_cast<LibTransformOwner*>(
                     lib_find_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), 0));
                 entry != 0;
                 entry = static_cast<LibTransformOwner*>(
                     lib_find_next_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), entry)))
            {
                if (entry->type_id == 0x120)
                {
                    entry->draw_flags |= LIB_DRAW_HIDDEN;
                }
            }
        }

        if (actor->unk548)
        {
            static_cast<FieldClass150F90*>(actor->unk548)->func_002042A0(0);
        }
    }
    else if (actor->unk6d2_6)
    {
        actor->unk6d2_6 = 0;
        actor->unk6d2_4 = actor->unk6d2_7;
    }

    LibClass1788B0** models = actor->unk5f0;

    for (s32 i = 0; i < 2; i++)
    {
        if (models[i])
        {
            models[i]->draw_flags |= LIB_DRAW_HIDDEN;
        }
    }
}

void func_00220150(void* object, s32 flag)
{
    FieldObject220150* state = static_cast<FieldObject220150*>(object);

    if (state->unk6D3_2 == 0)
    {
        state->unk6D2_6 = 1;
        state->unk6D2_7 = flag;
        state->value = 5.0f;
    }
}

/**
 * @brief Knock the actor back: store the target and duration, reset its state and motion, and play the hit sound.
 * @param actor Actor to knock back.
 * @param position Knock-back target.
 * @param duration Knock-back duration.
 */
extern "C" void func_002201B0(FieldClass152350* actor, const FieldVec4A* position, float duration)
{
    actor->unk610 = *position;
    actor->unk608 = duration;
    actor->unk3b4 = 0xFF;
    actor->unk1f0 = 0.0f;

    if (actor->unk384)
    {
        actor->unk384->func_001DD730();
    }

    actor->func_00202580();
    actor->unk3a0->func_001E8E00(actor->unk3ac | 0x320000, 0, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f);
    FieldClass1502E0* motion = actor->unk3a0;
    motion->unk94 = -2;
    motion->unk88 = 0;
    FieldClass155690* sound = new (0) FieldClass155690;

    if (sound)
    {
        func_0027A550(reinterpret_cast<FieldState2A550*>(sound), -1, reinterpret_cast<const FieldSource2A550*>(actor), 0,
                      (g_field_context_ref->context->update_count & 1) + 0x148, 0x7F, 0, 0);
        reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
    }
}

/**
 * @brief Test whether the object may act now: the base test passes and the field has a current object.
 * @return True when it may.
 */
bool FieldClass152350::func_00204420()
{
    if (!FieldClass152F00::func_00204420())
    {
        return false;
    }

    return g_field_context_ref->context->unk08->current_object ? true : false;
}

/**
 * @brief Check whether the actor may act on the field action button now.
 * @param actor Field actor.
 * @param confirm Nonzero to only check the conditions; zero also needs the button and calls func_001E95B0.
 * @return 1 when allowed (or func_001E95B0's result), otherwise 0. A pending one-shot block is cleared and
 * returns 0.
 */
extern "C" s32 func_00220630(FieldClass152350* actor, s32 confirm)
{
    if (actor->unk6d3_1 && !confirm)
    {
        actor->unk6d3_1 = false;
        return 0;
    }

    ResidentContext* context = g_field_context_ref->context;
    ResidentContextObject38* flags = context->unk38;
    ResidentContext08* loader = context->unk08;

    if (!loader)
    {
        return 1;
    }

    if (!loader->current_object)
    {
        return 1;
    }

    if (!(static_cast<FieldClass154C10*>(loader->current_object)->unk1e0 & 0x1000))
    {
        FieldOwner24E860* target = reinterpret_cast<FieldOwner24E860*>(loader->unke0);

        if (!target)
        {
            return 0;
        }

        if (!func_0024E830(target))
        {
            return 0;
        }
    }

    if (g_field_context_ref->context->unkde_4)
    {
        return 0;
    }

    if (!func_00217600(flags, 0x4E9) && !func_00217600(flags, 0x80F) && !func_00217600(flags, 0x810))
    {
        return 0;
    }

    if (confirm)
    {
        return 1;
    }

    if (func_002B0BC0(reinterpret_cast<FieldFlagOwner2B0BC0*>(g_field_context_ref->context)) ||
        g_field_context_ref->context->unkde_3 ||
        // TODO: The 0xFFFF does nothing to a u16, but without it the button bits load after the mask. I think the
        // original read the held buttons through a macro.
        !(reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[4] &
          (g_field_context_ref->unk04->unk06 & 0xFFFF)))
    {
        return 0;
    }

    return func_001E95B0(0);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002207F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00220DB0);

FieldVector2624* func_00221430(FieldVector2624* vector, float first, float second, float third, float fourth)
{
    vector->x = first;
    vector->y = second;
    vector->z = third;
    vector->w = fourth;
    return vector;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00221450);

extern "C" u8 D_001B6288;

extern "C" u8 D_001B628C;

/**
 * @brief Pass the actor's display offset and a packet word built from its key to the field display.
 * @param actor Actor receiver.
 */
extern "C" void func_00227090(FieldClass152430* actor);

static inline bool object_list_end(const FieldClass150060* list, const FieldClass150060* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

static inline FieldVec4A difference(const FieldVec4A& first, const FieldVec4A& second)
{
    FieldVec4A result = first;
    result.x -= second.x;
    result.y -= second.y;
    result.z -= second.z;
    return result;
}

static inline float planar_length(FieldVec4A offset)
{
    float squared = offset.x * offset.x + offset.z * offset.z;
    return ee_sqrt_in_place(squared);
}

/**
 * @brief Find the first live actor touching the player and fire its contact handler.
 * @param player Player actor.
 * @return 1 when an actor was touched, otherwise 0.
 */
extern "C" s32 func_00221A70(FieldClass152350* player)
{
    FieldClass150060* list = reinterpret_cast<FieldClass150060*>(g_field_context_ref->context->unk04);

    if (*reinterpret_cast<s32*>(reinterpret_cast<u8*>(list) + 0xC) == 1)
    {
        return 0;
    }

    FieldClass150060* link = list;

    for (;;)
    {
        link = link->unk08;

        if (!link)
        {
            break;
        }

        if (object_list_end(list, link))
        {
            break;
        }

        FieldClass152430* actor = static_cast<FieldClass152430*>(link);
        u32 flags = actor->unk78;

        if (!(flags & 0x2) || (flags & 0x10))
        {
            continue;
        }

        if (!actor->func_00204420() || !(actor->unk90 <= -2.0f) || !actor->unk200)
        {
            continue;
        }

        bool touch = false;

        if (actor->unk78 & 0x20)
        {
            if (!(player->unk638 <= 0.0f) || (player->unk204 & 0x200))
            {
                continue;
            }

            if (static_cast<FieldClass152FE0*>(actor)->unk69f_0)
            {
                touch = true;
            }
        }

        if (!touch)
        {
            float height = actor->unkA4;
            const FieldVec4A* position = &actor->unk20;

            if (player->unk20.y < actor->unk20.y - height || !(player->unk20.y - player->unkA4 <= actor->unk20.y))
            {
                continue;
            }

            float distance = planar_length(difference(*position, player->unk20));
            float radius = actor->unkA0;
            distance -= player->unkA0 + 1.2f * radius;

            if (!(distance <= 0.0f))
            {
                continue;
            }
        }
        else
        {
            if (!actor->unkA8)
            {
                continue;
            }

            D_001B6288 = 0xFF;
            D_001B628C = 0xFF;
            FieldClass154D20* shape = actor->unkA8;

            if (!func_0045F5A0(player->unkA8->func_001DDCD0(), shape))
            {
                continue;
            }
        }

        func_00227090(actor);

        if (D_001B6428)
        {
            D_001B6428->unk48 = 5.0f;
        }

        return 1;
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00221CE0);

void func_002227F0(void* object)
{
    func_00233660((FieldObject232640*)object);

    while (!func_00202310(object))
    {
    }
}

/**
 * @brief Destroy the actor's two attached models and its owned effect object.
 * @param object Actor whose models are released.
 */
static inline void release_attachments(FieldClass152350* object)
{
    for (s32 i = 0; i < 2; i++)
    {
        if (object->unk5f0[i])
        {
            object->unk5f0[i]->destroy();
            object->unk5f0[i] = 0;
        }
    }

    if (object->unk5f8)
    {
        lib_object_detach_owner(object->unk5f8);
        object->unk5f8->destroy();
        object->unk5f8 = 0;
    }
}

/**
 * @brief Destroy the actor's two attached models and its owned effect object.
 * @param object Actor whose models are released.
 * @param other Unused.
 */
extern "C" void func_00222840(FieldClass152350* object, void* other)
{
    release_attachments(object);
}

/**
 * @brief Select the initial state from the current resource's auxiliary file offset.
 * @param object Object whose state is set to one for a zero offset, or nine otherwise.
 */
void func_002228E0(FieldObject228E0* object)
{
    FieldContextIndex228E0* context = (FieldContextIndex228E0*)g_field_context_ref->context->unk08;
    FieldResourceDescriptor* resource = &D_303CB0[context->index];

    if (resource->auxiliary_file_offset == 0)
    {
        object->state = 1;
    }
    else
    {
        object->state = 9;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00222930);

s32 func_00222CC0(FieldObject22CC0* object)
{
    FieldContext22CC0* context;
    u32 value;

    if (object->flags & 0x200)
    {
        return 0;
    }

    context = (FieldContext22CC0*)g_field_context_ref->context;
    value = context->unk10->value;

    if (value != 0)
    {
        return func_001EF150(context->unk3C, reinterpret_cast<FieldClass152430*>(object), value);
    }

    return 0;
}

/**
 * @brief Test whether a sphere moved by the actor's transform touches the record of an earlier shape hit.
 * @param actor Actor whose transform moves the sphere.
 * @param sphere Aligned sphere: centre in xyz, radius in w.
 * @param hit Copy of the shape test result that found the record.
 * @return Whether the sphere touches the record.
 */
extern "C" bool func_00222D20(FieldClass152350* actor, const LibVector4* sphere, const LibShapeTestResult1C* hit)
{
    LibTransform* transform = reinterpret_cast<LibTransform*>(static_cast<FieldShapeOwner18*>(hit->unk04)->unk04);
    D_001B6574 = transform;

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    if (!transpose_is_current(transform))
    {
        transpose_transform(transform);
    }

    refresh_shape_scale(transform);
    LibMatrix44Value transposed;
    LibMatrix44Value inverse;
    LibVector4 scales;
    const LibMatrix44Value* matrix = &transform->transposed_transform;
    float scale = func_0045DAC0(static_cast<LibTransform*>(actor->unk80), &transposed, &inverse);
    scales.x = transform->unk204;
    scales.y = scale;
    vu0_load_shape_pair(matrix, &transposed, &scales);
    return func_0045D060(static_cast<FieldShapeRecord20*>(hit->unk0c), sphere, &transposed);
}

/**
 * @brief Clear the actor's 0x200 and 0x200000 flags, mark its linked object and enable it.
 * @param actor Actor to update.
 */
void func_00222EF0(FieldClass150EB0* actor)
{
    FieldObject22EF0* object = static_cast<FieldObject22EF0*>(actor);

    object->unk204 &= ~0x00200200;

    if (object->unk654)
    {
        object->unk654->flags |= 2;
    }

    object->func_002042A0(1);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00222F50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00223A40);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00223FF0);

FieldClass152350::~FieldClass152350()
{
}

/** @brief Start with no attached models or effect, the scale at one and the state bits clear. */
FieldClass152350::FieldClass152350()
{
    unk5d0.unk08 = 0;
    unk70 = 0;
    unk2e0 = 0;
    unk74 = 0;
    unk5e4 = 0;
    unk5c8 = 1;
    unk600 = 0;
    memset_guess(unk650, 0, sizeof(unk650));
    memset_guess(unk280, 0, sizeof(unk280));
    unk620 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk6d2_3 = 0;
    unk6d2_4 = 0;
    unk6d2_5 = 0;
    unk6d2_6 = 0;
    unk6d3_0 = 0;
    unk6d3_1 = 0;
    unk6d3_2 = 0;
    unk5f0[0] = 0;
    unk5f0[1] = 0;
    unk5f8 = 0;
    unk5e0 = 0;
    unk630 = 1.0f;
    unk634 = 1.0f;
    unk638 = 0.0f;
    unk63c = 0;
    unk640 = 0;
    set_type_bits(0x10);
}

/** @brief Destroy the two attached models and the owned effect object, then run the base handler. */
void FieldClass152350::func_001DD7B0()
{
    release_attachments(this);
    FieldClass152F00::func_001DD7B0();
}

s32 func_00224C30(void* object)
{
    return 0;
}

/** @brief Destroy the inherited input node. */
FieldInputState::~FieldInputState()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 0.
 */
s32 FieldInputState::get_default_list_kind()
{
    return 0;
}

/** @brief Detach the input and queue it for release. */
void FieldInputState::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Read the pressure of one pad button.
 * @param object Unused.
 * @param slot Pad slot.
 * @param button Single button bit.
 * @return The button's pressure, 0 for no button or an unpressurised one, or -1 when the pad is not analog.
 */
extern "C" s32 func_00224D10(void* object, s32 slot, u32 button)
{
    u8 pressures[12];

    if (!button)
    {
        return 0;
    }

    if (!resident_pad_get_pressures(g_input_system, slot, pressures, 0, 11))
    {
        return -1;
    }

    switch (button)
    {
    case 0x20:
        return pressures[0];
    case 0x80:
        return pressures[1];
    case 0x10:
        return pressures[2];
    case 0x40:
        return pressures[3];
    case 0x1000:
        return pressures[4];
    case 0x2000:
        return pressures[5];
    case 0x4000:
        return pressures[6];
    case 0x8000:
        return pressures[7];
    case 0x400:
        return pressures[8];
    case 0x800:
        return pressures[9];
    case 0x100:
        return pressures[10];
    case 0x200:
        return pressures[11];
    }

    return 0;
}

/**
 * @brief Clear all transient control words.
 * @param unused Unused reset argument.
 */
void FieldInputState::clear(s32 unused)
{
    button_masks[0] = 0;
    button_masks[1] = 0;
    button_masks[2] = 0;
    button_masks[3] = 0;
    button_masks[4] = 0;
    button_masks[5] = 0;
    button_masks[6] = 0;
    button_masks[7] = 0;
}

/**
 * @brief Copy both pads' buttons into the runtime, or clear them while time is stopped.
 * @param runtime Field runtime.
 */
extern "C" void func_464E40(FieldRuntime* runtime);

/** @brief Read both pads' button masks and the first pad's sticks, then clear the latched presses. */
void FieldInputState::update()
{
    if (0.0f == g_frame_ticks)
    {
        button_masks[0] = 0;
        button_masks[1] = 0;
        button_masks[2] = 0;
        button_masks[3] = 0;
        button_masks[4] = 0;
        button_masks[5] = 0;
        button_masks[6] = 0;
        button_masks[7] = 0;
    }
    else
    {
        button_masks[0] = resident_pad_get_held(g_input_system, 0);
        button_masks[2] = resident_pad_get_held_since_clear(g_input_system, 0);
        button_masks[4] = resident_pad_get_pressed(g_input_system, 0);
        button_masks[6] = resident_pad_get_repeated(g_input_system, 0);
    }

    button_masks[1] = resident_pad_get_held(g_input_system, 1);
    button_masks[3] = resident_pad_get_held_since_clear(g_input_system, 1);
    button_masks[5] = resident_pad_get_pressed(g_input_system, 1);
    button_masks[7] = resident_pad_get_repeated(g_input_system, 1);
    resident_pad_get_sticks(g_input_system, 0, &axes[0], &axes[1], &axes[2], &axes[3]);
    func_464E40(g_field_runtime);
    resident_pad_clear_latched(g_input_system, 0);
    resident_pad_clear_latched(g_input_system, 1);
}

/**
 * @brief Report this object's default list kind.
 * @return Always 2.
 */
s32 FieldClass152410::get_default_list_kind()
{
    return 2;
}

void FieldClass152410::func_001DD7B0()
{
    if (depth_of_field != 0)
    {
        lib_object_detach_owner(depth_of_field);
        depth_of_field->destroy();
        depth_of_field = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Fit the camera's screen bounds to the display, using this object's near and far depths. */
extern "C" void func_00225040(FieldClass152410* owner)
{
    LibCamera* camera = owner->unk308;

    if (camera == 0)
    {
        return;
    }

    float near_depth;
    float far_depth;
    far_depth = owner->unk348;
    near_depth = owner->unk344;

    if (!owner->unk370_3)
    {
        s32 half_width = g_display->display_area.width / 2;
        s32 half_height = g_display->display_area.height / 2;
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
        camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
        camera->screen_min.z = near_depth;
        camera->screen_min.w = 1.0f;
        camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
        camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
        camera->screen_max.z = far_depth;
        camera->screen_max.w = 1.0f;
    }
}

/**
 * @brief Set the camera's depth range and fill the screen bounds for the display unless they are locked; a zero depth
 * resets the range instead.
 * @param owner Camera controller.
 * @param name Name of the scene camera to set, or null for the controller's own camera.
 * @param near_depth Near depth.
 * @param far_depth Far depth.
 */
void func_00225150(FieldClass152410* owner, const char* name, float near_depth, float far_depth)
{
    if (near_depth == 0.0f || far_depth == 0.0f)
    {
        func_00225420(owner);
        return;
    }

    LibCamera* camera;
    owner->unk344 = near_depth;
    owner->unk348 = far_depth;

    if (name)
    {
        FieldClass150F90* scene = g_field_context_ref->context->unk08->current_object;

        if (scene && scene->unk7c)
        {
            camera =
                static_cast<LibCamera*>(lib_find_named_entry(static_cast<const LibEntryManager*>(scene->unk7c), name));
        }
    }
    else
    {
        camera = owner->unk308;
    }

    if (camera)
    {
        if (!owner->unk370_3)
        {
            s32 half_width = g_display->display_area.width / 2;
            s32 half_height = g_display->display_area.height / 2;
            resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
            camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
            camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
            camera->screen_min.z = near_depth;
            camera->screen_min.w = 1.0f;
            camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
            camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
            camera->screen_max.z = far_depth;
            camera->screen_max.w = 1.0f;
        }

        camera->unk3d2 = 0;
    }
}

extern LibCamera* g_scene_camera;

// TODO: func_002263B0 has this inlined while other units call it, and a static inline wrapper moves its first copy;
// a scoped auto_inline on the definition is the only way I've found to get both.
#pragma push
#pragma auto_inline on
/**
 * @brief Set a camera's pixel aspect from the display size, widened for a 16:9 screen, then reset the scene camera to
 * the plain 4:3 aspect and a 90 degree field of view.
 * @param owner Camera controller.
 * @param camera Camera to update, or null for the controller's own.
 */
extern "C" void func_002252D0(FieldClass152410* owner, LibCamera* camera)
{
    if (!camera)
    {
        camera = owner->unk308;
    }

    LibSystemSettings* settings =
        (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);

    if (settings->widescreen)
    {
        camera->pixel_aspect = (1.7777778f * (1.3333334f * (1.0714285f * (float)g_display->display_area.height) /
                                              (float)g_display->display_area.width)) /
                               1.3333334f;
    }
    else
    {
        camera->pixel_aspect =
            (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    }

    g_scene_camera->pixel_aspect =
        (1.3333334f * (1.0714285f * (float)g_display->display_area.height)) / (float)g_display->display_area.width;
    g_scene_camera->horizontal_fov = 1.5707964f;
}
#pragma pop

/**
 * @brief Reset the camera's depth range to 40 to 1000000 and clear the name, filling the screen bounds for the
 * display unless they are locked.
 * @param owner Camera controller.
 */
extern "C" void func_00225420(FieldClass152410* owner)
{
    LibCamera* camera = owner->unk308;

    if (!owner->unk370_3)
    {
        s32 half_width = g_display->display_area.width / 2;
        s32 half_height = g_display->display_area.height / 2;
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
        camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
        camera->screen_min.z = 40.0f;
        camera->screen_min.w = 1.0f;
        camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
        camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
        camera->screen_max.z = 1000000.0f;
        camera->screen_max.w = 1.0f;
    }

    owner->unk308->unk3d2 = 1;
    owner->unk344 = 40.0f;
    owner->unk348 = 1000000.0f;
    memset_guess(owner->unk34c, 0, 0x11);
}

/** Partial receiver of a named operand record. */
struct FieldObject225790
{
    u8 unk00[0x308];
    void* excluded;
    u8 unk30c[8];
    void* resource;
    char name[0x11];
    u32 flags;
    float scale;
};

/**
 * @brief Create the camera's depth-of-field effect if needed, then set its focus acceleration and capture count.
 * @param camera Camera owning the effect.
 * @param count Captures to create.
 * @param acceleration Focus acceleration.
 */
void func_00225550(FieldClass152410* camera, u32 count, float acceleration)
{
    if (!camera->depth_of_field)
    {
        camera->depth_of_field = new (0) LibClass1745F0(g_display, g_display_manager);

        if (camera->depth_of_field)
        {
            static_cast<LibUpdateList*>(g_update_list)->append_node(camera->depth_of_field, -1);
        }
        else
        {
            return;
        }
    }

    camera->depth_of_field->focus_acceleration = acceleration;
    camera->depth_of_field->set_capture_count(count);
}

/**
 * @brief Transform a direction by the camera's matrix and reverse it, with negative zeros cleared and w = 1.
 * @param camera Camera whose matrix to use.
 * @param direction Direction to transform.
 * @return The reversed, transformed direction.
 */
extern "C" FieldVec4B func_00225610(FieldClass152410* camera, FieldVec4B direction)
{
    func_00433730(&camera->unk30.unk1D0, &direction, &direction);
    direction *= -1.0f;

    if (ee_abs(direction.x) == 0.0f)
    {
        direction.x = 0.0f;
    }

    if (ee_abs(direction.y) == 0.0f)
    {
        direction.y = 0.0f;
    }

    if (ee_abs(direction.z) == 0.0f)
    {
        direction.z = 0.0f;
    }

    direction.w = 1.0f;
    return direction;
}

/**
 * @brief Bind an entry handle and copy its name, unless the handle is the one already excluded.
 * @param object Receiver.
 * @param handle Entry handle to bind.
 * @param flags Flags retained with the handle.
 * @param scale Scalar retained with the handle.
 * @return One when bound, zero when the handle is excluded.
 */
extern "C" s32 func_00225700(void* object, void* handle, u32 flags, float scale)
{
    if (static_cast<FieldObject225790*>(object)->excluded == handle)
    {
        return 0;
    }

    lib_copy_handle_entry_name(
        static_cast<const LibEntryManager*>(g_field_context_ref->context->unk08->current_object->unk7c), handle,
        static_cast<FieldObject225790*>(object)->name);
    static_cast<FieldObject225790*>(object)->resource = handle;
    static_cast<FieldObject225790*>(object)->flags = flags;
    static_cast<FieldObject225790*>(object)->scale = scale;
    return 1;
}

extern "C" void* func_00258F30(struct FieldClass153CD0* loader, const char* name);

/**
 * @brief Copy a 17-byte operand record and select the resident receiver.
 * @param object Receiver selected by the resident state.
 * @param source Packed operand record to retain.
 * @param flags Flags retained with the record.
 * @return Always one.
 */
s32 func_00225790(void* object, const void* source, u32 flags)
{
    static_cast<FieldObject225790*>(object)->resource = func_00258F30(
        reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08), static_cast<const char*>(source));
    memcpy_guess(static_cast<FieldObject225790*>(object)->name, source, 0x11);
    static_cast<FieldObject225790*>(object)->flags = flags;
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225800);

/**
 * @brief Make an object the display manager's current display.
 * @param manager Display manager.
 * @param display Object to show.
 */
static inline void show_display(LibDisplayManager* manager, LibListObject* display)
{
    manager->current_display = display;
}

/**
 * @brief Follow the field camera's targets.
 * @param owner Camera owner.
 */
extern "C" void func_00225800(FieldClass152410* owner);

/**
 * @brief Install the camera on its first update, otherwise follow the targets; then refresh the view distance and ease
 * the field of view.
 */
void FieldClass152410::update()
{
    if (unk370_4)
    {
        camera->fog_enabled = 0;
        LibVector4 position;
        set_vector(&position, 10000000.0f, 10000000.0f, 10000000.0f, 10000000.0f);
        camera->set_translation_vector(&position);
        float roll = unk30.unk94;
        LibCamera* view = camera;
        view->roll_angle = roll;
        copy_vector(&position, &LibClass173490Entry(0.0f, 0.0f, 10000000.0f, 1.0f));
        transform->set_translation_vector(&position);
        show_display(g_display_manager, camera);
        unk308 = camera;
        unk370_4 = false;
    }
    else
    {
        func_00225800(this);
    }

    unk250.func_00208E60();
    unk30.func_00208E60();
    const FieldVec4A* focus = &unk250.unk10;
    FieldDelta offset = field_delta(unk30.unk10, *focus);
    unk304 = field_length(offset);

    if (!(unk340 <= 0.0f))
    {
        float ticks = g_frame_ticks;
        unk340 -= ticks;
        unk334 += unk33c;

        if (unk340 <= 0.0f)
        {
            unk340 = 0.0f;
            unk334 = unk338;
        }

        LibCamera* view = unk308;

        if (view)
        {
            float angle = unk334;

            if (angle < 1.0f)
            {
                angle = 1.0f;
            }

            if (!(angle <= 44.0f))
            {
                angle = 44.0f;
            }

            view->unk24c = angle;
        }
    }

    if (unk370_2)
    {
        unk370_2 = false;

        LibCamera* view = unk308;

        if (view)
        {
            view->transform_dirty = 1;
            view->matrix_ready = 0;
            view->unk51 = 0;
            func_001DD5E0(static_cast<FieldClass150060*>(g_field_context_ref->context->unk04));
        }
    }
}

// TODO: The motion destructor is out of line in text_001FF260 but inlined here, so it is only inline in this unit.
/** @brief Destroy the motion. */
inline FieldClass150D00::~FieldClass150D00()
{
}

/** @brief Destroy the camera and transform, stop the motion, then destroy the members and the list node. */
FieldClass152410::~FieldClass152410()
{
    if (camera != 0)
    {
        camera->destroy();
        camera = 0;
    }

    if (transform != 0)
    {
        transform->destroy();
        transform = 0;
    }

    func_00209640(reinterpret_cast<FieldMotionF0*>(&unk30));
}

extern "C" const char D_31A8C0[];

/**
 * @brief Select one of a motion's entries.
 * @param motion Motion to update.
 * @param key Entry to select.
 * @param option Selection option.
 */
extern "C" void func_001FF5A0(FieldClass150D00* motion, s32 key, u32 option);

/**
 * @brief Reset the camera owner to the default camera: restart both motions, rebind them to the camera, queue a
 *        mode-two callback and drop the depth of field.
 * @param owner Field context owner.
 * @param flag Value for bit 1 at offset 0x370.
 */
extern "C" void func_00226110(FieldClass152410* owner, s32 flag)
{
    owner->unk30.unk70 &= ~0x81;
    owner->unk30.unk184 = 10.0f;
    owner->unk30.unk210_2 = 1;
    u8 previous = owner->unk30.unk210_0_1;
    owner->unk30.unk210_0_1 = false;

    if (previous)
    {
        func_00209CF0(reinterpret_cast<FieldMotionAngle*>(&owner->unk30), 0.0f, 30.0f);
    }

    func_001FF5A0(&owner->unk250, 0, 0);
    owner->unk30.unk08->func_002DDA70();
    owner->unk250.unk08->func_002DDA70();
    memcpy_guess(owner->camera_name, D_31A8C0, 0x10);
    owner->camera_name[0x10] = 0;
    owner->unk370_4 = 1;
    owner->unk30.func_00209160(owner->camera, 0xB);
    owner->unk250.func_00209160(owner->camera->look_at_target, 8);
    owner->unk36e = 0;
    owner->unk334 = 22.4f;
    FieldClass150630* command = new FieldClass150630;

    if (command)
    {
        command->unk18 = 0;
        command->unk19 = 1;
        command->unk1a = 0;
        command->unk1c = 2;
        g_update_list->append_node(command, -1);
    }

    owner->unk370_0 = 1;
    owner->unk370_1 = flag;

    if (owner->depth_of_field != 0)
    {
        lib_object_detach_owner(owner->depth_of_field);
        owner->depth_of_field->destroy();
        owner->depth_of_field = 0;
    }
}

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
static inline void rebind_motions(FieldClass152410* owner)
{
    owner->unk370_4 = 1;
    owner->unk30.func_00209160(owner->camera, 0xB);
    owner->unk250.func_00209160(owner->camera->look_at_target, 8);
}

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
void func_00226340(FieldClass152410* owner)
{
    rebind_motions(owner);
}

/**
 * @brief Create the field camera and its look-at transform if they are missing, reset them to the default view and
 *        show the camera.
 * @param owner Camera controller.
 */
extern "C" void func_002263B0(FieldClass152410* owner)
{
    owner->unk30.unk00 = 0;
    func_002094E0(reinterpret_cast<FieldMotionF0*>(&owner->unk30));
    owner->unk30.unkB0 = 1.0f;
    owner->unk250.unk00 = 0;

    if (!owner->camera)
    {
        owner->camera = new (0) LibCamera(g_display);
    }

    owner->camera->initialize_projection(g_display);

    if (!owner->transform)
    {
        owner->transform = new (0) LibTransform;
    }

    owner->camera->look_at_target = owner->transform;
    LibVector4 position;
    set_vector(&position, 1000000.0f, 0.0f, 0.0f, 1.0f);
    owner->camera->set_translation_vector(&position);
    owner->camera->roll_angle = owner->unk30.unk94;
    owner->camera->horizontal_fov = 1.5707964f;
    LibVector4 translation;
    set_vector(&translation, 0.0f, 0.0f, 0.0f, 0.0f);
    owner->transform->set_translation_vector(&translation);
    LibVector4 orientation;
    set_vector(&orientation, 0.0f, 0.0f, 0.0f, 0.0f);
    owner->transform->set_orientation(&orientation);
    LibVector4 scale;
    set_vector(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
    owner->transform->set_scale_vector(&scale);
    LibCamera* camera = owner->camera;

    if (!owner->unk370_3)
    {
        s32 half_width = g_display->display_area.width / 2;
        s32 half_height = g_display->display_area.height / 2;
        resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
        camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
        camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
        camera->screen_min.z = 40.0f;
        camera->screen_min.w = 1.0f;
        camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
        camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
        camera->screen_max.z = 1000000.0f;
        camera->screen_max.w = 1.0f;
    }

    owner->camera->set_depth_range(10, 0xFFE3D0);
    owner->camera->unk3d2 = 1;
    owner->camera->set_centre(2048.0f, 2048.0f);
    owner->camera->width_scale = 1.0f;
    owner->camera->unk270 = 0.25f;
    func_002252D0(owner, owner->camera);
    g_display_manager->append_node(owner->camera, -1);
    rebind_motions(owner);
}

/** @brief Name the default camera and set the default view distances and flags. */
FieldClass152410::FieldClass152410()
{
    memset_guess(camera_name, 0, sizeof(camera_name));
    memcpy_guess(camera_name, D_31A8C0, 0x10);
    memset_guess(unk34c, 0, sizeof(unk34c));
    unk314 = 0;
    unk308 = 0;
    camera = 0;
    transform = 0;
    depth_of_field = 0;
    unk36e = 0;
    unk334 = 22.4f;
    unk340 = 0;
    unk370_0 = 1;
    unk370_1 = false;
    unk370_2 = false;
    unk370_3 = false;
    unk344 = 40.0f;
    unk348 = 1000000.0f;
    unk370_4 = false;
}

/**
 * @brief Run the base handler.
 * @param other Other object.
 * @return Status result.
 */
s32 FieldClass152430::func_00204480(void* other)
{
    return FieldClass151510::func_00204480(other);
}

/** @brief Detach the actor and every actor attached to it, then run the base handler. */
void FieldClass152430::func_001DD7B0()
{
    func_00226CC0(this, 0, 0, 0, false);
    FieldClass150060* head = (FieldClass150060*)g_field_context_ref->context->unk04;
    FieldClass150060* current = head;

    while (true)
    {
        current = current->unk08;

        if (head == current)
        {
            break;
        }

        FieldClass152430* actor = static_cast<FieldClass152430*>(current);

        if (actor->unk78 & 0x2)
        {

            if (actor->test_unk148() && this == actor->unk148)
            {
                func_00226CC0(actor, 0, 0, 0, false);
            }
        }
    }

    FieldClass150F90::func_001DD7B0();
}

/** Partial scene entry metadata: the entry kind. */
struct LibEntryMetadata
{
    u8 unk00[0xF];
    u8 kind;
};

/**
 * @brief Put a scene entry's model and every descendant's model in a draw layer.
 * @param object Receiver, passed down unchanged.
 * @param bits Remaining flag bits, passed down unchanged.
 * @param bucket Draw layer; zero clears the display manager.
 * @param index Entry index.
 * @param table Scene with the entries.
 */
extern "C" void func_00226A50(void* object, u32 bits, u8 bucket, s32 index, void* table)
{
    LibEntryManager* manager = static_cast<LibEntryManager*>(table);
    LibManagedEntry* entry = &manager->entries[index];

    if (entry->unk00)
    {
        return;
    }

    if (entry->metadata->kind == 1)
    {
        LibTransformOwner* model = static_cast<LibTransformOwner*>(entry->handle);

        if (((u32)model->type_id >> 8) == 1)
        {
            model->layer = bucket;

            if (bucket)
            {
                model->display_manager = reinterpret_cast<LibSceneLayerTable*>(g_renderer)->get_display_manager(bucket);
            }
            else
            {
                model->display_manager = 0;
            }
        }
    }

    s32 count = lib_get_entry_child_count(manager, index);

    for (s32 i = 0; i < count; i++)
    {
        func_00226A50(object, bits, bucket, lib_get_entry_child_index(manager, index, i), table);
    }
}

/**
 * @brief Forward a flag word to func_00226A50: bit 0 passes bucket zero, otherwise the lowest set bit above bit 0
 * gives a bucket from 1 to 32.
 * @param object Receiver.
 * @param flags Flag word.
 * @param index Entry index.
 * @param table Entry table.
 */
extern "C" void func_00226B90(void* object, u32 flags, s32 index, void* table)
{
    if (flags & 1)
    {
        func_00226A50(object, 0, 0, index, table);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 bucket;

    for (bucket = 1; bucket <= 32; bucket++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    func_00226A50(object, flags >> 1, bucket, index, table);
}

/**
 * @brief Forward a flag word to func_00226A50 with the actor's entry: bit 0 passes bucket zero, otherwise the lowest
 * set bit above bit 0 gives a bucket from 1 to 32.
 * @param flags Flag word.
 */
void FieldClass152430::func_00226C10(u32 flags)
{
    void* table = unk7c;
    s32 index = lib_find_entry_index(static_cast<LibEntryManager*>(table), unk80);

    if (flags & 1)
    {
        func_00226A50(this, 0, 0, index, table);
        return;
    }

    u32 bits = flags >> 1;

    if (bits == 0)
    {
        return;
    }

    u8 bucket;

    for (bucket = 1; bucket <= 32; bucket++)
    {
        if (bits & 1)
        {
            break;
        }

        bits >>= 1;
    }

    func_00226A50(this, flags >> 1, bucket, index, table);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226CC0);

/**
 * @brief Pass the actor's display offset and a packet word built from its key to the field display.
 * @param actor Actor receiver.
 */
extern "C" void func_00227090(FieldClass152430* actor)
{
    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_0021DC60(actor->unk200, (actor->unk70 << 16) | 0x204);
}

/** @brief Jump the field script to the actor's script offset with its event packet, then set flag 0x40. */
void FieldClass152430::func_002270D0()
{
    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)
        ->func_0021DC60(unk1fc, (unk70 << 16) | 0x203);
    unk204 |= 0x40;
}

void func_00227130(void* object)
{
    FieldClass150F90* actor = static_cast<FieldClass150F90*>(object);
    actor->func_00204A10(actor->unk74);
}

/**
 * @brief Load the actor resource through the base, make sure the motion list exists and apply the actor's 'ATRC'
 *        resource.
 * @param key Resource key, or -1.
 * @return One on success, zero otherwise.
 */
s32 FieldClass152430::func_00204A10(s32 key)
{
    if (!FieldClass151510::func_00204A10(key))
    {
        return 0;
    }

    if (!unk144)
    {
        unk144 = new FieldClass15B890;
    }

    void* resource = func_00201EA0(g_field_context_ref->context->unk2c, 'ATRC', key, &unk2e1);

    if (resource)
    {
        func_0020BF50(resource);
    }

    return 1;
}

/**
 * @brief Run the base handler, reattach the actor to its parent and rebuild the saved motion tracks.
 * @return One on success, zero when the base handler or the reattachment fails.
 */
s32 FieldClass152430::func_00205140()
{
    if (!FieldClass150F90::func_00205140())
    {
        return 0;
    }

    if (unk148 && !func_00226CC0(this, static_cast<FieldFlaggedListObject*>(unk148), unk150, 1, unk2e2_0))
    {
        return 0;
    }

    if (unk144)
    {
        static_cast<FieldClass15B890*>(unk144)->func_002DBC50();
    }

    return 1;
}

/**
 * @brief Restore the saved parent transform, run the base handler, save the motion tracks and free the owned buffer.
 * @param value Release mode; the release ring passes zero, and only then are the tracks saved.
 */
void FieldClass152430::func_00204E40(s32 value)
{
    if (unk148 && unk80)
    {
        static_cast<LibTransform*>(unk80)->parent_transform = unk14c;
        unk14c = 0;
    }

    FieldClass151510::func_00204E40(value);

    if (!value && unk144)
    {
        static_cast<FieldClass15B890*>(unk144)->func_002DBDC0(&unk20);
    }

    if (unk2e1 && unkAC)
    {
        unk2e1 = 0;
        delete unkAC;
        unkAC = 0;
    }
}

/**
 * @brief Return the receiver's heading.
 * @param object Field receiver.
 * @return Heading in radians, from its rotation applied to the x axis.
 */
float func_002273B0(FieldClass152430* object)
{
    LibMatrix44Value matrix;

    vu0_start_microprogram_720_vf5(&object->unk30);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(1.0f, 0.0f, 0.0f, 1.0f);
    func_00433730(&matrix, &forward, &forward);
    return func_00142148(forward.z, forward.x);
}

/**
 * @brief Copy the position, drop it to the ground unless held, then reset the cached position and motion.
 * @param value Vector to copy, or null to keep the current one.
 */
void FieldClass152430::func_00205710(const FieldVec4A* value)
{
    if (value)
    {
        unk20 = *value;
    }

    if (!test_unk204(0x202))
    {
        unk20.y = func_00227840();
    }

    unk170 = unk20;
    unk180 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Set the actor's rotation, aim its facing along the rotated z axis, and optionally interpolate the turn.
 * @param object Actor to update.
 * @param vector New rotation.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_002274F0(void* object, const FieldVector2624* vector, float duration)
{
    FieldClass152430* actor = static_cast<FieldClass152430*>(object);
    LibMatrix44Value matrix;

    actor->unk1d0 = *reinterpret_cast<const FieldVec4A*>(vector);
    vu0_start_microprogram_720_vf5(&actor->unk1d0);
    matrix_row_vector(matrix, 3).x = 0.0f;
    matrix_row_vector(matrix, 3).y = 0.0f;
    matrix_row_vector(matrix, 3).z = 0.0f;
    matrix_row_vector(matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(&matrix);
    FieldVec4B forward(0.0f, 0.0f, 1.0f, 1.0f);
    func_00433730(&matrix, &forward, &forward);
    actor->unk1a0 = reinterpret_cast<const FieldVec4A&>(forward);

    if (duration == 0.0f)
    {
        actor->unk1f0 = 0.0f;
        actor->unk30 = actor->unk1d0;
        func_002040E0(actor, 2.0f);
    }
    else
    {
        actor->unk1e0 = actor->unk30;
        actor->unk1f0 = duration * actor->unk1f8;
        actor->unk1f4 = 0.0f;
    }
}

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_00227610(FieldClass152430* actor, float heading, float duration)
{
    FieldVec4A direction;
    FieldVec4A angles;
    direction.x = -lib_sine(heading);
    direction.y = 0.0f;
    direction.z = lib_cosine(heading);
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), 0.0f);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&actor->unk1d0), &angles.x);
    actor->unk1a0 = direction;

    if (duration == 0.0f)
    {
        actor->unk1f0 = 0.0f;
        actor->unk30 = actor->unk1d0;
        func_002040E0(actor, 2.0f);
    }
    else
    {
        actor->unk1e0 = actor->unk30;
        actor->unk1f0 = duration * actor->unk1f8;
        actor->unk1f4 = 0.0f;
    }
}

void func_002276F0(void* unused0, void* unused1, float* output)
{
    float vector[4];
    vector[0] = 0.0f;
    vector[1] = 0.0f;
    vector[2] = 0.0f;
    vector[3] = 1.0f;
    func_4CEE30(vector);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(output), vector);
}

/**
 * @brief Turn the actor to face a direction, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param vector Direction to face.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_00227740(FieldClass152430* actor, const FieldVec4B* vector, float duration)
{
    FieldVec4A direction = *reinterpret_cast<const FieldVec4A*>(vector);
    FieldVec4A angles;
    direction.w = 1.0f;

    if (actor->test_unk204(0x2) && actor->test_unk204(0x800000))
    {
        direction.y = 0.0f;
    }

    float z_angle = vector->w;
    angles.x = 0.0f;
    angles.y = 0.0f;
    angles.z = 0.0f;
    angles.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<LibVector4*>(&direction), z_angle);
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&actor->unk1d0), &angles.x);
    actor->unk1a0 = *reinterpret_cast<const FieldVec4A*>(vector);

    if (duration == 0.0f)
    {
        actor->unk1f0 = 0.0f;
        actor->unk30 = actor->unk1d0;
        func_002040E0(actor, 2.0f);
    }
    else
    {
        actor->unk1e0 = actor->unk30;
        actor->unk1f0 = duration * actor->unk1f8;
        actor->unk1f4 = 0.0f;
    }
}

/**
 * @brief Select the shape layer for the actor's kind and query the scene's ground height at the actor's position.
 * @return Ground height.
 */
float FieldClass152430::func_00227840()
{
    FieldClass153CD0* scene = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
    D_001B6288 = unk2e0 == 0 ? 2 : 1;
    D_001B628C = 0xFF;
    FieldVec4B position = reinterpret_cast<const FieldVec4B&>(unk20);
    position.w = 1.0f;

    if (test_unk204(0x100))
    {
        position.y += 25.0f;
        return scene->func_00259270(&position, 0);
    }
    else
    {
        return scene->func_00259270(&position, 0);
    }
}

/**
 * @brief Test the actor's motion flags.
 * @param actor Actor to test.
 * @param mask Flag bits.
 * @return One when any of the bits is set.
 */
static inline u8 field_motion_flag(const FieldClass152430* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
}

/**
 * @brief Measure the vector's squared xyz length.
 * @param v Vector to measure.
 * @return Squared length of the xyz components.
 */
static inline float field_length_squared(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_squared_xyz(&v, &out);
    return out.x;
}

/**
 * @brief Read a transform's position from its combined matrix.
 * @param transform Transform to read.
 * @param position Receives the position, with w set to one.
 */
static inline void field_carrier_position(const LibTransform* transform, FieldVec4B* position)
{
    position->x = transform->base_transform.m[0][3];
    position->y = transform->base_transform.m[1][3];
    position->z = transform->base_transform.m[2][3];
    position->w = 1.0f;
}

/**
 * @brief Read the frame's tick count.
 * @return Ticks elapsed this frame.
 */
static inline float field_ticks()
{
    return g_frame_ticks;
}

/** @brief Apply the motion step, settle on the ground or follow the carrier, then sync the transform. */
void FieldClass152430::func_001DE3B0()
{
    FieldVec4B step = reinterpret_cast<const FieldVec4B&>(unk180) + reinterpret_cast<const FieldVec4B&>(unk190);
    reinterpret_cast<FieldVec4B&>(unk20) += step;

    if (!unk148)
    {
        if (!field_motion_flag(this, 0xA00))
        {
            float ground;

            if (!field_motion_flag(this, 0x8000000) &&
                (field_length_squared(step) || field_motion_flag(this, 0x180) || !unk2e0))
            {
                ground = func_00227840();
                unk204 &= ~0x80;
            }
            else
            {
                ground = unk20.y;
            }

            if (field_motion_flag(this, 2))
            {
                if (ground < unk20.y)
                {
                    unk20.y = ground;
                }
            }
            else
            {
                if (field_motion_flag(this, 0x100))
                {
                    unk20c += 0.05f * (980.665f * g_frame_seconds);
                    unk20c -= 0.01f * unk20c * field_ticks();
                    float height = unk170.y + unk20c * field_ticks();

                    if (height < ground || field_motion_flag(this, 0x1000000))
                    {
                        ground = height;
                    }
                    else
                    {
                        unk20c = -(unk20c / 32.0f);

                        if (unk20c < 1.0f)
                        {
                            unk204 &= ~0x100;
                            unk20c = 0.0f;
                        }
                    }
                }
                else
                {
                    unk20c = 0.0f;
                }

                unk20.y = ground;
            }
        }
    }
    else if (unk2e2_0)
    {
        FieldClass150F90* carrier = static_cast<FieldClass150F90*>(unk148);
        const LibTransform* transform = static_cast<const LibTransform*>(carrier->unk80);
        FieldVec4B position;

        if ((carrier->unk78 & 0x2100) || !transform)
        {
            position.set(static_cast<FieldClass150F90*>(unk148)->unk20);
        }
        else
        {
            field_carrier_position(transform, &position);
        }

        reinterpret_cast<FieldVec4B&>(unk20).set(position);
    }

    func_00204FC0(this);
    reinterpret_cast<FieldVec4B&>(unk180) =
        reinterpret_cast<const FieldVec4B&>(unk20) - reinterpret_cast<const FieldVec4B&>(unk170);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00227CC0__16FieldClass152430Fv);

/** @brief Update the base actor and its node list, then advance the turn toward the target rotation. */
void FieldClass152430::update()
{
    FieldClass151510::update();
    reinterpret_cast<FieldClass1502A0*>(&unkc4)->update_nodes();

    if (unk1f0 == 0.0f)
    {
        return;
    }

    unk1f4 += g_frame_seconds;
    lib_quaternion_slerp_async(reinterpret_cast<FieldVec4B*>(&unk30), reinterpret_cast<FieldVec4B*>(&unk1e0), reinterpret_cast<FieldVec4B*>(&unk1d0), unk1f4 / unk1f0);

    if (!(unk1f4 < unk1f0))
    {
        unk1f0 = 0.0f;
        unk30 = unk1d0;
    }
}

/**
 * @brief Copy the vector at 0x20 to 0x170, set the vectors at 0x180 and 0x190 to (0, 0, 0, 1), clear 0x1F0 and
 * flag bit 0, then call slot 30.
 */
void FieldClass152430::func_00228DD0()
{
    unk170 = unk20;
    unk180 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk190 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk1f0 = 0.0f;
    unk204 &= ~1;
    func_00203A30();
}

// TODO: Out of line in text_0022DC70, inlined into ~FieldClass152430 here; the game's copy follows it.
inline FieldClass152E50::~FieldClass152E50()
{
}

// TODO: Out of line in text_00207AF0, inlined into ~FieldClass152430 here.
inline FieldClass151510::~FieldClass151510()
{
    if (unkA8)
    {
        delete unkA8;
        unkA8 = 0;
    }
}

/** @brief Release the shadow, the owned buffer and the camera's hold on this actor, then destroy the command list. */
FieldClass152430::~FieldClass152430()
{
    delete unk144;
    unk144 = 0;

    if (unk2e1 && unkAC)
    {
        ::operator delete(unkAC);
        unkAC = 0;
    }

    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);

    if (camera)
    {
        func_001FF4A0(reinterpret_cast<FieldFlaggedPointerA0*>(&camera->unk250), this);
    }
}

/** @brief Release the scalar track and record array, then destroy the list. */
FieldClass15B890::~FieldClass15B890()
{
    if (unk90)
    {
        unk90->func_001DF230();
        unk90 = 0;
    }

    delete[] unk98;
    unk98 = 0;
}

/** @brief Start with no motion, unit scale, the command list owned by this actor, and type bit 0x2 set. */
FieldClass152430::FieldClass152430()
{
    unkc4.unk7c = this;
    func_00228DD0();
    unk204 = 0;
    unk144 = 0;
    unk1fc = 0;
    unk200 = 0;
    unk20c = 0.0f;
    unk210 = 0;
    unk2e0 = 0;
    unk1a0 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk1c0 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk208 = 0;
    unk148 = 0;
    unk14c = 0;
    unk2e2_0 = 0;
    unk1f8 = 1.0f;
    unkB0 = 0;
    unk2e1 = 0;
    memset_guess(unk220, 0, sizeof(unk220));
    memset_guess(unk150, 0, 0x11);
    unk78 |= 2;
}

/** @brief Free the buffer and release the transition's texture. */
FieldClass1524C0::~FieldClass1524C0()
{
    ::operator delete(buffer);
    buffer = 0;
    g_texture_cache->release_texture(0x4A6F686E, 0x40);
}

/**
 * @brief Return the list kind the transition is added to.
 * @return Always 3.
 */
s32 FieldClass152600::get_default_list_kind()
{
    return 3;
}

/** @brief Use the transition's own draw bucket. */
void FieldClass152600::set_default_draw_bucket()
{
    draw_bucket = draw_bucket_default;
}

/** @brief Allocate the transition's packet from the field context's heap. */
void FieldClass1524C0::allocate_packet()
{
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);
    packet = new (0) FieldClass1525F0(0x100);
    resident_exchange_allocation_heap(heap);
}


/**
 * @brief Finish the transition's packet.
 * @param arg Unused.
 */
void FieldClass1524C0::func_001DDB30(void* arg)
{
    lib_finish_packet(this);
}

/** @brief Clear the field object's link to this transition. */
void FieldClass1524C0::unlink()
{
    FieldContext29310* context = (FieldContext29310*)g_field_context_ref->context;
    FieldOwner29310* owner = context->owner;

    if (this == owner->linked)
    {
        owner->linked = 0;
    }
}

/** @brief Mark the transition drawn and queue its packet chunks, with the completion callback on the last one. */
void FieldClass1524C0::render()
{
    FieldTransitionChunk* chunk = chunks;
    u32* extra = extra_packets;

    dma_pending = 1;

    for (s32 i = 0; i < chunk_count; i++)
    {
        if (i < extra_count)
        {
            func_4DC4F0(g_packet_queue, 3, 0, *extra, 0, 0);
            extra++;
        }

        func_4DC4F0(g_packet_queue, 2, 0, chunk->address & 0x0FFFFFFF, chunk->size, 0);
        chunk++;
    }

    func_4DC4F0(g_packet_queue, 2, 0, chunk->address & 0x0FFFFFFF, chunk->size, static_cast<FieldClass1DD400*>(this));
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", build_packet__16FieldClass1524C0FPCvPv);

/** Image capture with the field heap's operator new and delete; vtable 0x152560. */
class FieldClass152560 : public LibImageCapture
{
public:
    /** @brief Set the capture's type. */
    FieldClass152560()
    {
        type_id = 0x400D;
    }

    /**
     * @brief Allocate storage from the field heap.
     * @param size Size in bytes.
     * @return Storage.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldClass152560();

    u8 unk210[0x10];
};

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", update__16FieldClass1524C0Fv);

/**
 * @brief Start the transition.
 * @param first Starting colour.
 * @param second Unused.
 * @param duration Time the transition runs for.
 * @param mode Transition mode.
 * @param flag Unused.
 * @param angle Start angle.
 * @param third Third start value.
 * @return Nonzero when the transition started.
 */
s32 FieldClass1524C0::start(u32 first, u32 second, float duration, s8 mode, u32 flag, float angle, float third)
{
    float scale_x;
    float scale_y;

    color = first;
    this->duration = duration;
    this->mode = mode;
    this->angle = angle;
    unkcc = third;
    capture_state = 0;
    elapsed = 0.0f;
    elapsed = -1.0f;
    unkf4 = 0;
    start_color = 0x80808080;
    end_color = 0;
    g_display->get_area_scale(&scale_x, &scale_y);
    unk9c8 = ((s32)(224.0f * scale_y + 1.0f) * 256 + 0xFF) & ~0x7F;
    unk9cc = (((u32)(640.0f * scale_x) + 0x3F) & ~0x3F) >> 6;
    buffer = func_00433880(unk9cc * unk9c8 + 0x80, 0);

    if (buffer == 0)
    {
        return 0;
    }

    unkac = 4.0f;
    return 1;
}

/** @brief Clear the timers and mode, cover the whole screen and allocate the packet. */
inline void FieldClass152600::reset()
{
    color = 0;
    elapsed = 0.0f;
    mode = 0;
    draw_bucket_default = 9;
    s32 half_width = g_display->display_area.width / 2;
    s32 half_height = g_display->display_area.height / 2;
    rect.y = 0;
    rect.x = 0;
    rect.width = half_width + half_width;
    rect.height = half_height + half_height;
    depth = D_001B6694 - 0x3F;
    allocate_packet();
}

/** @brief Reset as the base does, one step deeper, without a buffer. */
void FieldClass1524C0::reset()
{
    FieldClass152600::reset();
    depth = D_001B6694 - 0x3E;
    buffer = 0;
    unk9d4 = 0;
}

/** @brief Clear the attached objects and the buffer. */
FieldClass1524C0::FieldClass1524C0()
{
    type_id = 0x400A;
    draw_bucket_default = 10;
    LibVector4 origin;
    origin.w = 1.0f;
    origin.x = 0.0f;
    origin.y = 0.0f;
    origin.z = D_001B6694;
    set_translation_vector(&origin);
    capture_state = 0;
    buffer = 0;

    for (s32 i = 0; i < 16; i++)
    {
        captures[i] = 0;
    }

    unk9d9 = 8;
    FlushCache(0);
}

/** Partial timed object with its elapsed and limit times and its mode bytes. */
struct FieldTimer2A160
{
    u8 unk00[0xA4];
    float elapsed;
    float limit;
    u8 unkAC[0x46];
    s8 unkF2;
    s8 mode;
};

/**
 * @brief Report whether the timed object is still running: modes 1 and 2 run until their flag is set, others
 * until the elapsed time reaches the limit.
 * @param object Timed object.
 * @return One while running, zero otherwise.
 */
extern "C" s32 func_0022A160(void* object)
{
    FieldTimer2A160* timer = static_cast<FieldTimer2A160*>(object);

    if ((timer->mode == 1 || timer->mode == 2) && timer->unkF2 == 0)
    {
        return 1;
    }

    if (timer->elapsed >= timer->limit)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Finish the transition's packet.
 * @param arg Unused.
 */
void FieldClass152600::func_001DDB30(void* arg)
{
    lib_finish_packet(this);
}

/** GIF A+D packet with the transition's texture, blend, test and depth buffer state. */
struct FieldTransitionStatePacket
{
    GsGifTag tag;
    GsRegisterValue registers[7];
};

/**
 * @brief Add the drawing state packet to the transition's packet: TEXFLUSH, TEXCLUT, TEX1_2, ALPHA_2, TEST_2, TEXA
 * and the display's depth buffer as ZBUF_2.
 * @param transition Transition whose packet to extend.
 */
extern "C" void func_0022A1E0(FieldClass152600* transition)
{
    FieldTransitionStatePacket* state =
        reinterpret_cast<FieldTransitionStatePacket*>(resident_packet_reserve(transition->packet, 8));

    if (state == 0)
    {
        return;
    }

    state->tag.tag = GIF_TAG_NREG(1) | GIF_TAG_EOP | 7;
    state->tag.registers = 0;
    state->tag.fields.register0 = GIF_REGISTER_AD;
    state->registers[0].data = 1;
    state->registers[0].address = GS_REGISTER_TEXFLUSH;
    state->registers[1].data = 4;
    state->registers[1].address = GS_REGISTER_TEXCLUT;
    state->registers[2].data = 0x61;
    state->registers[2].address = GS_REGISTER_TEX1_2;
    state->registers[3].data = 0x44;
    state->registers[3].address = GS_REGISTER_ALPHA_2;
    state->registers[4].data = 0x5000D;
    state->registers[4].address = GS_REGISTER_TEST_2;
    state->registers[5].data = 0x8000008080ULL;
    state->registers[5].address = GS_REGISTER_TEXA;
    state->registers[6].data = g_display->get_depth_buffer(0);
    state->registers[6].address = GS_REGISTER_ZBUF_2;
    resident_packet_align_cursor(transition->packet, reinterpret_cast<u8*>(state + 1));
}

/** @brief Mark the transition drawn and submit its packet. */
void FieldClass152600::render()
{
    dma_pending = 1;
    resident_packet_submit(packet, static_cast<FieldClass1DD400*>(this));
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", build_packet__16FieldClass152600FPCvPv);

/** Partial owner holding the table of linked objects. */
typedef struct FieldOwner2AA90
{
    u8 unk00[0x5A4];
    void* linked[256];
} FieldOwner2AA90;

/** Partial field context holding the link-table owner. */
typedef struct FieldContext2AA90
{
    u8 unk00[0x38];
    FieldOwner2AA90* owner;
} FieldContext2AA90;

/** @brief Clear this transition's slot in the field object's link table when it still holds the transition. */
void FieldClass152600::unlink()
{
    void** links = ((FieldContext2AA90*)g_field_context_ref->context)->owner->linked;
    void** link = &links[index];

    if (this == *link)
    {
        *link = 0;
    }
}

/**
 * @brief Blend the colour for the time so far and advance the transition; once it is over, restart a two-way
 * transition or destroy a finished one.
 */
void FieldClass152600::update()
{
    if (g_field_context_ref->context->unkdd.unk4)
    {
        destroy();
        return;
    }

    color = 0;

    if (duration == 0.0)
    {
        color = end_color;
    }
    else
    {
        for (s32 shift = 0; shift < 32; shift += 8)
        {
            s32 from = (start_color >> shift) & 0xFF;
            s32 to = (end_color >> shift) & 0xFF;
            color |= (s32)(from + elapsed * (to - from) / duration) << shift;
        }
    }

    if (elapsed < duration)
    {
        float step = unkf5_0 ? 1.0f : g_frame_ticks;

        if (unkac > 0.0f)
        {
            unkac -= step;
        }
        else
        {
            elapsed += step;
        }
    }
    else if ((mode == 1 || mode == 2) && !done)
    {
        done = 1;
        elapsed = 0.0f;
        color = start_color;
    }
    else if ((end_color & 0xFF000000) != 0x80000000)
    {
        destroy();
        return;
    }
}

/**
 * @brief Start the transition.
 * @param first Start colour.
 * @param second End colour.
 * @param duration Time the transition runs for.
 * @param mode Transition mode.
 * @param flag Byte kept at 0xF4.
 * @param angle Start angle of the corner points.
 * @param third Value kept at 0xCC.
 * @return Always 1.
 */
s32 FieldClass152600::start(u32 first, u32 second, float duration, s8 mode, u32 flag, float angle, float third)
{
    color = first;
    this->duration = duration;
    this->mode = mode;
    this->angle = angle;
    unkcc = third;
    done = 0;
    elapsed = 0.0f;
    depth = D_001B6694 - 0x3F;
    draw_bucket_default = 9;
    elapsed = 0.0f;
    unkf4 = flag;
    color = first;
    start_color = first;
    end_color = second;

    if (this->mode == 1)
    {
        this->duration /= 2.0f;
        float corner_angle = 2.3561945f + this->angle;

        for (s32 i = 0; i < 4; i++)
        {
            corners[i].x = (s32)(1.5f * (0.75f * rect.width) * lib_cosine(corner_angle));
            corners[i].y = (s32)(1.5f * (0.75f * rect.height) * -lib_sine(corner_angle));
            corner_angle += 1.5707964f;
        }
    }

    unkac = 5.0f;
    return 1;
}

/** @brief Destroy the packet. */
FieldClass152600::~FieldClass152600()
{
    delete packet;
    packet = 0;
}

FieldClass1525F0::~FieldClass1525F0()
{
    if (!unk14)
    {
        delete unk04;
    }
}

/** @brief Allocate the transition's packet from the field context's heap. */
void FieldClass152600::allocate_packet()
{
    void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);
    packet = new (0) FieldClass1525F0(0x80);
    resident_exchange_allocation_heap(heap);
}


/** @brief Clear the rectangle and corner points, reset the transition and place it at the screen depth. */
FieldClass152600::FieldClass152600()
{
    unk65 = 1;
    draw_flags = 0x400;
    type_id = 0x4004;
    unkac = 0.0f;
    index = 0;
    reset();
    LibVector4 origin;
    origin.x = 0.0f;
    origin.w = 1.0f;
    origin.y = 0.0f;
    origin.z = D_001B6694;
    set_translation_vector(&origin);
    unkf5_0 = 0;
    FlushCache(0);
}

/** @brief Destroy the capture. */
FieldClass152560::~FieldClass152560()
{
}

// TODO: Field keeps its own copy of this (0x22B440) next to the capture's destructor, so it's inline in this unit.
inline void LibImageCapture::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}

