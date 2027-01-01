#include "overlays/3454-00/battle_magic_manager.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_records.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/battle_data_read_manager.h"
#include "overlays/3454-00/system/Init.h"

extern s16 g_magic_file_ids[];

/** Settings of one spell as the common battle file stores them. */
struct BattleMagicSettingsEntry
{
    s16 sound;
    s16 knockback_forward;
    s16 knockback_up;
    u8 is_support;
};

void BattleMagicManager::update()
{
    for (s32 slot = 0; slot < SLOT_COUNT; slot++)
    {
        BattleMagicScript* script = scripts[slot];
        s32 slot_state = slot_states[slot];

        switch (slot_state)
        {
        case SLOT_FREE:
            break;
        case SLOT_READING:
            if (g_battle->status->phase == 4 && file_reader->get_request_state(read_requests[slot]) == 0)
            {
                void* file = (void*)file_reader->take_data(read_requests[slot]);

                if (file != 0)
                {
                    if (script->set_file(file, 0) != 0)
                    {
                        slot_states[slot]++;
                    }
                    else
                    {
                        script->state.is_reserved = 0;
                        slot_states[slot] = SLOT_FREE;
                    }
                }
                else
                {
                    script->state.is_reserved = 0;
                    slot_states[slot] = SLOT_FREE;
                }
            }

            break;
        case SLOT_READY:
            break;
        case SLOT_RUNNING:
            if (script->state.is_caster_free)
            {
                slot_states[slot] = slot_state + 1;
            }

            break;
        case SLOT_FINISHED:
            break;
        }
    }
}

void BattleMagicManager::release_slot(s32 slot)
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

s32 BattleMagicManager::is_slot_finished(s32 slot)
{
    return slot_states[slot] == SLOT_FINISHED;
}

/**
 * @brief Test whether 0x60000 bytes can be allocated from the battle heap.
 * @return True if there is enough memory.
 */
static inline bool has_room()
{
    ResidentHeap* heap = g_battle->app->packet_heap;

    if (heap != 0)
    {
        s32 block = (s32)resident_heap_allocate(heap, 0x60000);

        if (block != 0)
        {
            resident_heap_release((void*)block);
        }
        else
        {
            return false;
        }
    }
    else
    {
        s32 block = malloc_guess(0x60000);

        if (block != 0)
        {
            free((void*)block);
        }
        else
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Find the first free slot.
 * @param scripts Scripts of the slots.
 * @return Slot number, or -1 if all are used.
 */
static inline s32 find_free_slot(BattleMagicScript** scripts)
{
    for (s32 i = 0; i < BattleMagicManager::SLOT_COUNT; i++, scripts++)
    {
        BattleMagicScript* script = *scripts;

        if (!script->state.is_reserved && !script->state.is_running && script->file == 0)
        {
            return i;
        }
    }

    return -1;
}

s32 BattleMagicManager::start(s32 spell, BattleActor* caster, BattleActor** targets, s32 target_count, void* file, s32 unused)
{
    if (!has_room())
    {
        return -1;
    }

    s32 slot = find_free_slot(scripts);

    if (slot == -1)
    {
        return -1;
    }

    if (owner == 0)
    {
        return -1;
    }

    if (file == 0)
    {
        return -1;
    }

    BattleMagicScript* script = scripts[slot];
    script->reset();
    script->state.is_reserved = 1;
    script->state.is_chained = 1;

    if (script->set_file(file, 1) == 0)
    {
        return -1;
    }

    script->spell = spell;
    slot_states[slot] = SLOT_RUNNING;
    slot_spells[slot] = spell;
    script->caster = caster;
    script->set_targets(target_count, targets);
    script->state.can_play_voice = 1;
    script->state.is_running = 1;

    if (spell == SPELL_METEOR_SWARM)
    {
        BattleCamera* camera = g_battle->app->camera;
        camera->set_camera_mode(0x11, 0);
        camera->mode_time_left = 540.0f;
        camera->swing_distance = 4000.0f;
    }

    return slot;
}

s32 BattleMagicManager::start_on_target(s32 spell, BattleActor* caster, BattleActor* target, void* file, s32 unused)
{
    return start(spell, caster, &target, 1, file, unused);
}

s32 BattleMagicManager::queue_file(BattleActor* caster, s32 spell)
{
    if (!has_room())
    {
        return -1;
    }

    s32 slot = find_free_slot(scripts);

    if (slot == -1)
    {
        return -1;
    }

    if (owner == 0)
    {
        return -1;
    }

    if (g_battle->status->phase != 4)
    {
        return -1;
    }

    const BattleMagicFilePart* parts = file_parts[spell - 1];
    const s32* part_voice = &parts->voice_id;
    s32 count = part_counts[spell - 1];
    s32 voice_id = caster->voice_id;
    u32 offset;
    s32 size;
    s32 i;

    for (i = 0; i < count; i++, part_voice += 2)
    {
        if (voice_id == *part_voice)
        {
            offset = parts[i].offset;
            size = parts[i + 1].offset - offset;
            break;
        }
    }

    if (i >= count)
    {
        size = parts[1].offset - parts[0].offset;
        offset = 0;
    }

    s32 request = file_reader->queue_request(g_magic_file_ids[spell], 0, 1, 1, size, offset >> 11, 0x34BC0, 1);

    if (request == -1)
    {
        return -1;
    }

    BattleMagicScript* script = scripts[slot];
    script->reset();
    script->state.is_reserved = 1;
    script->spell = spell;
    script->state.is_chained = 0;
    read_requests[slot] = request;
    slot_states[slot] = SLOT_READING;
    slot_spells[slot] = spell;
    return slot;
}

/**
 * @brief Store the table with the parts of one spell file.
 * @param index Spell, starting at 0.
 * @param table Table entry of the common file; its last part only marks the end.
 */
void BattleMagicManager::set_file_table(s32 index, BattleDataFile* table)
{
    part_counts[index] = table->unk06 - 1;
    file_parts[index] = (const BattleMagicFilePart*)&table->unk08;
}

s32 BattleMagicManager::read_settings(s32 spell, BattleMagicSettings* settings)
{
    BattleIndexedData file;

    if (spell <= SPELL_NONE || spell > SPELL_COUNT)
    {
        return 0;
    }

    set_indexed_data(&file, (BattleIndexedDataBlock*)g_battle->status->common_file);
    BattleMagicSettingsEntry* entry = (BattleMagicSettingsEntry*)battle_get_indexed_entry(&file, 14) + (spell - 1);
    settings->sound = entry->sound;
    settings->knockback_forward = entry->knockback_forward;
    settings->knockback_up = entry->knockback_up;
    settings->is_support = entry->is_support;
    return 1;
}

s32 BattleMagicManager::are_scripts_idle()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        u8 voice_state = scripts[i]->voice_state;

        if (voice_state != BattleMagicScript::VOICE_IDLE && voice_state != BattleMagicScript::VOICE_DONE)
        {
            return 0;
        }
    }

    return 1;
}

/** @brief Delete the magic scripts. */
BattleMagicManager::~BattleMagicManager()
{
    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        BattleMagicScript* script = scripts[i];

        if (script != 0)
        {
            lib_object_detach_owner(script);
            scripts[i]->destroy();
            scripts[i] = 0;
        }
    }
}

/**
 * @brief Start without magic.
 * @param file_reader Reader that loads the magic files.
 */
BattleMagicManager::BattleMagicManager(BattleDataReadManager* file_reader)
{
    this->file_reader = file_reader;

    for (s32 i = 0; i < SLOT_COUNT; i++)
    {
        scripts[i] = new (0) BattleMagicScript;
        slot_states[i] = SLOT_FREE;
        slot_spells[i] = SPELL_NONE;
        read_requests[i] = 0;
        g_update_list->append_node(scripts[i], -1);
    }

    FlushCache(0);
}
