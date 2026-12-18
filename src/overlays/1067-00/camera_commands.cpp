#include "include_asm.h"
#include "overlays/1067-00/field_frame.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_camera.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/camera_commands.h"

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
    FieldTransformMotion* unk7c;
};

/** Partial context containing the rotation state and completion byte. */
struct FieldContextRotation
{
    u8 unk00[0x30];
    FieldMotionRotation210 motion;
    u8 unk240[0x12E];
    u8 unk36e;
};

/** @brief Destroy the command and detach its inherited node. */
FieldFloatPairsCommand::~FieldFloatPairsCommand()
{
}

/**
 * @brief Build the borrowed curve and begin its float transition.
 * @return Always one.
 */
s32 FieldFloatPairsCommand::execute()
{
    FieldContextMotion* object = (FieldContextMotion*)g_field_context_ref->context->camera;
    s32 count = unk1c + 2;
    FieldObject1573D0* motion = object->motion.unk90;
    FieldFloatPair8* pair;
    s32 index;
    FieldMotionF0* channel = &object->motion;
    motion->FieldComponentCurve::count = 0;
    delete[] motion->FieldComponentCurve::points;
    motion->FieldComponentCurve::points = 0;
    motion->FieldComponentCurve::points = new (0) FieldVec4B[count];
    (&motion->curve())->field_component_curve_append(0.0f, 0.0f);
    pair = unk28;

    for (index = 0; index < unk1c; index++)
    {
        (&motion->curve())->field_component_curve_append(pair->unk00, pair->unk04);
        pair++;
    }

    (&motion->curve())->field_component_curve_append(1.0f, 1.0f);
    (&motion->curve())->field_component_curve_build();
    motion->start(channel->unkb0, unk20, unk24);
    return 1;
}

/**
 * @brief Set the motion target and duration, then complete the command.
 * @return One.
 */
s32 FieldFloatDurationCommand::execute()
{
    FieldContextMotion* state = (FieldContextMotion*)g_field_context_ref->context->camera;
    state->motion.set_target(unk1c, unk20);
    return 1;
}

/**
 * @brief Set or apply the motion target and complete the command.
 * @return One.
 */
s32 FieldTargetDurationCommand::execute()
{
    FieldContextMotion4* state = (FieldContextMotion4*)g_field_context_ref->context->camera;
    state->motion.set_motion_target(unk20, unk1c);
    return 1;
}

/**
 * @brief Apply a queued planar movement at the current angle.
 * @return Always one.
 */
s32 FieldPlanarMagnitudeCommand::execute()
{
    FieldContextMotion2* object = (FieldContextMotion2*)g_field_context_ref->context->camera;
    FieldMotion2* channel = &object->motion;
    float angle = func_00142148(channel->unkf4, channel->current);
    float first = unk20 * lib_cosine(angle);
    float second = unk20 * lib_sine_degree9(angle);
    channel->func_00209BB0(first, unk1c);
    ((FieldTransformMotion*)channel)->func_00207EE0(second, unk1c);
    object->unk36e = 0;
    return 1;
}

/**
 * @brief Wait for the command list's owning motion.
 * @return Zero while active, otherwise one.
 */
s32 FieldWaitMotionCommand::execute()
{
    if (reinterpret_cast<FieldCommandOwner80*>(owner)->unk7c->is_busy())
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
    FieldContextMotion2* object = (FieldContextMotion2*)g_field_context_ref->context->camera;
    object->motion.func_00209BB0(unk20, unk1c);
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
    ((FieldContextMotion2*)g_field_context_ref->context->camera)->unk36e = 0;
    return 1;
}

void func_00207EE0(void* object)
{
}

/**
 * @brief Begin the queued angular motion.
 * @return Always one.
 */
s32 FieldClass1513A0::execute()
{
    FieldContextAngle* object = (FieldContextAngle*)g_field_context_ref->context->camera;
    object->motion.set_angle_target(unk20, unk1c);
    return 1;
}

/**
 * @brief Begin a queued rotation and clear the context state.
 * @return Always one.
 */
s32 FieldClass1513C0::execute()
{
    FieldContextRotation* object = (FieldContextRotation*)g_field_context_ref->context->camera;
    func_0020A600(reinterpret_cast<FieldCameraMotion*>(&object->motion), unk20, unk1c);
    object->unk36e = 0;
    return 1;
}

/**
 * @brief Wait for readiness, then apply the owner timer.
 * @return One when ready, otherwise zero.
 */
s32 FieldReadyTimerCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    static_cast<FieldMotionCommandList*>(owner)->unk78 = (float)unk1c;
    return 1;
}

/**
 * @brief Wait for readiness, then invoke the owner motion callback.
 * @return One when ready, otherwise zero.
 */
s32 FieldReadyInvokeCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    static_cast<FieldTransformMotion*>(static_cast<FieldMotionCommandList*>(owner)->unk7c)->start_interpolation();
    return 1;
}

/** Record of three points FieldSecondBufferCommand appends to a track under its key. */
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
static inline void append_track_key(FieldMotionTrack* track, const FieldVec4A& first, const FieldVec4A& second,
                                    const FieldVec4A& third, float key)
{
    track->field_motion_track_append(&first, &second, &third, key);
}

/**
 * @brief Rebuild the owner's track from the retained records, then apply the second buffer.
 * @return One when complete, zero while the field holds its messages back or the owner has no track.
 */
s32 FieldSecondBufferCommand::execute()
{
    FieldTrackRecord151420* record;
    s32 i;

    if (!g_field_context_ref->context->script->event_active)
    {
        return 0;
    }

    static_cast<FieldContextVector371*>(g_field_context_ref->context->camera)->unk36e = 1;
    FieldCameraMotionTrack* track = static_cast<FieldTransformMotion*>(static_cast<FieldMotionCommandList*>(owner)->unk7c)->unk08;
    track->clear();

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
            field_camera_track_set_timing(reinterpret_cast<FieldCameraTrackTiming*>(track), unk24, unk30, unk28, unk2c);
        }

        return 1;
    }

    static_cast<FieldMotionCommandList*>(owner)->unk78 = 1.0f;
    return 0;
}

/**
 * @brief Apply the retained motion vector when resident state is ready.
 * @return Always one.
 */
s32 FieldMotionVectorCommand::execute()
{
    if (!g_field_context_ref->context->script->event_active)
    {
        return 1;
    }

    FieldContextVector371* context = (FieldContextVector371*)g_field_context_ref->context->camera;
    context->unk36e = 1;
    FieldMotionVector81* motion = static_cast<FieldMotionVector81*>(static_cast<FieldMotionCommandList*>(owner)->unk7c);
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
FieldFloatDurationCommand::~FieldFloatDurationCommand()
{
}

/** @brief Destroy the command node. */
FieldTargetDurationCommand::~FieldTargetDurationCommand()
{
}

/** @brief Destroy the command node. */
FieldPlanarMagnitudeCommand::~FieldPlanarMagnitudeCommand()
{
}

/** @brief Destroy the command node. */
FieldWaitMotionCommand::~FieldWaitMotionCommand()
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
FieldReadyTimerCommand::~FieldReadyTimerCommand()
{
}

/** @brief Destroy the command and its inherited node. */
FieldReadyInvokeCommand::~FieldReadyInvokeCommand()
{
}

/** @brief Destroy the command node and its inherited record buffer. */
FieldSecondBufferCommand::~FieldSecondBufferCommand()
{
}

/** @brief Destroy the vector command and its inherited node. */
FieldMotionVectorCommand::~FieldMotionVectorCommand()
{
}

/** @brief Start the interpolation from the current position and mark it running. */
void FieldTransformMotion::start_interpolation()
{
    unk08->rebuild(&unk10.x, 0);
    unk81_0 = 1;
}

/**
 * @brief Report whether the interpolation is running.
 * @return True while it runs.
 */
bool FieldTransformMotion::is_busy() const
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
bool FieldTransformMotion::approach_value(float target, float* value, float threshold, float speed)
{
    float divisor;

    if (g_field_context_ref->context->script->event_active)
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

// TODO: This is inlined in this file but called from the others; a scoped auto_inline is the only way I've found to get
// both.
#pragma push
#pragma auto_inline on

/** @brief Create the interpolation and command lists once, on the field's allocation heap. */
void FieldTransformMotion::create_lists()
{
    if (!unk81_1)
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);
        unk08 = new (0) FieldCameraMotionTrack;
        unk04 = new (0) FieldMotionCommandList;
        resident_exchange_allocation_heap(heap);
        unk04->unk7c = this;
        unk81_1 = 1;
    }
}
#pragma pop

/** @brief Create the lists if needed, update the command list, then step the position toward its interpolated target. */
void FieldTransformMotion::update_motion()
{
    create_lists();
    unk04->update_nodes();

    if (unk81_2)
    {
        return;
    }

    if (unk81_0 && unk08)
    {
        if (!g_field_context_ref->context->script->event_active)
        {
            unk08->clear();
            unk81_0 = 0;
        }
        else
        {
            FieldVec4B position = unk10;
            bool finished = unk08->advance(&position, 0);
            reinterpret_cast<FieldVec4B*>(&unk30)->set(position);

            if (finished)
            {
                unk08->clear();
                unk81_0 = 0;
            }
        }
    }

    FieldVec4B target = reinterpret_cast<const FieldVec4B&>(unk30) + reinterpret_cast<const FieldVec4B&>(unk20)
        + reinterpret_cast<const FieldVec4B&>(unk40);
    approach_value(target.x, &unk10.x, 0.1f, 1.0f);
    approach_value(target.y, &unk10.y, 0.1f, 1.0f);
    approach_value(target.z, &unk10.z, 0.1f, 1.0f);
    unk10.w = 1.0f;
}

/**
 * @brief Follow a new transform: hand the old one the current position, then take the new one's translation.
 * @param source Transform to follow, or null.
 * @param flags Unused.
 */
void FieldTransformMotion::follow_transform(void* source, u32 flags)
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

FieldTransformMotion::~FieldTransformMotion()
{
    delete unk08;
    unk08 = 0;
    delete unk04;
    unk04 = 0;
}

FieldMotionCommandList::~FieldMotionCommandList()
{
}

/** @brief Release interpolation storage, then destroy the inherited list. */
FieldCameraMotionTrack::~FieldCameraMotionTrack()
{
    release_timing();
}

/** @brief Clear the source, the lists, the motion vectors and the state bits. */
FieldTransformMotion::FieldTransformMotion()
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
