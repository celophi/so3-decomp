#include "overlays/1067-00/button_wait.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_restore.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "overlays/lib/save_data.h"
#include "main/sound.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/field_runtime.h"

/** Steps of FieldInventionInfoWait::update. */
enum
{
    INVENTION_WAIT_BUTTON = 0,
    INVENTION_WAIT_CLEAR_OBJECTS = 1,
    INVENTION_WAIT_HAND_OVER = 2,
    INVENTION_WAIT_RETURN = 3,
    INVENTION_WAIT_FINISH = 4
};

/** Partial resident entry 4 with the field's busy and menu flags. */
static inline FieldRuntimeValues* field_resident_flags()
{
    return (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);
}

/**
 * @brief Get the field's display script.
 * @return The script.
 */
static inline FieldDisplayScript* field_display()
{
    return g_field_context_ref->context->script;
}

/** @brief Delete the object through its virtual destructor. */
void FieldInventionInfoWait::release()
{
    delete this;
}

/**
 * @brief Report the list kind this object goes in.
 * @return Always 4.
 */
s32 FieldInventionInfoWait::get_default_list_kind()
{
    return 4;
}

FieldInventionInfoWait::~FieldInventionInfoWait()
{
}

/**
 * @brief Reopen the main menu once the field is back, and mark the return as done.
 * @param arg Unused.
 */
void FieldInventionInfoWait::on_notify(void* arg)
{
    return_done = 1;
    ResidentContext* context = g_field_context_ref->context;
    FieldMenuCamera* camera = context->menu_camera;
    context->state_flags.menu_open = 1;
    FieldMenuOwner* menu = new (0) FieldMenuOwner(FIELD_MENU_MAIN, get_menu_flags(camera) | 0x800);

    if (menu)
    {
        camera->menu = menu;
        camera->menu->set_result_callback(static_cast<FieldCallback*>(camera), 0);
        camera->fade_timer = 0;
        g_update_list->append_node(menu, -1);
    }
}

/**
 * @brief Start loading the field to go back to once the delay ends; on a button press fade out, clear the scene's
 * objects and hand over to a FieldInventionInfoReturn, then finish once the field is back.
 */
void FieldInventionInfoWait::update()
{
    if (!load_started)
    {
        if (load_delay > 0.0f)
        {
            load_delay -= g_frame_ticks;
        }
        else
        {
            g_field_context_ref->context->loader->acquire_context_loader(saved_state->resource_index, 2);
            load_started = 1;
        }
    }

    FieldDisplayScript* script = field_display();

    switch (state)
    {
    case INVENTION_WAIT_BUTTON:
        if (test_script_flag(script, 0x1A) && !script->effects.transition
            && (g_field_context_ref->context->input->pressed[0] & g_field_context_ref->settings_record->cancel_buttons))
        {
            timer = 25.0f;
            state = INVENTION_WAIT_CLEAR_OBJECTS;
            load_delay = 5.0f;
            load_started = 0;
            script->stop_voices(-1, 1);
            script->invention_info_open = 0;
            script->destroy_attachments();
            start_screen_transition(script, 0, 0, 0x80000000, 0, 0, 0, 20.0f, 0.0f, 0.0f);
            FieldColorTransition* transition;
            (transition = field_display()->effects.transition)->depth = g_screen_overlay_depth;
            transition->draw_bucket_default = 10;
            FieldRuntimeValues* entry = field_resident_flags();
            entry->flags[3] = (entry->flags[3] & ~8) | 8;
            s32 flags = entry->flags[3];
            flags &= ~4;
            entry->flags[3] = flags;
            flags = entry->flags[0xA8];
            flags &= ~0x20;
            entry->flags[0xA8] = flags;
            resident_sound_play(g_sound, 2, 0, 0, 0x7F, 0x40, 0);
            g_field_context_ref->context->state_flags.exit_pending = 1;
        }

        break;
    case INVENTION_WAIT_CLEAR_OBJECTS:
        timer -= g_frame_ticks;

        if (timer <= 0.0f)
        {
            FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
            FieldObject* object;
            FieldListLinks* current = head->next;

            while (true)
            {
                if (!current)
                {
                    break;
                }

                object = static_cast<FieldObject*>(current);

                if (head == current)
                {
                    break;
                }

                current = current->next;

                if (!object->has_id_flags(FIELD_OBJECT_ID_SUSPENDED) && object->object_id)
                {
                    lib_object_detach_owner(object);
                    object->release();
                }
            }

            timer = 2.0f;
            state = INVENTION_WAIT_HAND_OVER;
        }

        break;
    case INVENTION_WAIT_HAND_OVER:
        timer -= g_frame_ticks;

        if (timer <= 0.0f)
        {
            g_field_context_ref->context->controllers->release_nodes();
            switch_music_track(g_field_context_ref->context->sounds, music_track, 0, 0x78);
            resident_sound_stop_all(g_sound, 0);
            FieldInventionInfoReturn* restore = new (0) FieldInventionInfoReturn(saved_state->resource_index);
            restore->done_callback = this;
            g_update_list->append_node(restore, -1);
            g_field_context_ref->context->state_flags.exit_pending = 0;
            state = INVENTION_WAIT_RETURN;
        }

        break;
    case INVENTION_WAIT_RETURN:
        if (load_started && return_done)
        {
            timer = 2.0f;
            state = INVENTION_WAIT_FINISH;
        }

        break;
    case INVENTION_WAIT_FINISH:
        timer -= g_frame_ticks;

        if (timer <= 0.0f)
        {
            lib_object_detach_owner(this);
            release();
        }

        break;
    }
}

/**
 * @brief Set the kept field state to go back to, and mark the exit as requested by a button.
 * @param saved_state Field state FieldInventionInfoEnter kept.
 */
void FieldInventionInfoWait::set_saved_state(FieldSavedState* saved_state)
{
    this->saved_state = saved_state;
    g_field_context_ref->context->exit_requested_by_button = 1;
}

/** @brief Start in state 0 with a five-tick delay before the field's load, and mark the script as busy. */
FieldInventionInfoWait::FieldInventionInfoWait()
{
    state = INVENTION_WAIT_BUTTON;
    load_delay = 5.0f;
    return_done = 0;
    load_started = 1;
    FieldRuntimeValues* entry = field_resident_flags();
    s32 flags = entry->flags[3];
    flags &= ~4;
    entry->flags[3] = flags;
    g_field_context_ref->context->script->invention_info_open = 1;
}
