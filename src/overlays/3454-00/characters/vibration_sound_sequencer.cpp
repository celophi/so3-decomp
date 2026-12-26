#include "overlays/3454-00/characters/vibration_sound_sequencer.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_sequencer.h"
#include "overlays/3454-00/battle_sequencer_manager.h"

#define FIRST_ENEMY_VOICE 0x1589

/** @brief Run every sequencer for one frame and delete the ones whose release time has come. */
void BattleSequencerManager::update()
{
    s32 frame_ticks;

    if (!(g_battle->status->pause_flags & 0x3B))
    {
        s32* release_time = release_ticks;
        BattleSequencer** entry = sequencers;
        s32 index = 0;
        frame_ticks = g_battle->frame_ticks;

        do
        {
            s32 ticks_left = *release_time;

            if (ticks_left > 0)
            {
                *release_time = ticks_left - frame_ticks;

                if (*release_time <= 0)
                {
                    delete *entry;
                    *entry = 0;
                }
            }

            BattleSequencer* sequencer = *entry;

            if (sequencer != 0)
            {
                sequencer->update();
            }

            index++;
            release_time++;
            entry++;
        } while (index < SEQUENCER_COUNT);
    }
}

/**
 * @brief Delete a running sequencer once a number of ticks has passed.
 * @param sequencer Sequencer to delete, or null.
 * @param delay Ticks to wait; zero and less count as one.
 */
void BattleSequencerManager::schedule_release(BattleSequencer* sequencer, s32 delay)
{
    s32 ticks = delay;

    if (sequencer != 0)
    {
        s32 slot = sequencer->slot;

        if (slot >= 0 && slot < SEQUENCER_COUNT)
        {
            if (ticks <= 0)
            {
                ticks = 1;
            }

            release_ticks[slot] = ticks;
        }
    }
}

/**
 * @brief Add a sequencer to the ones that are updated each frame.
 * @param sequencer Sequencer to add, or null.
 * @return One if there was a free slot, otherwise zero.
 */
s32 BattleSequencerManager::add(BattleSequencer* sequencer)
{
    if (sequencer == 0)
    {
        return 0;
    }

    BattleSequencer** entry = sequencers;

    for (s32 index = 0; index < SEQUENCER_COUNT; index++, entry++)
    {
        if (*entry == 0)
        {
            sequencer->slot = index;
            *entry = sequencer;
            return 1;
        }
    }

    return 0;
}

/** @brief Delete all sequencers. */
BattleSequencerManager::~BattleSequencerManager()
{
    BattleSequencer** sequencer = sequencers;

    for (s32 i = 0; i < SEQUENCER_COUNT; i++)
    {
        if (*sequencer != 0)
        {
            delete *sequencer;
        }

        sequencer++;
    }
}

/** @brief Start without sequencers. */
BattleSequencerManager::BattleSequencerManager()
{
    BattleSequencer** sequencer = sequencers;
    s32* release_tick = release_ticks;

    for (s32 i = 0; i < SEQUENCER_COUNT; i++)
    {
        *sequencer++ = 0;
        *release_tick++ = 0;
    }
}

/**
 * @brief Advance the sequence and run the entries whose conditions are met.
 *
 * An entry waits for its time, for one of eight signals, or for several of these together. Each entry runs once.
 * Entries start or stop pad vibration, play voices, start, fade or stop sounds, or go to the virtual handler for
 * other commands.
 */
void BattleSequencer::update()
{
    if (sequence == 0 || g_battle->status->phase >= 9)
    {
        return;
    }

    BattleSequenceEntry* entries = this->entries;
    float frame_step = g_battle->frame_step;

    for (s32 i = 0; i < SOUND_COUNT; i++)
    {
        float fade_time = fade_times[i];

        if (!(fade_time <= 0.0f))
        {
            fade_times[i] = fade_time - frame_step;

            if (fade_times[i] <= 0.0f)
            {
                s32 fading_sound = sounds[i];

                if (fading_sound != -1)
                {
                    resident_sound_stop(g_sound, fading_sound, 0);
                    sounds[i] = -1;
                }
            }
        }
    }

    time += frame_step;
    s32 count = entry_count;

    for (s32 i = 0; i < count; i++)
    {
        BattleSequenceEntry* entry = &entries[i];

        if (is_entry_done[i] == 0)
        {
            u16 conditions = entry->conditions;
            s32 met_count = 0;

            if (conditions & BattleSequenceEntry::WAITS_FOR_TIME && (s32)time >= entry->start_time)
            {
                met_count++;
            }

            if (waits_for_time_only[i] == 0)
            {
                u8* signal = signals;
                s32 mask = (u16)(conditions >> 1);

                for (s32 j = 0; j < SIGNAL_COUNT; j++, signal++)
                {
                    if ((u16)mask & 1 && *signal != 0)
                    {
                        met_count++;
                    }

                    mask = (u16)((u16)mask >> 1);
                }
            }

            if (met_count >= condition_counts[i])
            {
                s32 command = entry->command;
                s32 option = command & BattleSequenceEntry::OPTION_MASK;

                switch (command & BattleSequenceEntry::COMMAND_MASK)
                {
                case BattleSequenceEntry::COMMAND_START_VIBRATION:
                    s32 pad = 0;

                    if (actor != 0)
                    {
                        s32 controller = actor->controller;

                        if (controller == 0)
                        {
                            pad = 0;
                        }
                        else if (controller == 1)
                        {
                            pad = 1;
                        }
                    }

                    if (entry->large_motor_start_level > 0 || entry->large_motor_end_level > 0)
                    {
                        pad_index = pad;
                        vibration_id = g_battle->pads->start_pad_motor_fade(pad_index, 1, entry->large_motor_start_level, entry->large_motor_end_level,
                                                                             entry->large_motor_duration);
                    }

                    if (entry->small_motor_level > 0)
                    {
                        pad_index = pad;
                        vibration_id = g_battle->pads->start_pad_motor_fade(pad_index, 0, entry->small_motor_level, 0, entry->small_motor_duration);
                    }

                    break;
                case BattleSequenceEntry::COMMAND_STOP_VIBRATION:
                    if (vibration_id >= 0)
                    {
                        s32 active_pad = pad_index;

                        if (active_pad >= 0)
                        {
                            g_battle->pads->start_pad_motor_fade(active_pad, 1, 0, 0, 0);
                            g_battle->pads->start_pad_motor_fade(active_pad, 0, 0, 0, 0);
                        }
                    }

                    break;
                case BattleSequenceEntry::COMMAND_PLAY_VOICE:
                    BattleActor* speaker = actor;

                    if (speaker != 0)
                    {
                        switch (option)
                        {
                        case BattleSequenceEntry::VOICE_LINE:
                            speaker->play_voice_set_line(entry->sound, 1);
                            break;
                        case BattleSequenceEntry::VOICE_LONG_ATTACK:
                            speaker->play_attack_voice(1);
                            break;
                        case BattleSequenceEntry::VOICE_SHORT_ATTACK:
                            speaker->play_attack_voice(0);
                            break;
                        case BattleSequenceEntry::VOICE_ENEMY:
                            u16 voice = entry->sound;

                            if (voice != 0)
                            {
                                ((BattleEnemyActor*)speaker)->enemy_play_voice(voice + FIRST_ENEMY_VOICE);
                            }

                            break;
                        }
                    }
                    else if (option == BattleSequenceEntry::VOICE_ENEMY)
                    {
                        u16 voice = entry->sound;

                        if (voice != 0)
                        {
                            LibTransform* emitter = transform;

                            if (emitter != 0 && g_battle->settings->battle_voices != 0)
                            {
                                resident_sound_play_voice(g_sound, voice + FIRST_ENEMY_VOICE, (ResidentSoundEmitter*)emitter, 0, 0x7F, 0);
                            }
                        }
                    }

                    break;
                case BattleSequenceEntry::COMMAND_START_SOUND:
                    s32 previous_sound = sounds[entry->sound_slot];

                    if (previous_sound != -1 && resident_sound_is_active(g_sound, previous_sound) == 0)
                    {
                        sounds[entry->sound_slot] = -1;
                    }

                    if (sounds[entry->sound_slot] == -1)
                    {
                        LibTransform* own_emitter = transform;
                        LibTransform* sound_emitter = 0;

                        if (own_emitter != 0)
                        {
                            sound_emitter = own_emitter;
                        }
                        else
                        {
                            BattleActor* source = actor;

                            if (source != 0)
                            {
                                sound_emitter = source->sound_emitter;
                            }
                        }

                        if (sound_emitter != 0)
                        {
                            sounds[entry->sound_slot] = play_emitter_sound(sound_emitter, entry->sound, entry->volume, entry->pitch);
                        }
                        else
                        {
                            sounds[entry->sound_slot] = resident_sound_play(g_sound, entry->sound, 0, 0, entry->volume, 0x40, entry->pitch);
                        }
                    }

                    break;
                case BattleSequenceEntry::COMMAND_STOP_SOUND:
                    s32* stopped_sound = &sounds[entry->sound_slot];
                    s32 playing_sound = *stopped_sound;

                    if (playing_sound != -1 && resident_sound_stop(g_sound, playing_sound, 0))
                    {
                        *stopped_sound = -1;
                    }

                    break;
                case BattleSequenceEntry::COMMAND_STOP_ALL_SOUNDS:
                    for (s32 j = 0; j < SOUND_COUNT; j++)
                    {
                        s32 sound = sounds[j];

                        if (sound != -1)
                        {
                            resident_sound_stop(g_sound, sound, 0);
                            sounds[j] = -1;
                        }
                    }

                    break;
                case BattleSequenceEntry::COMMAND_FADE_SOUND:
                    s32 changed_sound = sounds[entry->sound_slot];

                    if (changed_sound != -1 && resident_sound_is_active(g_sound, changed_sound) == 0)
                    {
                        changed_sound = -1;
                        sounds[entry->sound_slot] = -1;
                    }

                    if (changed_sound != -1)
                    {
                        if (option == 0)
                        {
                            option = BattleSequenceEntry::FADES_ALL;
                        }

                        if (option & BattleSequenceEntry::FADES_VOLUME)
                        {
                            resident_sound_set_voice_volume(g_sound, changed_sound, entry->volume, entry->fade_duration, 0);

                            if (entry->volume <= 0)
                            {
                                fade_times[entry->sound_slot] = entry->fade_duration;
                            }
                        }

                        if (option & BattleSequenceEntry::FADES_PITCH)
                        {
                            resident_sound_voice_command_5(g_sound, changed_sound, entry->pitch, entry->fade_duration);
                        }

                        if (option & BattleSequenceEntry::FADES_PAN)
                        {
                            resident_sound_voice_command_4(g_sound, changed_sound, entry->pan, entry->fade_duration);
                        }
                    }

                    break;
                case BattleSequenceEntry::COMMAND_CUSTOM:
                    run_custom_command(entry, option);
                    break;
                }

                is_entry_done[i] = 1;
            }
        }
    }
}

/**
 * @brief Handle an entry with a command of its own. The plain sequencer ignores it.
 * @param entry Entry to run.
 * @param option Option of the command.
 */
void BattleSequencer::run_custom_command(BattleSequenceEntry* entry, s32 option)
{
}

/**
 * @brief Count the conditions of a sequence entry.
 * @param conditions Conditions, one bit each.
 * @return Number of set bits.
 */
static inline s32 count_conditions(u16 conditions)
{
    s32 count = 0;

    for (s32 i = 0; i < BattleSequenceEntry::CONDITION_COUNT; i++)
    {
        if (conditions & 1)
        {
            count++;
        }

        conditions = conditions >> 1;
    }

    return count;
}

/**
 * @brief Take over a sequence and count the conditions of each entry.
 * @param new_sequence Sequence, or null.
 */
void BattleSequencer::set_sequence(BattleSequence* new_sequence)
{
    if (new_sequence == 0 || new_sequence->tag != BattleSequence::TAG)
    {
        return;
    }

    sequence = new_sequence;
    s32 count = new_sequence->entry_count;
    BattleSequenceEntry* entry = new_sequence->entries;
    entries = entry;

    for (s32 i = 0; i < count; i++)
    {
        s32 condition_count = count_conditions(entry->conditions);
        condition_counts[i] = condition_count;

        if (condition_count == 1 && entry->conditions & BattleSequenceEntry::WAITS_FOR_TIME)
        {
            waits_for_time_only[i] = 1;
        }
        else
        {
            waits_for_time_only[i] = 0;
        }

        entry++;
    }

    entry_count = count;
}

/** @brief Stop the sounds and the pad vibration it started, and delete its emitter if it owns one. */
BattleSequencer::~BattleSequencer()
{
    for (s32 i = 0; i < SOUND_COUNT; i++)
    {
        s32 sound = sounds[i];

        if (sound != -1)
        {
            resident_sound_stop(g_sound, sound, 0);
            sounds[i] = -1;
        }
    }

    s32 index = pad_index;

    if (index >= 0 && vibration_id == (s32)g_battle->pads->pads[index].vibration_id)
    {
        g_battle->get_pads()->start_pad_motor_fade(index, 1, 0, 0, 0);
        g_battle->pads->start_pad_motor_fade(index, 0, 0, 0, 0);
    }

    if (owns_transform != 0 && transform != 0)
    {
        transform->destroy();
        transform = 0;
    }
}

/** @brief Clear the sequencer so that it plays nothing. */
void BattleSequencer::clear()
{
    sequence = 0;
    entries = 0;
    s32* sound = sounds;
    actor = 0;
    float* fade_time = fade_times;
    transform = 0;
    slot = -1;
    entry_count = 0;
    vibration_id = -1;
    pad_index = -1;
    time = 0.0f;

    for (s32 i = 0; i < SOUND_COUNT; i++)
    {
        *sound++ = -1;
        *fade_time++ = 0.0f;
    }

    s16* is_done = is_entry_done;

    for (s32 i = 0; i < ENTRY_COUNT; i++)
    {
        *is_done++ = 0;
    }

    signals[0] = 0;
    signals[1] = 0;
    signals[2] = 0;
    signals[3] = 0;
    signals[4] = 0;
    signals[5] = 0;
    signals[6] = 0;
    signals[7] = 0;
    owns_transform = 0;
}

/** @brief Create an empty sequencer. */
BattleSequencer::BattleSequencer()
{
    clear();
}
