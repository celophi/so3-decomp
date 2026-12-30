#ifndef SO3_OVERLAYS_1067_00_CHARACTER_STREAM_REQUEST_H
#define SO3_OVERLAYS_1067_00_CHARACTER_STREAM_REQUEST_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

/** Stages of a FieldCharacterStreamRequest. */
enum FieldStreamStage
{
    STREAM_STAGE_RELOAD = 0,
    STREAM_STAGE_UNLOAD = 1,
    STREAM_STAGE_RELEASE = 2
};

/**
 * Update-list task that streams a character in or out: it loads the character once enough memory is free, or unloads it
 * after a short delay and then frees its resources.
 */
class FieldCharacterStreamRequest : public FieldListObject
{
public:
#ifndef SO3_FIELD_1070
    /** @brief Start with no delays. */
    FieldCharacterStreamRequest()
    {
        release_delay = 0;
        unload_delay = 0;
    }
#endif

    virtual ~FieldCharacterStreamRequest();

    /**
     * @brief Report the list kind a stream request goes in.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the request and add it to the resident release queue. */
    virtual void release();

    /** @brief Load the character once there is enough memory, or unload it and then free its resources. */
    virtual void update();

    /**
     * @brief Set which character to stream, and whether to load or unload it.
     * @param actor Character.
     * @param first_stage STREAM_STAGE_RELOAD to load it, STREAM_STAGE_UNLOAD to unload it.
     */
    void bind(FieldCharacterActor* actor, u8 first_stage)
    {
        owner = actor;
        stage = first_stage;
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
};

#endif
