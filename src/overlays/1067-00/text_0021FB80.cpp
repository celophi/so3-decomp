#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"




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

struct FieldObject29250
{
    u8 unk00[0x60];
    u8 unk60;
    u8 unk61[0x8F];
    u8 unkF0;
};

struct FieldObject22CC0
{
    u8 unk00[0x204];
    u32 flags;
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0021FCF0);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0021FE00);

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

    LibTransformOwner** models = unk5f0;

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002205E0);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00222840);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00222EF0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00222F50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00223A40);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00223FF0);

FieldClass152350::~FieldClass152350()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __ct__16FieldClass152350Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00224B90);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225550);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225610);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225700);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225790);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225800);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00225D80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226000);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226110);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226340);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002263B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __ct__16FieldClass152410Fv);

extern "C" void func_0020BC40(void* object);

/**
 * @brief Forward to the FieldClass151510 handler at 0x20BC40.
 * @param argument Receiver, passed through unchanged.
 */
extern "C" void func_00226980(void* argument)
{
    func_0020BC40(argument);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002269A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226A50);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226B90);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00226C10);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00227160);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00227280);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00204E40__16FieldClass152430Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002273B0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00205710__16FieldClass152430FPC10FieldVec4A);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002274F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00227610);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00227740);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00227840);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002278F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00227CC0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", update__16FieldClass152430Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00228DD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __dt__16FieldClass152430Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00228F80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __ct__16FieldClass152430Fv);

FieldClass152E50::~FieldClass152E50()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_002291B0);

s32 func_00229240(void* object)
{
    return 3;
}

void func_00229250(FieldObject29250* object)
{
    object->unk60 = object->unkF0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00229260);


/**
 * @brief Finish the object's packet.
 * @param object Object to forward.
 */
extern "C" void func_002292F0(void* object)
{
    lib_finish_packet(static_cast<LibTransformOwner*>(object));
}

void func_00229310(void* object)
{
    FieldContext29310* context = (FieldContext29310*)g_field_context_ref->context;
    FieldOwner29310* owner = context->owner;

    if (object == owner->linked)
    {
        owner->linked = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00229340);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00229440);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00229A80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00229E80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_00229FD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022A080);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022A160);

/**
 * @brief Finish the object's packet.
 * @param object Object to forward.
 */
extern "C" void func_0022A1C0(void* object)
{
    lib_finish_packet(static_cast<LibTransformOwner*>(object));
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022A1E0);

struct N50OwnerC4_1067 { u8 pad00[0x64]; u8 active; u8 pad65[0x5F]; ResidentPacket* owner; };

void func_0022A2D0(N50OwnerC4_1067* object)
{
    object->active = 1;
    void* adjusted = object;

    if (object != 0)
    {
        adjusted = (u8*)adjusted + 0x90;
    }

    resident_packet_submit(object->owner, adjusted);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022A310);

/** Partial object holding its slot in the owner's link table. */
typedef struct FieldObject2AA90
{
    u8 unk00[0xF1];
    u8 index;
} FieldObject2AA90;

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

/**
 * @brief Clear the object's slot in the owner's link table when it still holds the object.
 * @param object Linked object.
 */
extern "C" void func_0022AA90(FieldObject2AA90* object)
{
    void** links = ((FieldContext2AA90*)g_field_context_ref->context)->owner->linked;
    void** link = &links[object->index];

    if (object == *link)
    {
        *link = 0;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022AAD0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022AD90);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022AEF0);

FieldClass1525F0::~FieldClass1525F0()
{
    if (!unk14)
    {
        delete unk04;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022B080);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022B110);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022B1A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", __dt__16FieldClass178A90Fv);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022B450);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0021FB80", func_0022B480);
