#include "include_asm.h"
#include "overlays/lib/scene.h"
#include "clamp.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/text_001DED80_callbacks.h"
#include "overlays/1067-00/text_00202240_callbacks.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "ee.h"
#include "vu0.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_0022B490.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/field_class_152E90.h"
#include "overlays/1067-00/field_class_1530A0.h"

#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_002607B0.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/text_00212560.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/text_00293610.h"
#include "overlays/1067-00/text_0024C4B0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/text_002541F0.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/1067-00/field_frame.h"

extern "C" u8 D_001B6288;

extern "C" u8 D_001B628C;

extern "C" s32 func_00202310(void* object);

extern "C" void func_00206C10(FieldListObject* helper, FieldClass152F00* actor);

/**
 * @brief Prepare the actor's model state before its model nodes are refreshed.
 * @param actor Actor to prepare.
 * @return Nonzero when the actor is ready.
 */
extern "C" s32 func_002029D0(FieldClass152430* actor, s32 key);

extern "C" const char D_31A8E0[];

extern "C" const char D_31A8E8[];

extern "C" const char D_31A8D0[];

extern "C" const char D_31A8D8[];

/**
 * @brief Ask every listed type-1 loader to remove itself.
 * @return True when every type-1 loader was queued for removal.
 */
extern "C" bool func_0025E420();

/**
 * @brief Keep or start the context loader for a resource with a policy.
 * @param loader Field loader.
 * @param resource_index Resource the context loader must load.
 * @param policy Auxiliary policy the context loader must use.
 * @return The kept or new context loader.
 */
extern "C" FieldContextResourceLoader* func_00258980(FieldClass153CD0* loader, s32 resource_index, s32 policy);

/**
 * @brief Measure the largest free heap block.
 * @return Free bytes.
 */
extern "C" s32 func_004339F0();

// C ABI names of methods that this unit's C-style callers still use; the shared
// header limits them to C because their C++ declarations are class members.
extern "C" {
void func_00202580(void* object);

s32 func_00202620(void* object);

void func_00204370(void* object, u8 enable, s32 update);
}

typedef struct FieldTarget336B0
{
    u8 unk00[0x48];
    u32 value;
} FieldTarget336B0;

typedef struct FieldAttachment336B0
{
    u8 unk00[4];
    void* current;
    FieldTarget336B0* target;
} FieldAttachment336B0;

struct FieldObject234B0
{
    u8 unk00[0x1B0];
    FieldVector2624 vector;
    u8 unk1c0[0x44];
    u32 flags;
    u8 unk208[0x26C];
    float value;
    u8 unk478[0x14C];
    u8 current;
    u8 unk5c5;
    u8 previous;
};

struct FieldObject232640
{
    u8 unk00[0x388];
    void* table;
    u8 unk38c[0x28];
    u32 state;
    u8 unk3b8[3];
    u8 unk3bb_0_1 : 2;
    u8 mode : 1;
    u8 unk3bb_3_7 : 5;
    u8 unk3bc[0xC4];
    float value;
    u8 unk484[0x100];
    FieldAttachment336B0* attachment;
    u8 unk588[0x3C];
    u8 current;
    u8 previous;
    u8 unk5c6[6];
    u8 flags;
    u8 active : 1;
    u8 other : 7;
};

extern u8 D_3013A0[];
extern u8 D_3014A0[];
extern u8 D_301500[];


typedef struct FieldObject22E3A0
{
    u8 unk00[0x78];
    float unk78;
    FieldObject31E30* nested;
} FieldObject22E3A0;

struct FieldObject22DD50
{
    u8 unk00[0x10];
    FieldObject22E3A0* target;
    u8 unk14[8];
    float unk1c;
};

typedef struct FieldObject31E30Attached
{
    u8 unk00[0x94];
    float unk94;
} FieldObject31E30Attached;

struct FieldObject31E30
{
    u8 unk00[0x144];
    FieldObject31E30Attached* attached;
    u8 unk148[0xBC];
    u32 flags;
    u8 unk208[0x338];
    float unk540;
};

typedef struct FieldObject32710Attached
{
    u8 unk00[0x48];
    FieldObject32710Result* target;
} FieldObject32710Attached;

struct FieldObject32710
{
    u8 unk00[0x588];
    FieldObject32710Attached* attached;
};

struct FieldObject2320D0
{
    u8 unk00[0x548];
    void* target;
};

struct FieldObject232090
{
    u8 unk00[0x4A4];
    s8 value;
    u8 active : 1;
    u8 other : 7;
};

struct FieldObject233470
{
    u8 unk00[0x204];
    u32 flags;
    u8 unk208[4];
    float unk20c;
    float unk210;
    float unk214;
};

/** List node holding one of an actor's alternative models, with vtable D_152EE0 in main data. */
class FieldClass152EE0 : public FieldListObject
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Start with no model and both flags clear. */
    FieldClass152EE0()
    {
        model = 0;
        unk20_0 = 0;
        current = 0;
    }

    /** @brief Destroy the model unless it is the actor's current one, then destroy the node. */
    virtual ~FieldClass152EE0();

    u8 unk14[4];
    LibScene* model;
    s32 key;
    u8 unk20_0 : 1;
    u8 current : 1;
    u8 unk20_2_7 : 6;
};

/** Object in one of the actor's four slots at 0x590, with its vtable pointer after 0x14 bytes of data. */
class FieldSlotObject233710
{
public:
    u8 unk00[8];
    float unk08;
    u8 unk0c[8];

    /**
     * @brief Apply the two scalars.
     * @param first First scalar.
     * @param second Second scalar.
     */
    virtual void func_slot08(float first, float second);
};

/** Object a renderable entry's link points at, with its pending-update flag. */
struct FieldLinkTarget231B90
{
    u8 unk00[0x8D];
    u8 unk8d_0 : 1;
    u8 unk8d_1 : 1;
    u8 unk8d_2_7 : 6;
};

/** Partial link in a renderable entry's list at offset 0x5A4, with a colour. */
class FieldLink231B90 : public LibListSentinel
{
public:
    u8 unk0c[3];
    u8 kind;
    FieldLinkTarget231B90* target;
    u8 unk14[4];
    u8 unk18;
    u8 unk19[0x27];
    FieldVec4B color;
    s32 unk50;
};

/** Partial renderable entry holding its link list at offset 0x5A4. */
struct FieldRenderable231B90
{
    u8 unk00[0x5A4];
    LibListSentinel links;
};

/**
 * @brief Start the turn and clear the actor's vector at offset 0x1A0.
 * @return Always one.
 */
s32 FieldClass152D10::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    if (use_direction)
    {
        if (!actor->test_unk204(2))
        {
            direction.y = 0.0f;
        }

        func_00227740(actor, &direction, duration / 60.0f);
        actor->unk1a0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }
    else
    {
        func_00227610(actor, heading, duration / 60.0f);
        actor->unk1a0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    return 1;
}

s32 func_0022DD50(FieldObject22DD50* object)
{
    func_00231E30(object->target->nested, object->unk1c);
    return 1;
}

/**
 * @brief Pass the vector to the actor; FieldClass152F00 actors also get the value 10.
 * @return Always one.
 */
s32 FieldClass152D50::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    actor->func_00205710(&value);

    if (actor->unk78 & 8)
    {
        func_002040E0(actor, 10.0f);
        static_cast<FieldClass152F00*>(actor)->unk568 = 10.0f;
    }

    return 1;
}

/**
 * @brief Pass the script offset and the actor's event word to the field script.
 * @return Always one.
 */
s32 FieldClass152D70::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;

    reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_0021DC60(offset, (actor->unk70 << 16) | 0x201);
    return 1;
}

/**
 * @brief Store the vector and the two floats that movement mode 1 uses.
 * @param actor Actor to update.
 * @param target Vector stored at offset 0x4F0.
 * @param first Float stored at offset 0x48C.
 * @param second Float stored at offset 0x490.
 */
static inline void set_mode1_parameters(FieldClass152F00* actor, const FieldVec4A& target, float first, float second)
{
    actor->unk4f0 = target;
    actor->unk48c = first;
    actor->unk490 = second;
}

/**
 * @brief Store the mode and copy the parameters that mode uses.
 * @return Always one.
 */
s32 FieldClass152D90::execute()
{
    FieldClass152F00* actor = static_cast<FieldClass152F00*>(static_cast<FieldClass152E50*>(owner)->unk7c);

    actor->unk5c4 = mode;

    if (actor->unk5c4 == 1)
    {
        actor->unk500.w = 0.0f;
    }

    switch (mode)
    {
    case 1:
        set_mode1_parameters(actor, unk20, unk54, unk58);
        func_00231E30(reinterpret_cast<FieldObject31E30*>(actor), unk44);
        break;
    case 2:
        actor->unk468 = unk48;
        actor->unk46c = unk4c;
        actor->unk470 = unk50;
        func_00231E30(reinterpret_cast<FieldObject31E30*>(actor), unk44);
        actor->unk3e0 = unk30;
        break;
    }

    return 1;
}

/**
 * @brief Test the states selected by the flags.
 * @return Zero while the actor is still busy, otherwise one.
 */
s32 FieldClass152DB0::execute()
{
    FieldClass152E50* list = static_cast<FieldClass152E50*>(owner);
    FieldClass152430* actor = list->unk7c;

    if (actor->unk78 & 8)
    {
        FieldClass152F00* mover = static_cast<FieldClass152F00*>(actor);
        u32 busy;
        u32 wanted;

        if (!unk20_0)
        {
            if (mover->test_unk204(0x40))
            {
                started_with_0x40 = 1;
            }
            else
            {
                started_with_0x40 = 0;
            }
        }

        if (!started_with_0x40 && mover->test_unk204(0x40))
        {
            list->unk78 = 10.0f;
            return 0;
        }

        wanted = 0;
        busy = 0;

        if (flags & 1)
        {
            wanted |= 1;

            if (mover->unk5c4 != 0)
            {
                busy |= 1;
            }
        }

        if (flags & 2)
        {
            wanted |= 2;

            if (mover->unk5c4 == 2 && mover->test_unk204(0x8000))
            {
                busy |= 2;
            }
        }

        if (flags & 4)
        {
            wanted |= 4;

            if (!mover->test_unk204(0x20003000))
            {
                busy |= 4;
            }
        }

        if (flags & 8)
        {
            wanted |= 8;

            if (!mover->test_unk204(0x4000))
            {
                busy |= 8;
            }
        }

        if (flags & 0x10)
        {
            wanted |= 0x10;

            const FieldVec4A* motion = &mover->unk180;

            if (motion->x != 0.0f || motion->y != 0.0f || motion->z != 0.0f)
            {
                busy |= 0x10;
            }
        }

        if (flags & 0x80000000)
        {
            if (busy != 0)
            {
                list->unk78 = 1.0f;
                return 0;
            }
        }
        else if (wanted != 0 && busy == wanted)
        {
            list->unk78 = 1.0f;
            return 0;
        }
    }
    else if (actor->unk78 & 0x2000)
    {
        if (actor->func_002039C0())
        {
            list->unk78 = 1.0f;
            return 0;
        }
    }

    return 1;
}

bool FieldClass1570D0::func_002039C0() const
{
    return unk2f0;
}

/**
 * @brief Wait for bit zero of the owning actor's state word to clear.
 *
 * Keep the command-list timer at one while waiting.
 * @return Zero while the bit is set, otherwise one.
 */
s32 FieldClass152DD0::execute()
{
    FieldClass152E50* owner = static_cast<FieldClass152E50*>(this->owner);
    s32 enabled = (owner->unk7c->unk204 & 1) ? 1 : 0;

    if (enabled)
    {
        owner->unk78 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Move the w component of the actor's vector at offset 0x50 towards the target over the duration.
 * @return One when complete, otherwise zero.
 */
s32 FieldClass152DF0::execute()
{
    FieldClass152430* actor = static_cast<FieldClass152E50*>(owner)->unk7c;
    FieldVec4B value(actor->unk50);
    float w;

    if (unk2c == 0.0f)
    {
        unk20 = value.w;
    }

    actor->unk204 |= 1;
    unk2c += g_frame_ticks;

    if (unk28 != 0.0f && !(unk28 <= unk2c))
    {
        w = unk20 + (unk2c * (unk1c - unk20)) / unk28;
    }
    else
    {
        w = unk1c;
    }

    value.w = w;
    // TODO: the copy's dead stack store says the vector at 0x50 is a FieldVec4B here, but FieldClass150F90 declares it
    // FieldVec4A (its constructor's chained assignment needs that).
    reinterpret_cast<FieldVec4B&>(actor->unk50) = value;
    actor->func_00204EC0((void*)unk24);

    if (unk28 <= unk2c)
    {
        actor->unk204 &= ~1;
        return 1;
    }

    return 0;
}

/**
 * @brief Initialize the scalar command.
 * @param value Target value.
 * @param word Word passed to the actor callback.
 * @param duration Duration.
 */
FieldClass152DF0::FieldClass152DF0(float value, u32 word, float duration)
{
    unk18 = 0x10013;
    unk28 = duration;
    unk2c = 0.0f;
    unk24 = word;
    unk1c = value;
}

/**
 * @brief Detach the command list's actor and invoke its removal handler.
 * @return Always one.
 */
s32 FieldClass152E10::execute()
{
    func_001DEDF0(g_field_context_ref->context->unk04, static_cast<FieldClass152E50*>(owner)->unk7c);
    return 1;
}

/**
 * @brief Store the command's value in the owning list's timer.
 * @return Always one.
 */
s32 FieldClass152E30::execute()
{
    static_cast<FieldClass152E50*>(owner)->unk78 = unk1c;
    return 1;
}

/**
 * @brief Test the timer and remaining nodes, ignoring a lone command 0x100AB.
 * @return One when the timer is active or a node other than a lone 0x100AB command remains.
 */
s32 FieldClass152E50::func_00239880()
{
    s32 count = node_count;

    if (1 < count)
    {
        return FieldClass152FA0::func_00239880();
    }

    if (unk78 > 0.0f)
    {
        return 1;
    }

    if (count == 0)
    {
        return 0;
    }

    return static_cast<FieldClass150440*>(reinterpret_cast<FieldClass150060*>(sentinel.next))->unk18 != 0x100AB;
}

inline FieldClass155690::~FieldClass155690()
{
}

FieldClass1526E0::~FieldClass1526E0()
{
}

inline FieldClass152740::~FieldClass152740()
{
}

FieldClass152710::~FieldClass152710()
{
}

/** @brief Point offset 0x50 at the embedded Lib object, clear state bit 3 and set the handle to -3. */
void FieldClass152740::func_slot24()
{
    unk50 = &unk60;
    unk4c_3 = 0;
    unk24 = -3;
}

FieldClass152770::~FieldClass152770()
{
}

FieldClass152790::~FieldClass152790()
{
}

FieldClass1527B0::~FieldClass1527B0()
{
}

FieldClass1527D0::~FieldClass1527D0()
{
}

FieldClass152810::~FieldClass152810()
{
}

FieldClass152830::~FieldClass152830()
{
}

FieldClass152850::~FieldClass152850()
{
}

FieldClass152870::~FieldClass152870()
{
}

FieldClass152890::~FieldClass152890()
{
}

FieldClass1528B0::~FieldClass1528B0()
{
}

FieldClass1528D0::~FieldClass1528D0()
{
}

FieldClass1528F0::~FieldClass1528F0()
{
}

FieldClass152910::~FieldClass152910()
{
}

FieldClass152930::~FieldClass152930()
{
}

FieldClass152950::~FieldClass152950()
{
}

FieldClass152970::~FieldClass152970()
{
}

FieldClass152990::~FieldClass152990()
{
}

FieldClass1529B0::~FieldClass1529B0()
{
}

FieldClass1529D0::~FieldClass1529D0()
{
}

FieldClass1529F0::~FieldClass1529F0()
{
}

FieldClass152A10::~FieldClass152A10()
{
}

FieldClass152A30::~FieldClass152A30()
{
}

FieldClass152A50::~FieldClass152A50()
{
}

FieldClass152A70::~FieldClass152A70()
{
}

FieldClass152A90::~FieldClass152A90()
{
}

FieldClass152AB0::~FieldClass152AB0()
{
}

FieldClass152AD0::~FieldClass152AD0()
{
}

FieldClass152AF0::~FieldClass152AF0()
{
}

FieldClass152B10::~FieldClass152B10()
{
}

FieldClass152B30::~FieldClass152B30()
{
}

FieldClass152B50::~FieldClass152B50()
{
}

FieldClass152B70::~FieldClass152B70()
{
}

FieldClass152B90::~FieldClass152B90()
{
}

FieldClass152BB0::~FieldClass152BB0()
{
}

FieldClass152BD0::~FieldClass152BD0()
{
}

FieldClass152BF0::~FieldClass152BF0()
{
}

FieldClass152C10::~FieldClass152C10()
{
}

FieldClass152C30::~FieldClass152C30()
{
}

FieldClass152C50::~FieldClass152C50()
{
}

FieldClass152C90::~FieldClass152C90()
{
}

FieldClass152CB0::~FieldClass152CB0()
{
}

FieldClass152CD0::~FieldClass152CD0()
{
}

FieldClass152CF0::~FieldClass152CF0()
{
}

FieldClass152D10::~FieldClass152D10()
{
}

FieldClass152D30::~FieldClass152D30()
{
}

FieldClass152D50::~FieldClass152D50()
{
}

FieldClass152D70::~FieldClass152D70()
{
}

FieldClass152D90::~FieldClass152D90()
{
}

FieldClass152DB0::~FieldClass152DB0()
{
}

FieldClass152DD0::~FieldClass152DD0()
{
}

FieldClass152DF0::~FieldClass152DF0()
{
}

FieldClass152E10::~FieldClass152E10()
{
}

FieldClass152E30::~FieldClass152E30()
{
}

extern "C" void func_002307D0(FieldClass152E90* object);

/**
 * @brief Report whether a list traversal has reached a null link.
 * @param node Traversal link to inspect.
 * @return True when the link is null.
 */
static inline bool null_node(const FieldClass150060* node)
{
    if (node)
    {
        return false;
    }

    return true;
}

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

/** Partial FieldListObject subclass with vtable D_152EB0 in main data. */
class FieldClass152EB0 : public FieldListObject
{
public:
    /** @brief Start with the words at 0x1C and 0x20 clear. */
    FieldClass152EB0()
    {
        unk1c = 0;
        unk20 = 0;
    }

    /** @brief Destroy the object. */
    virtual ~FieldClass152EB0();

    /**
     * @brief Bind the request to an actor and take the actor's word at 0x70.
     * @param actor Actor to bind.
     * @param kind Request kind.
     */
    void bind(FieldClass152F00* actor, u8 kind)
    {
        owner = actor;
        unk24 = kind;
        unk1c = 0;
        unk18 = owner->unk70;
    }

    FieldClass152F00* owner;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    u8 unk24;
    u8 unk25[3];
};

FieldClass152EB0::~FieldClass152EB0()
{
}

s32 func_00231110(FieldObject152EB0* object)
{
    return 9;
}

void func_00231120(FieldObject152EB0* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Test the actor's unk204 flags.
 * @param actor Actor to test.
 * @param mask Flags to test.
 * @return One when any flag in the mask is set, otherwise zero.
 */
static inline u8 test_flags(FieldClass152F00* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
}

/**
 * @brief Swing a dangling slot's entry transform under gravity towards the ground, keeping it at its rest length
 * from the transform, then turn the entry to point along the result.
 * @param slot Slot to update.
 */
extern "C" void func_00231150(FieldClass152F00Slot* slot)
{
    if (!slot->unk40_0)
    {
        slot->unk40_0 = 1;

        if (!static_cast<LibTransform*>(slot->entry)->matrix_ready)
        {
            static_cast<LibTransform*>(slot->entry)->update_transform_matrix();
        }

        FieldVec4A anchor;
        LibTransform* entry = static_cast<LibTransform*>(slot->entry);
        anchor.x = entry->base_transform.m[0][3];
        anchor.y = entry->base_transform.m[1][3];
        anchor.z = entry->base_transform.m[2][3];
        anchor.w = 1.0f;

        if (!static_cast<LibTransform*>(slot->child)->matrix_ready)
        {
            static_cast<LibTransform*>(slot->child)->update_transform_matrix();
        }

        FieldVec4A tip;
        LibTransform* child = static_cast<LibTransform*>(slot->child);
        tip.x = child->transform.m[0][3];
        tip.y = child->transform.m[1][3];
        tip.z = child->transform.m[2][3];
        tip.w = 1.0f;

        FieldDelta delta = field_delta(anchor, tip);
        slot->unk30 = field_length(delta);
        slot->unk34 = delta.y;
        LibTransform* transform = static_cast<LibTransform*>(slot->transform);
        delta.x = matrix_row_vector(transform->base_transform, 0).w;
        delta.y = matrix_row_vector(transform->base_transform, 1).w;
        delta.z = matrix_row_vector(transform->base_transform, 2).w;
        delta.w = 1.0f;
        slot->unk38 = delta.y - tip.y;
        slot->unk10 = tip;
    }

    if (!static_cast<LibTransform*>(slot->entry)->matrix_ready)
    {
        static_cast<LibTransform*>(slot->entry)->update_transform_matrix();
    }

    FieldVec4A base;
    LibTransform* entry = static_cast<LibTransform*>(slot->entry);
    ResidentContextRef* context = g_field_context_ref;
    base.x = entry->transform.m[0][3];
    base.y = entry->transform.m[1][3];
    base.z = entry->transform.m[2][3];
    base.w = 1.0f;
    float ground = reinterpret_cast<FieldClass153CD0*>(context->context->unk08)
                       ->func_00259270(reinterpret_cast<const FieldVec4B*>(&slot->unk10), 0);

    if (!test_flags(slot->owner, 2))
    {
        slot->unk3c += 980.665f;
        float y = slot->unk10.y;
        slot->unk10.y = y + 0.1f * (slot->unk3c * g_frame_seconds);

        if (y != ground)
        {
            float limit = ground - slot->unk38;

            if (limit < slot->unk10.y)
            {
                slot->unk10.y = limit;
                slot->unk3c = 0.0f;
            }
        }
    }

    FieldVec4A offset;
    offset.x = slot->unk10.x - base.x;
    offset.y = slot->unk10.y - base.y;
    offset.z = slot->unk10.z - base.z;
    offset.w = slot->unk10.w;
    offset.w = 1.0f;
    float scale = slot->unk30 / field_vector_length(offset);
    offset.x *= scale;
    offset.y *= scale;
    offset.z *= scale;

    if (test_flags(slot->owner, 2))
    {
        slot->unk3c = 10.0f * ((base.y + offset.y - slot->unk10.y) / g_frame_seconds);
    }

    slot->unk10.x = base.x + offset.x;
    slot->unk10.y = base.y + offset.y;
    slot->unk10.z = base.z + offset.z;
    slot->unk10.w = base.w;

    if (!static_cast<LibTransform*>(slot->transform)->matrix_ready)
    {
        static_cast<LibTransform*>(slot->transform)->update_transform_matrix();
    }

    LibMatrix44Value matrix = *static_cast<LibTransform*>(slot->transform)->get_transform_matrix();
    matrix.m[0][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[2][3] = 0.0f;
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    offset.w = 1.0f;
    func_00433730(&matrix, &offset, &offset);
    offset.y += slot->unk34;
    FieldVec4B rotation;
    const FieldVec4A& zero = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    base = zero;
    offset.x *= -1.0f;
    offset.y *= -1.0f;
    offset.z *= -1.0f;
    offset.w = 1.0f;
    lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&base), reinterpret_cast<LibVector4*>(&offset), 0.0f);
    lib_quaternion_from_euler(&rotation, &base.x);
    static_cast<LibTransform*>(slot->entry)->set_orientation(reinterpret_cast<const LibVector4*>(&rotation));
    LibTransform* rotated = static_cast<LibTransform*>(slot->entry);
    rotated->transform_dirty = 1;
    rotated->matrix_ready = 0;
    rotated->unk51 = 0;
    static_cast<LibTransform*>(slot->entry)->update_transform_matrix();
}

/**
 * @brief Build a model node's scene from its 'CHAR' resource and move the scene's objects into the main renderer.
 *
 * The scene is built against a temporary renderer. The light list's colour at 0x310 is saved before the build and
 * written back afterwards with negative components clamped to zero.
 * @param node Model node to fill.
 * @param resource Model resource.
 * @param key Resource key stored in the node.
 */
extern "C" void func_002316A0(FieldClass152EE0* node, void* resource, u32 key)
{
    if (node->model)
    {
        node->model->destroy();
        node->model = 0;
    }

    node->model = new (0) FieldClass158820;

    if (node->model == 0)
    {
        return;
    }

    LibRenderer* renderer = new (0) LibRenderer(g_display);

    if (renderer == 0)
    {
        return;
    }

    node->key = key;
    float red = g_light_list->unk310.x;
    float green = g_light_list->unk310.y;
    float blue = g_light_list->unk310.z;
    lib_scene_use_data(node->model, (u8*)RESIDENT_ALIGN_RESOURCE(resource));
    u8 saved = D_001B655C;

    if (!lib_scene_build_objects(node->model, g_display, g_update_list, g_light_list, g_display_manager, renderer, 1))
    {
        return;
    }

    func_004724A0(node->model);

    LibListSentinel* object;
    LibListSentinel* next = renderer->sentinel.previous;

    for (;;)
    {
        if (&renderer->sentinel == next)
        {
            break;
        }

        object = next;
        next = next->previous;
        lib_object_detach_owner(object);
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, object, -1);
    }

    node->model->renderer = static_cast<LibRenderer*>(g_renderer);
    static_cast<LibRenderer*>(g_renderer)->unk4458->unk9d = saved;

    LibLightList* lights = g_light_list;

    if (red < 0.0f)
    {
        red = 0.0f;
    }

    if (green < 0.0f)
    {
        green = 0.0f;
    }

    if (blue < 0.0f)
    {
        blue = 0.0f;
    }

    lights->unk310.x = red;
    lights->unk310.y = green;
    lights->unk310.z = blue;
    delete renderer;
    func_00472A00(node->model, true);
}

/**
 * @brief Test whether either ring holds an entry.
 * @param rings Queue to test.
 * @return True when the delete or the release ring is not empty.
 */
static inline bool rings_have_entries(const FieldClass153590* rings)
{
    s32 next = rings->delete_read + 1;

    if (next >= 128)
    {
        next = 0;
    }

    if (rings->delete_write != next)
    {
        return true;
    }

    next = rings->release_read + 1;

    if (next >= 128)
    {
        next = 0;
    }

    if (rings->release_write != next)
    {
        return true;
    }

    return false;
}

/**
 * @brief Step the request through its memory check, delay and release stages; free it when done or when the actor is gone.
 * @param request Request to step.
 */
extern "C" void func_002318C0(FieldClass152EB0* request)
{
    FieldClass152F00* actor = reinterpret_cast<FieldClass152F00*>(
        func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), request->unk18, 8));
    ResidentContext* context = g_field_context_ref->context;

    if (context->unkde_1 || !actor)
    {
        lib_object_detach_owner(request);
        request->func_001DD7B0();
        return;
    }

    switch (request->unk24)
    {
        case 0:
            if (!(actor->unk5cd_3 ? actor->unk5cd_4 : 0))
            {
                break;
            }

            if (func_004339F0() < 0x100000)
            {
                field_reclaim_loader_buffers(static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30), 0);

                if (func_004339F0() < 0x100000)
                {
                    return;
                }
            }

            if (request->owner->func_002378E0())
            {
                break;
            }

            return;
        case 1:
            if (request->unk20 > 0)
            {
                request->unk20--;
                return;
            }

            request->owner->func_00204E40(1);
            request->unk24 = 2;
            request->unk1c = 2;
            return;
        case 2:
            if (rings_have_entries(static_cast<FieldClass153590*>(g_field_context_ref->context->unk40)))
            {
                return;
            }

            if (request->unk1c > 0)
            {
                request->unk1c--;
                return;
            }

            {
                FieldClass152F00* owner = request->owner;
                func_00201870(context->unk2c, owner->unk74, owner->unk3ac);
                owner->unk5cd_4 = 0;
                owner->unk56c = 0;
            }

            break;
    }

    lib_object_detach_owner(request);
    request->func_001DD7B0();
}

/**
 * @brief Run the base handler, then copy the position to the attached object and pass the argument on to it.
 * @param arg Argument passed through.
 */
void FieldClass152F00::func_00204EC0(void* arg)
{
    FieldClass150EB0::func_00204EC0(arg);

    if (unk548)
    {
        FieldClass150F90* attached = static_cast<FieldClass150F90*>(unk548);
        reinterpret_cast<FieldVec4B&>(attached->unk50) = reinterpret_cast<const FieldVec4B&>(unk50);
        static_cast<FieldClass150F90*>(unk548)->func_00204EC0(arg);
    }
}

/**
 * @brief Set the colour of each renderable entry's first kind 6 link to white or black, following the lit flag.
 *
 * Runs only while the refresh flag is set and clears it once the colour is white.
 * @param actor Object whose renderable entries are updated.
 */
extern "C" void func_00231B90(FieldClass152F00* actor)
{
    if (!actor->unk4a5_4)
    {
        return;
    }

    u8 lit = actor->unk4a5_3;
    FieldVec4A color;

    if (lit)
    {
        color = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    }
    else
    {
        color = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    for (FieldRenderable231B90* entry = static_cast<FieldRenderable231B90*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), 0));
         entry != 0;
         entry = static_cast<FieldRenderable231B90*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), entry)))
    {
        LibListSentinel* links = &entry->links;

        if (links == 0)
        {
            continue;
        }

        for (FieldLink231B90* link = static_cast<FieldLink231B90*>(links->next); !at_list_end(links, link);
             link = static_cast<FieldLink231B90*>(link->next))
        {
            if (link->kind == 6)
            {
                link->color = color;

                if (!(link->color.x == 1.0f && link->color.y == 1.0f && link->color.z == 1.0f && link->color.w == 1.0f))
                {
                    if (link->unk18 != 1 && link->target)
                    {
                        link->target->unk8d_1 = true;
                    }

                    link->unk18 = 1;
                    link->unk50 = 0;
                }
                else
                {
                    link->unk50 = 2;
                }

                break;
            }
        }
    }

    if (lit)
    {
        actor->unk4a5_4 = false;
    }
}

/** @brief Refresh the attachments, then the child objects while the object may act. */
void FieldClass152F00::func_001DE3B0()
{
    if (unk5cd_2 && !(unk5cd_3 && unk5cd_4))
    {
        return;
    }

    FieldClass152430::func_001DE3B0();

    if (func_00204420() && slot_count)
    {
        for (s32 i = 0; i < slot_count; i++)
        {
            if (unk494[i] != 0)
            {
                func_00231150(unk494[i]);
            }
        }
    }
}

void func_00231E30(FieldObject31E30* object, float value)
{
    object->unk540 = value;

    if (object->attached != 0)
    {
        object->attached->unk94 = value;
    }
}

/**
 * @brief Point a slot at its owner, transform, entry and child.
 * @param slot Slot to fill.
 * @param owner Owning actor.
 * @param transform Owner's transform.
 * @param entry Scene entry.
 * @param child Entry child.
 */
static inline void bind_slot(FieldClass152F00Slot* slot, FieldClass152F00* owner, void* transform, void* entry, void* child)
{
    slot->owner = owner;
    slot->transform = transform;
    slot->entry = entry;
    slot->child = child;
}

/**
 * @brief Fill the actor's slots from the scene entries whose name starts with the D_31A8D0 prefix, each with its first
 * child named with the D_31A8D8 prefix.
 * @param actor Actor whose slots are filled.
 * @param create Nonzero to allocate each slot; zero to refill the existing ones, stopping at the first empty one.
 */
extern "C" void func_00231E50(FieldClass152F00* actor, s32 create)
{
    if (actor->slot_count == 0)
    {
        return;
    }

    s32 found = 0;
    s32 count = static_cast<LibScene*>(actor->unk7c)->header->count;

    for (s32 i = 0; i < count; i++)
    {
        void* entry = static_cast<LibScene*>(actor->unk7c)->entries[i].handle;

        if (entry == 0)
        {
            continue;
        }

        s32 children = lib_get_entry_child_count(static_cast<LibScene*>(actor->unk7c), i);

        if (children == 0)
        {
            continue;
        }

        char name[32];
        lib_copy_entry_name(static_cast<LibScene*>(actor->unk7c), i, name);

        if (strncmp(name, D_31A8D0, 5) != 0)
        {
            continue;
        }

        void* child = 0;

        for (s32 j = 0; j < children; j++)
        {
            lib_copy_entry_name(static_cast<LibScene*>(actor->unk7c), lib_get_entry_child_index(static_cast<LibScene*>(actor->unk7c), i, j), name);

            if (strncmp(name, D_31A8D8, 7) == 0)
            {
                child = lib_get_entry_child(static_cast<LibScene*>(actor->unk7c), i, j);
                break;
            }
        }

        if (child == 0)
        {
            continue;
        }

        FieldClass152F00Slot* slot;

        if (create)
        {
            slot = new FieldClass152F00Slot;
        }
        else
        {
            slot = actor->unk494[found];

            if (slot == 0)
            {
                return;
            }
        }

        bind_slot(slot, actor, actor->unk80, entry, child);

        if (create)
        {
            slot->unk40_0 = 0;
        }

        actor->unk494[found] = slot;
        found++;

        if (found >= actor->slot_count)
        {
            return;
        }
    }
}

void func_00232090(FieldObject232090* object, s8 value)
{
    if (value > 4)
    {
        value = 4;
    }

    object->value = value;
    object->active = 1;
}

void func_002320D0(FieldObject2320D0* object, bool value)
{
    if (object->target != 0)
    {
        func_00206200(static_cast<FieldListAC*>(object->target), value);
    }
}

void func_00232100(FieldObject2320D0* object, bool enable, s32 update)
{
    func_00204370(object, enable, update);

    if (object->target != 0)
    {
        func_00206200(static_cast<FieldListAC*>(object->target), enable);
    }
}

/**
 * @brief Drop the motion list's current node and release its two blend nodes.
 * @param motion Motion list to clear.
 */
static inline void clear_nodes(FieldClass1502E0* motion)
{
    motion->unk7c = 0;

    for (s32 i = 0; i < 2; i++)
    {
        if (motion->unk80[i])
        {
            motion->unk80[i]->func_001DD7B0();
            motion->unk80[i] = 0;
        }
    }
}

/**
 * @brief Set the motion list's animation target and loop flag, and rebind the current node's channel to it.
 * @param motion Motion list to update.
 * @param target Animation target.
 * @param loop Whether flag 0x100 is set.
 */
static inline void bind_target(FieldClass1502E0* motion, u32 target, bool loop)
{
    motion->unk8c = target;

    if (loop)
    {
        motion->unkb4 |= 0x100;
    }
    else
    {
        motion->unkb4 &= ~0x100;
    }

    FieldClass150280* node = motion->unk7c;

    if (node && motion->unk8c)
    {
        if (node->unk14 && motion->unk8c)
        {
            node->unk28 = lib_animation_find_channel(node->unk14, reinterpret_cast<const void*>(motion->unk8c), 10, 0);
        }
        else
        {
            node->unk28 = 0;
        }
    }
}

/**
 * @brief Make a model the actor's current one (offset 0x7C) and bind its transform entries.
 *
 * The motion list replays its current node on the new model, drops its nodes and rebinds its target.
 * @param actor Actor to update.
 * @param model Model to switch to.
 * @param flag Nonzero when the model's node is being released.
 */
extern "C" void func_00232150(FieldClass152F00* actor, LibScene* model, s32 flag)
{
    if (actor->unk7c == model)
    {
        return;
    }

    actor->unk7c = model;
    actor->unk80 = lib_find_transform_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A8E0);

    if (actor->unk80)
    {
        static_cast<LibTransformOwner*>(actor->unk80)->set_orientation(reinterpret_cast<const LibVector4*>(&actor->unk30));
        static_cast<LibTransformOwner*>(actor->unk80)->set_scale_vector(reinterpret_cast<const LibVector4*>(&actor->unk40));
        static_cast<LibTransformOwner*>(actor->unk80)->set_translation_vector(reinterpret_cast<const LibVector4*>(&actor->unk20));
    }

    FieldClass1502E0* motion = actor->unk3a0;

    if (motion == 0)
    {
        return;
    }

    FieldClass150280* node = motion->unk7c;

    if (node)
    {
        float start = node->unk30;
        motion->func_001E8E00(node->unk54, motion->unkb4, start, node->unk2c,
                              node->unk2c < 0.0f ? -1.0f * node->unk2c : 0.0f, node->unk60, node->unk34);
    }

    clear_nodes(actor->unk3a0);

    if (flag)
    {
        actor->unk3a0->unkb4 &= ~0x400;
    }
    else
    {
        actor->unk3a0->unkb4 |= 0x400;
    }

    actor->unk380 = reinterpret_cast<u32>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A8E8));
    bind_target(actor->unk3a0, actor->unk380, (actor->unk3a0->unkb4 & 0x100) != 0);
}

/**
 * @brief Make one of the actor's model nodes current: the one with the key, or with key -1 the last flagged one.
 * @param actor Actor to update.
 * @param key Node key, or -1.
 */
extern "C" void func_00232360(FieldClass152F00* actor, u32 key)
{
    LibListSentinel* node = &actor->unk3f0.sentinel;
    FieldClass152EE0* found = 0;

    for (;;)
    {
        node = node->next;

        if (&actor->unk3f0.sentinel == node)
        {
            break;
        }

        FieldClass152EE0* shape = reinterpret_cast<FieldClass152EE0*>(node);
        shape->current = 0;

        if (key == -1)
        {
            if (shape->unk20_0)
            {
                found = shape;
            }
        }
        else if (key == shape->key)
        {
            found = shape;
        }
    }

    if (found != 0)
    {
        func_00472A00(static_cast<LibScene*>(actor->unk7c), true);
        func_00232150(actor, found->model, found->unk20_0);
        func_00472A00(static_cast<LibScene*>(actor->unk7c), false);
        func_00234110(actor);
        found->current = 1;
    }
}


/**
 * @brief Detach and release every shape in the actor's list, noting on each whether its record was handed back.
 * @param actor Actor to update.
 */
extern "C" void func_00232450(FieldClass152F00* actor)
{
    FieldClass152EE0* shape;
    LibListSentinel* node = actor->unk3f0.sentinel.next;

    for (;;)
    {
        if (&actor->unk3f0.sentinel == node)
        {
            break;
        }

        shape = reinterpret_cast<FieldClass152EE0*>(node);
        node = node->next;

        if (shape->unk20_0 && shape->model)
        {
            func_00232150(actor, shape->model, 1);
            shape->current = 1;
        }
        else
        {
            shape->current = 0;
        }

        lib_object_detach_owner(shape);
        shape->func_001DD7B0();
    }
}

extern FieldClass152F00* D_001B6434;

/**
 * @brief Load one of the actor's alternative models from its 'CHAR' resource and add its node to the actor's list.
 * @param actor Actor to update.
 * @param key Resource key.
 */
extern "C" void func_00232520(FieldClass152F00* actor, u32 key)
{
    FieldClass152EE0* node = new FieldClass152EE0;

    if (node != 0)
    {
        void* resource = func_00201EA0(g_field_context_ref->context->unk2c, 'CHAR', key, 0);

        if (resource != 0)
        {
            D_001B6434 = actor;
            func_002316A0(node, resource, key);
            D_001B6434 = 0;
            actor->unk3f0.append_node(node, -1);
        }
    }
}

void func_00232640(FieldObject232640* object, u8 flags)
{
    if ((flags & 4) == 0)
    {
        object->table = object->mode ? D_3014A0 : D_3013A0;
        object->state = 0;
    }
}

void func_00232690(FieldObject232640* object, u8 flags, float value)
{
    if (object->current != 3)
    {
        object->previous = object->current;
    }

    object->current = 3;
    object->active = 0;
    object->flags = flags;
    object->value = value;

    if ((flags & 4) == 0)
    {
        object->table = object->mode ? D_3014A0 : D_3013A0;
        object->state = 0;
    }
}

FieldObject32710Result* func_00232710(FieldObject32710* object)
{
    if (object->attached == 0)
    {
        return 0;
    }

    return object->attached->target;
}

/**
 * @brief Queue the actor's 0x2E animation on its command list, then switch the list to mode 2, pick the actor's idle
 * table and mark its player.
 * @param actor Actor to update.
 */
void func_00232730(FieldClass150EB0* actor)
{
    FieldClass150D30* command = new FieldClass150D30(actor->unk3ac | 0x2E0000, 1, 1.0f, 0.0f, -1.0f, 15.0f, 1);
    actor->unk384->append_node(command, -1);

    func_002004E0(static_cast<FieldClass150D50*>(actor->unk384), 2);
    actor->unk308 = 2;
    actor->unk388 = actor->unk3bb_2 ? D_3014A0 : D_3013A0;

    if (actor->unk3a0->unk7c)
    {
        actor->unk3a0->unk7c->unk5c = 1;
    }

    actor->unk3b4 = 0;
    actor->unk3a0->unkb4 |= 0x100;
}

/**
 * @brief Start the actor's selected reaction when it has one.
 * @param actor Actor to update.
 * @return One when the reaction started, otherwise zero.
 */
s32 func_00232890(FieldClass150EB0* actor)
{
    if (!actor->unk3a0 || !actor->unk384)
    {
        return 0;
    }

    actor->unk384->func_001DD730();
    actor->unk3b4 = 0x10000;
    actor->unk3a0->func_001E8E00(actor->unk3ac | 0x2A0000, 12, 0.0f, 0.0f, 10.0f, 1.0f, -1.0f);
    actor->unk3a0->unkb4 &= ~0x100;
    actor->unk388 = D_301500;
    return 1;
}

/**
 * @brief Set up the actor's motion after it starts.
 * @param actor Actor to set up.
 * @param mode Setup mode; the start passes zero.
 */
extern "C" void func_00231E50(FieldClass152F00* actor, s32 mode);

/**
 * @brief Start the actor: unless it is held, run the base start, mark it started and set up its motion; a held
 * actor only clears its first two state bits.
 * @return Zero when the base start fails, otherwise one.
 */
s32 FieldClass152F00::func_00205140()
{
    if (!unk5cd_2)
    {
        if (!start())
        {
            return 0;
        }

        func_00231E50(this, 0);
    }
    else
    {
        unk8c_0 = 0;
        unk8c_1 = 0;
    }

    return 1;
}

s32 func_00232A10(void* object)
{
    if (func_00202620(object) == 0)
    {
        return 0;
    }

    func_00234110(object);
    return 1;
}

/**
 * @brief Switch the actor to mode 5 and set its scaled push vector.
 * @param actor Actor to push.
 * @param direction Push direction.
 */
void func_00232A60(FieldClass152F00* actor, const FieldVec4B* direction)
{
    if (actor->unk204 & 0x40)
    {
        return;
    }

    if (actor->unk5c4 != 5)
    {
        actor->unk5c7 = actor->unk5c4;
        actor->unk5c4 = 5;
    }

    actor->unk5bc = 0.0f;
    actor->unk520.set(*direction);
    actor->unk520 *= 1.5f;
}

extern "C" FieldShapeRecord20* D_001B6438;

/**
 * @brief Test whether an actor can be pushed aside (bit 0x20000 at offset 0x204).
 * @param actor Actor to test.
 * @return One when it can, otherwise zero.
 */
static inline s32 is_pushable(const FieldClass152430* actor)
{
    if (actor->unk204 & 0x20000)
    {
        return 1;
    }

    return 0;
}

// TODO: This fills FieldClass152F00's vtable slot 0x60 (func_002039A0, which returns s32), and func_00221450 passes
// its result on unmasked, but only a u8 return matches here, so I think the original prototypes disagreed.
/**
 * @brief Move an actor towards a free spot: first try pushing the touched actor aside, then try the requested move
 *        and moves turned up to 50 degrees either way.
 * @param actor Actor receiver.
 * @param channel Actor's channel.
 * @param other Shape the actor is tested against.
 * @param position Actor position.
 * @param offset Requested move; only x and z are used.
 * @param out Receives the free move that was found.
 * @param target In: actor touched. Out: actor touched, or null.
 * @return Zero when blocked or when the touched actor was pushed, one when the move is free.
 */
extern "C" u8 func_00232AE0(FieldClass152F00* actor, FieldClass154D20* channel, FieldClass1515D0* other,
                            const FieldVec4A* position, const FieldVec4A* offset, FieldVec4A* out,
                            FieldClass152430** target)
{
    u8 blocked;
    LibVector4 saved[12];
    const FieldShapeContact60& last = reinterpret_cast<const FieldShapeContact60&>(D_0050CB30);
    FieldShapeContact60 hit = last;
    FieldVec4A point;
    u32 flags;
    FieldClass152430* pushed = *target;
    FieldListOwner94* list = reinterpret_cast<FieldListOwner94*>(actor->owner);

    if (pushed)
    {
        flags = pushed->unk78;

        if ((flags & 8) && !(flags & 0x10) && actor->unk5c4 != 1)
        {
            u8 pushable = is_pushable(pushed);

            if (pushable && static_cast<FieldClass152F00*>(*target)->unk5c4 != 5)
            {
                vu0_save_vf1_vf9(saved);
                FieldVec4B direction = reinterpret_cast<const FieldVec4B&>(actor->unk1c0);
                float heading = func_00142148(direction.z, direction.x);
                direction.w = 1.0f;
                func_004CF640(&direction.x);
                direction *= 100.0f;
                float length = direction.x * direction.x + direction.z * direction.z;
                length = ee_sqrt_in_place(length);
                float turn;
                blocked = 1;

                for (s32 i = 0; i < 4; i++)
                {
                    switch (i)
                    {
                    case 0:
                        turn = 0.7853982f;
                        break;
                    case 1:
                        turn = -0.7853982f;
                        break;
                    case 2:
                        turn = 1.5707964f;
                        break;
                    case 3:
                        turn = -1.5707964f;
                        break;
                    }

                    float angle = heading + turn;

                    if (!(angle < 6.2831855f))
                    {
                        angle -= 6.2831855f;
                    }

                    if (angle < 0.0f)
                    {
                        angle += 6.2831855f;
                    }

                    direction.x = length * lib_cosine(angle);
                    direction.z = length * lib_sine(angle);
                    point = *position;
                    point.x = position->x + direction.x;
                    point.y = position->y + direction.y;
                    point.z = position->z + direction.z;
                    point.w = position->w;
                    static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
                    static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
                    mark_transpose_current(static_cast<LibTransform*>(actor->unk80));
                    blocked = func_0020D330(channel, other);

                    if (!blocked)
                    {
                        FieldClass152430* found = actor;
                        blocked = func_001DDD30(list, &found);

                        if (!blocked)
                        {
                            break;
                        }
                    }
                }

                vu0_restore_vf1_vf9(saved);

                if (!blocked)
                {
                    float angle = heading - turn;

                    if (!(angle < 6.2831855f))
                    {
                        angle -= 6.2831855f;
                    }

                    if (angle < 0.0f)
                    {
                        angle += 6.2831855f;
                    }

                    direction.x = length * lib_cosine(angle);
                    direction.y = 0.0f;
                    direction.z = length * lib_sine_degree9(angle);
                    direction.w = 1.0f;
                    func_004CF640(&direction.x);
                    FieldClass152F00* other_actor = static_cast<FieldClass152F00*>(*target);

                    if (!(other_actor->unk204 & 0x40))
                    {
                        if (other_actor->unk5c4 != 5)
                        {
                            other_actor->unk5c7 = other_actor->unk5c4;
                            other_actor->unk5c4 = 5;
                        }

                        other_actor->unk5bc = 0.0f;
                        other_actor->unk520.set(direction);
                        other_actor->unk520 *= 1.5f;
                    }

                    return 0;
                }
            }
        }
    }

    float heading;
    float length = offset->z * offset->z + offset->x * offset->x;

    if (length == 0.0f)
    {
        return 0;
    }

    length = ee_sqrt_in_place(length);

    if (!(length <= 30.0f))
    {
        return 0;
    }

    heading = func_00142148(offset->z, offset->x);
    FieldVec4A move(0.0f, 0.0f, 0.0f, 1.0f);
    float step = 0.0f;

    while (step < 0.87266463f)
    {
        step += 0.1308997f;

        for (s32 side = 0; side < 2; side++)
        {
            float angle;

            if (side == 0)
            {
                angle = heading + step;

                if (!(angle <= 6.2831855f))
                {
                    angle -= 6.2831855f;
                }
            }
            else
            {
                angle = heading - step;

                if (angle < 0.0f)
                {
                    angle += 6.2831855f;
                }
            }

            move.x = length * lib_cosine(angle);
            move.z = length * lib_sine(angle);
            float reach = move.x * move.x + move.z * move.z;

            if (ee_sqrt_in_place(reach) <= 30.0f)
            {
                vu0_save_vf1_vf9(saved);
                point.x = position->x + move.x;
                point.y = position->y + move.y;
                point.z = position->z + move.z;
                point.w = position->w;
                static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
                static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
                mark_transpose_current(static_cast<LibTransform*>(actor->unk80));
                D_001B656C = D_001B6438;
                D_001B6570 = other->unk00->prefix.unk0c;
                blocked = func_0045EBD0(hit.owner, reinterpret_cast<FieldShapeOwner18*>(other->unk00 + 1));

                if (!blocked)
                {
                    blocked = func_0020D330(channel, other);

                    if (!blocked)
                    {
                        *out = move;
                        break;
                    }
                }

                vu0_restore_vf1_vf9(saved);
            }
        }

        if (!blocked)
        {
            break;
        }
    }

    if (blocked)
    {
        return 0;
    }

    *target = 0;
    blocked = 1;
    vu0_save_vf1_vf9(saved);

    if (func_0020D330(channel, other))
    {
        blocked = 0;
    }
    else
    {
        FieldClass152430* found = actor;

        if (func_001DDD30(list, &found))
        {
            blocked = 0;
            *target = found;
        }
    }

    vu0_restore_vf1_vf9(saved);
    return blocked;
}

void func_00233470(FieldObject233470* object, float first, float second, float third)
{
    s32 set = (object->flags & 0x100) ? 1 : 0;

    if (!set)
    {
        object->unk20c = second;
        object->unk210 = third;
        object->unk214 = first;
        object->flags |= 0x100;
    }
}

void func_002334B0(FieldObject234B0* object)
{
    object->flags &= ~0x40;
    object->current = object->previous;

    if ((object->flags & 0x20) == 0 && (object->flags & 0x2000000) == 0)
    {
        func_002274F0(object, &object->vector, 0.25f);
    }

    object->value = 15.0f;
}

/**
 * @brief Run FieldClass152430's handler, then take the actor's ground position and pending pose, and unless flag
 * 0x20 is set, turn towards the focus actor over a quarter second.
 */
void FieldClass152F00::func_002270D0()
{
    FieldClass152430::func_002270D0();

    if (unk474 == 0.0f)
    {
        unk1b0 = unk30;
    }

    if (unk5c4 == 5)
    {
        unk5c6 = unk5c7;
    }
    else
    {
        unk5c6 = unk5c4;
    }

    unk5c4 = 0;

    if (!test_unk204(0x20))
    {
        FieldVec4B direction = static_cast<FieldClass152430*>(g_field_context_ref->context->unk18)->unk20;
        direction -= reinterpret_cast<const FieldVec4B&>(unk20);
        direction.y = 0.0f;
        direction.w = 0.0f;
        func_00227740(this, &direction, 0.25f);
        unk1c0 = *reinterpret_cast<FieldVec4A*>(&direction);
    }
}

void func_00233620(void* object)
{
    FieldObject2320D0* owner = static_cast<FieldObject2320D0*>(object);
    FieldListObject* attached = static_cast<FieldListObject*>(owner->target);

    if (attached != 0)
    {
        attached->func_001DD7B0();
        owner->target = 0;
    }
}

void func_00233660(FieldObject232640* object)
{
    func_00202580(object);
    object->table = object->mode ? D_3014A0 : D_3013A0;
    object->state = 0;
}

void func_002336B0(FieldObject232640* object, s32 state)
{
    object->state = state;

    if (state == 0xFF)
    {
        FieldAttachment336B0* attachment = object->attachment;

        if (attachment != 0)
        {
            if (attachment->current != 0)
            {
                lib_morph_target_set_weight((LibMorphTarget*)attachment->current, 0.0f);
            }

            if (attachment->target != 0)
            {
                attachment->target->value = 0;
            }
        }
    }
}

/**
 * @brief Pass an event to the actor's face state, or to its four slot objects when it has none.
 *
 * When the event differs from the face state, or the face's hold timer has run out, the face takes the event and
 * the timer restarts at a random 5 to 14. Without a face state, event zero resets every slot object with a nonzero
 * value; otherwise the slot numbered by the event gets the scaled value and the others reset.
 * @param actor Actor to update.
 * @param event Event value; nonzero also sets the actor's timer at 0x478 to 5.
 * @param value Value scaled by 100 for the slot numbered by the event.
 */
extern "C" void func_00233710(FieldClass152F00* actor, u8 event, float value)
{
    if (event)
    {
        actor->unk478 = 5.0f;
    }

    if (actor->unk5a0)
    {
        if ((event == 0 && actor->unk5a0->unk0a) || (event != 0 && !actor->unk5a0->unk0a))
        {
            actor->unk47c = 0.0f;
        }

        if (actor->unk47c <= 0.0f)
        {
            actor->unk5a0->unk0a = event;
            actor->unk47c = field_random_spread(10) + 5;
        }
    }
    else if (event == 0)
    {
        for (s32 i = 0; i < 4; i++)
        {
            FieldSlotObject233710* slot = static_cast<FieldSlotObject233710*>(actor->unk590[i]);

            if (slot && slot->unk08 != 0.0f)
            {
                slot->func_slot08(0.0f, 5.0f);
            }
        }
    }
    else
    {
        float scaled = 100.0f * value;

        for (s32 i = 0; i < 4; i++)
        {
            FieldSlotObject233710* slot = static_cast<FieldSlotObject233710*>(actor->unk590[i]);

            if (slot)
            {
                if (i + 1 != event)
                {
                    if (slot->unk08 != 0.0f)
                    {
                        slot->func_slot08(0.0f, 5.0f);
                    }
                }
                else
                {
                    slot->func_slot08(scaled, 5.0f);
                }
            }
        }
    }
}

extern "C" const char D_31A8F0[];

extern "C" const char D_31A900[];

/**
 * @brief Lift a foot off the ground: clear both planted flags, set both raised flags and zero the ground height.
 * @param foot Foot to lift.
 */
static inline void lift_foot(FieldFootPlacement* foot)
{
    foot->unkac_0 = foot->unkac_2 = 0;
    foot->unkac_1 = foot->unkac_3 = 1;
    foot->ground_height = 0.0f;
}

/**
 * @brief Update both feet, then play a step sound for each foot that has just touched down.
 * @param actor Actor to update.
 * @return Whether a step sound was queued.
 */
bool func_00233950(FieldClass152F00* actor)
{
    if (!actor->unk57c || !actor->unk580)
    {
        return false;
    }

    s32 planted = actor->unk3b4 != 0x10000;
    static_cast<FieldFootPlacement*>(actor->unk57c)->update(planted);
    static_cast<FieldFootPlacement*>(actor->unk580)->update(planted);

    if (!(actor->unk568 <= 0.0f))
    {
        actor->unk568 -= g_frame_ticks;
        lift_foot(static_cast<FieldFootPlacement*>(actor->unk57c));
        lift_foot(static_cast<FieldFootPlacement*>(actor->unk580));
        return false;
    }

    s32 id;

    if (actor->unk5c0 == -1)
    {
        u8 kind = actor->unk5c8;

        if (kind == 0)
        {
            return false;
        }

        if (kind > 12)
        {
            kind = 9;
        }

        switch (kind)
        {
        case 9:
            kind = 11;
            break;
        case 10:
            kind = 2;
            break;
        case 11:
            kind = 9;
            break;
        case 12:
            kind = 10;
            break;
        }

        if (actor->test_unk204(0x200) && !actor->test_unk204(0x200000))
        {
            u8 step = actor->unk5ca >= 2 ? 0 : actor->unk5ca;

            id = (u8)(kind - 1) + step * 9 + 0x124;
        }
        else
        {
            u8 step = actor->unk5c9 >= 11 ? 0 : actor->unk5c9;

            id = step * 22 + (u8)(kind - 1) * 2 + 0x32;
        }

        if (actor->unk3b4 != 0 && actor->unk3b4 != 2)
        {
            id++;
        }
    }
    else
    {
        id = actor->unk5c0;
    }

    s32 volume = resident_random_range(0x68, 0x80);
    s32 pan = resident_random_range(-0xC4, 0xC4);
    bool played = false;

    if (static_cast<FieldFootPlacement*>(actor->unk57c)->unkac_2)
    {
        FieldClass155690* sound = new (0) FieldClass155690;

        if (sound)
        {
            func_0027A550(reinterpret_cast<FieldState2A550*>(sound), -1, reinterpret_cast<const FieldSource2A550*>(actor),
                          D_31A8F0, id, volume, pan, 0);
            reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
            played = true;
        }
    }

    if (static_cast<FieldFootPlacement*>(actor->unk580)->unkac_2)
    {
        FieldClass155690* sound = new (0) FieldClass155690;

        if (sound)
        {
            func_0027A550(reinterpret_cast<FieldState2A550*>(sound), -1, reinterpret_cast<const FieldSource2A550*>(actor),
                          D_31A900, id, volume, pan, 0);
            reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->append_node(sound, -1);
            played = true;
        }
    }

    actor->unk5c9 = g_field_context_ref->context->unk08->unkf3;
    return played;
}

/**
 * @brief Create and register the actor's item helper when the current map and field object permit it.
 * @param object Actor owning the helper at offset 0x548.
 */
void func_00234000(void* object)
{
    FieldClass152F00* actor = static_cast<FieldClass152F00*>(object);
    ResidentContext08* field = g_field_context_ref->context->unk08;
    s32 map = field->unkb8;

    if ((map < 699 || map > 801) && actor->unk548 == 0 && actor->unk7c != 0)
    {
        FieldClass151510* current = static_cast<FieldClass151510*>(field->current_object);

        if (current != 0 && current->unkA8 != 0 && static_cast<FieldClass151640*>(current->unkA8)->unk100.node_count != 0)
        {
            if (actor->unk548 == 0)
            {
                actor->unk548 = new (0) FieldClass1511F0;
            }

            func_00206C10(actor->unk548, actor);
        }
    }
}

extern "C" void func_00235110(FieldLookAt588* look);

extern "C" const char D_31A910[];
extern "C" const char D_31A920[];
extern "C" const char D_31A930[];
extern "C" const char D_31A940[];
extern "C" const char D_31A950[];
extern "C" const char D_31A958[];
extern "C" const char D_31A968[];
extern "C" const char D_31A978[];
extern "C" const char D_31A988[];
extern "C" const char D_31A998[];
extern "C" const char D_31A9A8[];

/** Look-at helper an actor allocates for offset 0x588. */
class FieldLookAt : public FieldLookAt588
{
    public:
        /**
         * @brief Allocate through the Lib heap.
         * @param size Allocation size.
         * @return Storage or null.
         */
        static void* operator new(u32 size);

        /**
         * @brief Reset the helper and bind it to an actor.
         * @param actor Actor to bind.
         */
        FieldLookAt(FieldClass152F00* actor)
        {
            func_00235110(this);
            func_0028F690(this, actor);
        }
};

/** Face state an actor allocates for offset 0x5A0. */
class FieldFaceState : public FieldState5A0
{
    public:
        /** @brief Start with no target, a zero timer and every counter clear. */
        FieldFaceState()
        {
            target = 0;
            unk0a = 0;
            unk09 = 0;
            unk0c = 0;
            stage = 0;
            timer = 0.0f;
            unk0d_0 = 0;
        }
};

/**
 * @brief Find a model's render channel of a kind and flag.
 * @param model Model to search.
 * @param kind Channel kind.
 * @param flag Channel flag byte.
 * @return Channel, or null.
 */
static inline LibRenderChannel* find_model_channel(LibModel* model, u32 kind, u8 flag)
{
    LibListReceiver* channels = model->get_render_channels();
    LibListSentinel* node = &channels->sentinel;

    for (;;)
    {
        node = node->next;

        if (&channels->sentinel == node)
        {
            break;
        }

        LibRenderChannel* channel = static_cast<LibRenderChannel*>(node);

        if (channel->unk3c == kind && channel->unk40 == flag)
        {
            return channel;
        }
    }

    return 0;
}

/**
 * @brief Find the first render channel of a kind and flag on any of an actor's models.
 * @param actor Actor whose models to search.
 * @param kind Channel kind.
 * @param flag Channel flag byte.
 * @return Channel, or null.
 */
static inline LibRenderChannel* find_actor_channel(FieldClass152F00* actor, u32 kind, u8 flag)
{
    for (LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), 0)); model != 0;
         model = static_cast<LibModel*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), model)))
    {
        LibRenderChannel* channel = find_model_channel(model, kind, flag);

        if (channel)
        {
            return channel;
        }
    }

    return 0;
}

// TODO: Only matches at optimization level 4 with two levels of inlining; I don't know what the rest of the file does
// differently.
#pragma push
#pragma inline_depth(2)
#pragma optimization_level 4
/**
 * @brief Set up an actor's feet, look-at helper, blend state, morph fades, face state and map effect from its
 * models.
 * @param object Actor to set up.
 */
void func_00234110(void* object)
{
    FieldClass152F00* actor = static_cast<FieldClass152F00*>(object);

    func_00238700(actor, 0);
    float base = actor->func_00227840();
    actor->unk550 = base;
    actor->unk54c = base;
    actor->unk55c = base;
    actor->unk558 = base;
    actor->unk554 = base;
    actor->unk564 = 0.0f;
    actor->unk560 = 0.0f;

    if (!actor->unk57c)
    {
        actor->unk57c = new (0) FieldFootPlacement(actor, D_31A8F0, D_31A910, D_31A920);
    }

    if (!actor->unk580)
    {
        actor->unk580 = new (0) FieldFootPlacement(actor, D_31A900, D_31A930, D_31A940);
    }

    if (!actor->unk588)
    {
        actor->unk588 = new FieldLookAt(actor);

        if (!actor->unk588)
        {
            return;
        }

        func_0028F5B0(static_cast<FieldLookAt588*>(actor->unk588), 0, 0, 0, 0.0f, 1.0f, 1.0f);
    }
    else
    {
        func_0028F690(static_cast<FieldLookAt588*>(actor->unk588), actor);
    }

    FieldState28F8F0* blend = static_cast<FieldState28F8F0*>(operator new(0x80, 0));

    if (blend)
    {
        blend = func_0028FFD0(blend, actor);
    }

    actor->unk584 = blend;

    if (!actor->unk584)
    {
        return;
    }

    LibModel* face_model = 0;

    for (LibModel* model = static_cast<LibModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), 0)); model != 0;
         model = static_cast<LibModel*>(lib_find_next_renderable_entry(static_cast<LibEntryManager*>(actor->unk7c), model)))
    {
        if (!face_model)
        {
            LibResourceBuffer* resource = model->resource;
            LibMeshHeader* mesh = reinterpret_cast<LibMeshHeader*>(lib_resource_active_payload(resource));

            if (mesh->unk54 & 4)
            {
                face_model = model;
            }
        }

        LibListSentinel* end = &model->children.sentinel;

        for (LibListSentinel* node = model->children.sentinel.next; !at_list_end(end, node); node = node->next)
        {
            switch (static_cast<LibListObject*>(node)->object_kind)
            {
            case 2:
            {
                LibMorphTarget* morph = static_cast<LibMorphTarget*>(static_cast<LibListObject*>(node));
                s32 index = morph->shape->id;

                switch (index)
                {
                case 0:
                    actor->unk584->morph = morph;
                    break;
                case 1 ... 4:
                {
                    FieldMorphFade** fade = reinterpret_cast<FieldMorphFade**>(&actor->unk590[index - 1]);
                    delete *fade;
                    *fade = 0;
                    *fade = new (0) FieldLatchedMorphFade;
                    (*fade)->target = morph;
                    break;
                }
                case 5 ... 10:
                {
                    FieldMorphFade** fade = reinterpret_cast<FieldMorphFade**>(&actor->unk5a4[index - 5]);
                    delete *fade;
                    *fade = 0;
                    *fade = new (0) FieldMorphFade;
                    (*fade)->target = morph;
                    break;
                }
                }

                break;
            }
            case 5:
                actor->unk584->unk10 = reinterpret_cast<FieldBlendTarget28F710*>(node);
                break;
            }
        }
    }

    if (!actor->unk584->morph)
    {
        LibRenderChannel* cells = find_actor_channel(actor, 4, 1);

        if (cells)
        {
            FieldState28F8F0* state = actor->unk584;
            state->cells = reinterpret_cast<FieldCellTarget*>(cells);
            state->unk24 = 10.0f;
            state->unk35[1] = 4;
            state->unk37 = 0;
        }
        else
        {
            cells = find_actor_channel(actor, 2, 1);

            if (cells)
            {
                FieldState28F8F0* state = actor->unk584;
                state->cells = reinterpret_cast<FieldCellTarget*>(cells);
                state->unk24 = 10.0f;
                state->unk35[1] = 2;
                state->unk37 = 0;
            }
        }
    }

    LibRenderChannel* child = find_actor_channel(actor, 1, 1);
    FieldState28F8F0* state = actor->unk584;
    state->child = reinterpret_cast<FieldCellTarget*>(child);
    state->value = 0;

    if (!actor->unk584->unk10)
    {
        LibRenderChannel* second = find_actor_channel(actor, 1, 0);
        LibRenderChannel* first = find_actor_channel(actor, 2, 0);
        state = actor->unk584;
        state->unk14 = reinterpret_cast<LibBlendSubTarget*>(first);
        state->unk18 = reinterpret_cast<LibBlendSubTarget*>(second);
    }

    actor->unk584->model = face_model;

    if (!actor->unk590[0] && !actor->unk590[1] && !actor->unk590[2] && !actor->unk590[3])
    {
        actor->unk5a0 = new (0) FieldFaceState;

        if (!actor->unk5a0)
        {
            return;
        }

        LibRenderChannel* cells;

        if ((cells = find_actor_channel(actor, 5, 1)))
        {
            FieldState5A0* face = actor->unk5a0;
            face->target = reinterpret_cast<FieldCellTarget*>(cells);
            face->mode = 5;
        }
        else if ((cells = find_actor_channel(actor, 3, 1)))
        {
            FieldState5A0* face = actor->unk5a0;
            face->target = reinterpret_cast<FieldCellTarget*>(cells);
            face->mode = 3;
        }
        else if ((cells = find_actor_channel(actor, 7, 1)))
        {
            FieldState5A0* face = actor->unk5a0;
            face->target = reinterpret_cast<FieldCellTarget*>(cells);
            face->mode = 7;
        }
        else if ((cells = find_actor_channel(actor, 6, 1)))
        {
            FieldState5A0* face = actor->unk5a0;
            face->target = reinterpret_cast<FieldCellTarget*>(cells);
            face->mode = 6;
        }
    }

    func_00234000(actor);
    actor->unk578 = actor->unk7c ? reinterpret_cast<u32>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A950)) : 0;

    if (!actor->unk58c)
    {
        LibRenderChannel* target = 0;
        float cycle;
        LibModel* model;

        if ((model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A958))))
        {
            target = find_model_channel(model, 0x100, 0);
            cycle = 250.0f;
        }
        else if ((model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A968))))
        {
            target = find_model_channel(model, 0x101, 0);
            cycle = 150.0f;
        }
        else
        {
            model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A978));

            if (model)
            {
                target = find_model_channel(model, 0x102, 0);
                cycle = 250.0f;
            }
        }

        if (target)
        {
            actor->unk58c = new (0) FieldScrollEffect;
            FieldScrollEffect* effect = static_cast<FieldScrollEffect*>(actor->unk58c);
            effect->target = reinterpret_cast<LibBlendSubTarget*>(target);
            effect->cycle = cycle;
            effect->speed = 128.0f / cycle;
        }
    }

    if (!actor->unk58c)
    {
        LibRenderChannel* targets[4];

        for (s32 i = 0; i < 4; i++)
        {
            targets[i] = 0;
        }

        LibModel* model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A988));

        if (model)
        {
            targets[0] = find_model_channel(model, 0x100, 0);
            targets[1] = find_model_channel(model, 0x101, 0);
        }

        model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A998));

        if (model)
        {
            targets[2] = find_model_channel(model, 0x100, 0);
            targets[3] = find_model_channel(model, 0x101, 0);
        }

        if (targets[0] || targets[1] || targets[2] || targets[3])
        {
            actor->unk58c = new (0) FieldScrollPairEffect;
            FieldScrollPairEffect* effect = static_cast<FieldScrollPairEffect*>(actor->unk58c);

            for (s32 i = 0; i < 4; i++)
            {
                effect->targets[i] = reinterpret_cast<LibBlendSubTarget*>(targets[i]);
            }
        }
    }

    if (!actor->unk58c)
    {
        LibModel* model = static_cast<LibModel*>(lib_find_named_entry(static_cast<LibEntryManager*>(actor->unk7c), D_31A9A8));

        if (model)
        {
            LibRenderChannel* glow = find_model_channel(model, 0, 2);
            actor->unk58c = new (0) FieldColorPulseEffect;
            FieldColorPulseEffect* effect = static_cast<FieldColorPulseEffect*>(actor->unk58c);
            effect->model = model;
            effect->glow = reinterpret_cast<LibBlendSubTarget*>(glow);
        }
    }
}
#pragma pop

/**
 * @brief Reset the look-at helper to its defaults, with no target and no head or spine entry.
 * @param look Look-at helper to reset.
 */
extern "C" void func_00235110(FieldLookAt588* look)
{
    look->head = 0;
    look->spine = 0;
    look->index = 0;
    look->mode = 1;
    look->flags = 0;
    look->unk5c = 0.0f;
    look->unk58 = 0.0f;
    look->unk60 = 1.0f;
    look->unk64 = 1.0f;
    look->unk6e_0 = 0;
    look->unk6e_1 = 0;
    look->unk6e_2 = 0;
    look->unk50 = 500.0f;
    look->unk10.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    look->unk20.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    look->unk30.set(FieldVec4B(0.0f, 0.0f, 1.0f, 1.0f));
    look->unk40 = 0;
}

/**
 * @brief Load the 'CHAR' model of every alternative model node, then make sure the actor's own model has a flagged
 * node, refresh the actor and parent its transform to the field root's.
 * @param object Actor to update.
 * @param key Load key passed through to the base load.
 * @return 1 on success, 0 when the actor is not ready or the node can't be allocated.
 */
s32 func_002351F0(void* object, s32 key)
{
    FieldClass152F00* actor = static_cast<FieldClass152F00*>(object);

    if (!func_002029D0(actor, key))
    {
        return 0;
    }

    FieldClass152EE0* found = 0;
    LibListSentinel* node = &actor->unk3f0.sentinel;

    for (;;)
    {
        node = node->next;

        if (&actor->unk3f0.sentinel == node)
        {
            break;
        }

        FieldClass152EE0* shape = reinterpret_cast<FieldClass152EE0*>(node);

        if (shape->unk20_0)
        {
            found = shape;
        }
        else
        {
            void* resource = func_00201EA0(g_field_context_ref->context->unk2c, 'CHAR', shape->key, 0);

            if (resource != 0)
            {
                D_001B6434 = actor;
                func_002316A0(shape, resource, shape->key);
                D_001B6434 = 0;
            }
        }
    }

    if (found == 0)
    {
        found = new FieldClass152EE0;

        if (found == 0)
        {
            return 0;
        }

        actor->unk3f0.append_node(found, -1);
    }

    LibScene* model = static_cast<LibScene*>(actor->unk7c);
    found->unk20_0 = 1;
    found->model = model;
    found->current = 1;
    func_00234110(actor);

    if (actor->unk80)
    {
        FieldClass14FE30* root = static_cast<FieldClass14FE30*>(g_field_context_ref->context->unk04);

        if (root != 0)
        {
            static_cast<LibTransform*>(actor->unk80)->parent_transform = &root->unkA0;
        }
    }

    return 1;
}

/**
 * @brief Take the base ground height, then track the ground ahead of the actor and the slope towards it.
 * @return Ground height.
 */
float FieldClass152F00::func_00227840()
{
    unk554 = FieldClass152430::func_00227840();

    if (test_unk204(0x202))
    {
        if (unk20.y < unk554)
        {
            unk554 = unk20.y;
        }

        unk558 = unk554;
        unk55c = unk554;
    }
    else
    {
        unk55c = unk558;
        FieldVec4B ahead(0.0f, 0.0f, 5.0f, 1.0f);
        LibMatrix44Value rotation = func_004CE980(reinterpret_cast<const FieldVec4B&>(unk30));
        func_00433730(&rotation, &ahead, &ahead);
        ahead.x += unk20.x;
        ahead.z += unk20.z;
        ahead.y = unk554;
        FieldClass153CD0* scene = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);
        D_001B6288 = unk2e0 == 0 ? 2 : 1;
        D_001B628C = 0xFF;
        unk558 = scene->func_00259270(&ahead, 0);
        unk560 = unk564;
        unk564 = func_00142148(unk554 - unk558, 5.0f);
    }

    return unk554;
}

/**
 * @brief Test bits of the actor's word at offset 0x204.
 * @param actor Actor to test.
 * @param mask Bits to test.
 * @return One when any bit in mask is set, otherwise zero.
 */
static inline u8 has_unk204_bits(FieldClass152F00* actor, u32 mask)
{
    return (actor->unk204 & mask) ? 1 : 0;
}

/**
 * @brief Read the actor's float at offset 0xA4.
 * @param actor Actor to read.
 * @return The value at offset 0xA4.
 */
static inline float actor_unka4(const FieldClass152F00* actor)
{
    return actor->unkA4;
}

/**
 * @brief Steer the actor towards a target, turning away from walls in front of it.
 * @param actor Actor to steer.
 * @param target Target position.
 * @param reset Nonzero clears the steering state and the output.
 * @param out Receives the velocity.
 * @param direction Direction to use instead of the one towards the target, or null.
 * @return Zero when there is no current object to test against, otherwise one.
 */
extern "C" s32 func_00235540(FieldClass152F00* actor, const FieldVec4A* target, bool reset, FieldVec4B* out, const FieldVec4A* direction)
{
    FieldVec4B result(0.0f, 0.0f, 0.0f, 0.0f);

    if (reset)
    {
        actor->unk204 &= ~0x8000;
        actor->unk5cd_1 = 0;
        const FieldVec4A* zero = &FieldVec4A(0.0f);
        out->set(*zero);
    }
    else
    {
        FieldVec4B offset;

        if (direction)
        {
            offset.set(*direction);
        }
        else
        {
            offset = reinterpret_cast<const FieldVec4B&>(*target) - reinterpret_cast<const FieldVec4B&>(actor->unk20);
        }

        if (has_unk204_bits(actor, 0x8))
        {
            offset.w = 1.0f;
            func_004CF640(&offset.x);
            result.set(offset);
        }
        else
        {
            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            actor->unk204 |= 0x8000;

            if (!actor->unk5cd_1)
            {
                actor->unk570 = func_00142148(offset.z, offset.x);
                actor->unk574 = 0.0f;
                actor->unk5cb = 3;
            }

            D_001B6288 = 1;
            D_001B628C = 0xFF;
            FieldVec4B side(0.0f, 0.0f, 0.0f, 0.0f);
            FieldVec4B ahead(0.0f, 0.0f, 0.0f, 0.0f);
            float angle = actor->unk570 + actor->unk574;

            if (angle < -3.1415927f)
            {
                angle += 6.2831855f;
            }

            if (angle >= 3.1415927f)
            {
                angle -= 6.2831855f;
            }

            if (!actor->unkA8)
            {
                return 0;
            }

            float reach = 0.75f * static_cast<FieldClass153570*>(actor->unkA8)->volume.spheres[0].w;
            side.x = reach * lib_cosine_degree9(1.5707964f + angle);
            side.z = reach * lib_sine_degree9(1.5707964f + angle);
            float step = 100.0f * actor->unk5cb;
            ahead.x = step * lib_cosine_degree9(angle);
            ahead.z = step * lib_sine_degree9(angle);
            FieldClass152430* current = static_cast<FieldClass152430*>(g_field_context_ref->context->unk08->current_object);

            if (!current)
            {
                return 0;
            }

            FieldClass1515D0* shape = current->unkA8->func_001DDCD0();

            if (!shape)
            {
                return 0;
            }

            FieldClass150060* list = static_cast<FieldClass150060*>(g_field_context_ref->context->unk04);
            FieldVec4B from;
            FieldVec4B to;
            from = reinterpret_cast<const FieldVec4B&>(actor->unk20) + side;
            from.y -= 15.0f;
            to = from + ahead;
            s32 hit = func_0045BD20(shape, &from, &to) & 0xFF;
            hit = (hit | func_001DDBA0(list, actor, &from, &to)) & 0xFF;
            from.y -= 0.75f * actor_unka4(actor);
            to.y -= 0.75f * actor_unka4(actor);
            hit = (hit | func_0045BD20(shape, &from, &to)) & 0xFF;
            hit = (hit | func_001DDBA0(list, actor, &from, &to)) & 0xFF;
            from = reinterpret_cast<const FieldVec4B&>(actor->unk20) - side;
            from.y -= 15.0f;
            to = from + ahead;
            hit = (hit | func_0045BD20(shape, &from, &to)) & 0xFF;
            hit = (hit | func_001DDBA0(list, actor, &from, &to)) & 0xFF;
            from.y -= 0.75f * actor_unka4(actor);
            to.y -= 0.75f * actor_unka4(actor);
            hit = (hit | func_0045BD20(shape, &from, &to)) & 0xFF;
            hit = (hit | func_001DDBA0(list, actor, &from, &to)) & 0xFF;

            if (hit)
            {
                actor->unk5cd_1 = 1;
                actor->unk5cb--;

                if (actor->unk5cb <= 0)
                {
                    actor->unk5cb = 3;

                    if (actor->unk574 == 0.0f)
                    {
                        actor->unk574 += 0.17453292f;
                    }
                    else if (actor->unk574 > 0.0f)
                    {
                        actor->unk574 = -actor->unk574;
                    }
                    else if ((actor->unk574 = 0.17453292f + -1.0f * actor->unk574) > 3.1415927f)
                    {
                        actor->unk204 &= ~0x8000;
                        actor->unk5cd_1 = 0;
                    }
                }

                result.set(actor->unk1c0);
                result.w = 1.0f;
                func_004CF640(&result.x);
                result *= actor->unk540;
            }
            else
            {
                float heading = func_00142148(offset.z, offset.x);
                float difference = heading - angle;

                if (difference > 3.1415927f)
                {
                    angle += 6.2831855f;
                    difference = heading - angle;
                }

                if (difference < -3.1415927f)
                {
                    angle -= 6.2831855f;
                    difference = heading - angle;
                }

                if (difference < 0.17453292f && difference > -0.17453292f)
                {
                    actor->unk570 = heading;
                    actor->unk5cd_1 = 0;
                }
                else if (difference >= 0.0f)
                {
                    actor->unk570 = 0.17453292f + angle;
                }
                else
                {
                    actor->unk570 = angle - 0.17453292f;
                }

                actor->unk574 = 0;
                actor->unk5cb = 3;
                float scale = 1.0f;

                if (distance > 300.0f)
                {
                    scale += (distance - 300.0f) / 200.0f;

                    if (scale > 1.75f)
                    {
                        scale = 1.75f;
                    }
                }

                float speed = actor->unk540 * scale;
                result.x = lib_cosine_degree9(angle);
                result.y = 0.0f;
                result.z = lib_sine_degree9(angle);
                result.w = 1.0f;
                func_004CF640(&result.x);
                result *= speed;
            }
        }
    }

    out->set(result);
    return 1;
}

/**
 * @brief Dot product of two vectors' xyz parts.
 * @param left First vector.
 * @param right Second vector.
 * @return Dot product.
 */
static inline float dot_xyz(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A dot;
    vu0_dot_xyz(&dot, &left, &right);
    return dot.x;
}

/**
 * @brief Replace a point with the track curve's point just before its end, when the track has a curve.
 * @param track Track to read.
 * @param point Receives the point.
 */
static inline void track_end_point(FieldClass15B950* track, FieldVec4B& point)
{
    if (track->unk78)
    {
        point = track->unk78->func_slot80(track->unk80 - 0.01f);
    }
}

/**
 * @brief Build the rotation matrix of a quaternion.
 * @param matrix Receives the matrix.
 * @param quaternion 16-byte aligned quaternion.
 */
static inline void quaternion_matrix(LibMatrix44Value* matrix, const void* quaternion)
{
    vu0_start_microprogram_720_vf5(quaternion);
    matrix_row_vector(*matrix, 3).x = 0.0f;
    matrix_row_vector(*matrix, 3).y = 0.0f;
    matrix_row_vector(*matrix, 3).z = 0.0f;
    matrix_row_vector(*matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(matrix);
}

/**
 * @brief Start a movement step from the actor's position with no motion.
 * @param actor Actor to update.
 */
static inline void start_motion_step(FieldClass152F00* actor)
{
    actor->unk170 = actor->unk20;
    const FieldVec4A* unit = &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    actor->unk190 = *unit;
}

/**
 * @brief Get the actor's collision radius.
 * @param actor Actor to read.
 * @return Radius.
 */
static inline float actor_radius(const FieldClass152430* actor)
{
    return actor->unkA0;
}

/**
 * @brief Multiply two matrices.
 * @param left Left matrix.
 * @param right Right matrix.
 * @return left times right.
 */
static inline LibMatrix44Value operator*(const LibMatrix44Value& left, const LibMatrix44Value& right)
{
    return func_004CF7C0(left, right);
}

/**
 * @brief Work out the actor's move for this frame from its movement mode, then update its face and attached objects.
 * @param actor Actor receiver.
 */
extern "C" void func_00235E80(FieldClass152F00* actor)
{
    if (actor->unk5cd_2 && (!actor->unk5cd_3 || !actor->unk5cd_4))
    {
        return;
    }

    start_motion_step(actor);
    FieldVec4B velocity(0.0f, 0.0f, 0.0f, 1.0f);

    if (!actor->func_00204420() || g_field_context_ref->context->unkdd.unk6 || func_00291110(g_field_context_ref) || field_frame_ticks() == 0.0f)
    {
        actor->func_00202CF0(velocity, 0);
        reinterpret_cast<FieldVec4B&>(actor->unk180).set(velocity);
        reinterpret_cast<FieldVec4B&>(actor->unk190).set(velocity);
        return;
    }

    if (has_unk204_bits(actor, 0x100))
    {
        FieldVec4B forward(0.0f, 0.0f, 0.0f, 0.0f);
        forward.z = actor->unk210;
        float cosine = lib_cosine(actor->unk214);
        float sine = lib_sine(actor->unk214);
        FieldVec4B heading(-sine, 0.0f, cosine, 1.0f);
        FieldVec4B angles(0.0f, 0.0f, 0.0f, 0.0f);
        lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<const LibVector4*>(&heading), 0.0f);
        FieldVec4B quaternion;
        lib_quaternion_from_euler(&quaternion, &angles.x);
        LibMatrix44Value matrix = func_004CE930(reinterpret_cast<const FieldVec4B&>(actor->unk30)) * func_004CE930(quaternion);
        func_00433730(&matrix, &forward, &forward);
        reinterpret_cast<FieldVec4B&>(actor->unk190).set(forward);
        reinterpret_cast<FieldVec4B&>(actor->unk190) -= reinterpret_cast<const FieldVec4B&>(actor->unk180);
        actor->func_00202CF0(velocity, 0);
    }
    else
    {
        bool moving = true;

        switch (actor->unk5c4)
        {
        case 1:
        {
            if (actor->unk500.w == 0.0f)
            {
                actor->unk500.x = actor->unk4f0.x + (2.0f * actor->unk4f0.w * (field_random() & 0xFFFF) / 65536.0f - actor->unk4f0.w);

                if (actor->unk48c)
                {
                    actor->unk500.y = actor->unk4f0.y - actor->unk48c * (field_random() & 0xFFFF) / 65536.0f;
                }
                else
                {
                    actor->unk500.y = actor->unk4f0.y + (2.0f * actor->unk4f0.w * (field_random() & 0xFFFF) / 65536.0f - actor->unk4f0.w);
                }

                actor->unk500.z = actor->unk4f0.z + (2.0f * actor->unk4f0.w * (field_random() & 0xFFFF) / 65536.0f - actor->unk4f0.w);

                if (has_unk204_bits(actor, 2))
                {
                    float ground = actor->unk490 + reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08)->func_00259270(&actor->unk500, 0);

                    if (ground < actor->unk500.y)
                    {
                        actor->unk500.y = ground;
                    }
                }

                if (actor->unkA8)
                {
                    FieldVec4B ahead = actor->unk500 - reinterpret_cast<const FieldVec4B&>(actor->unk20);
                    ahead.w = 1.0f;
                    func_004CF640(&ahead.x);
                    ahead = ahead * (3.0f * actor_radius(actor)) + reinterpret_cast<const FieldVec4B&>(actor->unk20);
                    static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<const LibVector4*>(&ahead));
                    static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
                    mark_transpose_current(static_cast<LibTransform*>(actor->unk80));
                    FieldClass154D20* channel = static_cast<FieldClass151510*>(g_field_context_ref->context->unk08->current_object)->unkA8;

                    if (channel && func_0020D330(channel, actor->unkA8->func_001DDCD0()))
                    {
                        static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<const LibVector4*>(&actor->unk20));
                        static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
                        break;
                    }

                    FieldListOwner94* list = reinterpret_cast<FieldListOwner94*>(actor->owner);
                    FieldClass152430* found = actor;

                    if (func_001DDD30(list, &found))
                    {
                        static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<const LibVector4*>(&actor->unk20));
                        static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
                        break;
                    }

                    static_cast<LibTransform*>(actor->unk80)->set_translation_vector(reinterpret_cast<const LibVector4*>(&actor->unk20));
                    static_cast<LibTransform*>(actor->unk80)->update_transform_matrix();
                    actor->unk500.w = -1.0f;
                }
            }
            else if (actor->unk500.w > 0.0f)
            {
                actor->unk500.w -= field_frame_ticks();

                if (actor->unk500.w <= 0.0f)
                {
                    actor->unk500.w = 0.0f;
                }

                break;
            }

            velocity.x = actor->unk500.x - actor->unk20.x;
            velocity.y = actor->unk500.y - actor->unk20.y;
            velocity.z = actor->unk500.z - actor->unk20.z;
            velocity.w = actor->unk500.w;

            if (!has_unk204_bits(actor, 2))
            {
                velocity.y = 0.0f;
            }

            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity));
            float speed = field_vector_length(actor->unk180);

            if (distance <= speed && !(actor->unk204 & 0x3000))
            {
                actor->unk500.w = resident_random_range(0, 360);
            }
            else if (speed == 0.0f || (actor->unk204 & 0x2000))
            {
                actor->unk500.w -= field_frame_ticks();

                if (actor->unk500.w < -60.0f)
                {
                    if (actor->unk78 & 0x20)
                    {
                        actor->unk500.w = resident_random_range(0, 180);
                    }
                    else
                    {
                        actor->unk500.w = resident_random_range(0, 360);
                    }
                }
            }

            velocity.w = 1.0f;
            func_004CF640(&velocity.x);
            velocity *= actor->unk540;
            velocity.w = 1.0f;
            break;
        }

        case 2:
        {
            FieldClass150F90* leader =
                reinterpret_cast<FieldClass150F90*>(func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), actor->unk468, 8));

            if (!leader)
            {
                break;
            }

            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(leader->unk20);
            offset -= actor->unk530;

            if (!has_unk204_bits(actor, 2))
            {
                offset.y = 0.0f;
            }

            float moved = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            const FieldVec4A* position = &leader->unk20;
            offset.set(*position);
            LibMatrix44Value matrix;
            quaternion_matrix(&matrix, &leader->unk30);
            FieldVec4B place;
            func_00433730(&matrix, &actor->unk3e0, &place);
            offset = offset + place - reinterpret_cast<const FieldVec4B&>(actor->unk20);

            if (!has_unk204_bits(actor, 2))
            {
                offset.y = 0.0f;
            }

            float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));
            bool reset = (actor->unk470 != 0.0f && moved > actor->unk470) || distance < actor->unk46c || distance < 80.0f;

            if (!func_00235540(actor, &leader->unk20, reset, &velocity, reinterpret_cast<const FieldVec4A*>(&offset)))
            {
                moving = false;
            }

            break;
        }

        case 3:
        {
            if (static_cast<FieldClass15B890*>(actor->unk144)->unk9e_0)
            {
                break;
            }

            if (actor->unk5cd_0 || (actor->unk204 & 0x2000) || ((actor->unk204 & 0x10000) && (actor->unk204 & 0x4000)))
            {
                actor->unk5c4 = actor->unk5c5;
                break;
            }

            velocity.set(actor->unk20);
            actor->unk5cd_0 = actor->unk144->func_002DD5F0(&velocity, has_unk204_bits(actor, 2));

            if (actor->unk5cd_0)
            {
                if (!actor->unk4a5_5)
                {
                    FieldVec4B still(0.0f, 0.0f, 0.0f, 0.0f);
                    actor->func_00202CF0(still, 0);
                    track_end_point(actor->unk144, velocity);
                    velocity.w = 1.0f;
                    velocity -= reinterpret_cast<const FieldVec4B&>(actor->unk20);

                    if (!has_unk204_bits(actor, 2))
                    {
                        velocity.y = 0.0f;
                    }

                    float speed = field_vector_length(actor->unk180);
                    float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity));

                    if (speed < distance && distance > 2.0f)
                    {
                        if (speed < 0.1f)
                        {
                            speed = 0.1f;
                        }

                        lib_normalize_vector3(&velocity.x);
                        velocity *= speed;
                        velocity.w = 1.0f;
                        actor->unk5cd_0 = 0;
                    }
                    else
                    {
                        actor->unk144->func_002DDA70();
                    }
                }
                else
                {
                    actor->unk144->func_002DDA70();
                }

                if (dot_xyz(reinterpret_cast<const FieldVec4B&>(actor->unk1c0), velocity) < 0.0f)
                {
                    const FieldVec4B* unit = &FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
                    velocity.set(*unit);
                }

                if (!actor->unk4a5_5)
                {
                    if (((actor->unk5cc & 1) && (actor->unk5cc & 2) && field_frame_ticks() != 0.0f) || !(actor->unk5cc & 1))
                    {
                        reinterpret_cast<FieldVec4B&>(actor->unk1a0).set(velocity);
                        reinterpret_cast<FieldVec4B&>(actor->unk1c0).set(velocity);
                    }

                    moving = false;
                    reinterpret_cast<FieldVec4B&>(actor->unk190) = velocity - reinterpret_cast<const FieldVec4B&>(actor->unk180);
                    break;
                }
            }
            else
            {
                reinterpret_cast<FieldVec4B&>(actor->unk510).set(velocity);
            }

            velocity.x *= actor->unk540;
            velocity.y *= actor->unk540;
            velocity.z *= actor->unk540;

            if (actor->unk5cc & 1)
            {
                actor->func_00202CF0(velocity, 0);
                velocity *= 138.8889f * field_frame_seconds();

                if ((actor->unk5cc & 2) && field_frame_ticks() != 0.0f)
                {
                    reinterpret_cast<FieldVec4B&>(actor->unk1a0).set(velocity);
                    reinterpret_cast<FieldVec4B&>(actor->unk1c0).set(velocity);
                }

                moving = false;
                reinterpret_cast<FieldVec4B&>(actor->unk190) = velocity - reinterpret_cast<const FieldVec4B&>(actor->unk180);
            }

            break;
        }

        case 5:
        {
            if (field_vector_length(actor->unk180) == 0.0f)
            {
                actor->unk5bc += field_frame_ticks();
            }
            else
            {
                actor->unk5bc += field_vector_length(actor->unk180);
            }

            FieldVec4B goal;
            bool reset;

            if (!(actor->unk5bc < 100.0f) || (actor->unk204 & 0x3000))
            {
                if (actor->unk5c4 == 5)
                {
                    actor->unk5c4 = actor->unk5c7;
                }

                actor->unk5bc = 0.0f;
                reset = true;
            }
            else
            {
                goal = actor->unk520 * 100.0f + reinterpret_cast<const FieldVec4B&>(actor->unk20);
                reset = false;
            }

            if (!func_00235540(actor, reinterpret_cast<const FieldVec4A*>(&goal), reset, &velocity, 0))
            {
                moving = false;
            }

            break;
        }
        }

        if (moving)
        {
            if (field_frame_ticks() != 0.0f)
            {
                reinterpret_cast<FieldVec4B&>(actor->unk1c0).set(velocity);
            }

            velocity = actor->func_00202CF0(velocity, 0);
            reinterpret_cast<FieldVec4B&>(actor->unk190) = velocity - reinterpret_cast<const FieldVec4B&>(actor->unk180);
        }
    }

    if (actor->unk584)
    {
        func_0028F970(actor->unk584);
    }

    for (s32 i = 0; i < 6; i++)
    {
        if (actor->unk5a4[i])
        {
            static_cast<FieldMorphFade*>(actor->unk5a4[i])->update();
        }
    }

    for (s32 i = 0; i < 4; i++)
    {
        if (actor->unk590[i])
        {
            static_cast<FieldMorphFade*>(actor->unk590[i])->update();
        }
    }

    if (actor->unk5a0)
    {
        func_002900A0(actor->unk5a0);
    }

    func_00231B90(actor);
}

/**
 * @brief Record a newly overlapping shape.
 * @param actor Field receiver.
 * @param shape Shape to record.
 * @return One for a new entry, otherwise zero.
 */
s32 func_00237420(FieldClass152F00* actor, FieldClass1505B0* shape)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        if (actor->unk4a8[i].shape && actor->unk4a8[i].shape->unk34 == shape->unk34 &&
            actor->unk4a8[i].shape->unk38 == shape->unk38)
        {
            actor->unk4a8[i].active = 1;
            return 0;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if (!actor->unk4a8[i].shape)
        {
            actor->unk4a8[i].shape = shape;
            actor->unk4a8[i].active = 1;
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Test a rectangular shape's enable bit.
 * @param shape Shape to test.
 * @return True when it is enabled.
 */
static inline bool rectangle_enabled(const FieldClass150570* shape)
{
    if (shape->unk90 & 1)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test a cylindrical shape's enable bit.
 * @param shape Shape to test.
 * @return True when it is enabled.
 */
static inline bool cylinder_enabled(const FieldClass150530* shape)
{
    if (shape->unk50 & 1)
    {
        return true;
    }

    return false;
}

/**
 * @brief Drop recorded shapes that were removed or disabled, then run the context's shape list for the actor and its
 * slot-19 handler.
 * @param actor Field receiver.
 * @param kind Shape evaluation kind; zero also allows the actor's own handler.
 * @return Bit 0 when a shape dispatched a command, bit 1 when the actor's handler fired.
 */
extern "C" u8 func_002374D0(FieldClass152F00* actor, u8 kind)
{
    s32 i;

    for (i = 0; i < 8; i++)
    {
        FieldClass1505B0* shape = actor->unk4a8[i].shape;

        if (shape)
        {
            if (!(shape->unk1c & 1))
            {
                if (shape->unk1c & 2)
                {
                    if (!rectangle_enabled(static_cast<FieldClass150570*>(shape)))
                    {
                        actor->unk4a8[i].shape = 0;
                    }
                }
                else
                {
                    if (!cylinder_enabled(static_cast<FieldClass150530*>(shape)))
                    {
                        actor->unk4a8[i].shape = 0;
                    }
                }
            }
            else
            {
                actor->unk4a8[i].shape = 0;
            }

            if (shape->unk1c & 2)
            {
                if ((static_cast<FieldClass150570*>(shape)->unk90 & 0xE) != 2 || !g_field_context_ref->context->unk38->unk4c8_0)
                {
                    actor->unk4a8[i].active = 0;
                }
            }
            else if ((static_cast<FieldClass150530*>(shape)->unk50 & 0xE) != 2 || !g_field_context_ref->context->unk38->unk4c8_0)
            {
                actor->unk4a8[i].active = 0;
            }
        }
        else
        {
            actor->unk4a8[i].active = 0;
        }
    }

    u8 result = 0;
    ResidentContext* context = g_field_context_ref->context;

    if (context->unk08 && context->unk08->unkf5_5 && (kind != 0 || !context->unk38->unk4c8_0) &&
        func_001EF4A0(static_cast<LibUpdateList*>(context->unk3c), actor, kind))
    {
        result |= 1;
    }

    if (kind == 0)
    {
        context = g_field_context_ref->context;

        if (!context->unk38->unk4c8_0 && !context->unkde_3 && actor->func_00203990())
        {
            result |= 2;
        }
    }

    for (i = 0; i < 8; i++)
    {
        if (!actor->unk4a8[i].active)
        {
            actor->unk4a8[i].shape = 0;
        }
    }

    return result;
}

/**
 * @brief Test whether the object may act now.
 * @return True when the base allows it, the context and the object are not held, and the active bits allow it.
 */
bool FieldClass152F00::func_00204420()
{
    if (!FieldClass150F90::func_00204420())
    {
        return false;
    }

    if (g_field_context_ref->context->unkde_1)
    {
        return false;
    }

    if (unk3bb_0)
    {
        return false;
    }

    if (unk5cd_2 && (!unk5cd_3 || !unk5cd_4))
    {
        return false;
    }

    return true;
}

// TODO: FieldClass152F00::update has this inlined while other callers call it; a scoped auto_inline on the
// definition is the only way I've found to get both.
#pragma push
#pragma auto_inline on
/**
 * @brief Run the actor's base update unless the field is paused or the actor is busy.
 * @param actor Actor to update.
 * @return True while the actor reports itself busy, otherwise false.
 */
extern "C" bool func_002377D0(FieldClass152F00* actor)
{
    if (g_field_context_ref->context->unkdd.unk6 || func_00291110(g_field_context_ref))
    {
        return 0;
    }

    if (!actor->func_00204420())
    {
        if (actor->unk3bb_0 && !func_00202310(actor) && !test_flags(actor, 2) && !actor->unk4a5_2)
        {
            actor->unk4a5_2 = 1;
            actor->unk20.y = actor->func_00227840();
        }

        actor->FieldClass152430::update();
        return 0;
    }

    actor->unk4a5_2 = 0;
    return 1;
}
#pragma pop

/**
 * @brief Reload the actor's resource, then reset its state flags.
 * @return Zero when the resource could not be loaded, otherwise one.
 */
s32 FieldClass152F00::func_002378E0()
{
    if (!func_00204A10(unk74))
    {
        return 0;
    }

    u8 flag = unk8c_6;

    if (flag)
    {
        func_002042A0(!flag);
    }

    func_00202580();
    unk3bb_0 = 1;
    unk3bb_1 = 0;
    unk3ba = 0;
    return 1;
}

/**
 * @brief Submit a newly allocated request for the actor when its state bits permit, then update those bits.
 * @param actor Actor whose state bits are checked and updated.
 * @param flag Nonzero to give the request a pseudo-random bit.
 */
void func_002379A0(FieldClass152F00* actor, s32 flag)
{
    if (actor->unk5cd_2 && actor->unk5cd_3)
    {
        actor->unk56c = 0;
        FieldClass152EB0* request = new (0) FieldClass152EB0;
        request->bind(actor, actor->unk5cd_4 ? 1 : 2);

        if (flag)
        {
            request->unk20 = field_random() & 1;
        }

        g_update_list->append_node(request, -1);
        actor->unk5cd_3 = 0;
        actor->unk8c_1 = 1;
    }
}

/**
 * @brief Test whether a value is above zero.
 * @param value Value to test.
 * @return One when the value is above zero, otherwise zero.
 */
static inline u8 is_positive(float value)
{
    if (value > 0.0f)
    {
        return 1;
    }

    return 0;
}

/** Partial view of the field context's object at offset 0x08. */
struct FieldContext08Scale
{
    u8 unk00[0x44];
    float unk44;
};

/**
 * @brief Read the float at offset 0x44 of the field context's object at offset 0x08.
 * @return The value.
 */
static inline float field_context_unk44()
{
    return reinterpret_cast<FieldContext08Scale*>(g_field_context_ref->context->unk08)->unk44;
}

/**
 * @brief Load the actor's resources and send its request once it comes within range of the camera, then queue
 * its scalar commands as the countdown at 0x56C runs.
 * @param actor Actor to update.
 */
extern "C" void func_00237B30(FieldClass152F00* actor)
{
    if (actor->unk5cd_2)
    {
        FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
        const FieldVec4A& center = camera->unk250.unk10;
        FieldDelta flat = field_delta(actor->unk20, center);
        flat.y = 0.0f;
        float distance = field_length(flat);
        FieldResourceList14* resources = g_field_context_ref->context->unk2c;
        float radius = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk304;
        float range = 1.1f * radius;

        if (range < 500.0f)
        {
            range = 500.0f;
        }

        range *= actor->unk488;

        if (!actor->unk4a5_1 && (distance < range || (actor->unk5cd_3 && !actor->unk5cd_4)))
        {
            if (!actor->unk5cd_4 && !actor->unk8c_5)
            {
                actor->unk5cd_3 = 1;

                if (func_002019C0(resources, (u32)actor->unk74, actor->unk3ac, is_positive(field_context_unk44())) != 0)
                {
                    func_002017B0(resources, (u32)actor->unk74, actor->unk3ac);
                    FieldClass152EB0* request = new (0) FieldClass152EB0;
                    request->bind(actor, 0);
                    g_update_list->append_node(request, -1);
                    actor->unk5cd_4 = 1;
                }
            }

            actor->unk56c = 15.0f;
        }
        else if (actor->unk56c > 0.0f)
        {
            actor->unk56c -= g_frame_ticks;
        }
        else
        {
            func_002379A0(actor, 0);
        }

        if (!actor->unk5cd_5)
        {
            if (actor->unk56c > 0.0f && actor->unk56c < 15.0f)
            {
                func_00239720(reinterpret_cast<FieldClass150060*>(&actor->unkc4), 0x10013);
                func_00239720(reinterpret_cast<FieldClass150060*>(&actor->unkc4), 0x10014);
                actor->unkc4.append_node(new FieldClass152DF0(0.0f, 2, 15.0f), -1);
                actor->unk5cd_5 = 1;
            }
        }
        else if (actor->unk56c == 15.0f && actor->unk5cd_4 && !actor->unk8c_5)
        {
            func_00239720(reinterpret_cast<FieldClass150060*>(&actor->unkc4), 0x10013);
            actor->unk50 = FieldVec4A(1.0f, 1.0f, 1.0f, 0.0f);
            actor->unkc4.unk78 = 5.0f;
            actor->unkc4.append_node(new FieldClass152DF0(1.0f, 2, 15.0f), -1);
            actor->unkc4.append_node(new FieldClass152DD0, -1);
            actor->unkc4.append_node(new FieldClass152DF0(1.0f, 0, 0.0f), -1);
            actor->unk5cd_5 = 0;
        }
    }
}

/**
 * @brief Dot product of two vectors' first three components.
 * @param left First vector.
 * @param right Second vector.
 * @return The dot product.
 */
static inline float dot3(const void* left, const void* right)
{
    FieldVec4A result;
    vu0_dot_xyz(&result, left, right);
    return result.x;
}

/** @brief Update the actor. */
void FieldClass152F00::update()
{
    unk544 += field_frame_ticks();

    if (unk478 > 0.0f)
    {
        unk478 -= field_frame_ticks();

        if (unk478 <= 0.0f)
        {
            unk478 = 0.0f;
        }
    }

    if (unk47c > 0.0f)
    {
        unk47c -= field_frame_ticks();
    }

    func_00237B30(this);

    if (!unk5cd_2 && unk4a5_0)
    {
        unk4a5_0 = 0;

        for (s32 i = 0; i < 4; i++)
        {
            if (unk494[i])
            {
                delete unk494[i];
                unk494[i] = 0;
            }
        }

        func_00231E50(this, 1);
    }

    if (unk474 > 0.0f)
    {
        unk474 -= field_frame_ticks();

        if (unk474 <= 0.0f)
        {
            unk474 = 0.0f;
        }
    }

    func_00233950(this);

    if (unk588)
    {
        func_0028E890((FieldLookAt588*)unk588);
    }

    if (unk548)
    {
        unk548->update();
    }

    if (unk58c)
    {
        static_cast<FieldMapEffect*>(unk58c)->update();
    }

    if (func_002377D0(this))
    {
        func_002374D0(this, unk2e0);
        FieldClass150EB0::update();

        float x = ee_abs(unk1c0.x);
        float z = ee_abs(unk1c0.z);

        if (x > 0.001f || z > 0.001f)
        {
            FieldVec4B velocity = reinterpret_cast<const FieldVec4B&>(unk1c0);
            float speed = field_vector_length(unk180);
            float previous = field_vector_length(unk3c0);
            float target;

            if (unk480 == 0.0f || speed < 1.0f || previous < 1.0f)
            {
                target = 0.0f;
            }
            else
            {
                target = unk480 * func_00141F48(dot3(&unk180, &unk3c0) / (speed * previous)) * speed * speed * 0.5f;
            }

            unk484 += 0.1f * (target - unk484);
            velocity.w = unk484;
            func_00227740(this, &velocity, 0.25f);
            unk3d0 = unk1c0;
        }
        else if (unk484 != 0.0f)
        {
            unk484 += 0.1f * -unk484;
            FieldVec4B velocity = reinterpret_cast<const FieldVec4B&>(unk3d0);
            velocity.w = unk484;
            func_00227740(this, &velocity, 0.25f);
        }

        unk3c0 = unk180;
    }
}

/** @brief Advance the effect by a frame; the base effect does nothing. */
void FieldMapEffect::update()
{
}

/**
 * @brief Run the base slot 0x24 handler, then let go of the actor's shape models, held request and motion state.
 * @param actor Actor to update.
 * @param mode Mode passed to the base handler; zero also clears the request's fourth state bit.
 */
extern "C" void func_00238530(FieldClass152F00* actor, s32 mode)
{
    actor->FieldClass150EB0::func_00204E40(mode);
    LibListSentinel* node = &actor->unk3f0.sentinel;

    for (;;)
    {
        node = node->next;

        if (&actor->unk3f0.sentinel == node)
        {
            break;
        }

        FieldClass152EE0* shape = reinterpret_cast<FieldClass152EE0*>(node);

        if (!shape->current && shape->model != 0)
        {
            shape->model->destroy();
            shape->model = 0;
        }

        shape->model = 0;
        shape->current = false;
    }

    actor->unk3bb_0 = false;
    actor->unk3bb_1 = false;

    if (actor->unk5cd_2)
    {
        actor->unk310.unk54 = -1;

        if (actor->unk5cd_3 && actor->unk5cd_4)
        {
            func_002016F0(g_field_context_ref->context->unk2c, actor->unk74, actor->unk3ac);
        }

        actor->unk5cd_3 = false;
        actor->unk8c_0 = false;

        if (!mode)
        {
            actor->unk5cd_4 = false;
        }
    }

    if (actor->unk548)
    {
        actor->unk548->func_001DD7B0();
        actor->unk548 = 0;
    }

    func_00238700(actor, mode);

    if (actor->unk80)
    {
        static_cast<LibTransform*>(actor->unk80)->parent_transform = 0;
    }
}

/** Motion block at 0x588 whose two counters are cleared on release. */
struct FieldMotionCounters588
{
    u8 unk00[0x40];
    s32 unk40;
    u8 unk44[4];
    s32 unk48;
};

/**
 * @brief Release the actor's held motion state.
 * @param actor Actor to update.
 * @param mode Release mode; the actor's own release passes zero.
 */
extern "C" void func_00238700(FieldClass152F00* actor, s32 mode)
{
    FieldMotionCounters588* counters = static_cast<FieldMotionCounters588*>(actor->unk588);

    if (counters)
    {
        counters->unk48 = 0;
        counters->unk40 = 0;
    }

    operator delete(actor->unk57c);
    actor->unk57c = 0;
    operator delete(actor->unk580);
    actor->unk580 = 0;
    operator delete(actor->unk584);
    actor->unk584 = 0;

    for (s32 i = 0; i < 4; i++)
    {
        operator delete(actor->unk590[i]);
        actor->unk590[i] = 0;
    }

    for (s32 i = 0; i < 6; i++)
    {
        operator delete(actor->unk5a4[i]);
        actor->unk5a4[i] = 0;
    }

    operator delete(actor->unk5a0);
    actor->unk5a0 = 0;
    operator delete(actor->unk58c);
    actor->unk58c = 0;
}

/** @brief Clear the parent link, release the motion state, child and resources, free the slots, then release the base. */
void FieldClass152F00::func_001DD7B0()
{
    if (unk80)
    {
        static_cast<LibTransform*>(unk80)->parent_transform = 0;
    }

    func_00238700(this, 0);

    if (unk548)
    {
        unk548->func_001DD7B0();
        unk548 = 0;
    }

    func_00232450(this);

    for (s32 i = 0; i < 4; i++)
    {
        if (unk494[i])
        {
            delete unk494[i];
            unk494[i] = 0;
        }
    }

    FieldClass152430::func_001DD7B0();
}

FieldClass152F00::~FieldClass152F00()
{
    FieldResourceList14* resources = g_field_context_ref->context->unk2c;

    if (unk5cd_4)
    {
        func_00201870(resources, unk74, unk3ac);
    }

    operator delete(unk588);
    unk588 = 0;
}

/** @brief Initialize the inherited actor and its resource state. */
FieldClass152F00::FieldClass152F00()
{
    for (s32 i = 0; i < 8; i++)
    {
        unk4a8[i].shape = 0;
        unk4a8[i].active = 0;
    }

    unk5c4 = 0;
    unk5c5 = 0;
    unk510 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk3d0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk3e0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk500.w = 0.0f;
    unk2e0 = 1;
    unk554 = 0.0f;
    unk5c8 = 0;
    unk5c9 = 0;
    unk5ca = 0;
    unk5c0 = -1;
    unk540 = 1.0f;
    unk544 = resident_random_range(0, 500);
    unk480 = 0;
    unk484 = 0;
    unk490 = -30.0f;
    unk570 = 0;
    unk5cd_1 = false;
    unk578 = 0;
    unk57c = 0;
    unk580 = 0;
    unk548 = 0;
    unk584 = 0;
    unk588 = 0;
    unk58c = 0;

    for (s32 i = 0; i < 4; i++)
    {
        unk590[i] = 0;
    }

    unk5a0 = 0;

    for (s32 i = 0; i < 6; i++)
    {
        unk5a4[i] = 0;
    }

    unk564 = 0.0f;
    unk560 = 0.0f;
    unk5cd_2 = false;
    unk5cd_3 = false;
    unk5cd_4 = false;
    unk4a5_1 = false;
    unk5bc = 0.0f;
    unk56c = 0;
    unk474 = 0.0f;

    for (s32 i = 0; i < 4; i++)
    {
        unk494[i] = 0;
    }

    slot_count = 0;
    unk4a5_0 = false;
    unk478 = 0.0f;
    unk568 = 20.0f;
    unk47c = 0.0f;
    unk488 = 1.0f;
    unk48c = 0.0f;
    unk4a5_2 = false;
    unk4a5_3 = false;
    unk4a5_4 = false;
    unk5cd_5 = true;
    unk4a5_5 = false;
    unk78 |= 8;
}

/** @brief Destroy the model unless it is the actor's current one, then destroy the node. */
FieldClass152EE0::~FieldClass152EE0()
{
    if (!current && model != 0)
    {
        model->destroy();
        model = 0;
    }

    model = 0;
    current = 0;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Vector to add.
 * @return left plus right, keeping left's fourth component.
 */
static inline FieldVec4B sum(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x += right.x;
    value.y += right.y;
    value.z += right.z;
    return value;
}

/**
 * @brief Return a track's last keyframe.
 * @param track Track with at least one keyframe.
 * @return The last keyframe.
 */
static inline FieldTrackKey1595D0& last_entry(FieldClass1595D0* track)
{
    return static_cast<FieldTrackKey1595D0*>(track->unk04)[track->state.key_count - 1];
}

/**
 * @brief Return a keyframe's key.
 * @param entry Keyframe.
 * @return The key, stored in the value's fourth component.
 */
static inline float key_of(const FieldTrackKey1595D0* entry)
{
    return entry->value.w;
}

/**
 * @brief Evaluate the track at a key, extrapolating past either end, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldClass159090::func_slot80(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    FieldVec4B result;

    if (!unk04 || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w) || state.before_mode != 6))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldTrackKey1595D0*>(unk04)[0].value);
    }

    extrapolate = 0;

    if (key < static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w && state.before_mode == 6)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = func_002394C0(key);

        if (state.cycle_count)
        {
            if (state.before_mode == 0 && state.cycle_count < 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldTrackKey1595D0*>(unk04)[0].value);
            }

            if (state.after_mode == 0 && state.cycle_count > 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count - 1].value);
            }
        }

        extrapolate = func_002395B0(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            FieldTrackKey1595D0* first = lower >= 0 ? static_cast<FieldTrackKey1595D0*>(unk04) + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w) && state.after_mode == 2) ||
                                  (key < static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w && state.before_mode == 2)))
            {
                FieldTrackKey1595D0* entries = static_cast<FieldTrackKey1595D0*>(unk04);
                FieldTrackKey1595D0* second = entries + upper;
                segment.func_00239460(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&entries[0].value),
                                      reinterpret_cast<const FieldVec4A*>(&entries[0].in_tangent));
            }
            else if (lower < upper)
            {
                FieldTrackKey1595D0* second = static_cast<FieldTrackKey1595D0*>(unk04) + upper;
                segment.func_00239460(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
            else
            {
                FieldTrackKey1595D0* second = static_cast<FieldTrackKey1595D0*>(unk04) + last;
                segment.func_00239460(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
        }

        result = func_4B1640(&segment, wrapped_key);

        if (state.cycle_count && ((state.before_mode == 5 && state.cycle_count < 0) ||
            (state.after_mode == 5 && state.cycle_count > 0)))
        {
            FieldVec4B delta = difference(static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count - 1].value, static_cast<FieldTrackKey1595D0*>(unk04)[0].value);
            result += scaled((float)state.cycle_count, delta);
        }
    }
    else
    {
        FieldVec4B slope;

        if (wrapped_key < key)
        {
            slope = scaled(1.0f / (last_entry(this).value.w - key_of(static_cast<FieldTrackKey1595D0*>(unk04) + (state.key_count - 2))), static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count - 1].in_tangent);
            result = sum(static_cast<FieldTrackKey1595D0*>(unk04)[state.key_count - 1].value, scaled(key - last_entry(this).value.w, slope));
        }
        else
        {
            slope = scaled(1.0f / (key_of(static_cast<FieldTrackKey1595D0*>(unk04) + 1) - key_of(static_cast<FieldTrackKey1595D0*>(unk04))), static_cast<FieldTrackKey1595D0*>(unk04)[0].out_tangent);
            result = sum(static_cast<FieldTrackKey1595D0*>(unk04)[0].value, scaled(key - static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w, slope));
        }
    }

    unkC0 = scaled(g_inverse_frame_ticks, difference(result, unkB0));
    unkB0 = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

/**
 * @brief Set the segment from the keys, values and tangents at its two ends.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 */
void FieldClass159970::func_00239460(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent, const FieldVec4A* to_value,
                                     const FieldVec4A* to_tangent)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float FieldClass1595D0::func_002394C0(float key)
{
    float first = static_cast<FieldTrackKey1595D0*>(unk04)[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == 3 && state.cycle_count < 0) || (state.after_mode == 3 && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            FieldTrackKey1595D0* last_entry = static_cast<FieldTrackKey1595D0*>(unk04) + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 FieldClass1595D0::func_002395B0(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == 4 && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == 4 && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<FieldTrackKey1595D0*>(unk04)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<FieldTrackKey1595D0*>(unk04)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/**
 * @brief Remove every command with a code from a command list and release it.
 * @param sentinel Command list sentinel.
 * @param code Command code to remove.
 */
extern "C" void func_00239720(FieldClass150060* sentinel, u32 code)
{
    FieldClass150060* current;
    FieldClass150060* node = sentinel->unk08;

    for (;;)
    {
        current = node;

        if (null_node(node) || sentinel == node)
        {
            break;
        }

        node = node->unk08;

        if (code == static_cast<FieldClass150440*>(current)->unk18)
        {
            lib_object_detach_owner(current);
            static_cast<FieldClass150440*>(current)->func_001DD7B0();
        }
    }
}

void FieldClass152FA0::update_nodes()
{
    FieldClass150060* list = reinterpret_cast<FieldClass150060*>(&sentinel);
    FieldClass150060* current;
    FieldClass150060* node = list->unk08;

    for (;;)
    {
        if (unk78 > 0.0f)
        {
            unk78 -= g_frame_ticks;
            break;
        }

        current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->unk08;

        if (static_cast<FieldClass150440*>(current)->execute())
        {
            lib_object_detach_owner(current);
            static_cast<FieldClass150440*>(current)->func_001DD7B0();
        }
    }
}

s32 FieldClass152FA0::func_00239880()
{
    if (unk78 > 0.0f)
    {
        return 1;
    }

    return node_count != 0;
}

FieldClass152FA0::~FieldClass152FA0()
{
    func_001DD730();
}

/**
 * @brief Mark the actor's third flag, then run the base slot 0x24 handler.
 * @param actor Actor receiver.
 * @param mode Mode passed through to the base handler.
 */
extern "C" void func_00239940(FieldClass152FE0* actor, s32 mode)
{
    actor->unk69f_2 = 1;
    func_00238530(actor, mode);
}

/** @brief Destroy the object, clearing the list at unk5d0 first. */
FieldClass152FE0::~FieldClass152FE0()
{
    unk5d0.func_001DD730();
}

/**
 * @brief Set or clear bit 0 of the actor byte at 0x69F.
 * @param actor Actor containing the flag byte.
 * @param enabled Nonzero to set the bit; zero to clear it.
 */
void func_00239A10(FieldClass152FE0* actor, u32 enabled)
{
    actor->unk69f_0 = enabled;
}

/** List node holding one point, with vtable D_153080 in main data. */
class FieldClass153080 : public FieldListObject
{
public:
    /**
     * @brief Allocate the object's storage through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the object. */
    virtual ~FieldClass153080();

    u8 unk14[0xC];
    FieldVec4A point;
};

/**
 * @brief Store three supplied floats and replace the actor's point list.
 * @param actor Actor receiving the points.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 * @param count Number of three-word integer points.
 * @param points Integer points converted to vectors.
 */
void func_00239A30(FieldClass152FE0* actor, float first, float second, float third, s32 count, const u32* points)
{
    actor->unk5d0.func_001DD730();
    actor->unk680 = first;
    actor->unk688 = second;
    actor->unk68c = third;

    for (s32 i = 0; i < count; i++)
    {
        FieldClass153080* node = new FieldClass153080;
        node->point.x = (s32)points[0];
        node->point.y = (s32)points[1];
        node->point.z = (s32)points[2];
        points += 3;
        actor->unk5d0.append_node(node, LibUpdateList::DEFAULT_NODE_KIND);
    }
}

/**
 * @brief Copy the actor's position and store three supplied floats.
 * @param actor Actor containing the vector and float fields.
 * @param first Value for the float at 0x680.
 * @param second Value for the float at 0x688.
 * @param third Value for the float at 0x68C.
 */
void func_00239B60(FieldClass152FE0* actor, float first, float second, float third)
{
    actor->unk650.set(actor->unk20);
    actor->unk680 = first;
    actor->unk688 = second;
    actor->unk68c = third;
}

s32 func_00239B80(void* object, s32 key)
{
    return func_002351F0(object, key) != 0;
}

extern "C" void func_00235E80(FieldClass152F00* actor);

/** One of the two nearest listed actors behind the receiver, kept while searching. */
struct FieldNearActor20
{
    float distance;
    FieldClass152430* actor;
    FieldVec4B offset;
};

/**
 * @brief Test whether a list walk is back at the list's sentinel.
 * @param list List being walked.
 * @param node Current node.
 * @return True at the sentinel.
 */
static inline bool at_sentinel(const FieldClass1502A0* list, const LibListSentinel* node)
{
    return (&list->sentinel == node) ? true : false;
}

/**
 * @brief Set a vector to (0, 0, 0, 1).
 * @param out Vector to set.
 */
static inline void reset_unit(FieldVec4A* out)
{
    const FieldVec4A* unit = &FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    *out = *unit;
}

/**
 * @brief Get the actor's position.
 * @param actor Actor to read.
 * @return Position.
 */
static inline const FieldVec4B& actor_position(const FieldClass152FE0* actor)
{
    return reinterpret_cast<const FieldVec4B&>(actor->unk20);
}

/**
 * @brief Length of an offset's x, y and z through the VU0 helper.
 * @param offset Offset to measure.
 * @return Length.
 */
static inline float offset_length(const FieldVec4A& offset)
{
    FieldVec4A out;
    // TODO: Same as field_vector_length, but the registers only match with this pointer.
    FieldVec4A* length = &out;
    vu0_length_xyz(length, &offset);
    return out.x;
}

/**
 * @brief Chase or flee the player while it is within range, otherwise run FieldClass152F00's movement.
 * @param actor Actor receiver.
 */
extern "C" void func_00239BA0(FieldClass152FE0* actor)
{
    FieldVec4B velocity;

    if (actor->unk5cd_2 && (!actor->unk5cd_3 || !actor->unk5cd_4))
    {
        return;
    }

    if (((ResidentHudSection1B4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4))->unk1bc > 0)
    {
        const FieldVec4A* still = &FieldVec4A(0.0f);
        velocity.set(*still);
        actor->unk1c0 = reinterpret_cast<const FieldVec4A&>(velocity);
        reinterpret_cast<FieldVec4B&>(actor->unk190) = actor->func_00202CF0(velocity, 0) - reinterpret_cast<const FieldVec4B&>(actor->unk180);
        return;
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->unk38->unk4c8_0)
    {
        func_00235E80(actor);
        return;
    }

    FieldClass152350* player = static_cast<FieldClass152350*>(context->unk18);
    u8 active = 0;

    if (actor->unk69d && player->unk638 <= 0.0f)
    {
        u8 busy = has_unk204_bits(player, 0x200);

        if (!busy)
        {
            if ((actor->unk684 -= field_frame_ticks()) <= 0.0f)
            {
                actor->unk660.set(player->unk20);
                actor->unk684 = actor->unk688;

                switch (actor->unk69d)
                {
                case 1:
                    velocity = actor->unk660 - actor->unk650;
                    break;
                case 2:
                    velocity = actor->unk660 - reinterpret_cast<const FieldVec4B&>(actor->unk20);
                    break;
                }

                if (field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity)) <= actor->unk680)
                {
                    if (actor->unk5c4 != 4)
                    {
                        actor->unk69e = actor->unk5c4;
                        actor->unk5c4 = 4;
                    }

                    active = 1;
                }
            }
            else
            {
                active = 1;
            }
        }
    }

    if (!active && actor->unk5c4 == 4)
    {
        actor->unk5c4 = actor->unk69e;
    }

    if (actor->unk5c4 != 4)
    {
        func_00235E80(actor);
        return;
    }

    actor->unk170 = actor->unk20;
    reset_unit(&actor->unk190);
    const FieldVec4A* zero = &FieldVec4A(0.0f);
    velocity.set(*zero);

    switch (actor->unk69d)
    {
    case 1:
    {
        velocity = actor->unk660 - actor_position(actor);

        if (offset_length(reinterpret_cast<const FieldVec4A&>(velocity)) < 50.0f)
        {
            const FieldVec4A* stop = &FieldVec4A(0.0f);
            velocity.set(*stop);
        }
        else
        {
            velocity.w = 1.0f;
            func_004CF640(&velocity.x);
            velocity *= actor->unk68c;
        }

        break;
    }
    case 2:
        if (actor->unk5d0.node_count)
        {
            FieldNearActor20 nearest[2];
            LibListSentinel* node = &actor->unk5d0.sentinel;

            for (s32 i = 0; i < 2; i++)
            {
                nearest[i].distance = 3.4028235e38f;
                nearest[i].actor = 0;
            }

            FieldVec4B to_player;
            to_player = actor->unk660 - reinterpret_cast<const FieldVec4B&>(actor->unk20);

            for (;;)
            {
                node = node->next;

                if (at_sentinel(&actor->unk5d0, node))
                {
                    break;
                }

                FieldClass152430* other = reinterpret_cast<FieldClass152430*>(node);
                FieldVec4B offset;
                offset = reinterpret_cast<const FieldVec4B&>(other->unk20) - reinterpret_cast<const FieldVec4B&>(actor->unk20);

                if (dot_xyz(offset, to_player) <= 0.0f)
                {
                    float distance = field_vector_length(reinterpret_cast<const FieldVec4A&>(offset));

                    for (s32 i = 0; i < 2; i++)
                    {
                        if (!(nearest[i].distance <= distance))
                        {
                            nearest[i].distance = distance;
                            nearest[i].actor = other;
                            nearest[i].offset.set(offset);
                            break;
                        }
                    }
                }
            }

            s32 count = 0;

            for (s32 i = 0; i < 2; i++)
            {
                if (!nearest[i].actor)
                {
                    break;
                }

                count++;
            }

            if (count)
            {
                s32 pick;

                if (count == 2)
                {
                    if (!(nearest[0].distance <= nearest[1].distance))
                    {
                        FieldNearActor20 swap;
                        swap = nearest[0];
                        nearest[0] = nearest[1];
                        nearest[1] = swap;
                    }

                    if (1.5f * nearest[0].distance < nearest[1].distance)
                    {
                        pick = 0;
                    }
                    else
                    {
                        count = resident_random_range(0, count);
                        pick = count;
                    }
                }
                else
                {
                    pick = 0;
                }

                velocity.set(nearest[pick].offset);
                velocity.w = 1.0f;
                func_004CF640(&velocity.x);
                velocity *= actor->unk68c;
            }
        }

        if (field_vector_length(reinterpret_cast<const FieldVec4A&>(velocity)) == 0.0f)
        {
            velocity = reinterpret_cast<const FieldVec4B&>(actor->unk20) - actor->unk660;
            velocity.w = 1.0f;
            func_004CF640(&velocity.x);
            velocity *= actor->unk68c;
        }

        break;
    }

    if (!has_unk204_bits(actor, 2))
    {
        velocity.y = 0.0f;
    }

    reinterpret_cast<FieldVec4B&>(actor->unk1c0) = velocity;
    reinterpret_cast<FieldVec4B&>(actor->unk190) = actor->func_00202CF0(velocity, 0) - reinterpret_cast<const FieldVec4B&>(actor->unk180);
}

/* Declared again here because the pragma below would otherwise already apply to func_00239BA0. */
extern "C" bool func_002377D0(FieldClass152F00* actor);

// TODO: This calls func_002377D0 where FieldClass152F00::update inlines it; I think they were in different files.
#pragma push
#pragma dont_inline on
/**
 * @brief Update the actor, then while it can act: write its pending key and level back to its script record
 * once, and mark its animation.
 */
void FieldClass152FE0::update()
{
    FieldClass152F00::update();

    if (func_002377D0(this) && unk7c != 0 && !unk3bb_0)
    {
        if (unk69f_2 && unk69f_1)
        {
            unk69f_2 = 0;

            u32* record = const_cast<u32*>(func_0020EF20(
                reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38), unk200, 0x38));

            if (record != 0)
            {
                record[1] = (record[1] & 0xFFFF0000) | (u16)unk690;
                record[2] = (record[2] & 0xFFFFFF) | (unk69c << 24);
            }
        }

        if (unk3a0 != 0)
        {
            unk3a0->unkb4 |= 0x200;
        }
    }
}

#pragma pop

FieldClass153080::~FieldClass153080()
{
}

/** @brief Destroy the object. */
FieldClass1530A0::~FieldClass1530A0()
{
}

void func_0023A6E0(FieldObject1530A0* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Wait for the queued deletes and releases, the start delay and the sound list; then hand over to the loader
 * of the resource (or wait until no scene loader is running), clear the other loaders, wait for the screen transition
 * when asked, notify the owner and delete this object.
 */
void FieldClass1530A0::update()
{
    if (rings_have_entries(static_cast<FieldClass153590*>(g_field_context_ref->context->unk40)))
    {
        return;
    }

    if (unk28 > 0)
    {
        unk28--;
        return;
    }

    if (!unk2d_3)
    {
        if (func_0027B5F0(reinterpret_cast<FieldList27B5F0*>(g_field_context_ref->context->unk58)))
        {
            return;
        }

        if (g_field_context_ref->context->unk2c)
        {
            func_00201FF0(g_field_context_ref->context->unk2c, unk2d_2);
        }
    }

    if (g_field_context_ref->context->unk30)
    {
        field_request_loader_removal(static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30), 0);
    }

    if (unk2d_1)
    {
        static_cast<FieldClass1522C0*>(g_field_context_ref->context->unk34)->func_001DD730();
    }

    if (loader)
    {
        if (!g_field_context_ref->context->unkde_1 && !func_00291080(g_field_context_ref))
        {
            func_001DD7B0();
            return;
        }

        FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->unk08);

            if (static_cast<void*>(&loaders->sentinel) == node)
            {
                break;
            }

            if (node->get_load_kind() == 1)
            {
                FieldContextResourceLoader* candidate = static_cast<FieldContextResourceLoader*>(node);

                if (kind == candidate->resource_index && policy == candidate->auxiliary_policy &&
                    candidate->request_state == 5)
                {
                    loader = candidate;
                    break;
                }
            }
        }

        if (loader->request_state != 5)
        {
            return;
        }

        bool finished = true;

        for (FieldResourceLoadTask* next = reinterpret_cast<FieldResourceLoadTask*>(loaders->sentinel.next);;)
        {
            node = next;

            if (next == 0 || static_cast<void*>(&loaders->sentinel) == next)
            {
                break;
            }

            next = static_cast<FieldResourceLoadTask*>(next->unk08);

            if (node->get_load_kind() != 6 && node != loader)
            {
                node->request_removal();
                finished = false;
            }
        }

        if (!finished)
        {
            return;
        }
    }
    else
    {
        FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
        FieldResourceLoadTask* node = reinterpret_cast<FieldResourceLoadTask*>(&loaders->sentinel);

        for (;;)
        {
            node = static_cast<FieldResourceLoadTask*>(node->unk08);

            if (static_cast<void*>(&loaders->sentinel) == node)
            {
                break;
            }

            if (node->get_load_kind() == 1)
            {
                return;
            }
        }
    }

    if (unk20 && static_cast<FieldResourceLoadTask*>(unk20)->request_state != 5)
    {
        return;
    }

    if (!unk2d_4 && g_field_context_ref->context->unkdd.unk7)
    {
        FieldClass152600* transition = reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38)->effects.transitions[0];

        if (!transition)
        {
            return;
        }

        if (func_0022A160(transition))
        {
            return;
        }

        FieldClass1537C0* camera = reinterpret_cast<FieldClass1537C0*>(g_field_context_ref->context->unk44);

        if (camera->menu)
        {
            camera->menu->func_001DD7B0();
        }

        camera->func_001DDB30(0);
    }

    if (unk18)
    {
        unk18->func_001DDB30(loader);
    }

    func_001DD7B0();
}

/**
 * @brief Initialize the object and start the context loader for the resource, then ask the loader list to drop the
 * loaders it no longer needs.
 * @param kind Resource index, or negative for none.
 * @param flags Low six bits stored as separate flag bits at offset 0x2D.
 */
FieldClass1530A0::FieldClass1530A0(s32 kind, s32 flags)
{
    this->kind = kind;
    unk18 = 0;
    loader = 0;
    unk20 = 0;
    unk28 = 4;
    policy = 0;
    unk2d_0 = (flags & 1) != 0;
    unk2d_1 = (flags & 2) != 0;
    unk2d_2 = (flags & 4) != 0;
    unk2d_3 = (flags & 8) != 0;
    unk2d_4 = (flags & 0x10) != 0;
    unk2d_5 = (flags & 0x20) != 0;

    FieldClass153CD0* field_loader = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);

    if (kind < 0 || unk2d_3)
    {
        func_0025E420();
    }
    else
    {
        u8 selected = unk2d_5 ? 2 : !unk2d_2;
        policy = selected;
        loader = func_00258980(field_loader, kind, selected);
    }

    FieldResourceLoaderList* loaders = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);

    if (!unk2d_0)
    {
        field_request_loader_removal(loaders, 2);
        g_field_context_ref->context->unk1c = 0;
    }
    else
    {
        field_request_loader_removal(loaders, 6);
        unk20 = g_field_context_ref->context->unk1c;
    }
}

/**
 * @brief Free the buffer when this request owns it.
 * @return One if the buffer was freed, otherwise zero.
 */
s32 FieldResourceRequest::release_buffer()
{
    if (buffer_base && unk16_1)
    {
        delete reinterpret_cast<u8*>(buffer_base);
        buffer_base = 0;
        return 1;
    }

    return 0;
}

/**
 * @brief Poll every registered loader with the selected load kind to release its buffers.
 * @param owner Resource-loader list to traverse.
 * @param load_kind Load kind's low byte, or -1 to include every loader.
 */
extern "C" void func_0023AD60(FieldResourceLoaderList* owner, s16 load_kind)
{
    FieldResourceLoadTask* loader = reinterpret_cast<FieldResourceLoadTask*>(&owner->sentinel);

    for (;;)
    {
        loader = static_cast<FieldResourceLoadTask*>(loader->unk08);

        if (static_cast<void*>(&owner->sentinel) == loader)
        {
            break;
        }

        if (load_kind == -1 || static_cast<u8>(load_kind) == loader->get_load_kind())
        {
            loader->poll_request_release();
        }
    }
}

/**
 * @brief Request removal of registered loaders with the selected load kind.
 * @param owner Resource-loader list to traverse.
 * @param load_kind Load kind's low byte, or -1 to include every loader.
 */
extern "C" void field_request_loader_removal(FieldResourceLoaderList* owner, s16 load_kind)
{
    FieldResourceLoadTask* loader;

    for (FieldResourceLoadTask* next = reinterpret_cast<FieldResourceLoadTask*>(owner->sentinel.next);;)
    {
        loader = next;

        if (!next || static_cast<void*>(&owner->sentinel) == next)
        {
            break;
        }

        // Removal can detach this node, so keep the following link first.
        next = static_cast<FieldResourceLoadTask*>(next->unk08);

        if (load_kind == -1 || static_cast<u8>(load_kind) == loader->get_load_kind())
        {
            loader->request_removal();
        }
    }
}

/**
 * @brief Poll other loaders in reverse snapshot order until one reports released buffers.
 * @param owner Resource-loader list whose registered nodes are inspected.
 * @param excluded Loader whose buffers must be retained.
 * @return One when a loader reports released buffers, otherwise zero.
 */
extern "C" u8 field_reclaim_loader_buffers(FieldResourceLoaderList* owner, FieldListObject* excluded)
{
    owner->active_node_count = owner->node_count;
    owner->active_node_buffer = new(0) void*[owner->active_node_count];
    LibUpdateList& list = *owner;
    lib_list_collect_nodes_by_kind(&list, owner->active_node_buffer);
    u8 released = 0;

    for (owner->active_node_index = owner->active_node_count - 1; owner->active_node_index >= 0; owner->active_node_index--)
    {
        FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(owner->active_node_buffer[owner->active_node_index]);

        if (loader && loader->is_listed && excluded != loader && loader->poll_request_release() == 1)
        {
            released = 1;
            break;
        }
    }

    delete[] owner->active_node_buffer;
    owner->active_node_buffer = 0;
    return released;
}

/**
 * @brief Allow snapshot entry zero to load and request cancellation from later entries.
 *
 * Skipping a null or detached entry zero does not promote another loader.
 */
void FieldResourceLoaderList::update_nodes()
{
    if (func_002B0BC0(reinterpret_cast<FieldFlagOwner2B0BC0*>(g_field_context_ref->context)))
    {
        return;
    }

    active_node_count = node_count;

    if (active_node_count == 0)
    {
        return;
    }

    void** items = new(0) void*[active_node_count];

    if (!items)
    {
        // This resident hook currently does no work, but still receives the selected heap.
        resident_sound_do_nothing(resident_get_allocation_heap());
        return;
    }

    LibUpdateList& list = *this;
    lib_list_collect_nodes_by_kind(&list, items);

    for (s32 index = 0; index < active_node_count; index++)
    {
        FieldResourceLoadTask* loader = static_cast<FieldResourceLoadTask*>(items[index]);

        if (loader && loader->is_listed)
        {
            if (index == 0)
            {
                loader->update_requests(0);
            }
            else
            {
                loader->update_requests(1);
            }
        }
    }

    delete[] items;
}

/** @brief Destroy the Lib list owner and detach the inherited field node. */
FieldResourceLoaderList::~FieldResourceLoaderList()
{
}

/** @brief Dispatch the list's virtual update handler. */
void FieldResourceLoaderList::update()
{
    update_nodes();
}

/**
 * @brief Report this object's default list kind.
 * @return Always 12.
 */
s32 FieldResourceLoaderList::get_default_list_kind()
{
    return 12;
}
