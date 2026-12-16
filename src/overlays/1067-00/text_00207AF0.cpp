#include "include_asm.h"
#include "overlays/1067-00/text_0024C4B0.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/ui_object.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/image_animation.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/light_glare.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/text_00207AF0.h"
#include "overlays/1067-00/text_002934A0.h"
#include "overlays/1067-00/text_00272360.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/lib/look_at_transform.h"
#include "overlays/1067-00/text_002DBC50.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/text_0028E530.h"
#include "overlays/lib/save_data.h"

// This overlay only has an untyped view of the Lib entry tables these take.

struct FieldMotionVector81
{
    u8 unk00[0x10];
    FieldVec4A unk10;
    u8 unk20[0x10];
    FieldVec4A unk30;
    u8 unk40[0x30];
    u32 unk70;
    u8 unk74[0x0C];
    u8 unk80;
};
struct FieldContextVector371
{
    u8 unk00[0x308];
    void* unk308;
    u8 unk30c[0x62];
    u8 unk36e;
    u8 unk36f;
    u8 unk370_0_1 : 2;
    u8 unk370_2 : 1;
    u8 unk370_3_7 : 5;
};
/** Format used for camera table-entry names. */
static const char D_31A840[] = "Camera%02d";

typedef unsigned __int128 FieldLocalQword;

extern "C" s32 func_0022A160(void*);

extern "C" void func_00208C30(void*);


extern "C" void func_001FF5A0(void*, u32, u32);

extern "C" void func_001FF7F0(FieldFlaggedPointerA0*, u32);

union FieldLocalVector4
{
    u32 words[4];
    FieldLocalQword packed;
};

extern "C" void func_00228DD0(FieldTransform*);

extern "C" bool func_00227280(FieldState3BA*);

struct FieldSlot { u8 pad[0x20]; FieldLocalQword unk20; };
struct FieldState704 { u8 pad[0x704]; u32 unk704; };
struct FieldState79C { u8 pad[0x79C]; u8 unk79c; };
struct FieldState794 { u8 pad[0x794]; u8 unk794; };
struct FieldState570 { u8 pad[0x570]; u8 unk570; };
struct FieldNested634 { u8 pad[0x634]; u32 unk634; };
struct FieldOuter870 { u8 pad[0x838]; FieldNested634* unk838; u8 pad83c[0x34]; void* unk870; };
struct FieldFlagTarget { u8 pad[0x6A]; u16 flags; };
struct FieldItem10 {
    FieldFlagTarget* target;
    u8 pad04[8];
    u8 unk0_1 : 2;
    u8 unk2 : 1;
    u8 unk3_7 : 5;
    u8 pad0d[3];
};
struct FieldListAC { u8 pad[0xA4]; FieldItem10* items; s32 count; };
struct FieldStateAD { u8 pad[0xA0]; void* unka0; u8 pad_a4[9]; u8 unkad_0 : 1; u8 unkad_rest : 7; };
struct FieldState820 { u8 pad[0x820]; void* unk820; };
struct FieldState634 { u8 pad[0x5A0]; u8 unk5a0; u8 pad5a1[0x93]; void* unk634; };
struct FieldState2C { u8 pad[0x1C]; u32 unk1c; u32 unk20; float unk24; u8 pad28[4]; u8 unk2c_0 : 1; u8 unk2c_rest : 7; };

extern "C" int func_00206280(void*);

extern "C" void func_4C9010(FieldOuter870*, void*, void*);

extern "C" void func_4A5E60(FieldState820*, void*, void*);

extern "C" void func_4D5C90(void*);

extern "C" void func_448250(FieldState634*);

struct FieldState544 { u8 pad[0x544]; float source; };

struct FieldState260 { u8 pad[0x260]; FieldVec4A unk260; };

/** Partial context containing an angular transition. */
struct FieldContextAngle
{
    u8 unk00[0x30];
    FieldMotionAngle motion;
};

/** Partial context receiver containing its first motion state. */
struct FieldContextMotion
{
    u8 unk00[0x30];
    FieldMotionF0 motion;
};

/** Partial context containing the target motion state. */
struct FieldContextMotion4
{
    u8 unk00[0x30];
    FieldMotionC8 motion;
};

struct FieldMotion2 {
    u8 pad00[0x70]; u32 flags;
    u8 pad74[0x80]; float unkf4; float current;
    u8 padFC[0xC]; float fallback;
    u8 pad10C[0x14]; float duration;
    float change;
    float target;
};
/** Partial context containing the planar motion state and its completion byte. */
struct FieldContextMotion2
{
    u8 unk00[0x30];
    FieldMotion2 motion;
    u8 unk15c[0x212];
    u8 unk36e;
};
/** Partial command-list owner containing a motion back-pointer. */
struct FieldCommandOwner80
{
    u8 unk00[0x78];
    float unk78;
    FieldClass151460* unk7c;
};
struct FieldMotion3 {
    u8 pad00[0x70]; u32 flags;
    float duration;
    float change;
    float target;
    u8 pad80[0x74]; float current;
    u8 padF8[0xC]; float fallback;
};


/** Partial context containing the rotation state and completion byte. */
struct FieldContextRotation
{
    u8 unk00[0x30];
    FieldMotionRotation210 motion;
    u8 unk240[0x12E];
    u8 unk36e;
};


extern "C" void* func_00204A10(void*);

extern "C" void func_45B0E0(void*, void*, bool);

/** @brief Destroy the command and detach its inherited node. */
FieldClass1512C0::~FieldClass1512C0()
{
}

/**
 * @brief Build the borrowed curve and begin its float transition.
 * @return Always one.
 */
s32 FieldClass1512C0::execute()
{
    FieldContextMotion* object = (FieldContextMotion*)g_field_context_ref->context->unk14;
    s32 count = unk1c + 2;
    FieldObject1573D0* motion = object->motion.unk90;
    FieldFloatPair8* pair;
    s32 index;
    FieldMotionF0* channel = &object->motion;
    motion->FieldClass1514F8::unk00 = 0;
    delete[] motion->FieldClass1514F8::unk04;
    motion->FieldClass1514F8::unk04 = 0;
    motion->FieldClass1514F8::unk04 = new (0) FieldVec4B[count];
    func_00272950(&motion->curve(), 0.0f, 0.0f);
    pair = unk28;

    for (index = 0; index < unk1c; index++)
    {
        func_00272950(&motion->curve(), pair->unk00, pair->unk04);
        pair++;
    }

    func_00272950(&motion->curve(), 1.0f, 1.0f);
    func_002723E0(&motion->curve());
    motion->start(channel->unkb0, unk20, unk24);
    return 1;
}

/**
 * @brief Set the motion target and duration, then complete the command.
 * @return One.
 */
s32 FieldClass1512E0::execute()
{
    FieldContextMotion* state = (FieldContextMotion*)g_field_context_ref->context->unk14;
    func_00209780(&state->motion, unk1c, unk20);
    return 1;
}

/**
 * @brief Set or apply the motion target and complete the command.
 * @return One.
 */
s32 FieldClass151300::execute()
{
    FieldContextMotion4* state = (FieldContextMotion4*)g_field_context_ref->context->unk14;
    func_00209C90(&state->motion, unk20, unk1c);
    return 1;
}

/**
 * @brief Apply a queued planar movement at the current angle.
 * @return Always one.
 */
s32 FieldClass151320::execute()
{
    FieldContextMotion2* object = (FieldContextMotion2*)g_field_context_ref->context->unk14;
    FieldMotion2* channel = &object->motion;
    float angle = func_00142148(channel->unkf4, channel->current);
    float first = unk20 * lib_cosine(angle);
    float second = unk20 * lib_sine_degree9(angle);
    func_00209BB0(channel, first, unk1c);
    ((FieldClass151460*)channel)->func_00207EE0(second, unk1c);
    object->unk36e = 0;
    return 1;
}

/**
 * @brief Wait for the command list's owning motion.
 * @return Zero while active, otherwise one.
 */
s32 FieldClass151340::execute()
{
    if (reinterpret_cast<FieldCommandOwner80*>(owner)->unk7c->func_00208C80())
    {
        reinterpret_cast<FieldCommandOwner80*>(owner)->unk78 = 1.0f;
        return 0;
    }

    return 1;
}

/**
 * @brief Begin the queued scalar motion and clear the context state.
 * @return Always one.
 */
s32 FieldClass151360::execute()
{
    FieldContextMotion2* object = (FieldContextMotion2*)g_field_context_ref->context->unk14;
    func_00209BB0(&object->motion, unk20, unk1c);
    object->unk36e = 0;
    return 1;
}

/**
 * @brief Begin motion through the command list's owner.
 * @return Always one.
 */
s32 FieldClass151380::execute()
{
    reinterpret_cast<FieldCommandOwner80*>(owner)->unk7c->func_00207EE0(unk20, unk1c);
    ((FieldContextMotion2*)g_field_context_ref->context->unk14)->unk36e = 0;
    return 1;
}

extern "C" void func_00207EE0(void* object)
{
}

/**
 * @brief Begin the queued angular motion.
 * @return Always one.
 */
s32 FieldClass1513A0::execute()
{
    FieldContextAngle* object = (FieldContextAngle*)g_field_context_ref->context->unk14;
    func_00209CF0(&object->motion, unk20, unk1c);
    return 1;
}

/**
 * @brief Begin a queued rotation and clear the context state.
 * @return Always one.
 */
s32 FieldClass1513C0::execute()
{
    FieldContextRotation* object = (FieldContextRotation*)g_field_context_ref->context->unk14;
    func_0020A600(reinterpret_cast<FieldClass1514D0*>(&object->motion), unk20, unk1c);
    object->unk36e = 0;
    return 1;
}

/**
 * @brief Wait for readiness, then apply the owner timer.
 * @return One when ready, otherwise zero.
 */
s32 FieldClass1513E0::execute()
{
    if (!g_field_context_ref->context->unk38->unk4c8_0)
    {
        return 0;
    }

    static_cast<FieldClass151490*>(owner)->unk78 = (float)unk1c;
    return 1;
}

/**
 * @brief Wait for readiness, then invoke the owner motion callback.
 * @return One when ready, otherwise zero.
 */
s32 FieldClass151400::execute()
{
    if (!g_field_context_ref->context->unk38->unk4c8_0)
    {
        return 0;
    }

    static_cast<FieldClass151460*>(static_cast<FieldClass151490*>(owner)->unk7c)->func_00208C30();
    return 1;
}

/** Record of three points FieldClass151420 appends to a track under its key. */
struct FieldTrackRecord151420
{
    u32 key;
    float first[3];
    float second[3];
    float third[3];
};

/**
 * @brief Append a keyed node holding three vectors to the track, taking the vectors by reference.
 * @param track Track to append to.
 * @param first First vector.
 * @param second Second vector.
 * @param third Third vector.
 * @param key Node key.
 */
static inline void append_track_key(FieldClass15B950* track, const FieldVec4A& first, const FieldVec4A& second,
                                    const FieldVec4A& third, float key)
{
    func_002DD990(track, &first, &second, &third, key);
}

/**
 * @brief Rebuild the owner's track from the retained records, then apply the second buffer.
 * @return One when complete, zero while the field holds its messages back or the owner has no track.
 */
s32 FieldClass151420::execute()
{
    FieldTrackRecord151420* record;
    s32 i;

    if (!g_field_context_ref->context->unk38->unk4c8_0)
    {
        return 0;
    }

    static_cast<FieldContextVector371*>(g_field_context_ref->context->unk14)->unk36e = 1;
    FieldClass15B900* track = static_cast<FieldClass151460*>(static_cast<FieldClass151490*>(owner)->unk7c)->unk08;
    track->func_002DDA70();

    if (track)
    {
        record = static_cast<FieldTrackRecord151420*>(unk1c);

        for (i = 0; i < unk20; i++)
        {
            float key = record->key;
            FieldVec4A first;
            first = FieldVec4A(record->first[0], record->first[1], record->first[2], 1.0f);
            FieldVec4A second;
            second = FieldVec4A(record->second[0], record->second[1], record->second[2], 1.0f);
            FieldVec4A third;
            third = FieldVec4A(record->third[0], record->third[1], record->third[2], 1.0f);
            append_track_key(track, first, second, third, key);
            record++;
        }

        if (unk24)
        {
            func_002DCCF0(reinterpret_cast<FieldFloatState2DCCF0*>(track), unk24, unk30, unk28, unk2c);
        }

        return 1;
    }

    static_cast<FieldClass151490*>(owner)->unk78 = 1.0f;
    return 0;
}

/**
 * @brief Apply the retained motion vector when resident state is ready.
 * @return Always one.
 */
s32 FieldClass151440::execute()
{
    if (!g_field_context_ref->context->unk38->unk4c8_0)
    {
        return 1;
    }

    FieldContextVector371* context = (FieldContextVector371*)g_field_context_ref->context->unk14;
    context->unk36e = 1;
    FieldMotionVector81* motion = static_cast<FieldMotionVector81*>(static_cast<FieldClass151490*>(owner)->unk7c);
    motion->unk30 = unk20;

    if (motion->unk80 == 1)
    {
        motion->unk70 &= ~0x10;
    }

    if (!(unk30 & 1))
    {
        motion->unk10 = unk20;
        resident_sound_set_listener(g_sound, context->unk308, 75.0f, 1000.0f);
        context->unk370_2 = 1;
    }

    return 1;
}

/** @brief Destroy the command node. */
FieldClass1512E0::~FieldClass1512E0()
{
}

/** @brief Destroy the command node. */
FieldClass151300::~FieldClass151300()
{
}

/** @brief Destroy the command node. */
FieldClass151320::~FieldClass151320()
{
}

/** @brief Destroy the command node. */
FieldClass151340::~FieldClass151340()
{
}

/** @brief Destroy the command node. */
FieldClass151360::~FieldClass151360()
{
}

/** @brief Destroy the command node. */
FieldClass151380::~FieldClass151380()
{
}

/** @brief Destroy the command node. */
FieldClass1513A0::~FieldClass1513A0()
{
}

/** @brief Destroy the command and detach its inherited node. */
FieldClass1513C0::~FieldClass1513C0()
{
}

/** @brief Destroy the timer command and its inherited node. */
FieldClass1513E0::~FieldClass1513E0()
{
}

/** @brief Destroy the command and its inherited node. */
FieldClass151400::~FieldClass151400()
{
}

/** @brief Destroy the command node and its inherited record buffer. */
FieldClass151420::~FieldClass151420()
{
}

/** @brief Destroy the vector command and its inherited node. */
FieldClass151440::~FieldClass151440()
{
}

/** @brief Start the interpolation from the current position and mark it running. */
void FieldClass151460::func_00208C30()
{
    unk08->func_002DD870(&unk10.x, 0);
    unk81_0 = 1;
}

/**
 * @brief Report whether the interpolation is running.
 * @return True while it runs.
 */
bool FieldClass151460::func_00208C80() const
{
    return unk81_0 != 0;
}

/**
 * @brief Move a value a frame-scaled fraction of the way toward a target.
 * @param target Value to reach.
 * @param value Value to move.
 * @param threshold Smallest step, before scaling, that is still taken; smaller steps snap to the target.
 * @param speed Step scale.
 * @return True when the value moved and has not reached the target yet.
 */
bool FieldClass151460::func_00208C90(float target, float* value, float threshold, float speed)
{
    float divisor;

    if (g_field_context_ref->context->unk38->unk4c8_0)
    {
        divisor = 10.0f;
    }
    else
    {
        divisor = 5.0f;
    }

    float delta = target - *value;

    if (delta == 0.0f)
    {
        return false;
    }

    float step = speed * (delta / divisor) * field_frame_ticks();
    float size = ee_abs(step);

    if (size < speed * (threshold / divisor) * field_frame_ticks())
    {
        *value = target;
        return false;
    }

    *value = *value + step;
    return true;
}


/**
 * @brief Follow a new transform: hand the old one the current position, then take the new one's translation.
 * @param source Transform to follow, or null.
 * @param flags Unused.
 */
void FieldClass151460::func_00209160(void* source, u32 flags)
{
    if (unk81_2)
    {
        return;
    }

    if (unk00)
    {
        unk00->set_translation_vector(reinterpret_cast<const LibVector4*>(&unk60));
    }

    unk00 = static_cast<LibPositionTransform*>(source);

    if (unk00)
    {
        unk60 = reinterpret_cast<const FieldVec4B&>(unk00->translation);
    }
}

FieldClass151460::~FieldClass151460()
{
    delete unk08;
    unk08 = 0;
    delete unk04;
    unk04 = 0;
}

FieldClass151490::~FieldClass151490()
{
}

/** @brief Release interpolation storage, then destroy the inherited list. */
FieldClass15B900::~FieldClass15B900()
{
    func_002DCD20();
}

/** @brief Clear the source, the lists, the motion vectors and the state bits. */
FieldClass151460::FieldClass151460()
{
    unk00 = 0;
    unk10 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk20 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk30 = unk10;
    unk40 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk81_0 = 0;
    unk81_1 = 0;
    unk81_2 = 0;
    unk70 = 0;
    unk80 = 0;
    unk08 = 0;
    unk04 = 0;
}

/** @brief Reset the base motion, then the scale, the turn state and the motion flags. */
void FieldClass1514D0::func_00208AB0()
{
    FieldClass151460::func_00208AB0();
    unk70 = 0;
    unk210_3 = 0;
    unkB0 = 1.0f;
    unkB4 = 1.0f;
    unkB8 = 1.0f;
    unkE0 = 0;
    unkE4 = 0;
    unkEC = 0;
    unkE8 = 0;
    unk70 |= 0x200;
}

/** @brief Create the interpolation and command lists once, on the field's allocation heap. */
inline void FieldClass151460::func_00208D40()
{
    if (!unk81_1)
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);
        unk08 = new (0) FieldClass15B900;
        unk04 = new (0) FieldClass151490;
        resident_exchange_allocation_heap(heap);
        unk04->unk7c = this;
        unk81_1 = 1;
    }
}

/** @brief Create the lists if needed, update the command list, then step the position toward its interpolated target. */
void FieldClass151460::func_00208E60()
{
    func_00208D40();
    unk04->update_nodes();

    if (unk81_2)
    {
        return;
    }

    if (unk81_0 && unk08)
    {
        if (!g_field_context_ref->context->unk38->unk4c8_0)
        {
            unk08->func_002DDA70();
            unk81_0 = 0;
        }
        else
        {
            FieldVec4B position = unk10;
            bool finished = unk08->func_002DD5F0(&position, 0);
            reinterpret_cast<FieldVec4B*>(&unk30)->set(position);

            if (finished)
            {
                unk08->func_002DDA70();
                unk81_0 = 0;
            }
        }
    }

    FieldVec4B target = reinterpret_cast<const FieldVec4B&>(unk30) + reinterpret_cast<const FieldVec4B&>(unk20)
        + reinterpret_cast<const FieldVec4B&>(unk40);
    func_00208C90(target.x, &unk10.x, 0.1f, 1.0f);
    func_00208C90(target.y, &unk10.y, 0.1f, 1.0f);
    func_00208C90(target.z, &unk10.z, 0.1f, 1.0f);
    unk10.w = 1.0f;
}



/**
 * @brief Create the motion's eased-value object unless it already has one.
 * @param motion Motion state.
 * @return One when the motion has the object, zero when it could not be allocated.
 */
s32 func_002094E0(FieldMotionF0* motion)
{
    if (!motion->unk90)
    {
        motion->unk90 = new (0) FieldObject1573D0;

        if (!motion->unk90)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Delete the motion's eased-value object and clear its curve flag.
 * @param motion Motion state.
 */
void func_00209640(FieldMotionF0* motion)
{
    delete motion->unk90;
    motion->unk90 = 0;
    motion->curve_active = 0;
}

extern "C" void func_00209780(FieldMotionF0* object, float target, float duration)
{
    object->start = object->source->source;
    object->target = target;
    object->duration = duration;

    if (duration > 0.0f)
    {
        object->step = (object->target - object->start) / object->duration;
    }
    else
    {
        object->step = object->target - object->start;
    }

    object->flags |= 0x200;
}

/**
 * @brief Start the camera motion's screen offset, or with a zero x stop it and clear the offsets and velocities.
 * @param motion Camera motion to update.
 * @param x Horizontal offset; zero stops the offset.
 * @param y Vertical offset.
 */
void func_002097F0(FieldClass1514D0* motion, float x, float y)
{
    if (x == 0.0f)
    {
        motion->unk210_3 = 0;
        motion->unk20 = FieldVec4A(0.0f);
        FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
        camera->unk250.unk20 = FieldVec4A(0.0f);
        motion->unk1A0 = FieldVec4A(0.0f);
        motion->unk1B0 = FieldVec4A(0.0f);
    }
    else
    {
        motion->unk210_3 = 1;
        motion->unk1C0 = x;
        motion->unk1C4 = y;
        motion->unk1C8 = 0.0f;
    }
}

extern "C" void func_002098C0(FieldMotionRange* object, float target, float duration)
{
    if (target == 0.0f)
    {
        FieldVec4A measured;
        FieldVec4A delta;
        FieldVec4A length;
        const FieldVec4A& center = static_cast<FieldState260*>(g_field_context_ref->context->unk14)->unk260;
        delta = object->position;
        delta.x -= center.x;
        delta.y -= center.y;
        delta.z -= center.z;
        measured = delta;
        vu0_length_xyz(&length, &measured);
        object->target = length.x;
    }
    else
    {
        object->target = target;
    }

    if (duration == 0.0f)
    {
        object->start = object->target;
    }
    else
    {
        object->duration = duration;
        object->step = (object->target - object->start) / object->duration;
        object->flags |= 0x100;
    }
}

/**
 * @brief Restore the saved scale, view offsets, field of view and offset, clear the motion flags, turn back to the
 * saved yaw and place the camera at the field camera's position plus its rotated offset.
 * @param object Camera motion.
 */
extern "C" void func_002099B0(FieldClass1514D0* object)
{
    object->unkB4 = object->unkB0 = object->unkB8;
    object->unk98 = object->unk94 = object->unk9C;
    object->unkCC = object->unkC8 = object->unkD0;
    object->unkF0.set(object->unk110);
    object->unk70 &= ~0xEF;
    func_0020A600(object, object->unk150.y - object->unk140.y, 0.0f);

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, object->unk140.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    object->unk170 = reinterpret_cast<FieldVec4A&>(quaternion);
    object->unk1D0 = func_004CE930(quaternion);
    const FieldClass150D00& camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250;
    object->unkF0.w = 1.0f;
    func_00433730(&object->unk1D0, &object->unkF0, &point);
    const FieldVec4A& origin = camera.unk10;
    point += origin;
    object->unk00->set_translation_vector(reinterpret_cast<LibVector4*>(&point));
    object->unk10 = reinterpret_cast<FieldVec4A&>(point);
    object->unk30 = reinterpret_cast<FieldVec4A&>(point);
}

extern "C" void func_00209B30(FieldCopyState* object)
{
    object->dstB8 = object->srcB0;
    object->dst9C = object->src94;
    object->dstD0 = object->srcC8;
    object->dst110 = object->srcF0;
    object->dst150 = object->src140;
}

// TODO: the target keeps both join pads, which only happens with conditional rebuilding off.
#pragma push
#pragma opt_rebuildconditionals off
/**
 * @brief Report whether the motion is busy.
 * @return True while interpolating or while one of the low four motion flags is set.
 */
bool FieldClass1514D0::func_00208C80() const
{
    if (FieldClass151460::func_00208C80()) return true;
    return (unk70 & 0xF) != 0;
}
#pragma pop

extern "C" void func_00209BB0(FieldMotion2* object, float target, float duration)
{
    if (target == 3.402823466e+38f)
    {
        target = object->fallback;
    }

    object->change = target - object->current;
    float zero = 0.0f;

    if (duration != zero)
    {
        object->change /= duration;
    }

    object->target = target;
    object->duration = duration;
    object->flags |= 8;
}

extern "C" void func_00209C20(FieldMotion3* object, float target, float duration)
{
    if (target == 3.402823466e+38f)
    {
        target = object->fallback;
    }

    object->change = target - object->current;
    float zero = 0.0f;

    if (duration != zero)
    {
        object->change /= duration;
    }

    object->target = target;
    object->duration = duration;
    object->flags |= 4;
}

extern "C" void func_00209C90(FieldMotionC8* object, float target, float duration)
{
    float zero = 0.0f;

    if (duration != zero)
    {
        object->duration = duration;
        object->target = target;
        object->change = (target - object->current) / duration;
        object->flags |= 0x20;
    }
    else
    {
        object->current = target;
        object->previous = target;
        object->flags &= ~0x20u;
    }
}

/**
 * @brief Wrap an angle into [-pi, pi] by at most one turn.
 * @param angle Angle to wrap in place.
 */
static inline void wrap_half_turn(float& angle)
{
    if (angle > 3.1415927f)
    {
        angle -= 6.2831855f;
    }

    if (angle < -3.1415927f)
    {
        angle += 6.2831855f;
    }
}

/**
 * @brief Turn the angle motion towards a target by the shorter way: at once with no duration, otherwise over it.
 * @param object Angle motion.
 * @param target Angle to reach.
 * @param duration Time the turn takes; zero applies it at once.
 */
extern "C" void func_00209CF0(FieldMotionAngle* object, float target, float duration)
{
    object->duration = duration;
    wrap_half_turn(object->current);
    wrap_half_turn(object->previous);
    float delta = target - object->current;
    wrap_half_turn(delta);

    if (delta == 0.0f)
    {
        return;
    }

    if (duration == 0.0f)
    {
        object->current = object->previous = delta + object->current;
        return;
    }

    float zero = 0.0f;

    if (duration != zero)
    {
        object->change = delta / duration;
    }

    object->target = delta + object->current;
    object->flags |= 2;
}

/**
 * @brief Store a rotation, turn its yaw by the turn rate wrapped to one revolution, and rebuild the yaw quaternion.
 * @param object Turning object.
 * @param rotation Rotation to store; its y component is the yaw.
 */
extern "C" void func_00209EB0(FieldClass1514D0* object, const FieldVec4A* rotation)
{
    object->unk140 = *rotation;
    object->unk140.y += object->unk130;

    if (object->unk140.y < 0.0f)
    {
        object->unk140.y += 6.2831855f;
    }

    if (object->unk140.y >= 6.2831855f)
    {
        object->unk140.y -= 6.2831855f;
    }

    float angle = object->unk140.y;
    LibVector4 axis;
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.w = angle;
    axis.z = 0.0f;
    lib_quaternion_from_axis_angle(reinterpret_cast<FieldVec4B*>(&object->unk160), &axis);
}

/**
 * @brief Add a point's first three components to an offset.
 * @param offset Offset, whose fourth component the sum keeps.
 * @param point Point to add.
 * @return The sum.
 */
static inline FieldVec4B field_offset_point(const FieldVec4A& offset, const FieldVec4B& point)
{
    FieldVec4B result(offset);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
}

/**
 * @brief Copy a FieldVec4B into a FieldVec4A.
 * @param destination Vector receiving the copy.
 * @param source Vector to copy.
 */
static inline void field_store_vector(FieldVec4A& destination, const FieldVec4B& source)
{
    destination = reinterpret_cast<const FieldVec4A&>(source);
}

/**
 * @brief Rebuild the yaw quaternion and matrix from the stored yaw, then place the object at the camera origin plus its rotated offset.
 * @param object Turning object.
 */
extern "C" void func_00209F50(FieldClass1514D0* object)
{
    FieldVec4B quaternion;
    FieldVec4B origin;
    LibVector4 axis;
    float angle = object->unk140.y;
    axis.x = 0.0f;
    axis.y = 1.0f;
    axis.w = angle;
    axis.z = 0.0f;
    lib_quaternion_from_axis_angle(&quaternion, &axis);
    object->unk160 = reinterpret_cast<FieldVec4A&>(quaternion);
    object->unk1D0 = func_004CE930(quaternion);
    object->unk180 = 1.0f;
    object->unk70 &= ~0x81;
    object->unk170 = reinterpret_cast<FieldVec4A&>(quaternion);
    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
    reinterpret_cast<FieldVec4A&>(origin) = camera->unk250.unk30;
    camera->unk250.unk10 = reinterpret_cast<FieldVec4A&>(origin);
    object->unkF0.w = 1.0f;
    const FieldVec4A& offset = reinterpret_cast<const FieldVec4A&>(object->unkF0);
    field_store_vector(object->unk10, origin = field_offset_point(func_004CF6C0(object->unk1D0, offset), origin));
    object->unk30 = reinterpret_cast<FieldVec4A&>(origin);
}

/**
 * @brief Re-aim the camera from a source, then ease the offset height and distance, the field of view and the turn
 * from their old values to the new ones.
 * @param object Camera controller.
 * @param source Source passed to the controller's aim handler.
 * @param duration Time the changes take.
 */
extern "C" void func_0020A090(FieldClass1514D0* object, void* source, float duration)
{
    LibCamera* camera = static_cast<LibCamera*>(object->unk00);
    float fov = camera->horizontal_fov;
    float turn = object->unk130;
    FieldVec4B offset = object->unkF0;
    object->func_00209160(source, 0);
    object->unkF0.set(offset);
    offset = reinterpret_cast<const FieldVec4B&>(object->unk100) - offset;
    object->unk78 = offset.y / duration;
    object->unk7c = object->unk100.y;
    object->unk74 = duration;
    object->unk70 |= 0x4;
    object->unk124 = offset.z / duration;
    object->unk128 = object->unk100.z;
    object->unk120 = duration;
    object->unk70 |= 0x8;
    object->unkC8 = fov;
    object->unkDC = static_cast<LibCamera*>(object->unk00)->horizontal_fov;
    object->unkD8 = (object->unkDC - fov) / duration;
    object->unkD4 = duration;
    object->unk70 |= 0x40;
    static_cast<LibCamera*>(object->unk00)->horizontal_fov = fov;
    func_0020A600(object, object->unk130 - turn, duration);
    object->unk70 |= 0x80;
}

/**
 * @brief Follow a new camera, then refresh the turn, the saved offset, the field of view, the distance to the field
 * centre and the sound listener.
 * @param source Camera to follow, or null.
 * @param flags Bit 1 eases the turn to the new heading; bit 0 rebuilds the yaw and places the camera.
 */
void FieldClass1514D0::func_00209160(void* source, u32 flags)
{
    if (unk81_2)
    {
        return;
    }

    FieldClass151460::func_00209160(source, flags);
    LibCamera* camera = static_cast<LibCamera*>(source);
    float turn = func_0020A340(this, camera);

    if (flags & 2)
    {
        func_0020A600(this, turn - unk130, 10.0f);
    }

    if (flags & 1)
    {
        func_00209F50(this);
    }

    unk130 = turn;
    unk100 = reinterpret_cast<const FieldVec4A&>(unkF0);
    unkC8 = camera->horizontal_fov;

    FieldVec4A measured;
    FieldVec4A delta;
    FieldVec4A length;
    const FieldVec4A& center = static_cast<FieldState260*>(g_field_context_ref->context->unk14)->unk260;
    delta = unk10;
    delta.x -= center.x;
    delta.y -= center.y;
    delta.z -= center.z;
    measured = delta;
    vu0_length_xyz(&length, &measured);
    unk18C = length.x;
    unk188 = unk18C;
    resident_sound_set_listener(g_sound, unk00, 300.0f, 1000.0f);
}

/**
 * @brief Measure the camera's look-at target: store the height and ground distance from the camera, and return the
 * heading of the target around the camera.
 * @param object Camera controller; receives the height in unkF0.y and the distance in unkF0.z.
 * @param camera Camera transform.
 * @return Heading in radians, or zero when the camera has no target.
 */
extern "C" float func_0020A340(FieldClass1514D0* object, LibLookAtTransform* camera)
{
    LibTransform* target = camera->look_at_target;

    if (!target)
    {
        return 0.0f;
    }

    object->unkF0.y = camera->translation.y - target->translation.y;
    float dx = target->translation.x - camera->translation.x;
    float dz = target->translation.z - camera->translation.z;
    object->unkF0.z = ee_sqrt_in_place(dx * dx + dz * dz);

    float angle;

    if (dx > 0.01f || dx < -0.01f)
    {
        angle = 1.5707964f + atanf(dz / dx);

        if (dx < 0.0f)
        {
            angle = angle + 3.1415927f;
        }
    }
    else if (dz < 0.0f)
    {
        angle = 0.0f;
    }
    else
    {
        angle = 3.1415927f;
    }

    return angle;
}

/**
 * @brief Set the camera motion's yaw, wrapped to [0, 2pi): over a duration, or at once by rebuilding the matrix and
 * placing the camera at the field origin plus its rotated offset.
 * @param object Camera motion.
 * @param angle New yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
extern "C" void func_0020A470(FieldClass1514D0* object, float angle, float duration)
{
    object->unk180 = 0.0f;
    object->unk160 = object->unk170;
    object->unk140.y = angle;

    if (object->unk140.y >= 6.2831855f)
    {
        object->unk140.y -= 6.2831855f;
    }

    if (object->unk140.y < 0.0f)
    {
        object->unk140.y += 6.2831855f;
    }

    if (duration > 0.0f)
    {
        object->unk184 = duration;
        object->unk70 |= 0x1;
        return;
    }

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, object->unk140.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    object->unk1D0 = func_004CE930(quaternion);
    object->unkF0.w = 1.0f;
    func_00433730(&object->unk1D0, &object->unkF0, &point);
    const FieldVec4A& origin = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250.unk30;
    field_store_vector(object->unk30, point += origin);
    object->unk10 = reinterpret_cast<FieldVec4A&>(point);
}

/**
 * @brief Turn the camera motion's yaw by an angle, wrapped to [0, 2pi): over a duration, or at once by rebuilding the
 * matrix and placing the camera at the field origin plus its rotated offset.
 * @param object Camera motion.
 * @param angle Angle to add to the yaw.
 * @param duration Time the turn takes; zero or less applies it at once.
 */
extern "C" void func_0020A600(FieldClass1514D0* object, float angle, float duration)
{
    object->unk180 = 0.0f;
    object->unk160 = object->unk170;
    object->unk140.y += angle;

    if (object->unk140.y >= 6.2831855f)
    {
        object->unk140.y -= 6.2831855f;
    }

    if (object->unk140.y < 0.0f)
    {
        object->unk140.y += 6.2831855f;
    }

    if (duration > 0.0f)
    {
        object->unk184 = duration;
        object->unk70 |= 0x1;
        return;
    }

    FieldVec4B quaternion;
    FieldVec4B point;
    FieldVec4B axis(0.0f, 1.0f, 0.0f, object->unk140.y);
    lib_quaternion_from_axis_angle(&quaternion, reinterpret_cast<LibVector4*>(&axis));
    object->unk1D0 = func_004CE930(quaternion);
    object->unkF0.w = 1.0f;
    func_00433730(&object->unk1D0, &object->unkF0, &point);
    const FieldVec4A& origin = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250.unk30;
    field_store_vector(object->unk30, point += origin);
    object->unk10 = reinterpret_cast<FieldVec4A&>(point);
}

/**
 * @brief Build the unit quaternion for a rotation about an axis.
 * @param quaternion Receives the quaternion.
 * @param axis Axis in x, y and z, angle in radians in w.
 */
static inline void quaternion_from_axis_angle(FieldVec4B* quaternion, const FieldVec4B& axis)
{
    const LibVector4* axis_angle = reinterpret_cast<const LibVector4*>(&axis);
    lib_quaternion_from_axis_angle(quaternion, axis_angle);
}

/**
 * @brief Move the camera behind a followed object: read its position, add the camera offset rotated by its
 *        orientation, then turn toward the camera source and rebuild the yaw quaternion and matrix.
 * @param object Camera controller.
 * @param target Followed object.
 * @param position Receives the camera position.
 */
extern "C" void func_0020A790(FieldClass1514D0* object, FieldClass152430* target, FieldVec4B* position)
{
    if (!target->func_00204420())
    {
        return;
    }

    LibMatrix44Value matrix;
    FieldVec4B offset;
    FieldVec4B quaternion;

    if (target->test_unk148())
    {
        LibTransform* transform = static_cast<LibTransform*>(target->unk80);

        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        position->x = transform->base_transform.m[0][3];
        position->y = transform->base_transform.m[1][3];
        position->z = transform->base_transform.m[2][3];
        position->w = 1.0f;
        matrix.set(*transform->get_transform_matrix());
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
    }
    else
    {
        position->set(target->unk20);
        vu0_start_microprogram_720_vf5(&target->unk30);
        matrix_row_vector(matrix, 3).x = 0.0f;
        matrix_row_vector(matrix, 3).y = 0.0f;
        matrix_row_vector(matrix, 3).z = 0.0f;
        matrix_row_vector(matrix, 3).w = 1.0f;
        vu0_wait_microprogram();
        vu0_store_rows_vf8_vf10(&matrix);
    }

    func_00433730(&matrix, &object->unk50, &offset);
    *position += offset;

    float turn = func_0020A340(object, reinterpret_cast<LibLookAtTransform*>(object->unk00));
    object->unk140.y = turn;

    quaternion_from_axis_angle(&quaternion, FieldVec4B(0.0f, 1.0f, 0.0f, turn));
    object->unk170 = reinterpret_cast<FieldVec4A&>(quaternion);
    object->unk160 = reinterpret_cast<FieldVec4A&>(quaternion);
    object->unk1D0 = func_004CE930(quaternion);
    object->unk180 = 1.0f;
}

/**
 * @brief Create the motion's eased-value object unless it already has one.
 * @param motion Camera motion.
 * @return True when the motion has the object, false when it could not be allocated.
 */
static inline bool create_eased_value(FieldClass1514D0* motion)
{
    if (!motion->unk90)
    {
        motion->unk90 = new (0) FieldObject1573D0;

        if (!motion->unk90)
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Read the frame's tick count.
 * @return Ticks elapsed this frame.
 */
static inline float field_ticks()
{
    return g_frame_ticks;
}

/**
 * @brief Add a point's first three components to a vector.
 * @param vector Vector, whose fourth component the sum keeps.
 * @param point Point to add.
 * @return The sum.
 */
static inline FieldVec4B add_point(const FieldVec4B& vector, const FieldVec4A& point)
{
    FieldVec4B result(vector);
    result.x += point.x;
    result.y += point.y;
    result.z += point.z;
    return result;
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
 * @brief Test whether the camera has a depth-of-field effect.
 * @param camera Camera to test.
 * @return True when the effect exists.
 */
static inline bool has_depth_of_field(const FieldClass152410* camera)
{
    if (camera->depth_of_field)
    {
        return true;
    }

    return false;
}

/**
 * @brief Divide all four components of a vector.
 * @param left Vector to divide.
 * @param right Divisor.
 * @return The divided vector.
 */
static inline FieldVec4B operator/(const FieldVec4B& left, float right)
{
    float scale = 1.0f / right;
    FieldVec4B result(left);
    result.x *= scale;
    result.y *= scale;
    result.z *= scale;
    result.w *= scale;
    return result;
}

/**
 * @brief Step the camera: ease its yaw, offset, roll, zoom, field of view and fog, keep it out of the scenery, lean it
 * after a turn, shake it, then move the followed transform.
 */
void FieldClass1514D0::func_00208E60()
{
    if (!unk210_4)
    {
        if (create_eased_value(this))
        {
            unk210_4 = true;
        }
    }

    if (func_00291110(g_field_context_ref))
    {
        return;
    }

    if (!static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk250.unk00)
    {
        return;
    }

    FieldVec4B previous = reinterpret_cast<const FieldVec4B&>(unk170);

    if (unk81_2)
    {
        return;
    }

    FieldVec4B rotation;
    FieldVec4B target;

    if (unk70 & 1)
    {
        if (unk184 > 0.0f)
        {
            unk180 += field_ticks() / unk184;
        }
        else
        {
            unk180 = 1.0f;
        }

        if (unk180 < 0.0f)
        {
            unk180 = 0.0f;
        }

        if (unk180 >= 1.0f)
        {
            unk180 = 1.0f;
            unk70 &= ~0x81;
        }

        quaternion_from_axis_angle(&target, FieldVec4B(0.0f, 1.0f, 0.0f, unk140.y));
        lib_quaternion_slerp_async(&rotation, reinterpret_cast<const FieldVec4B*>(&unk160), &target, unk180);

        if (!(unk70 & 1))
        {
            unk160 = reinterpret_cast<const FieldVec4A&>(target);
        }
    }
    else
    {
        quaternion_from_axis_angle(&rotation, FieldVec4B(0.0f, 1.0f, 0.0f, unk140.y));
    }

    unk170 = reinterpret_cast<const FieldVec4A&>(rotation);
    quaternion_matrix(&unk1D0, &rotation);

    if (unk70 & 2)
    {
        unkA0 -= field_ticks();

        if (unkA0 <= 0.0f)
        {
            unk98 = unkAC;
            unk70 &= ~2;
        }
        else
        {
            unk98 += unkA8 * field_ticks();
        }
    }

    if (unk70 & 4)
    {
        unk74 -= field_ticks();

        if (unk74 <= 0.0f)
        {
            unkF0.y = unk7c;
            unk70 &= ~4;
        }
        else
        {
            unkF0.y += unk78 * field_ticks();
        }
    }

    if (unk70 & 8)
    {
        unk120 -= field_ticks();

        if (unk120 <= 0.0f)
        {
            unkF0.z = unk128;
            unk70 &= ~8;
        }
        else
        {
            unkF0.z += unk124 * field_ticks();
        }
    }

    if ((unk70 & 0x40) && unk00)
    {
        unkD4 -= field_ticks();

        if (unkD4 <= 0.0f)
        {
            unkC8 = unkDC;
            unk70 &= ~0x40;
        }
        else
        {
            unkC8 += unkD8 * field_ticks();
        }

        static_cast<LibCamera*>(unk00)->horizontal_fov = unkC8;
    }

    if (unk70 & 0x20)
    {
        unkBC -= field_ticks();

        if (unkBC <= 0.0f)
        {
            unkB4 = unkC4;
            unk70 &= ~0x20;
        }
        else
        {
            unkB4 += unkC0 * field_ticks();
        }
    }
    else if (unk90)
    {
        unk90->update();

        FieldObject1573D0* eased = unk90;

        if (eased->running)
        {
            unkB4 = eased->value;

            if (eased->finished)
            {
                eased->running = 0;
            }
        }
    }

    if ((unk70 & 0x200) && unk00)
    {
        unkE8 -= field_ticks();
        unkE0 += unkEC * field_ticks();

        if (unkE8 <= 0.0f)
        {
            unkE0 = unkE4;
            unk70 &= ~0x200;
        }

        static_cast<LibCamera*>(unk00)->set_near_fog_fraction(unkE0);
    }

    if (unk70 & 0x100)
    {
        unk190 -= field_ticks();
        unk188 += unk194 * field_ticks();

        if (unk190 <= 0.0f)
        {
            unk188 = unk18C;
            unk70 &= ~0x100;
        }
    }

    FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
    FieldClass150D00* focus = &camera->unk250;

    switch (camera->unk36e)
    {
    case 1:
    {
        float turn = func_0020A340(this, reinterpret_cast<LibLookAtTransform*>(unk00));
        unk140.y = turn;
        quaternion_from_axis_angle(&rotation, FieldVec4B(0.0f, 1.0f, 0.0f, turn));
        unk170 = reinterpret_cast<const FieldVec4A&>(rotation);
        unk160 = reinterpret_cast<const FieldVec4A&>(rotation);
        unk1D0 = func_004CE930(rotation);
        unk180 = 1.0f;
        break;
    }

    case 0:
    {
        unkF0.w = 1.0f;
        FieldVec4B point = unkF0;
        func_00433730(&unk1D0, &point, &point);
        D_001B6288 = 0x80;
        D_001B628C = 0xFF;
        FieldClass151510* scene = static_cast<FieldClass151510*>(g_field_context_ref->context->unk08->current_object);

        if (scene && focus)
        {
            FieldClass154D20* channel = scene->unkA8;

            if (scene->func_00204420() && channel)
            {
                FieldVec4B origin = reinterpret_cast<const FieldVec4B&>(focus->unk30);
                origin.w = 1.0f;
                FieldVec4B end = point + origin;
                end.w = 1.0f;
                u8 hit = func_0045BD20(channel, &origin, &end);

                if (hit)
                {
                    float back = 0.0f;
                    float limit = unkF0.z;
                    limit = ee_abs(limit);

                    for (;;)
                    {
                        if (limit - back < 200.0f || !hit)
                        {
                            break;
                        }

                        end.set(unkF0);
                        back += 10.0f;
                        end.w = 1.0f;
                        end.y -= back;
                        end.z -= back;
                        func_00433730(&unk1D0, &end, &end);
                        const FieldVec4A& centre = focus->unk30;
                        FieldVec4B probe = add_point(end, centre);
                        probe.w = 1.0f;
                        hit = func_0045BD20(channel, &origin, &probe);
                    }

                    if (back != 0.0f)
                    {
                        point.set(end);
                        point.y -= 100.0f;
                    }
                }
            }
        }

        const FieldVec4A& centre = camera->unk250.unk30;
        point += centre;
        point.w = 1.0f;
        unk30 = reinterpret_cast<const FieldVec4A&>(point);
        break;
    }

    case 3:
    {
        FieldClass152430* actor = focus->unka0;
        FieldVec4B place(0.0f, 0.0f, 0.0f, 0.0f);
        func_0020A790(this, actor, &place);
        unk30 = reinterpret_cast<const FieldVec4A&>(place);
        break;
    }
    }

    if (unk210_0_1)
    {
        LibMatrix44Value before;
        LibMatrix44Value after;
        quaternion_matrix(&before, &previous);
        quaternion_matrix(&after, &unk170);
        vu0_start_microprogram_2d0_vf1_vf4(&before);
        vu0_wait_microprogram();
        vu0_store_vf1_vf4(&before);
        after = func_004CF7C0(before, after);
        FieldVec4B axis(1.0f, 0.0f, 0.0f, 1.0f);
        func_00433730(&after, &axis, &axis);
        float angle = axis.x != 0.0f ? atanf(axis.z / axis.x) : 0.0f;

        if (angle > 0.07f)
        {
            angle = 0.07f;
        }

        if (angle < -0.07f)
        {
            angle = -0.07f;
        }

        if (unk210_0_1 == 1)
        {
            angle = -angle;
        }

        func_00209CF0(reinterpret_cast<FieldMotionAngle*>(this), 10.0f * angle, 30.0f);
    }

    if (unk210_3)
    {
        if (unk1C8 <= 0.0f)
        {
            s32 range = 100.0f * unk1C0;
            unk1C8 = unk1C0 / unk1C4 + 0.01f * resident_random_range(0, range);

            if (!focus->func_00208C80())
            {
                FieldVec4B angles = reinterpret_cast<const FieldVec4B&>(unk10);
                lib_direction_angles_xz(reinterpret_cast<LibVector4*>(&angles), reinterpret_cast<const LibVector4*>(&focus->unk10), 0.0f);
                FieldVec4B quaternion;
                lib_quaternion_from_euler(&quaternion, &angles.x);
                LibMatrix44Value matrix;
                quaternion_matrix(&matrix, &quaternion);
                unk1A0.x = 0.01f * resident_random_range(-range, range);
                unk1A0.y = 0.01f * resident_random_range(-range, range);
                unk1A0.z = 0.0f;
                func_00433730(&matrix, &unk1A0, &unk1A0);
            }
            else
            {
                const FieldVec4A* zero = &FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
                unk1A0 = *zero;
            }

            reinterpret_cast<FieldVec4B&>(unk1B0) = (reinterpret_cast<const FieldVec4B&>(unk1A0) - reinterpret_cast<const FieldVec4B&>(unk20)) / unk1C8;
        }
        else
        {
            unk1C8 -= field_ticks();
            FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(focus->unk20);
            offset += reinterpret_cast<const FieldVec4B&>(unk1B0) * field_ticks();
            focus->unk20 = reinterpret_cast<const FieldVec4A&>(offset);
        }
    }

    FieldClass151460::func_00208E60();
    func_00208C90(unk98, &unk94, 0.1f, 1.0f);
    func_00208C90(unkB4, &unkB0, 0.1f, 1.0f);

    if (!g_field_context_ref->context->unk08->current_object)
    {
        return;
    }

    LibCamera* view = static_cast<LibCamera*>(unk00);

    if (!view)
    {
        return;
    }

    FieldVec4B place = reinterpret_cast<const FieldVec4B&>(unk10) + reinterpret_cast<const FieldVec4B&>(unk20);
    place.w = 1.0f;
    view->set_translation_vector(reinterpret_cast<const LibVector4*>(&place));
    view->roll_angle = unk94;

    if (reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1))->widescreen)
    {
        view->width_scale = 0.8148148f * unkB0;
    }
    else
    {
        view->width_scale = unkB0;
    }

    if (!has_depth_of_field(static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)))
    {
        view->unk244 = unk188;
    }
}

/** @brief Delete the eased-value object, then destroy the base motion. */
FieldClass1514D0::~FieldClass1514D0()
{
    delete unk90;
    unk90 = 0;
}

/** @brief Set the default scale, view offset, axes and matrix. */
FieldClass1514D0::FieldClass1514D0()
{
    unk80 = 0;
    unk94 = 0.0f;
    unkB0 = 1.0f;
    unk9C = unk98 = unk94;
    unkB8 = unkB4 = unkB0;
    unk184 = 10.0f;
    unk90 = 0;
    unkF0 = FieldVec4A(0.0f, -320.0f, 160.0f, 1.0f);
    unk130 = 0;
    unk140 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk160 = FieldVec4A(0.0f, 1.0f, 0.0f, 0.0f);
    unk170 = FieldVec4A(0.0f, 1.0f, 0.0f, 0.0f);
    unk1A0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk1B0 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    unk180 = 1.0f;
    unk210_2 = 1;
    unk210_3 = 0;
    unk12C = 0;
    unk210_0_1 = 0;
    unk90 = 0;
    unk1D0.set_identity();
}

/** @brief Delete the optional channel and destroy the inherited field object. */
FieldClass151510::~FieldClass151510()
{
    if (unkA8)
    {
        delete unkA8;
        unkA8 = 0;
    }
}

/**
 * @brief Copy the inherited resource and optional channel, then bind its context.
 * @param other Source actor using the same channel protocol.
 * @return One on success; zero if either initialization fails.
 */
s32 FieldClass151510::func_00204480(void* other)
{
    if (!FieldClass150F90::func_00204480(other))
    {
        return 0;
    }

    FieldClass154D20* channel = ((FieldClass151510*)other)->unkA8;

    if (channel)
    {
        if (!func_0020BF00())
        {
            return 0;
        }

        unkA8->func_0020BD00(channel);
        unkA8->func_0020BCF0(unk80);
    }

    return 1;
}

/**
 * @brief Default context handler.
 * @param context Unused context pointer.
 */
void FieldClass154D20::func_0020BCF0(void* context)
{
}

/**
 * @brief Default copy handler.
 * @param other Unused source channel.
 */
void FieldClass154D20::func_0020BD00(FieldClass154D20* other)
{
}

/** @brief Re-apply the inherited enable state, then load the channel if the resource is set but has none yet. */
void FieldClass151510::func_00204210()
{
    FieldClass150F90::func_00204210();

    if (unkB0 && !unkA8)
    {
        func_0020BE50();
    }
}

/** @brief Update the inherited object and optional channel. */
void FieldClass151510::update()
{
    FieldClass150F90::update();

    if (unkA8)
    {
        unkA8->func_0020BDA0();
    }
}

void FieldClass154D20::func_0020BDA0()
{
}

/**
 * @brief Load the selected actor resource.
 * @param key Resource key, or -1.
 * @return One on success, zero otherwise.
 */
s32 FieldClass151510::func_00204A10(s32 key)
{
    return FieldClass150F90::func_00204A10(key) != 0;
}

extern "C" void func_0020BDD0(FieldCallbackState* object, void* context, u32 enabled)
{
    if (object->active)
    {
        func_45B0E0(object->target, context, enabled != 0);
    }
}

/**
 * @brief Clear the inherited resource, aligned payload pointer, and optional channel.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass151510::func_00204E40(s32 value)
{
    FieldClass150F90::func_00204E40(value);
    unkB0 = 0;
    delete unkA8;
    unkA8 = 0;
}

/** @brief Create the channel and bind it to the actor's context, resource and scene, then take its sizes. */
void FieldClass151510::func_0020BE50()
{
    if (func_0020BF00())
    {
        FieldClass153570* channel = static_cast<FieldClass153570*>(unkA8);
        channel->func_0020BCF0(unk80);
        func_0045B210(channel, unkB0);
        func_0045B110(channel, static_cast<LibScene*>(unk7c));
        func_0024C6E0(channel);
        unkA4 = 2.0f * channel->volume.bounds.half_size.y;
        unkA0 = channel->volume.spheres[0].w;
    }
}

/**
 * @brief Store the channel context.
 * @param context Context pointer.
 */
void FieldClass153570::func_0020BCF0(void* context)
{
    unkC4 = context;
}

/**
 * @brief Allocate the optional channel.
 * @return Always one.
 */
s32 FieldClass151510::func_0020BF00()
{
    unkA8 = new (0) FieldClass153570;
    return 1;
}

/**
 * @brief Store the resource pointer and its aligned payload address.
 * @param resource Resource address.
 */
void FieldClass151510::func_0020BF50(void* resource)
{
    unkAC = resource;
    unkB0 = (void*)(((u32)resource + 0x7F) & ~0x7F);
}

/** @brief Clear the optional channel, set defaults 50 and 180, and set type bit one. */
FieldClass151510::FieldClass151510()
{
    unkAC = 0;
    unkB0 = 0;
    unkA8 = 0;
    unkA0 = 50.0f;
    unkA4 = 180.0f;
    unk78 |= 0x1;
}

/** @brief Clear the optional owner's attachment and destroy the inherited node. */
FieldClass151570::~FieldClass151570()
{
    if (unk20)
    {
        unk20->unk80 = 0;
    }
}

/** @brief Detach the node and enqueue it for deferred destruction. */
void FieldClass151570::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Update both matrices from the attached transform. */
void FieldClass151570::update()
{
    if (!unk14)
    {
        return;
    }

    LibTransform* transform = static_cast<LibTransform*>(unk18);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value parent = *lib_get_parent_matrix(transform);
    LibMatrix44Value local;
    vu0_start_microprogram_2d0_vf1_vf4(&unk30);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&local);
    unk70.set(parent);
    unk70 = func_004CF7C0(unk70, local);
    unk30.set(parent);
}

/**
 * @brief Test a shape descriptor while its record range is inactive.
 * @param node Node supplying the descriptor and first record index.
 * @param other Other descriptor passed to the shape test.
 * @return Low byte of the shape-test result.
 */
extern "C" s32 func_0020C230(FieldClass1515B0* node, FieldShapeOwner18* other)
{
    FieldShapeRecord20* records = node->unk14->unk0c;
    FieldShapeRecord20* record = &records[node->unk1c];

    for (;;)
    {
        record->unk0c.unk00_4 = 0;

        if (record->unk0c.unk00_5)
        {
            break;
        }

        ++record;
    }

    s32 result = func_0045EBD0(node->unk18, other) & 0xFF;
    record = &records[node->unk1c];

    for (;;)
    {
        record->unk0c.unk00_4 = 1;

        if (record->unk0c.unk00_5)
        {
            break;
        }

        ++record;
    }

    return result;
}

// TODO: The target's child walk isn't rotated (it jumps to the test first); this only matches with loop
// rotation off.
#pragma push
#pragma opt_rotateloops off

/**
 * @brief Bind shape data and find the model child of object kind 7.
 * @param shape Descriptor associated with the node.
 * @param data Shape data supplying the records.
 * @param index Starting record index.
 */
void FieldClass1515E0::func_0020DBC0(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index)
{
    unk14 = data;
    unk18 = shape;
    unk1c = index;
    LibTransformOwner* transform = shape->unk04;

    if (transform->type_id == 0x100)
    {
        LibModel* model = static_cast<LibModel*>(transform);
        LibListSentinel* end = &model->children.sentinel;
        LibListSentinel* node = model->children.sentinel.next;

        while (end != node)
        {
            if (static_cast<LibListObject*>(node)->object_kind == 7)
            {
                unk20 = static_cast<LibListObject*>(node);
                return;
            }

            node = node->next;
        }
    }
}
#pragma pop

/**
 * @brief Dot product of two vectors' xyz parts.
 * @param left First vector.
 * @param right Second vector.
 * @return The dot product.
 */
static inline float field_dot_xyz(const FieldVec4A& left, const FieldVec4A& right)
{
    FieldVec4A dot;
    vu0_dot_xyz(&dot, &left, &right);
    return dot.x;
}

/**
 * @brief Squared length of a vector's xyz part.
 * @param vector Vector to measure.
 * @return The squared length.
 */
static inline float field_length_squared_xyz(const FieldVec4A& vector)
{
    FieldVec4A length_squared;
    vu0_length_squared_xyz(&vector, &length_squared);
    return length_squared.x;
}

/**
 * @brief Mirror a point in the owner's plane.
 * @param owner Object holding the plane: normal in x, y and z, distance in w.
 * @param point Point to mirror.
 * @return The mirrored point, with w = 1.
 */
extern "C" FieldVec4B func_0020C360(const FieldPlaneOwner60* owner, const FieldVec4A& point)
{
    FieldVec4B result;
    float distance = owner->plane.w + field_dot_xyz(point, owner->plane);
    bool front;

    if (distance > 0.0f)
    {
        front = true;
    }
    else
    {
        front = false;
    }

    distance = ee_abs(distance);
    float scale = field_length_squared_xyz(owner->plane);

    if (front)
    {
        result.x = point.x + 2.0f * (distance * -owner->plane.x / scale);
        result.y = point.y + 2.0f * (distance * -owner->plane.y / scale);
        result.z = point.z + 2.0f * (distance * -owner->plane.z / scale);
    }
    else
    {
        result.x = point.x + 2.0f * (distance * owner->plane.x / scale);
        result.y = point.y + 2.0f * (distance * owner->plane.y / scale);
        result.z = point.z + 2.0f * (distance * owner->plane.z / scale);
    }

    result.w = 1.0f;
    return result;
}

/**
 * @brief Test whether a point stands on or inside a shape node's cylinder.
 *
 * Nodes of kind 0x80 are floors: a point within the record's radius and between the bottom and ten units above the
 * top is snapped onto the top. Other nodes test the full height, and are skipped while their parent has
 * LIB_DRAW_FLAG_0010 set, unless the parent is the current object's.
 * @param node Shape node supplying the descriptor and record.
 * @param query Point to test; w is set to 1 for a floor hit, 2 for a body hit, otherwise 0.
 * @return The node's transform for a floor hit, its parent for a body hit, otherwise null.
 */
extern "C" LibTransformOwner* func_0020C4C0(FieldClass1515B0* node, FieldVec4B* query)
{
    query->w = 0.0f;
    LibTransformOwner* transform = node->unk18->unk04;

    if (transform != 0 && node->unk18->unk0e != -1)
    {
        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        LibMatrix44Value matrix(*transform->get_transform_matrix());
        FieldShapeRecord20* record = &node->unk14->unk0c[node->unk1c];
        FieldVec4B center(record->unk10);
        center.w = 1.0f;
        func_00433730(&matrix, &center, &center);

        if (node->unk18->unk0b == 0x80)
        {
            float top = center.y + record->unk04;

            if (query->y <= 10.0f + top && !(query->y <= center.y - record->unk04))
            {
                center -= *query;

                if (ee_sqrt_in_place(center.x * center.x + center.z * center.z) < record->unk00)
                {
                    query->w = 1.0f;
                    query->y = top;
                    return transform;
                }
            }
        }
        else
        {
            void* active = g_field_context_ref->context->unk08->current_object->unk80;
            LibTransform* parent = static_cast<LibTransform*>(node->unk18->unk04)->parent_transform;

            if (parent != 0 && parent != active && (parent->draw_flags & LIB_DRAW_FLAG_0010))
            {
                return 0;
            }

            // TODO: The game copies the centre and the record's extents here and never reads the copies; I think
            // whatever used them was compiled out.
            FieldVec4B point = center;
            FieldVec4B extents = *reinterpret_cast<FieldVec4B*>(record);

            if (query->y >= center.y - record->unk04 && query->y <= center.y + record->unk04)
            {
                center -= *query;

                if (ee_sqrt_in_place(center.x * center.x + center.z * center.z) < record->unk00)
                {
                    query->w = 2.0f;
                    return parent;
                }
            }
        }
    }

    return 0;
}

/**
 * @brief Multiply a matrix by a column vector.
 * @param matrix Source matrix.
 * @param value Source vector.
 * @return Transformed vector.
 */
static inline FieldVec4A transform_vector(const LibMatrix44Value& matrix, const FieldVec4A& value)
{
    return func_004CF6C0(matrix, value);
}

/**
 * @brief Bind the descriptor and compute its plane and mirror matrix.
 * @param shape Associated shape descriptor.
 * @param data Shape data supplying the record.
 * @param index Record index.
 */
void FieldClass151600::func_0020DBC0(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index)
{
    unk14 = data;
    unk18 = shape;
    unk1c = index;
    LibTransform* transform = static_cast<LibTransform*>(shape->unk04);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value matrix(*transform->get_transform_matrix());
    matrix.m[2][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[0][3] = 0.0f;
    FieldVec4A normal = transform_vector(matrix, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f));
    unk60 = normal;
    FieldVec4A translation;
    translation.x = transform->base_transform.m[0][3];
    translation.y = transform->base_transform.m[1][3];
    translation.z = transform->base_transform.m[2][3];
    translation.w = 1.0f;
    unk60.w = translation.x * -unk60.x + translation.y * -unk60.y + translation.z * -unk60.z;
    FieldVec4B quaternion;
    lib_quaternion_from_direction_xz((float*)&quaternion, (const LibVector4*)&normal, 0.0f);
    matrix = func_004CE930(quaternion);
    LibMatrix44Value reflection;
    memset_guess(&reflection, 0, sizeof(reflection));
    reflection.m[0][0] = 1.0f;
    reflection.m[1][1] = 1.0f;
    reflection.m[2][2] = -1.0f;
    reflection.m[3][3] = 1.0f;
    LibMatrix44Value inverse;
    LibMatrix44Value* mirror = &reflection;
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&inverse);
    vu0_multiply_matrix_output_first(&inverse, mirror, &inverse);
    vu0_multiply_matrix_output_first(&unk20, &matrix, &inverse);
}

/**
 * @brief Copy the entry's name and bind its matching transform.
 * @param entry Shape entry to update.
 * @param name Source of the 17-byte name buffer.
 * @return Matching transform, or null.
 */
extern "C" LibTransformOwner* func_0020CA10(FieldClass151620* entry, const char* name)
{
    memcpy_guess(entry->unk84, name, sizeof(entry->unk84));
    LibTransformOwner* transform = (LibTransformOwner*)lib_find_named_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->unk08->current_object->unk7c), entry->unk84);
    entry->shape.unk04 = transform;
    return transform;
}

/** @brief Detach the optional attachment and destroy the inherited list node. */
FieldClass151620::~FieldClass151620()
{
    if (unk80)
    {
        lib_object_detach_owner(unk80);
        unk80->func_001DD7B0();
        unk80 = 0;
    }
}

extern "C" s32 func_0020CB20(FieldCbOwner* object, u16 kind)
{
    FieldCbLink* node = &object->sentinel;

    for (;;)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        if (((FieldCbEntry*)node)->kind == kind)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Find the first specialized shape node passing the descriptor test.
 * @param object Shape list and resource owner.
 * @param other Descriptor tested against each node.
 * @param data Resource supplying the other descriptor's record array.
 * @param height Receives the matching transformed vertical offset.
 * @return Matching node, or null when the list has no match.
 */
extern "C" FieldClass1515B0* func_0020CB70(FieldClass151640* object,
    FieldShapeOwner18* other, FieldShapeData10* data, float* height)
{
    LibListNode* node = (LibListNode*)&object->unk1f0;
    D_001B656C = ((FieldShapeData10*)object->FieldClass1515D0::unk00)->unk0c;
    D_001B6570 = data->unk0c;

    for (;;)
    {
        node = node->next;

        if (!node || (LibListNode*)&object->unk1f0 == node)
        {
            break;
        }

        if (func_0020C230((FieldClass1515B0*)node, other))
        {
            FieldVec4A transformed;
            FieldVec4A* point = &((FieldShapeRecord20*)D_0050CB30.unk0c)->unk10;
            const void* matrix = D_0050CB30.unk14->get_transform_matrix();
            func_00433730(matrix, point, &transformed);
            *height = transformed.y - ((FieldShapeRecord20*)D_0050CB30.unk0c)->unk04;
            return (FieldClass1515B0*)node;
        }
    }

    return 0;
}

/**
 * @brief Find a named camera for a shape node passing the query test.
 * @param object Shape resource and list owner.
 * @param query Position supplied to the shape predicate.
 * @return Camera entry handle, or null when no matching name is found.
 */
extern "C" void* func_0020CC50(FieldClass151640* object, FieldVec4A* query)
{
    FieldClass150F90* root = g_field_context_ref->context->unk08->current_object;

    if (!root)
    {
        return 0;
    }

    if (!root->unk7c)
    {
        return 0;
    }

    FieldClass1515D0* first = object->func_001DDCD0();
    FieldClass1515D0* second = object->func_001DDCD0();
    func_0045F580(first, second);
    LibListNode* node = (LibListNode*)&object->unk178;

    for (;;)
    {
        node = node->next;

        if (!node || (LibListNode*)&object->unk178 == node)
        {
            break;
        }

        FieldClass1515B0* shape = (FieldClass1515B0*)node;
        FieldShapeRecord20* records = shape->unk14->unk0c;
        s32 index = shape->unk18->unk0e;

        for (;;)
        {
            FieldShapeRecord20& record = records[index];
            record.unk0c.unk00_4 = 0;

            if (record.unk0c.unk00_5)
            {
                break;
            }

            ++index;
        }

        u8 found = func_0045BFB0(shape->unk18, reinterpret_cast<const LibVector4*>(query));
        FieldShapeRecord20* restore_records = shape->unk14->unk0c;
        s32 restore_index = shape->unk18->unk0e;

        for (;;)
        {
            FieldShapeRecord20& record = restore_records[restore_index];
            record.unk0c.unk00_4 = 1;

            if (record.unk0c.unk00_5)
            {
                break;
            }

            ++restore_index;
        }

        void* result;

        if (!found)
        {
            result = 0;
        }
        else
        {
            char name[32];
            sprintf_guess(name, D_31A840, (u8)(shape->unk18->unk0b - 0x3f));
            result = lib_find_camera_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->unk08->current_object->unk7c), name);
        }

        if (result)
        {
            return result;
        }
    }

    return 0;
}

/**
 * @brief Return this shape resource.
 * @return The inherited resource receiver.
 */
FieldClass1515D0* FieldClass151640::func_001DDCD0()
{
    return this;
}

/**
 * @brief Test transform attachments against another shape resource.
 * @param object Attachment list and resource owner.
 * @param other Resource supplying the other shape descriptor.
 * @param point Point transformed in place when an attachment passes the test.
 * @return One when a test passes, otherwise zero.
 */
extern "C" u8 func_0020CE40(FieldClass151640* object, FieldClass1515D0* other,
    FieldVec4A* point)
{
    func_0045F580(object->func_001DDCD0(), other);
    FieldShapeAttributeResource resource;
    LibListNode* node = (LibListNode*)&object->unk88;
    FieldClass1515D0 storage;
    bool prepared = false;

    for (;;)
    {
        node = node->next;

        if (node == 0 || (LibListNode*)&object->unk88 == node)
        {
            break;
        }

        FieldClass151570* attachment = (FieldClass151570*)node;
        FieldClass151620* entry = attachment->unk20;

        if (entry)
        {
            if (!prepared)
            {
                resource.tag = 0x415452;
                func_0045B210(&storage, &resource);
                prepared = true;
            }

            resource.data.prefix.unk0c = &entry->record;
            D_001B656C = ((FieldShapeData10*)storage.unk00)->unk0c;
        }
        else
        {
            D_001B656C = ((FieldShapeData10*)object->func_001DDCD0()->unk00)->unk0c;
        }

        u8 passed = func_0045EBD0(attachment->unk1c,
            (FieldShapeOwner18*)((FieldShapeData30*)other->unk00 + 1));

        if (!passed)
        {
            continue;
        }

        func_00433730(&attachment->unk70, point, point);
        return 1;
    }

    return 0;
}

/**
 * @brief Test the shape entries using a temporary borrowed attribute resource.
 * @param object Receiver containing the shape list.
 * @param query Input passed to the Lib shape predicate.
 * @return One when a shape passes the predicate, otherwise zero.
 */
extern "C" s32 func_0020D060(FieldShapeListOwner20* object, void* query)
{
    if (object->count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = 0x415452;
        FieldClass1515D0 storage;
        func_0045B210(&storage, &resource);
        FieldClass151620* node = (FieldClass151620*)&object->unk10;

        for (;;)
        {
            node = static_cast<FieldClass151620*>(node->unk08);

            if (node == 0 || (FieldClass151620*)&object->unk10 == node)
            {
                break;
            }

            resource.data.prefix.unk0c = &node->record;
            D_001B656C = ((FieldShapeData10*)storage.unk00)->unk0c;
            u8 result = func_0045CBE0(&node->shape, static_cast<const LibVector4*>(query));

            if (!result)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Test the main shape and attached shapes against a vector pair.
 * @param object Receiver containing the shape list.
 * @param query Two contiguous vectors passed to the Lib shape predicate.
 * @return One when a shape passes the predicate, otherwise zero.
 */
extern "C" s32 func_0020D1A0(FieldClass154D20* object, FieldVec4B* query)
{
    if (object->unk00 == 0)
    {
        return 0;
    }

    u8 initial_result = func_0045BD20(object->func_001DDCD0(), query, &query[1]);

    if (initial_result)
    {
        return 1;
    }

    FieldShapeListOwner20* list = (FieldShapeListOwner20*)object;

    if (list->count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = 0x415452;
        FieldClass1515D0 storage;
        func_0045B210(&storage, &resource);
        FieldClass151620* node = (FieldClass151620*)&list->unk10;

        for (;;)
        {
            node = static_cast<FieldClass151620*>(node->unk08);

            if (node == 0 || (FieldClass151620*)&list->unk10 == node)
            {
                break;
            }

            resource.data.prefix.unk0c = &node->record;
            func_0045F580(&storage, &storage);
            u8 result = func_0045B920(&node->shape, reinterpret_cast<const LibVector4*>(query),
                                      reinterpret_cast<const LibVector4*>(&query[1]));

            if (!result)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Test the main shape and attached shapes against another resource.
 * @param object Receiver containing the shape list.
 * @param other Resource storage supplying the other shape descriptors.
 * @return One when a shape passes the predicate, otherwise zero.
 */
extern "C" s32 func_0020D330(FieldClass154D20* object, FieldClass1515D0* other)
{
    if (object->unk00 == 0)
    {
        return 0;
    }

    u8 initial_result = func_0045F5A0(object->func_001DDCD0(), other);

    if (initial_result)
    {
        return 1;
    }

    FieldShapeListOwner20* list = (FieldShapeListOwner20*)object;

    if (list->count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = 0x415452;
        FieldClass1515D0 storage;
        func_0045B210(&storage, &resource);
        FieldClass151620* node = (FieldClass151620*)&list->unk10;

        for (;;)
        {
            node = static_cast<FieldClass151620*>(node->unk08);

            if (node == 0 || (FieldClass151620*)&list->unk10 == node)
            {
                break;
            }

            resource.data.prefix.unk0c = &node->record;
            func_0045F580(&storage, other);
            u8 result = func_0045EBD0(&node->shape, (FieldShapeOwner18*)((FieldShapeData30*)other->unk00 + 1));

            if (!result)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Allocate a transform attachment and append it to the receiver's list.
 * @param object Receiver containing the attachment list.
 * @param shape Shape descriptor supplying the transform receiver.
 */
extern "C" void func_0020D4C0(FieldClass151640* object, FieldShapeOwner18* shape)
{
    FieldClass151570* node = new (0) FieldClass151570;
    node->unk18 = node->unk14 = shape->unk04;
    node->unk1c = shape;
    node->unk30 = *node->unk18->get_transform_matrix();
    object->unk88.append_node(node, -1);
}

/**
 * @brief Test the descriptor array's terminal flag.
 * @param shape Descriptor to test.
 * @return Whether the array ends here.
 */
static inline bool field_owner_is_last(const FieldShapeOwner18* shape)
{
    if (shape->unk0a & 0x20)
    {
        return true;
    }

    return false;
}

/**
 * @brief Append attachments for descriptors whose transforms have animation channels.
 * @param object Receiver containing the attachment list.
 * @param manager Animation manager searched for bound transform channels.
 * @param shape First descriptor in the terminated descriptor array.
 * @return Last attachment created in this array, or null.
 */
extern "C" FieldClass151570* func_0020D5E0(FieldClass151640* object, LibAnimation* manager, FieldShapeOwner18* shape)
{
    if (manager == 0)
    {
        return 0;
    }

    FieldClass151570* node = 0;

    for (;; shape++)
    {
        LibTransformOwner* transform = shape->unk04;

        if (shape->unk0e != -1 && transform)
        {
            bool found;

            do
            {
                found = true;

                if (lib_animation_find_channel(manager, transform, 0, 0) ||
                    lib_animation_find_channel(manager, transform, 1, 0) ||
                    lib_animation_find_channel(manager, transform, 2, 0))
                {
                    break;
                }

                transform = ((FieldTransformParentLink20C*)transform)->unk208;
                found = false;
            } while (transform);

            if (found)
            {
                node = new (0) FieldClass151570;
                node->unk14 = shape->unk04;
                node->unk18 = transform;
                node->unk1c = shape;
                node->unk30 = *node->unk18->get_transform_matrix();
                object->unk88.append_node(node, -1);
            }
        }

        if (shape->unk00)
        {
            func_0020D5E0(object, manager, shape->unk00);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }

    return node;
}

/**
 * @brief Create specialized nodes for descriptors and mark their associated records.
 * @param object Receiver supplying shape data and the destination list.
 * @param shape First descriptor in the terminated descriptor array.
 */
extern "C" void func_0020D810(FieldClass151640* object, FieldShapeOwner18* shape)
{
    FieldShapeRecord20* records = ((FieldShapeData10*)object->FieldClass1515D0::unk00)->unk0c;

    for (;; shape++)
    {
        s32 index = shape->unk0e;

        if (shape->unk0b == 1 && shape->unk04 && index != -1)
        {
            FieldClass1515E0* node = new (0) FieldClass1515E0;

            if (node == 0)
            {
                break;
            }

            node->func_0020DBC0(shape, (FieldShapeData10*)object->FieldClass1515D0::unk00, index);
            object->unk1f0.append_node(node, -1);

            for (;; index++)
            {
                records[index].unk0c.unk00_4 = 1;

                if (records[index].unk0c.unk00_5)
                {
                    break;
                }
            }
        }

        if (shape->unk00)
        {
            func_0020D810(object, shape->unk00);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }
}
