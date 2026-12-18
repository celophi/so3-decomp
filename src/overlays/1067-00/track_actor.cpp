#include "include_asm.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"

/** Partial nested state containing three adjacent words. */
typedef struct FieldState5CC
{
    u8 unk00[0x5CC];
    u32 unk5CC;
    u32 unk5D0;
    u32 unk5D4;
} FieldState5CC;

/** Partial field context with a nested state pointer at offset 0x38. */
typedef struct FieldContext38
{
    u8 unk00[0x38];
    FieldState5CC* state;
} FieldContext38;

/** Partial resident state containing a signed word at offset 0x14. */
typedef struct FieldState6648
{
    u8 unk00[0x14];
    s32 unk14;
} FieldState6648;

extern FieldState6648* D_001B6648;

s32 func_00291080(const ResidentContextRef* object)
{
    FieldState5CC* state = ((FieldContext38*)object->context)->state;

    if (state != 0)
    {
        if (state->unk5CC != 0)
        {
            return 1;
        }

        if (state->unk5D0 != 0)
        {
            return 1;
        }
    }

    return 0;
}

s32 func_002910D0(const ResidentContextRef* object)
{
    s32 result = (0xF2 - D_001B6648->unk14 % 0x106) * 1024;

    if (result < 0x400)
    {
        result = 0x400;
    }

    return result;
}

s32 func_00291110(void* object)
{
    return ((FieldContext38*)g_field_context_ref->context)->state->unk5D4 != 0;
}

/** Partial state object with a flag halfword. */
struct FieldFlags291130
{
    u8 unk00[0x14];
    u16 flags;
};

/** Partial field target with its state object at offset 0x11C. */
struct FieldTarget291130
{
    u8 unk00[0x11C];
    FieldFlags291130* state;
};

/** Partial holder of a field target at offset 0xE0. */
struct FieldHolder291130
{
    u8 unk00[0xE0];
    FieldTarget291130* target;
};

/** Partial owner of a target holder at offset 8. */
struct FieldOwner291130
{
    u8 unk00[8];
    FieldHolder291130* holder;
};

/**
 * @brief Test the first flag of the owner's held target.
 * @param object Receiver whose first word is the owner.
 * @return One when the target exists and its state's first flag is set.
 */
s32 func_00291130(FieldOwner291130** object)
{
    FieldTarget291130* target = (*object)->holder->target;

    if (target == 0)
    {
        return 0;
    }

    if (target->state->flags & 1)
    {
        return 1;
    }

    return 0;
}

FieldTrackActor::~FieldTrackActor()
{
}

/**
 * @brief Start moving along the scalar track.
 * @param setting Unused.
 * @param value Unused.
 */
void FieldTrackActor::set_motion_state(u8 setting, float value)
{
    unk2f0 = 1;
}

/**
 * @brief Create the scalar track if it is missing and clear the two low flags at offset 0x8C, without loading.
 * @return Always one.
 */
s32 FieldTrackActor::reload()
{
    if (!motion_track)
    {
        motion_track = new FieldActorMotionTrack;
    }

    is_unloaded = 0;
    unload_pending = 0;
    return 1;
}

/** @brief Save the position and, while moving, take the scalar track's next step as the velocity. */
void FieldTrackActor::step_motion()
{
    begin_motion_frame();

    if (unk2f0)
    {
        FieldVec4B step(position);

        bool finished = motion_track->advance(&step, has_actor_flags(2));

        if (finished)
        {
            step.set(FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
            unk2f0 = 0;
            motion_track->clear();
        }

        step *= 138.8889f * g_frame_seconds;
        reinterpret_cast<FieldVec4B&>(correction) = step - reinterpret_cast<FieldVec4B&>(displacement);
    }
}
