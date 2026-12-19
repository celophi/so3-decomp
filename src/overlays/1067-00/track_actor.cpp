#include "include_asm.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"

/** Partial resident state containing a signed word at offset 0x14. */
typedef struct FieldState6648
{
    u8 unk00[0x14];
    s32 unk14;
} FieldState6648;

extern FieldState6648* D_001B6648;

/**
 * @brief Test whether the field script is playing a movie.
 * @param object Field context reference.
 * @return One when the script has a movie player or a movie slot, otherwise zero.
 */
s32 field_movie_active(const ResidentContextRef* object)
{
    ResidentContextScript* script = object->context->script;

    if (script != 0)
    {
        if (script->movie_player != 0)
        {
            return 1;
        }

        if (script->movie_slot != 0)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Return how many bytes a resource stream may decode this frame.
 * @param object Unused.
 * @return (242 - counter % 262) * 1024 from a resident counter, at least 1024.
 */
s32 stream_decode_budget(const ResidentContextRef* object)
{
    s32 result = (0xF2 - D_001B6648->unk14 % 0x106) * 1024;

    if (result < 0x400)
    {
        result = 0x400;
    }

    return result;
}

/**
 * @brief Test whether a script list window is open.
 * @param object Unused.
 * @return One when the field script has a list opener, otherwise zero.
 */
s32 field_list_window_open(void* object)
{
    return g_field_context_ref->context->script->list_opener != 0;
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
 * @brief Test whether the current map's image keeps explored cells.
 * @param object Field context reference; its loader holds the map window, whose map image holds the flags.
 * @return One when the map window exists and its image has the explored-cells flag.
 */
s32 field_map_keeps_explored_cells(FieldOwner291130** object)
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
 * @brief Start moving along the motion track.
 * @param setting Unused.
 * @param value Unused.
 */
void FieldTrackActor::set_motion_state(u8 setting, float value)
{
    moving_on_track = 1;
}

/**
 * @brief Create the motion track if it is missing and mark the actor loaded, without loading anything.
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

/** @brief Save the position and, while moving, take the motion track's next step as the correction. */
void FieldTrackActor::step_motion()
{
    begin_motion_frame();

    if (moving_on_track)
    {
        FieldVec4B step(position);

        bool finished = motion_track->advance(&step, has_actor_flags(ACTOR_FLAG_FLYING));

        if (finished)
        {
            step.set(FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
            moving_on_track = 0;
            motion_track->clear();
        }

        step *= 138.8889f * g_frame_seconds;
        reinterpret_cast<FieldVec4B&>(correction) = step - reinterpret_cast<FieldVec4B&>(displacement);
    }
}
