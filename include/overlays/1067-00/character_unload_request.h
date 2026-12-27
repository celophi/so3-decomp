#ifndef SO3_OVERLAYS_1067_00_CHARACTER_UNLOAD_REQUEST_H
#define SO3_OVERLAYS_1067_00_CHARACTER_UNLOAD_REQUEST_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

/** Stages of a FieldCharacterUnloadRequest. */
enum FieldStreamStage
{
    STREAM_STAGE_RELOAD = 0,
    STREAM_STAGE_UNLOAD = 1,
    STREAM_STAGE_RELEASE = 2
};

/**
 * Update-list task that streams a character in or out, with vtable D_152EB0 in main data: it reloads the actor once
 * enough memory is free, or unloads it after a short delay and then releases its resources.
 */
class FieldCharacterUnloadRequest : public FieldListObject
{
public:
#ifndef SO3_FIELD_1070
    /** @brief Start with no delays. */
    FieldCharacterUnloadRequest()
    {
        release_delay = 0;
        unload_delay = 0;
    }
#endif

    virtual ~FieldCharacterUnloadRequest();

    /**
     * @brief Report the list kind a stream request goes in.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the request and add it to the resident release queue. */
    virtual void release();

    /**
     * @brief Step the request through its memory check, delay and release stages; free it when done or when the actor is gone.
     */
    virtual void update();

    /**
     * @brief Bind the request to an actor and remember the actor's id.
     * @param actor Actor to bind.
     * @param kind First stage (FieldStreamStage).
     */
    void bind(FieldCharacterActor* actor, u8 kind)
    {
        owner = actor;
        stage = kind;
        release_delay = 0;
        actor_id = owner->object_id;
    }

    FieldCharacterActor* owner;
    s32 actor_id;
    s32 release_delay;
#ifndef SO3_FIELD_1070
    s32 unload_delay;
#endif
    u8 stage;
    u8 unk25[3];
};

#endif
