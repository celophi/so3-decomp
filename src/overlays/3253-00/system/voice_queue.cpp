#include "overlays/3454-00/battle_voice_queue.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_voice.h"

/**
 * @brief Start a line at the end of the battle; an actor that is out of the battle says nothing.
 * @param index Line.
 */
void BattleEndVoiceQueue::start_line(s32 index)
{
    voices[index] = play_end_queue_line(actors[index], (void*)files[index]);
}

/**
 * @brief Start a line at the start of the battle.
 * @param index Line.
 */
void BattleStartVoiceQueue::start_line(s32 index)
{
    voices[index] = play_start_queue_line(actors[index], (void*)files[index]);
}

struct Battle1F6160Object
{
    u8 unk00[0x4];
    s32 unk04;
    s32 unk08;
};

/**
 * @brief Play the lines in order, each after its delay, and skip those of actors that are down. After the last line, or
 *        when the battle ends, free the voice files and delete the queue.
 */
void BattleVoiceQueue::update()
{
    bool state2 = 0;

    if (g_battle->status->phase >= 9)
    {
        state2 = 1;
        goto block_34;
    }

    if (is_started > 0)
    {
        for (s32 j = 0; j < line_count; j++)
        {
            if (battle_actor_is_down(actors[j]) && states[j] == 0)
            {
                states[j] = 2;
                turn++;
            }

            switch (states[j])
            {
            case 0:
                if (turn >= j)
                {
                    if (!(g_battle->status->pause_flags & 0x2B))
                    {
                        delays[j] -= g_battle->frame_step;
                    }

                    if (delays[j] <= 0.0f)
                    {
                        start_line(j);

                        if (voices[j] == -1)
                        {
                            states[j] = 2;
                            turn++;
                        }
                        else
                        {
                            data[j] = 0;
                            states[j]++;
                        }
                    }
                }

                break;
            case 1:
                if (has_length[j] == 0)
                {
                    Battle1F6160Object* target = (Battle1F6160Object*)resident_sound_get_voice_data(g_sound, voices[j]);

                    if (target != 0)
                    {
                        const u16* frames = (const u16*)((u8*)target + target->unk08);
                        float scale = frames[target->unk04 - 1];

                        if (j + 1 < 4)
                        {
                            delays[j + 1] += scale * delay_scale;
                        }

                        has_length[j] = 1;
                        turn++;
                    }
                }

                if (resident_sound_is_active(g_sound, voices[j]) == 0)
                {
                    states[j]++;
                }

                break;
            case 2:
                operator delete((void*)data[j]);
                data[j] = 0;
                finished_count++;
                states[j]++;
                break;
            }
        }

    block_34:

        if (finished_count >= line_count)
        {
            state2 = 1;
        }

        if (state2)
        {
            s32 state = 0;

            for (s32 i = 0; i < 4; i++)
            {
                void* value38 = (void*)data[i];

                if (value38 != 0)
                {
                    operator delete(value38);
                    data[i] = 0;
                }

                if (data[i] == 0)
                {
                    state++;
                }
            }

            if (state >= 4)
            {
                lib_object_detach_owner(this);
                destroy();
            }
        }
    }
}

struct Battle1F6470Object
{
    u8 unk00[0x14];
    s32 unk14;
    u8 unk18[0x10];
    s32 unk28[4];
    s32 unk38[4];
    s32 unk48[12];
    float unk78[1];
};

/**
 * @brief Add a line to a voice queue when it has fewer than four.
 * @param queue Voice queue.
 * @param actor Actor that speaks.
 * @param file Voice file.
 * @param file_data Buffer to free after the line.
 * @param delay Time to wait before the line.
 */
void add_voice_line(Battle1F6470Object* queue, s32 actor, s32 file, s32 file_data, float delay)
{
    s32 line_index = queue->unk14;

    if (line_index < 4)
    {
        queue->unk28[line_index] = file;
        queue->unk38[queue->unk14] = file_data;
        queue->unk48[queue->unk14] = actor;
        queue->unk78[queue->unk14] = delay;
        queue->unk14++;
    }
}

/** @brief Take the queue off the app's count of running voice queues. */
inline BattleVoiceQueue::~BattleVoiceQueue()
{
    g_battle->app->pending_release_count--;
}

/** @brief Start with no lines and add the queue to the app's count of running voice queues. */
BattleVoiceQueue::BattleVoiceQueue() : line_count(0), is_started(0), finished_count(0), turn(0)
{
    for (s32 i = 0; i < 4; i++)
    {
        files[i] = 0;
        data[i] = 0;
        actors[i] = 0;
        states[i] = 0;
        voices[i] = -1;
        delays[i] = 0.0f;
    }

    for (s32 i = 0; i < 4; i++)
    {
        has_length[i] = 0;
    }

    g_battle->app->pending_release_count++;
}
