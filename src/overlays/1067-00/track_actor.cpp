#include "include_asm.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_loader.h"

/**
 * @brief Test whether the field script is playing a movie.
 * @param object Field context reference.
 * @return One when the script has a movie player or a movie slot, otherwise zero.
 */
s32 field_movie_active(const ResidentContextRef* object)
{
    FieldDisplayScript* script = object->context->script;

    if (script != 0)
    {
        if (script->movie != 0)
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
 * @return 1 KiB for each of the 242 visible lines the frame drawer has not reached yet, at least 1 KiB.
 */
s32 stream_decode_budget(const ResidentContextRef* object)
{
    s32 result = (0xF2 - g_frame_drawer->frame_start_line % 0x106) * 1024;

    if (result < 0x400)
    {
        result = 0x400;
    }

    return result;
}

/**
 * @brief Test whether the event-skip prompt is open.
 * @param object Unused.
 * @return One while the field script shows the prompt, otherwise zero.
 */
s32 field_event_skip_prompt_open(void* object)
{
    return g_field_context_ref->context->script->event_skip_prompt != 0;
}

/**
 * @brief Test whether the current map's image only shows the cells the player has explored.
 * @param object Holder of the field context.
 * @return One when there is a map window and its image is flagged FIELD_MAP_IMAGE_EXPLORED_CELLS.
 */
s32 field_map_keeps_explored_cells(const ResidentContextRef* object)
{
    FieldMapWindow* window = object->context->loader->map_window;

    if (window == 0)
    {
        return 0;
    }

    if (window->map_image->flags & FIELD_MAP_IMAGE_EXPLORED_CELLS)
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
 * @param flags Unused.
 * @param lean_scale Unused.
 */
void FieldTrackActor::start_track_mode(u8 flags, float lean_scale)
{
    moving_on_track = 1;
}

/**
 * @brief Create the motion track if it is missing and mark the actor loaded, without loading anything.
 * @return Always true.
 */
bool FieldTrackActor::reload()
{
    if (!motion_track)
    {
        motion_track = new FieldActorMotionTrack;
    }

    is_unloaded = 0;
    unload_pending = 0;
    return true;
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
