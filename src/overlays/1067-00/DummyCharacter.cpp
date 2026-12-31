#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/DummyCharacter.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/MapManager.h"
#include "overlays/1067-00/Minimap.h"
#include "overlays/1067-00/field_context.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/path_motion.h"

#define LINES_PER_FIELD 262
#define DECODE_SPARE_LINES 20
#define DECODE_BYTES_PER_LINE 1024

/**
 * @brief Test whether the field script has a movie, from when it's queued until it's torn down.
 * @param ref Field context reference.
 * @return One when it has a full-screen movie or one placed in the scene, otherwise zero.
 */
s32 field_movie_active(const ResidentContextRef* ref)
{
    FieldDisplayScript* script = ref->context->script;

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
 * @brief Work out how many bytes a loader may decode this frame.
 * @param ref Unused.
 * @return 1 KiB for each screen line the last frame's updates left in the field, bar the last 20, and at least 1 KiB.
 */
s32 stream_decode_budget(const ResidentContextRef* ref)
{
    s32 budget = (LINES_PER_FIELD - DECODE_SPARE_LINES - g_frame_drawer->frame_start_line % LINES_PER_FIELD) * DECODE_BYTES_PER_LINE;

    return budget < DECODE_BYTES_PER_LINE ? DECODE_BYTES_PER_LINE : budget;
}

/**
 * @brief Test whether the event-skip prompt is open.
 * @param ref Unused.
 * @return One while it is, otherwise zero.
 */
s32 field_event_skip_prompt_open(const ResidentContextRef* ref)
{
    return g_field_context_ref->context->script->event_skip_prompt != 0;
}

/**
 * @brief Test whether the current map only shows the cells the player has explored.
 * @param ref Field context reference.
 * @return One when there is a map window and its image has FIELD_MAP_IMAGE_EXPLORED_CELLS, otherwise zero.
 */
s32 field_map_shows_explored_cells(const ResidentContextRef* ref)
{
    FieldMapWindow* window = ref->context->loader->map_window;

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

FieldDummyActor::~FieldDummyActor()
{
}

/**
 * @brief Start moving along the motion track.
 * @param flags Unused.
 * @param lean_scale Unused.
 */
void FieldDummyActor::start_track_mode(u8 flags, float lean_scale)
{
    moving_on_track = true;
}

/**
 * @brief Mark the actor loaded, creating its motion track if it is missing; there is no model to load.
 * @return Always true.
 */
bool FieldDummyActor::reload()
{
    if (!motion_track)
    {
        motion_track = new FieldActorMotionTrack;
    }

    is_unloaded = 0;
    unload_pending = 0;
    return true;
}

/** @brief Save the position and, while moving, correct the displacement to the motion track's next step. */
void FieldDummyActor::step_motion()
{
    begin_motion_frame();

    if (moving_on_track)
    {
        FieldVec4B step(position);

        bool finished = motion_track->advance(&step, has_actor_flags(ACTOR_FLAG_FLYING));

        if (finished)
        {
            step.set(FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
            moving_on_track = false;
            motion_track->clear();
        }

        step *= TRACK_WALK_SPEED * g_frame_seconds;
        reinterpret_cast<FieldVec4B&>(correction) = step - displacement;
    }
}
