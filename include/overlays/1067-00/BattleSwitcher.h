#ifndef SO3_OVERLAYS_1067_00_BATTLE_SWITCHER_H
#define SO3_OVERLAYS_1067_00_BATTLE_SWITCHER_H

#include "types.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/screen_transitions.h"
#include "overlays/1067-00/CharacterManager.h"

#define FIELD_PROGRAM_REQUEST_TAG 0x80000001
#define FIELD_PROGRAM_REQUEST_PRIORITY 0x34BC1

/** Battle flags of the script's battle command: a BattleEncounterKind in the low byte, BattleSetupFlags above it. */
enum FieldBattleFlags
{
    BATTLE_FLAG_LOSS_CONTINUES = BATTLE_SETUP_LOSS_CONTINUES << 8,
    BATTLE_FLAG_KEEP_FIELD_MUSIC = BATTLE_SETUP_KEEP_FIELD_MUSIC << 8,
    BATTLE_FLAG_VERSUS = BATTLE_SETUP_VERSUS << 8,
    BATTLE_FLAG_GUARD_ENEMIES_0 = BATTLE_SETUP_GUARD_ENEMIES_0 << 8,
    BATTLE_FLAG_GUARD_ENEMIES_1 = BATTLE_SETUP_GUARD_ENEMIES_1 << 8,
    BATTLE_FLAG_GUARD_ENEMIES_2 = BATTLE_SETUP_GUARD_ENEMIES_2 << 8,
    BATTLE_FLAG_GUARD_ENEMIES_3 = BATTLE_SETUP_GUARD_ENEMIES_3 << 8
};

class FieldBattleResourcePreloader;
class FieldSavedState;

/** Completion receiver that only records that it was called. */
class FieldCalledFlagCallback : public FieldCallback
{
public:
    /**
     * @brief Record the completion.
     * @param arg Unused.
     */
    virtual void on_notify(void* arg);

    u8 done : 1;
};

/** Starts a battle: loads the battle program, puts the field away and hands over. */
class FieldBattleStart : public FieldListObject, public FieldCallback
{
public:
    /**
     * @brief Set up a battle start: reset the field's effects, pick the battle resources and fade the field music.
     * @param position Unused.
     * @param id Battle id.
     * @param formation Enemy formation.
     * @param area Battle area.
     * @param flags FieldBattleFlags.
     */
    FieldBattleStart(const LibVector4* position, s32 id, u8 formation, s32 area, u32 flags);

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

    /**
     * @brief Allocate the battle's heap, make it current and create the screen transition in it.
     * @param saved Saved field state, which keeps the heap's block.
     */
    void create_transition(FieldSavedState* saved);

    /**
     * @brief Release the preloader, and its request list when it loaded this battle.
     * @param preloader Battle preloader.
     */
    void drop_preloader(FieldBattleResourcePreloader* preloader);

    /**
     * @brief Prepare the battle from its id, the tutorial, the outfits and the music.
     * @param setup Battle setup.
     * @param preloader Battle preloader, or null.
     */
    void prepare_setup(LibBattleSetup* setup, const FieldBattleResourcePreloader* preloader);

    FieldCalledFlagCallback program_read;
    LibScreenWarp* transition;
    s32 id;
    s32 area;
    u32 flags;
    s32 step;
    void* program_buffer;
    u8 formation;
    u8 unk39_0 : 1;
    bool field_released : 1;
    bool program_missing : 1;
    bool transition_created : 1;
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
