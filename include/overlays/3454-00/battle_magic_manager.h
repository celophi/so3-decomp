#ifndef SO3_OVERLAYS_3454_00_BATTLE_MAGIC_MANAGER_H
#define SO3_OVERLAYS_3454_00_BATTLE_MAGIC_MANAGER_H

#include "types.h"
#include "overlays/3454-00/battle_data.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/3454-00/battle_script.h"
#include "overlays/3454-00/battle_spells.h"
#include "overlays/lib/clip_region.h"

struct BattleDataFile;

/** Part of a spell file: the version of the spell that belongs to one voice. */
struct BattleMagicFilePart
{
    u32 offset;
    s32 voice_id;
};

/** Settings of one spell, read from the common battle file. */
struct BattleMagicSettings
{
    float knockback_forward;
    float knockback_up;
    s16 sound;
    s16 is_support;
};

/** Runs the magic scripts, with vtable D_15EF70 in main data. */
class BattleMagicManager : public LibListObject
{
public:
    enum
    {
#ifdef SO3_BATTLE_3253
        SLOT_COUNT = 6
#else
        SLOT_COUNT = 4
#endif
    };

    /** States of a slot. */
    enum
    {
        SLOT_FREE,
        SLOT_READING,
        SLOT_READY,
        SLOT_RUNNING,
        SLOT_FINISHED
    };

    /**
     * @brief Start without magic.
     * @param file_reader Reader that loads the magic files.
     */
    BattleMagicManager(BattleDataReadManager* file_reader);

    virtual ~BattleMagicManager();

    /** Advance the magic slots: hand over files that have been read, and notice magic that has ended. */
    virtual void update();

    /**
     * @brief Free a magic slot.
     * @param slot Slot to free.
     */
    void release_slot(s32 slot);

    /**
     * @brief Return whether the magic in a slot has ended.
     * @param slot Magic slot.
     * @return Nonzero if it has.
     */
    s32 is_slot_finished(s32 slot);

    /**
     * @brief Start a spell on a list of targets.
     * @param spell Number of the spell.
     * @param caster Actor that casts it.
     * @param targets Actors it is aimed at.
     * @param target_count Number of targets.
     * @param file Loaded file of the spell.
     * @param unused Unused.
     * @return Magic slot, or -1 if it could not be started.
     */
    s32 start(s32 spell, BattleActor* caster, BattleActor** targets, s32 target_count, void* file, s32 unused);

    /**
     * @brief Start a spell on one target.
     * @param spell Number of the spell.
     * @param caster Actor that casts it.
     * @param target Target of the spell.
     * @param file Loaded file of the spell.
     * @param unused Passed on.
     * @return Magic slot, or -1 if it could not be started.
     */
    s32 start_on_target(s32 spell, BattleActor* caster, BattleActor* target, void* file, s32 unused);

    /**
     * @brief Reserve a magic slot and start to read the file of a spell.
     *
     * A spell file holds one part per caster, found by the caster's voice number. The first part is used when there
     * is none for it.
     *
     * @param caster Actor that casts the spell.
     * @param spell Number of the spell.
     * @return Reserved magic slot, or -1 if there is no slot or no memory.
     */
    s32 queue_file(BattleActor* caster, s32 spell);

    /**
     * @brief Store the table with the parts of one spell file.
     * @param index Spell, starting at 0.
     * @param table Table entry of the common file; its last part only marks the end.
     */
    void set_file_table(s32 index, BattleDataFile* table);

    /**
     * @brief Read the settings of a spell.
     * @param spell Number of the spell, from 1 to 29.
     * @param settings Receives the settings.
     * @return 1 if the number is valid, otherwise 0.
     */
    s32 read_settings(s32 spell, BattleMagicSettings* settings);

    /**
     * @brief Return whether none of the magic scripts is at work.
     * @return 1 if all are idle, otherwise 0.
     */
    s32 are_scripts_idle();

    /**
     * @brief Tell whether a slot is in a state.
     * @param slot Magic slot.
     * @param state State to look for.
     * @return Nonzero if it is.
     */
    u8 is_slot_in_state(s32 slot, s32 state)
    {
        return slot_states[slot] == state;
    }

    /**
     * @brief Let the caster speak for the spell of a slot whose file is ready.
     * @param slot Magic slot.
     * @param caster Actor that casts the spell.
     */
    void start_voice(s32 slot, BattleActor* caster)
    {
        if (slot_states[slot] == SLOT_READY && owner != 0)
        {
            BattleMagicScript* script = scripts[slot];
            script->caster = caster;
            script->state.can_play_voice = 1;
        }
    }

    /**
     * @brief Run the spell of a slot whose file is ready.
     * @param slot Magic slot.
     * @param caster Actor that casts the spell.
     * @param target_count Number of targets.
     * @param targets Actors it is aimed at.
     */
    void run_slot(s32 slot, BattleActor* caster, s32 target_count, BattleActor** targets)
    {
        if (slot_states[slot] == SLOT_READY && owner != 0)
        {
            slot_states[slot] = SLOT_RUNNING;
            BattleMagicScript* script = scripts[slot];
            script->caster = caster;
            script->set_targets(target_count, targets);
            script->state.is_running = 1;
        }
    }

    /**
     * @brief Free a magic slot; the inlined form of release_slot.
     * @param slot Slot to free.
     */
    void free_slot(s32 slot)
    {
        if (slot >= SLOT_COUNT || slot < 0)
        {
            return;
        }

        if (owner != 0)
        {
            scripts[slot]->state.is_reserved = 0;
            slot_states[slot] = SLOT_FREE;
        }
    }

    /**
     * @brief Free a slot whose spell hasn't started, and stop to read its file.
     * @param slot Magic slot.
     */
    void cancel_slot(s32 slot)
    {
        if (slot >= SLOT_COUNT || slot < 0)
        {
            return;
        }

        if (slot_states[slot] == SLOT_READING)
        {
            if (g_battle->status->phase == 4)
            {
                file_reader->cancel_request(read_requests[slot]);
            }
        }
        else if (slot_states[slot] == SLOT_READY)
        {
            scripts[slot]->end();
        }

        free_slot(slot);
    }

    BattleDataReadManager* file_reader;
    const BattleMagicFilePart* file_parts[SPELL_COUNT];
    BattleMagicScript* scripts[SLOT_COUNT];
    u8 slot_states[SLOT_COUNT];
    s8 slot_spells[SLOT_COUNT];
    s32 read_requests[SLOT_COUNT];
    u16 part_counts[SPELL_COUNT];
    s32 next_slot;
};

#endif
