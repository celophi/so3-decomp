#include "overlays/1067-00/button_wait.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_restore.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_object.h"
#include "main/resident_data.h"
#include "main/sound.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_loader.h"

/** Partial resident entry 4 with the field's busy and menu flags. */
struct FieldResidentFlags4
{
    u8 unk00[7];
    u8 unk07;
    u8 unk08[0xA4];
    u8 unkac;
};

static inline FieldResidentFlags4* field_resident_flags()
{
    return (FieldResidentFlags4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
}

static inline FieldDisplayScript* field_display()
{
    return reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);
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
    FieldMenuCamera* camera = reinterpret_cast<FieldMenuCamera*>(context->menu_camera);
    context->state_flags.menu_open = 1;
    FieldMenuOwner* menu = new (0) FieldMenuOwner(FIELD_MENU_MAIN, get_menu_flags(camera) | 0x800);

    if (menu)
    {
        camera->menu = menu;
        field_set_menu_callback((FieldMenuCallbackView*)camera->menu, static_cast<FieldCallback*>(camera), 0);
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
            reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->acquire_context_loader(source->resource_index, 2);
            load_started = 1;
        }
    }

    FieldDisplayScript* script = field_display();

    switch (state)
    {
    case 0:
        if (test_script_flag((ResidentContextScript*)script, 0x1A) && !script->effects.transition
            && (((FieldInputWord*)g_field_context_ref->context->input)->held & g_field_context_ref->settings_record->walk_button))
        {
            timer = 25.0f;
            state = 1;
            load_delay = 5.0f;
            load_started = 0;
            script->stop_voices(-1, 1);
            script->unk59d_2 = 0;
            script->destroy_attachments();
            start_screen_transition(script, 0, 0, 0x80000000, 0, 0, 0, 20.0f, 0.0f, 0.0f);
            FieldScreenTransition* transition;
            (transition = field_display()->effects.transition)->depth = D_001B6694;
            transition->unkf0 = 10;
            FieldResidentFlags4* entry = field_resident_flags();
            entry->unk07 = (entry->unk07 & ~8) | 8;
            s32 flags = entry->unk07;
            flags &= ~4;
            entry->unk07 = flags;
            flags = entry->unkac;
            flags &= ~0x20;
            entry->unkac = flags;
            resident_sound_play(g_sound, 2, 0, 0, 0x7F, 0x40, 0);
            g_field_context_ref->context->state_flags.exit_pending = 1;
        }

        break;
    case 1:
        timer -= g_frame_ticks;

        if (timer <= 0.0f)
        {
            FieldListLinks* head = (FieldListLinks*)g_field_context_ref->context->object_manager;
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
            state = 2;
        }

        break;
    case 2:
        timer -= g_frame_ticks;

        if (timer <= 0.0f)
        {
            g_field_context_ref->context->controllers->release_nodes();
            switch_music_track(reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds), music_track, 0, 0x78);
            resident_sound_stop_all(g_sound, 0);
            FieldInventionInfoReturn* restore = new (0) FieldInventionInfoReturn(source->resource_index);
            restore->done_callback = this;
            g_update_list->append_node(restore, -1);
            g_field_context_ref->context->state_flags.exit_pending = 0;
            state = 3;
        }

        break;
    case 3:
        if (load_started && return_done)
        {
            timer = 2.0f;
            state = 4;
        }

        break;
    case 4:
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
 * @param source Field state FieldInventionInfoEnter kept.
 */
void FieldInventionInfoWait::set_source(FieldObject1573A0Source* source)
{
    this->source = source;
    g_field_context_ref->context->exit_requested_by_button = 1;
}

/** @brief Start in state 0 with a five-tick delay before the field's load, and mark the script as busy. */
FieldInventionInfoWait::FieldInventionInfoWait()
{
    state = 0;
    load_delay = 5.0f;
    return_done = 0;
    load_started = 1;
    FieldResidentFlags4* entry = field_resident_flags();
    s32 flags = entry->unk07;
    flags &= ~4;
    entry->unk07 = flags;
    reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->unk59d_2 = 1;
}
