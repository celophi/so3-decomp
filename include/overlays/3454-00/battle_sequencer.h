#ifndef SO3_OVERLAYS_3454_00_BATTLE_SEQUENCER_H
#define SO3_OVERLAYS_3454_00_BATTLE_SEQUENCER_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"

class BattleActor;
class LibTransform;

/** One command of a sequence and the conditions it waits for. */
struct BattleSequenceEntry
{
    /** Command in the upper half of the byte, its option in the lower half. */
    enum
    {
        COMMAND_START_VIBRATION = 0x00,
        COMMAND_STOP_VIBRATION = 0x10,
        COMMAND_PLAY_VOICE = 0x20,
        COMMAND_START_SOUND = 0x30,
        COMMAND_STOP_SOUND = 0x40,
        COMMAND_STOP_ALL_SOUNDS = 0x50,
        COMMAND_FADE_SOUND = 0x60,
        COMMAND_CUSTOM = 0x70,
        COMMAND_MASK = 0xF0,
        OPTION_MASK = 0x0F
    };

    /** Options of COMMAND_PLAY_VOICE. */
    enum
    {
        VOICE_LINE = 0,
        VOICE_LONG_ATTACK = 1,
        VOICE_SHORT_ATTACK = 2,
        VOICE_ENEMY = 3
    };

    /** Options of COMMAND_FADE_SOUND. No option means all of them. */
    enum
    {
        FADES_VOLUME = 1,
        FADES_PITCH = 2,
        FADES_PAN = 4,
        FADES_ALL = 7
    };

    /** Conditions. The bits above the first one stand for the signals. */
    enum
    {
        WAITS_FOR_TIME = 1,
        CONDITION_COUNT = 9
    };

    u16 start_time;
    u16 conditions;
    u8 unk04;
    u8 command;
    u16 sound;
    s16 fade_duration;
    s16 pitch;
    u8 volume;
    s8 pan;
    u8 sound_slot;
    u8 small_motor_level;
    u16 small_motor_duration;
    u16 large_motor_duration;
    u8 large_motor_start_level;
    u8 large_motor_end_level;
    u8 unk16[0x6];
};

/** Sequence file. It starts with the tag TSQf. */
struct BattleSequence
{
    enum
    {
        TAG = 0x66515354
    };

    s32 tag;
    s32 entry_count;
    BattleSequenceEntry entries[1];
};

/** Plays the sounds, voices and pad vibrations of a sequence for an actor or an effect. The vtable is D_15EF20. */
class BattleSequencer
{
public:
    enum
    {
        SOUND_COUNT = 16,
        ENTRY_COUNT = 48,
        SIGNAL_COUNT = 8
    };

    enum InlineTag
    {
        INLINE
    };

    /** @brief Create an empty sequencer. */
    BattleSequencer();

    /**
     * @brief Create an empty sequencer in the calling function.
     * @param tag Selects this constructor.
     */
    // TODO: My guess is the boss dying effect saw the body of the plain constructor and got it inline.
    inline explicit BattleSequencer(InlineTag tag)
    {
        clear();
    }

    /** @brief Clear the sequencer so that it plays nothing. */
    void clear();

    /**
     * @brief Take over a sequence and count the conditions of each entry.
     * @param new_sequence Sequence, or null.
     */
    void set_sequence(BattleSequence* new_sequence);

    /**
     * @brief Set the actor the commands work on.
     * @param new_actor Actor, or null.
     */
    inline void set_actor(BattleActor* new_actor)
    {
        actor = new_actor;
    }

    /**
     * @brief Advance the sequence and run the entries whose conditions are met.
     *
     * An entry waits for its time, for one of eight signals, or for several of these together. Each entry runs once.
     * Entries start or stop pad vibration, play voices, start, fade or stop sounds, or go to the virtual handler for
     * other commands.
     */
    void update();

    BattleSequence* sequence;
    BattleSequenceEntry* entries;
    BattleActor* actor;
    LibTransform* transform;
    s32 slot;
    s32 entry_count;
    s32 vibration_id;
#ifndef SO3_BATTLE_3253
    s32 pad_index;
#endif
    float time;
    s32 sounds[SOUND_COUNT];
    s32 condition_counts[ENTRY_COUNT];
    float fade_times[SOUND_COUNT];
    s16 is_entry_done[ENTRY_COUNT];
    u8 waits_for_time_only[ENTRY_COUNT];
    u8 signals[SIGNAL_COUNT];
    u8 owns_transform;

    /**
     * @brief Handle an entry with a command of its own. The plain sequencer ignores it.
     * @param entry Entry to run.
     * @param option Option of the command.
     */
    virtual void run_custom_command(BattleSequenceEntry* entry, s32 option);

    /** @brief Stop the sounds and the pad vibration it started, and delete its emitter if it owns one. */
    virtual ~BattleSequencer();
};

#endif
