#include "include_asm.h"
#include "ee.h"
#include "vu0.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/heap_probe.h"
#include "main/resident_data.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/lights.h"
#include "overlays/1067-00/button_wait.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_restore.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/save_data.h"
#include "main/sound.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/text_transform.h"
#include "overlays/lib/scene.h"

extern const char g_invention_infomation_manager_cpp_name[];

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
    FieldMenuOwner* menu = new (152, g_invention_infomation_manager_cpp_name) FieldMenuOwner(FIELD_MENU_MAIN, get_menu_flags(camera) | 0x700);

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
    FieldDisplayScript* script = field_display();

    switch (state)
    {
    case INVENTION_WAIT_BUTTON:
        if (!test_script_flag(script, 0x1A))
        {
            break;
        }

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

        if (!script->effects.transition
            && (g_field_context_ref->context->input->pressed[0] & g_field_context_ref->settings_record->cancel_buttons))
        {
            timer = 25.0f;
            state = INVENTION_WAIT_CLEAR_OBJECTS;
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
            g_field_context_ref->context->script->stop_voices(-1, 1);
            FieldSoundList* sounds = g_field_context_ref->context->sounds;

            if (sounds->pending_music >= 0)
            {
                sounds->music_stopped = 0;
                sounds->fade_queued = 1;
                sounds->music_start_value = 60;
            }
            else
            {
                switch_music_track(sounds, -1, 60, 0);
            }

            FieldInventionInfoReturn* restore = new (123, g_invention_infomation_manager_cpp_name) FieldInventionInfoReturn(saved_state->resource_index);
            restore->done_callback = this;
            g_update_list->append_node(restore, -1);
            state = INVENTION_WAIT_RETURN;
        }

        break;
    case INVENTION_WAIT_RETURN:
        if (return_done)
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
    load_started = 0;
    g_field_context_ref->context->exit_requested_by_button = 1;
}

/** @brief Start in state 0 with a one-second delay before the field's load. */
FieldInventionInfoWait::FieldInventionInfoWait()
{
    state = INVENTION_WAIT_BUTTON;
    load_delay = 60.0f;
    return_done = 0;
    load_started = 0;
    FieldRuntimeValues* entry = field_resident_flags();
    s32 flags = entry->flags[3];
    flags &= ~4;
    entry->flags[3] = flags;
}
