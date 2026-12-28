#ifndef SO3_OVERLAYS_1067_00_TRACK_ACTOR_H
#define SO3_OVERLAYS_1067_00_TRACK_ACTOR_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"
#ifdef SO3_FIELD_1070
#include "overlays/1070-00/debug_build.h"

extern const char g_dummy_character_h_name[];
#endif

/** Actor that only moves along its motion track, flying and without collisions, once a script starts it. */
class FieldTrackActor : public FieldActor
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Set the actor type and flags and create its motion track. */
    FieldTrackActor()
    {
        type_flags |= FIELD_TYPE_TRACK;
        actor_flags |= ACTOR_FLAG_FLYING | ACTOR_FLAG_NO_DUST | ACTOR_FLAG_NO_COLLISION;
#ifdef SO3_FIELD_1070
        motion_track = ::new (19, g_dummy_character_h_name) FieldActorMotionTrack;
#else
        motion_track = new FieldActorMotionTrack;
#endif
        moving_on_track = 0;
        actor_kind = ACTOR_KIND_CHARACTER;
    }

    virtual ~FieldTrackActor();

    /**
     * @brief Report whether the actor is moving along its track.
     * @return True while it is.
     */
    virtual bool is_moving() const;

    /**
     * @brief Start moving along the motion track.
     * @param flags Unused.
     * @param lean_scale Unused.
     */
    virtual void start_track_mode(u8 flags, float lean_scale);

    /**
     * @brief Create the motion track if it is missing and mark the actor loaded, without loading anything.
     * @return Always true.
     */
    virtual bool reload();

    /** @brief Save the position and, while moving, take the motion track's next step as the correction. */
    virtual void step_motion();

    bool moving_on_track;
};

#endif
