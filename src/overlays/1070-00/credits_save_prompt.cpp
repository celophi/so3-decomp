#include "include_asm.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/memory_card.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/system_settings.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/input.h"
#include "overlays/1067-00/field_duration.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/MapManager.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/BattleSwitcher.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/ChessManager.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "main/archive.h"
#include "main/resource_queue.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/CharacterManager.h"

extern const char g_check_save_data_and_inherit_cpp_name[];

/** @brief Destroy the object. */
FieldSavePrompt::~FieldSavePrompt()
{
}

/**
 * @brief Set or clear one packed flag in the resident runtime values.
 * @param index Flag index.
 * @param value New flag state; any nonzero value sets it.
 */
static inline void set_runtime_flag(s32 index, u32 value)
{
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
    values->flags[index / 8] = (values->flags[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
}

static const s32 SAVE_PROMPT_FLAG_RECORD_CANCELLED = 0x83E;

/** Script variables the save prompt shares with its script packets. */
enum
{
    SAVE_PROMPT_VAR_DONE = 0,
    SAVE_PROMPT_VAR_ANSWER = 27,
    SAVE_PROMPT_VAR_RUNNING = 29
};

/** Steps of FieldSavePrompt::update. */
enum
{
    SAVE_PROMPT_START_CHECK = 0,
    SAVE_PROMPT_CHECK_CARDS = 1,
    SAVE_PROMPT_ASK = 2,
    SAVE_PROMPT_ANSWER = 3,
    SAVE_PROMPT_RETRY_ANSWER = 4,
    SAVE_PROMPT_ASK_RETRY = 0x7D,
    SAVE_PROMPT_MENU = 0x7E,
    SAVE_PROMPT_END = 0x7F
};

/** @brief Run the memory card check, then the script packets chosen by the script's answer variable. */
void FieldSavePrompt::update()
{
    ResidentContext* context = g_field_context_ref->context;
    FieldScript* script = context->script;
    FieldScriptRecord* record;

    switch (step)
    {
    case SAVE_PROMPT_START_CHECK:
        if (card_task == 0)
        {
            card_task = new (37, g_check_save_data_and_inherit_cpp_name) FieldSaveLoadTask;
        }

        if (card_task != 0 && static_cast<FieldSaveLoadTask*>(card_task)->create_card_objects(0))
        {
            g_update_list->append_node(card_task, -1);
            step = SAVE_PROMPT_CHECK_CARDS;
        }

        break;

    case SAVE_PROMPT_CHECK_CARDS:
        if (static_cast<FieldSaveLoadTask*>(card_task)->is_finished())
        {
            s32 first = static_cast<FieldSaveLoadTask*>(card_task)->get_slot_result(0);
            s32 second = static_cast<FieldSaveLoadTask*>(card_task)->get_slot_result(1);

            if (first > 0 || second > 0)
            {
                step = SAVE_PROMPT_ASK;
            }
            else
            {
                step = SAVE_PROMPT_END;
            }
        }

        break;

    case SAVE_PROMPT_ASK:
        record = script->find_resource_record(0);

        if (record != 0)
        {
            script->select_packet(record->offset, record->packet);
        }

        script->variables[SAVE_PROMPT_VAR_RUNNING] = 1;
        step = SAVE_PROMPT_ANSWER;
        break;
    case SAVE_PROMPT_ANSWER:
        if (script->variables[SAVE_PROMPT_VAR_RUNNING] == 0)
        {
            switch (script->variables[SAVE_PROMPT_VAR_ANSWER])
            {
            case 1:
                set_runtime_flag(SAVE_PROMPT_FLAG_RECORD_CANCELLED, 0);

                if (card_task != 0)
                {
                    lib_object_detach_owner(card_task);
                    card_task->release();
                    card_task = 0;
                }

                open_field_menu(g_field_context_ref->context->menu_camera, FIELD_MENU_CARD,
                                FIELD_MENU_CARD_LOAD | FIELD_MENU_CARD_RECORD_ONLY, 0.0f);
                step = SAVE_PROMPT_MENU;
                break;
            case 2:
                step = SAVE_PROMPT_ASK_RETRY;
                break;
            }
        }

        break;

    case SAVE_PROMPT_RETRY_ANSWER:
        if (script->variables[SAVE_PROMPT_VAR_RUNNING] == 0)
        {
            if (script->variables[SAVE_PROMPT_VAR_ANSWER] == 2)
            {
                step = SAVE_PROMPT_END;
            }
            else
            {
                step = SAVE_PROMPT_ASK;
            }
        }

        break;

    case SAVE_PROMPT_ASK_RETRY:
        record = script->find_resource_record(1);

        if (record != 0)
        {
            script->select_packet(record->offset, record->packet);
        }

        script->variables[SAVE_PROMPT_VAR_RUNNING] = 1;
        step = SAVE_PROMPT_RETRY_ANSWER;
        break;
    case SAVE_PROMPT_MENU:
        if (!context->state_flags.menu_open)
        {
            if (test_script_flag(context->script, SAVE_PROMPT_FLAG_RECORD_CANCELLED))
            {
                step = SAVE_PROMPT_ASK_RETRY;
            }
            else
            {
                step = SAVE_PROMPT_END;
            }
        }

        break;

    case SAVE_PROMPT_END:
        script->variables[SAVE_PROMPT_VAR_DONE] = 1;
        lib_object_detach_owner(this);
        release();
        break;
    }
}

/** @brief Detach and release the card task, then delete this object. */
void FieldSavePrompt::release()
{
    if (card_task != 0)
    {
        lib_object_detach_owner(card_task);
        card_task->release();
        card_task = 0;
    }

    delete this;
}

/** @brief Clear the card task and the step, and script variable 0. */
FieldSavePrompt::FieldSavePrompt()
{
    step = 0;
    card_task = 0;
    g_field_context_ref->context->script->variables[0] = 0;
}
