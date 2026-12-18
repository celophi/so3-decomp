#ifndef SO3_OVERLAYS_1067_00_BATTLE_START_H
#define SO3_OVERLAYS_1067_00_BATTLE_START_H

#include "types.h"
#include "overlays/lib/screen_transitions.h"
#include "overlays/1067-00/object_lists.h"

/** Completion receiver that only records that it was called, with vtable D_15AD20 in main data. */
class FieldCalledFlagCallback : public FieldCallback
{
public:
    /**
     * @brief Record the completion.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    u8 done : 1;
    u8 unk04_1_7 : 7;
};

/**
 * @brief Field list object with a completion receiver member, with vtable D_15ACF0 in main data.
 *
 * Its FieldCallback base at offset 0x14 receives the stop request, and the
 * FieldCalledFlagCallback member at 0x18 is handed to the work it starts.
 */
class FieldClass15ACF0 : public FieldListObject, public FieldCallback
{
public:
    /**
     * @brief Set up a battle start: reset the field's effects, pick the battle resources and fade the field music.
     * @param position Unused.
     * @param id Battle id.
     * @param formation Enemy formation.
     * @param level Battle level.
     * @param flags Battle flags; bit 9 keeps the field music playing.
     */
    FieldClass15ACF0(const LibVector4* position, s32 id, u8 formation, s32 level, u32 flags);

    virtual ~FieldClass15ACF0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    virtual void update();

    /**
     * @brief Request a stop by setting flag bit one.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    FieldCalledFlagCallback receiver;
    LibClass172120* transition;
    s32 id;
    s32 level;
    u32 flags;
    s32 step;
    void* resource_buffer;
    u8 formation;
    u8 unk39_0 : 1;
    bool stop_requested : 1;
    bool resources_missing : 1;
    bool buffers_created : 1;
    u8 unk39_4_7 : 4;
};

/**
 * @brief Read how far the music has got.
 * @param sound Sound system.
 * @return Music position, zero before it starts, or one when music is disabled.
 */
static inline s32 music_position(ResidentSound* sound)
{
    if (sound->music_disabled)
    {
        return 1;
    }

    return sound->unk38 >= 0 ? sound->unk3bc : 0;
}

#endif
