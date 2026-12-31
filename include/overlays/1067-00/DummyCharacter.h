#ifndef SO3_OVERLAYS_1067_00_DUMMY_CHARACTER_H
#define SO3_OVERLAYS_1067_00_DUMMY_CHARACTER_H

#include "types.h"
#include "overlays/1067-00/FldCharacter.h"
#ifdef SO3_FIELD_1070
#include "overlays/1070-00/debug_build.h"

extern const char g_dummy_character_h_name[];
#endif

/** Actor without a model that marks a place for scripts; it flies, never collides and can follow a motion track. */
class FieldDummyActor : public FieldActor
{
public:
    static void* operator new(u32 size);

    static void operator delete(void* object);

    /** @brief Set the actor type and flags and create its motion track. */
    FieldDummyActor()
    {
        type_flags |= FIELD_TYPE_DUMMY;
        actor_flags |= ACTOR_FLAG_FLYING | ACTOR_FLAG_PROP | ACTOR_FLAG_NO_COLLISION;
#ifdef SO3_FIELD_1070
        motion_track = ::new (19, g_dummy_character_h_name) FieldActorMotionTrack;
#else
        motion_track = new FieldActorMotionTrack;
#endif
        moving_on_track = false;
        actor_kind = ACTOR_KIND_CHARACTER;
    }

    virtual ~FieldDummyActor();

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
     * @brief Mark the actor loaded, creating its motion track if it is missing; there is no model to load.
     * @return Always true.
     */
    virtual bool reload();

    /** @brief Save the position and, while moving, correct the displacement to the motion track's next step. */
    virtual void step_motion();

    bool moving_on_track;
};

#endif
