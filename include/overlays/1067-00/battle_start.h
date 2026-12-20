#ifndef SO3_OVERLAYS_1067_00_BATTLE_START_H
#define SO3_OVERLAYS_1067_00_BATTLE_START_H

#include "types.h"
#include "overlays/lib/screen_transitions.h"
#include "overlays/1067-00/object_lists.h"

/** Bits of the battle flags FieldBattleStart takes. */
enum FieldBattleFlags
{
    BATTLE_FLAG_KEEP_MUSIC = 0x200,
    BATTLE_FLAG_KEEP_SETUP = 0x8000
};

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
 * @brief Battle start the script's battle command creates: it fades the field out, loads the battle program, puts
 * the field away and hands over to the battle. Vtable D_15ACF0 in main data.
 *
 * Its FieldCallback base hears when the field change has put the field away, and the receiver hears when the battle
 * program's read is done.
 */
class FieldBattleStart : public FieldListObject, public FieldCallback
{
public:
    /**
     * @brief Set up a battle start: reset the field's effects, pick the battle resources and fade the field music.
     * @param position Unused.
     * @param id Battle id.
     * @param formation Enemy formation.
     * @param level Battle level.
     * @param flags Battle flags (BATTLE_FLAG_KEEP_MUSIC, BATTLE_FLAG_KEEP_SETUP); bits 8 and up go to the battle as
     *        its options.
     */
    FieldBattleStart(const LibVector4* position, s32 id, u8 formation, s32 level, u32 flags);

    virtual ~FieldBattleStart();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void release();

    /** @brief Start the battle: set up the transition, load the battle program, put the field away and hand over. */
    virtual void update();

    /**
     * @brief Note that the field change has put the field away.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    FieldCalledFlagCallback receiver;
    LibScreenWarp* transition;
    s32 id;
    s32 level;
    u32 flags;
    s32 step;
    void* resource_buffer;
    u8 formation;
    u8 unk39_0 : 1;
    bool field_released : 1;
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

    return sound->current_music >= 0 ? sound->music_progress : 0;
}

#endif
