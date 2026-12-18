#ifndef SO3_OVERLAYS_1067_00_TRACK_ACTOR_H
#define SO3_OVERLAYS_1067_00_TRACK_ACTOR_H

#include "types.h"
#include "overlays/1067-00/actor_base.h"

/** 0x300-byte actor whose scalar track is retained at offset 0x144. */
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

    /** @brief Set the actor flags and create its scalar track. */
    FieldTrackActor()
    {
        type_flags |= 0x2000;
        actor_flags |= 0x2 | 0x4 | 0x8;
        motion_track = new FieldActorMotionTrack;
        unk2f0 = 0;
        actor_kind = 1;
    }

    virtual ~FieldTrackActor();

    /**
     * @brief Report the stored moving flag.
     * @return Flag at offset 0x2F0.
     */
    virtual bool is_moving() const;

    /**
     * @brief Start moving along the scalar track.
     * @param setting Unused.
     * @param value Unused.
     */
    virtual void set_motion_state(u8 setting, float value);

    /**
     * @brief Create the scalar track if it is missing and clear the two low flags at offset 0x8C, without loading.
     * @return Always one.
     */
    virtual s32 reload();

    /** @brief Save the position and, while moving, take the scalar track's next step as the velocity. */
    virtual void step_motion();

    bool unk2f0;
};

#endif
