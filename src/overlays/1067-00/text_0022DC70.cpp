#include "include_asm.h"
#include "clamp.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/text_001DED80_callbacks.h"
#include "overlays/1067-00/text_00202240_callbacks.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_002AE9E0.h"
#include "overlays/1067-00/text_0022B490.h"
#include "overlays/1067-00/text_001ED7E0.h"

#include "overlays/1067-00/text_002764D0.h"
#include "overlays/1067-00/text_002607B0.h"
#include "overlays/1067-00/text_00200710.h"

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

struct FieldObject239A10
{
    u8 unk00[0x69F];
    u8 unk69f_0 : 1;
    u8 unk69f_rest : 7;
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

struct FieldObject239B60
{
    u8 unk00[0x20];
    FieldVec4A unk20;
    u8 unk30[0x620];
    FieldVec4A unk650;
    u8 unk660[0x20];
    float unk680;
    u8 unk684[4];
    float unk688;
    float unk68c;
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0022DC70);

s32 func_0022DD50(FieldObject22DD50* object)
{
    func_00231E30(object->target->nested, object->unk1c);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0022DD80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0022DDF0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0022DE40);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0022DF10);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", execute__16FieldClass152DF0Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", __ct__16FieldClass152DF0FfUif);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0022E420);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0022E530);

void func_0022E650(FieldObject22E680* object)
{
    func_0027ABF0(object);
    object->unk50 = &object->unk60;
}

void func_0022E680(FieldObject22E680* object)
{
    object->unk50 = &object->unk60;
    object->unk4c_3 = 0;
    object->unk24 = -3;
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002307D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00230AE0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00230E60);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00230EB0);

/** Partial FieldClass1507A0 object with vtable D_152E90 in main data. */
class FieldClass152E90 : public FieldClass1507A0
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass152E90();
};

FieldClass152E90::~FieldClass152E90()
{
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00230FC0);

/** Partial FieldListObject subclass with vtable D_152EB0 in main data. */
class FieldClass152EB0 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass152EB0();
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00231150);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002316A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002318C0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00231B30);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00231B90);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00231D50);

void func_00231E30(FieldObject31E30* object, float value)
{
    object->unk540 = value;

    if (object->attached != 0)
    {
        object->attached->unk94 = value;
    }
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00231E50);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00232150);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00232360);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00232450);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00232520);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00232730);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00232890);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00232940);

s32 func_00232A10(void* object)
{
    if (func_00202620(object) == 0)
    {
        return 0;
    }

    func_00234110(object);
    return 1;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00232A60);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00232AE0);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00233520);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00233710);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00233950);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00234000);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00234110);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00235110);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002351F0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002353E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00235540);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00235E80);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00237420);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002374D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00237710);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002377D0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002378E0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002379A0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00237B30);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00238060);

void func_00238520(void* object)
{
}

extern "C" void func_00238530(void* object, void* other);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00238530);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00238700);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_002387D0);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", __ct__16FieldClass152F00Fv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00238C00);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00239720);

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
 * @param other Object passed through to the base handler.
 */
extern "C" void func_00239940(FieldClass152FE0* actor, void* other)
{
    actor->unk69f_2 = 1;
    func_00238530(actor, other);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00239970);

void func_00239A10(FieldObject239A10* object, u32 enabled)
{
    object->unk69f_0 = enabled;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00239A30);

void func_00239B60(FieldObject239B60* object, float first, float second, float third)
{
    object->unk650 = object->unk20;
    object->unk680 = first;
    object->unk688 = second;
    object->unk68c = third;
}

s32 func_00239B80(void* object)
{
    return func_002351F0(object) != 0;
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_00239BA0);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0023A4C0);

/** Partial FieldListObject subclass with vtable D_153080 in main data. */
class FieldClass153080 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass153080();

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);
};

FieldClass153080::~FieldClass153080()
{
}

/** Partial FieldListObject subclass with vtable D_1530A0 in main data. */
class FieldClass1530A0 : public FieldListObject
{
public:
    /** @brief Destroy the object. */
    virtual ~FieldClass1530A0();

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);
};

FieldClass1530A0::~FieldClass1530A0()
{
}

void func_0023A6E0(FieldObject1530A0* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0023A710);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0023AB00);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", release_buffer__20FieldResourceRequestFv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_0022DC70", func_0023AD60);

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
