#include "overlays/3454-00/battle_script.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/magic/magic_common.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/battle_spells.h"
#include "overlays/3253-00/characters/vibration_sound_sequencer.h"
#include "overlays/3253-00/system/battle_setup.h"
#include "overlays/3253-00/system/debug_memory.h"

typedef void (BattleMagicScript::*BattleSpellHandler)();

extern BattleSpellHandler D_3EC690[];

void BattleMagicScript::update_voice()
{
    switch (voice_state)
    {
    case VOICE_IDLE:
        if (state.can_play_voice)
        {
            voice_state++;
        }

        break;
    case VOICE_CHOOSING:
        if (state.is_finished)
        {
            voice_state = VOICE_DONE;
            break;
        }

        if (clip_count > 0)
        {
            if (clip_count >= 2 && (u16)(s32)resident_next_random_word() <= 0x4A38)
            {
                clip = (s32)resident_random_below(clip_count - 1) + 1;
            }
            else
            {
                clip = 0;
            }

            s32 spell = this->spell;

            if ((u32)(spell - SPELL_HEALING) <= SPELL_PROTECTION - SPELL_HEALING || spell == SPELL_REFLECTION)
            {
                if (caster == targets[0])
                {
                    clip = 0;
                }
            }

            if (state.is_chained)
            {
                clip_delays[clip] = 0.0f;
            }

            voice_state++;
        }
        else
        {
            voice_state = VOICE_DONE;
            break;
        }

    case VOICE_WAITING:
        if (state.is_finished)
        {
            voice_state = VOICE_DONE;
            break;
        }

        if (!(g_battle->status->pause_flags & 0x2B))
        {
            clip_delays[clip] -= g_battle->frame_ticks;

            if (clip_delays[clip] <= 0.0f)
            {
                if (g_battle->status->phase == 4)
                {
                    s32 clip_size = clip_sizes[clip];
                    s32 buffer = g_battle->app->allocate_low_block(clip_size, 0x80);

                    if (buffer != 0)
                    {
                        FlushCache(0);
                        memcpy((void*)buffer, (void*)clips[clip], clip_size);
                        voice_sound = caster->play_cast_voice(buffer);

                        if (voice_sound == -1)
                        {
                            free((void*)buffer);
                        }
                    }
                    else
                    {
                        voice_sound = -1;
                    }
                }
                else
                {
                    voice_sound = -1;
                }

                if (voice_sound == -1)
                {
                    voice_state = VOICE_DONE;
                    break;
                }

                voice_state++;
            }
        }

        break;
    case VOICE_PLAYING:
        if (resident_sound_is_active(g_sound, voice_sound) == 0)
        {
            voice_state++;
        }

        break;
    }
}

void BattleMagicScript::update()
{
    if (g_battle->status->phase >= 5)
    {
        release_sequencer(20);
    }

    update_voice();

    if (state.is_finished && !state.is_running)
    {
        if (!state.can_play_voice || voice_state >= VOICE_DONE)
        {
            if (!state.is_file_borrowed)
            {
                if (file != 0)
                {
                    free_debug_block(file, g_magic_kernel_cpp_name, 352);
                    file = 0;
                }
            }
            else
            {
                file = 0;
                state.is_reserved = 0;
            }

            file_data = 0;

            release_sequencer(3);

            state.is_finished = 0;
            state.can_play_voice = 0;
            voice_state = VOICE_IDLE;
        }
    }

    if (state.is_running)
    {
        s32 index = spell - 1;

        if (index >= 0 && (u32)index < SPELL_COUNT)
        {
            BattleSpellHandler* handler = &D_3EC690[index];

            if (*handler != 0)
            {
                (this->**handler)();
            }
        }
    }
}

// TODO: the listed objects made in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

void BattleMagicScript::end()
{
    state.is_finished = 1;
    file_data = 0;
}

s32 BattleMagicScript::set_file(void* file, s32 is_borrowed)
{
    BattleIndexedData index;

    if (file == 0)
    {
        return 0;
    }

    this->file = (s32)file;
    set_indexed_data(&index, (BattleIndexedDataBlock*)file);

    if (battle_get_indexed_entry(&index, 0) == 0)
    {
        return 0;
    }

    file_data = (BattleIndexedDataBlock*)battle_get_indexed_entry(&index, 0);
    set_indexed_data((BattleIndexedData*)&data, file_data);
    s32 count;
    s32 found_count = 0;
    state.is_file_borrowed = is_borrowed;
    count = index.count;

    for (s32 i = 0; i < count; i++)
    {
        s32 key = get_indexed_entry_header(&index, i);

        if ((key & 0xFF00) == 0x7200)
        {
            clip_delays[found_count] = (float)(u32)(key & 0xFF);
            clips[found_count] = battle_get_indexed_entry(&index, i);
            s32 clip_end = battle_get_indexed_entry(&index, i + 1);
            clip_sizes[found_count] = clip_end - battle_get_indexed_entry(&index, i);
            found_count++;
        }
    }

    clip_count = found_count;
    return 1;
}

void BattleMagicScript::set_targets(s32 count, BattleActor** targets)
{
    if (count > TARGET_COUNT)
    {
        count = TARGET_COUNT;
    }

    BattleActor** target = this->targets;

    for (s32 i = 0; i < count; i++, target++, targets++)
    {
        *target = *targets;
    }

    target_count = count;
}

void BattleMagicScript::reset()
{
    step = 0;
    timer = 0.0f;
    step_count = 0;
    second_timer = 0.0f;
    shot_total = 0;
    step_delay = 0.0f;
    chain_bonus = 0;
    shot_interval = 0.0f;
    FieldVec4A end;
    FieldVec4A start;
    clear_vector((LibVector4*)&end);
    end.w = 1.0f;
    clear_vector((LibVector4*)&start);
    directions[0] = start;
    positions[0] = end;
    directions[1] = start;
    positions[1] = end;
    directions[2] = start;
    positions[2] = end;
    directions[3] = start;
    positions[3] = end;
    directions[4] = start;
    positions[4] = end;
    directions[5] = start;
    positions[5] = end;
    directions[6] = start;
    positions[6] = end;
    directions[7] = start;
    positions[7] = end;
    release_effects(1);
    file_data = 0;
    file = 0;
    sequencer = 0;

    for (s32 i = 0; i < CLIP_COUNT; i++)
    {
        clip_delays[i] = 0.0f;
        clips[i] = 0;
        clip_sizes[i] = 0;
    }

    clip_count = 0;
    clip = 0;
    caster = 0;
    target_count = 0;
    voice_sound = -1;

    BattleActor** target = targets;

    for (s32 i = 0; i < TARGET_COUNT; i++)
    {
        *target++ = 0;
    }

    spell = SPELL_NONE;
    voice_state = VOICE_IDLE;
    state.is_running = 0;
    state.is_caster_free = 0;
    state.is_reserved = 0;
    state.is_file_borrowed = 0;
    state.is_finished = 0;
    state.can_play_voice = 0;
    state.is_chained = 0;
    state.bit7 = 0;
}

void BattleMagicScript::release_effects(s32 deletes_effects)
{
    BattleMagicScriptEffect* entry = effects;
    BattleEffectManager* effect_manager = g_battle->app->effects;

    if (deletes_effects != 0)
    {
        for (s32 i = 0; i < EFFECT_COUNT; i++)
        {
            BattleEffect* effect = entry->effect;

            if (effect != 0)
            {
                s32 slot = entry->slot;

                if (slot == -2)
                {
                    if (effect != 0)
                    {
                        lib_object_detach_owner(effect);
                        effect->destroy();
                    }
                }
                else if (slot == -3)
                {
                    if (effect != 0)
                    {
                        lib_object_detach_owner(effect);
                        effect->destroy();
                    }
                }
                else if (slot != -1)
                {
                    effect_manager->remove(entry->pool, slot);
                }
                else
                {
                    operator delete(effect);
                    entry->effect = 0;
                }

                entry->effect = 0;
            }

            entry->slot = -1;
            entry->pool = 0;
            entry++;
        }

        return;
    }

    for (s32 i = 0; i < EFFECT_COUNT; i++)
    {
        entry->effect = 0;
        entry->slot = -1;
        entry->pool = 0;
        entry++;
    }
}

/** @brief Destroy the script with its effects, and its file unless it is borrowed. */
BattleMagicScript::~BattleMagicScript()
{
    release_effects(1);

    if (!state.is_file_borrowed)
    {
        if (file != 0)
        {
            free_debug_block(file, g_magic_kernel_cpp_name, 68);
            file = 0;
        }
    }
}

/** @brief Construct an empty spell script. */
BattleMagicScript::BattleMagicScript()
{
    data.block = 0;
    data.count = 0;
    release_effects(0);
    reset();
}
