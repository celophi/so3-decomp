#include "overlays/1067-00/invention_info_manager.h"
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

#define INVENTION_INFO_LOAD_DELAY 5.0f
#define INVENTION_INFO_FADE_OUT_TICKS 20.0f
#define INVENTION_INFO_CLEAR_DELAY 25.0f
#define INVENTION_INFO_STEP_DELAY 2.0f
#define INVENTION_INFO_MUSIC_FADE_IN_FRAMES 120
#define INVENTION_INFO_CANCEL_SOUND 2
#define OPAQUE_BLACK 0x80000000
#define LAST_DRAW_BUCKET 10

/**
 * @brief Get the field's display script.
 * @return The script.
 */
static inline FieldDisplayScript* field_display()
{
    return g_field_context_ref->context->script;
}

/** @brief Delete the object through its virtual destructor. */
void FieldInventionInfoManager::release()
{
    delete this;
}

/**
 * @brief Report the list kind this object goes in.
 * @return Always 4.
 */
s32 FieldInventionInfoManager::get_default_list_kind()
{
    return 4;
}

FieldInventionInfoManager::~FieldInventionInfoManager()
{
}

/**
 * @brief Reopen the main menu on its Invention Info row once the field is back.
 * @param arg Unused.
 */
void FieldInventionInfoManager::on_notify(void* arg)
{
    return_done = 1;
    ResidentContext* context = g_field_context_ref->context;
    FieldMenuCamera* camera = context->menu_camera;
    context->state_flags.menu_open = 1;
    FieldMenuOwner* menu = new (0) FieldMenuOwner(
        FIELD_MENU_MAIN, get_menu_flags(camera) | (MAIN_MENU_INVENTION_INFO << FIELD_MENU_START_ROW_SHIFT));

    if (menu)
    {
        camera->menu = menu;
        camera->menu->set_result_callback(camera, 0);
        camera->fade_timer = 0.0f;
        g_update_list->append_node(menu, LibUpdateList::DEFAULT_NODE_KIND);
    }
}

/** @brief Load the field to go back to once the load delay is over. */
inline void FieldInventionInfoManager::load_field()
{
    if (!load_started)
    {
        if (load_delay > 0.0f)
        {
            load_delay -= g_frame_ticks;
        }
        else
        {
            g_field_context_ref->context->loader->acquire_context_loader(saved_state->resource_index, PLAYER_FILE_NEVER);
            load_started = 1;
        }
    }
}

/**
 * @brief Fade the scene out and tell its script that the player left.
 * @param script The field's display script.
 */
inline void FieldInventionInfoManager::start_leaving(FieldDisplayScript* script)
{
    timer = INVENTION_INFO_CLEAR_DELAY;
    state = INVENTION_INFO_CLEAR_SCENE;
    load_delay = INVENTION_INFO_LOAD_DELAY;
    load_started = 0;
    script->stop_voices(-1, 1);
    script->invention_info_open = 0;
    script->destroy_attachments();
    start_screen_transition(script, 0, 0, OPAQUE_BLACK, 0, 0, 0, INVENTION_INFO_FADE_OUT_TICKS, 0.0f, 0.0f);
    // TODO: I'd rather set the pointer on its own line, but the assignment only matches inside the member access.
    FieldColorTransition* transition;
    (transition = field_display()->effects.transition)->depth = g_screen_overlay_depth;
    transition->draw_bucket_default = LAST_DRAW_BUCKET;
    FieldRuntimeValues* values = field_name_section();
    set_script_flag(values, INVENTION_INFO_FLAG_LEFT, true);
    set_script_flag(values, INVENTION_INFO_FLAG_CAN_LEAVE, false);
    set_script_flag(values, INVENTION_INFO_FLAG_SHOWING, false);
    resident_sound_play(g_sound, INVENTION_INFO_CANCEL_SOUND, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
    g_field_context_ref->context->state_flags.exit_pending = 1;
}

/** @brief Release the scene's controllers, change the music back and start the object that restores the field. */
inline void FieldInventionInfoManager::start_return()
{
    g_field_context_ref->context->controllers->release_nodes();
    switch_music_track(g_field_context_ref->context->sounds, music_track, 0, INVENTION_INFO_MUSIC_FADE_IN_FRAMES);
    resident_sound_stop_all(g_sound, 0);
    FieldInventionInfoReturn* restore = new (0) FieldInventionInfoReturn(saved_state->resource_index);
    restore->done_callback = this;
    g_update_list->append_node(restore, LibUpdateList::DEFAULT_NODE_KIND);
    g_field_context_ref->context->state_flags.exit_pending = 0;
}

/** @brief Show the scene until the player cancels, then clear it, bring the field back and finish. */
void FieldInventionInfoManager::update()
{
    load_field();

    FieldDisplayScript* script = field_display();

    switch (state)
    {
    case INVENTION_INFO_SHOW_SCENE:
        if (test_script_flag(script, INVENTION_INFO_FLAG_CAN_LEAVE) && !script->effects.transition
            && (g_field_context_ref->context->input->pressed[0] & g_field_context_ref->settings_record->cancel_buttons))
        {
            start_leaving(script);
        }

        break;
    case INVENTION_INFO_CLEAR_SCENE:
        timer -= g_frame_ticks;

        if (timer <= 0.0f)
        {
            FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
            FieldObject* object;
            FieldListLinks* current = head->next;

            for (;;)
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

            timer = INVENTION_INFO_STEP_DELAY;
            state = INVENTION_INFO_START_RETURN;
        }

        break;
    case INVENTION_INFO_START_RETURN:
        timer -= g_frame_ticks;

        if (timer <= 0.0f)
        {
            start_return();
            state = INVENTION_INFO_WAIT_FOR_FIELD;
        }

        break;
    case INVENTION_INFO_WAIT_FOR_FIELD:
        if (load_started && return_done)
        {
            timer = INVENTION_INFO_STEP_DELAY;
            state = INVENTION_INFO_FINISH;
        }

        break;
    case INVENTION_INFO_FINISH:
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
 * @brief Set the field state to go back to, and stop the field from preloading the next map.
 * @param saved_state Field state FieldInventionInfoEnter kept.
 */
void FieldInventionInfoManager::set_saved_state(FieldSavedState* saved_state)
{
    this->saved_state = saved_state;
    g_field_context_ref->context->map_preload_disabled = 1;
}

/** @brief Start with the scene showing and the player not yet allowed to leave. */
FieldInventionInfoManager::FieldInventionInfoManager()
{
    state = INVENTION_INFO_SHOW_SCENE;
    load_delay = INVENTION_INFO_LOAD_DELAY;
    return_done = 0;
    // Nothing to load until the player leaves.
    load_started = 1;
    set_script_flag(field_name_section(), INVENTION_INFO_FLAG_CAN_LEAVE, false);
    g_field_context_ref->context->script->invention_info_open = 1;
}
