#include "include_asm.h"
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0021FFA0);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002201B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __dt__16FieldClass155750Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __dt__16FieldClass155780Fv);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00220630);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00221A70);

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
        return func_001EF150(context->unk3C, reinterpret_cast<FieldClass151510*>(object), value);
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00222D20);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __ct__16FieldClass152350Fv);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00224D10);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", update__15FieldInputStateFv);

s32 func_00224FC0(FieldObject152410* object)
{
    return 2;
}

void FieldClass152410::func_001DD7B0()
{
    if (unk300 != 0)
    {
        lib_object_detach_owner(unk300);
        unk300->func_001DD7B0();
        unk300 = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225040);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225150);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002252D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225420);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225550);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225610);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225D80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226000);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226110);

/**
 * @brief Set bit 4 at offset 0x370 and reattach both motion states to the camera.
 * @param owner Field context owner.
 */
void func_00226340(FieldClass152410* owner)
{
    owner->unk370_4 = 1;
    owner->unk30.func_00209160(owner->camera, 0xB);
    owner->unk250.func_00209160(owner->camera->look_at_target, 8);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002263B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __ct__16FieldClass152410Fv);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226A50);

extern "C" void func_00226A50(void* object, u32 bits, u8 bucket, s32 index, void* table);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00204E40__16FieldClass152430Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002273B0);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002274F0);

/**
 * @brief Update the actor heading, optionally interpolating it.
 * @param actor Actor whose orientation to update.
 * @param heading Heading in radians.
 * @param duration Interpolation duration; zero updates immediately.
 */
void func_00227610(FieldClass151510* actor, float heading, float duration)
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
void func_00227740(FieldClass151510* actor, const FieldVec4B* vector, float duration)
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

extern "C" u8 D_001B6288;

extern "C" u8 D_001B628C;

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
static inline u8 field_motion_flag(const FieldClass151510* actor, u32 mask)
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", update__16FieldClass152430Fv);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __dt__16FieldClass152430Fv);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __ct__16FieldClass152430Fv);

FieldClass152E50::~FieldClass152E50()
{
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", update__16FieldClass1524C0Fv);

/**
 * @brief Start the transition.
 * @param first Starting colour.
 * @param second Unused.
 * @param mode Transition mode.
 * @param duration Time the transition runs for.
 * @param angle Start angle.
 * @param third Third start value.
 * @param flag Unused.
 * @return Nonzero when the transition started.
 */
s32 FieldClass1524C0::start(u32 first, u32 second, s8 mode, float duration, float angle, float third, u8 flag)
{
    float scale_x;
    float scale_y;

    color = first;
    this->duration = duration;
    this->mode = mode;
    this->angle = angle;
    unkcc = third;
    unk9d8 = 0;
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
    unk9d8 = 0;
    buffer = 0;

    for (s32 i = 0; i < 16; i++)
    {
        objects[i] = 0;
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
 * @param mode Transition mode.
 * @param duration Time the transition runs for.
 * @param angle Start angle of the corner points.
 * @param third Value kept at 0xCC.
 * @param flag Byte kept at 0xF4.
 * @return Always 1.
 */
s32 FieldClass152600::start(u32 first, u32 second, s8 mode, float duration, float angle, float third, u8 flag)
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

/** Image capture with the field heap's operator delete; vtable 0x152560. */
class FieldClass152560 : public LibImageCapture
{
public:
    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    virtual ~FieldClass152560();
};

FieldClass152560::~FieldClass152560()
{
}

// TODO: Field keeps its own copy of this (0x22B440) next to the capture's destructor, so it's inline in this unit.
inline void LibImageCapture::set_default_draw_bucket()
{
    draw_bucket = default_draw_bucket;
}

