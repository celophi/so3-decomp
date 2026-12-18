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
void FieldObject1573A0::release()
{
    delete this;
}

/**
 * @brief Report the list kind this object goes in.
 * @return Always 4.
 */
s32 FieldObject1573A0::get_default_list_kind()
{
    return 4;
}

FieldObject1573A0::~FieldObject1573A0()
{
}

/**
 * @brief Open the menu object on the camera controller and mark the hand-over as done.
 * @param arg Unused.
 */
void FieldObject1573A0::on_notify(void* arg)
{
    handed_over = 1;
    ResidentContext* context = g_field_context_ref->context;
    FieldMenuCamera* camera = reinterpret_cast<FieldMenuCamera*>(context->menu_camera);
    context->state_flags.menu_open = 1;
    FieldMenuOwner* menu = new (0) FieldMenuOwner(1, func_00254BD0(camera) | 0x800);

    if (menu)
    {
        camera->menu = menu;
        func_00261810((FieldObject261810*)camera->menu, static_cast<FieldCallback*>(camera), 0);
        camera->unk24 = 0;
        g_update_list->append_node(menu, -1);
    }
}

/** @brief Run the delay, then the press, clear, hand-over and finish states. */
void FieldObject1573A0::update()
{
    if (!delay_done)
    {
        if (delay > 0.0f)
        {
            delay -= g_frame_ticks;
        }
        else
        {
            reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader)->acquire_context_loader(source->unk874, 2);
            delay_done = 1;
        }
    }

    FieldDisplayScript* script = field_display();

    switch (state)
    {
    case 0:
        if (func_00217600((ResidentContextScript*)script, 0x1A) && !script->effects.transition
            && (((FieldInputWord*)g_field_context_ref->context->input)->held & g_field_context_ref->settings_record->walk_button))
        {
            timer = 25.0f;
            state = 1;
            delay = 5.0f;
            delay_done = 0;
            script->clear_field_requests(-1, 1);
            script->unk59d_2 = 0;
            script->destroy_attachments();
            func_0020F230(script, 0, 0, 0x80000000, 0, 0, 0, 20.0f, 0.0f, 0.0f);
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

                if (!object->has_id_flags(0x80000000) && object->object_id)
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
            g_field_context_ref->context->context_loaders->release_nodes();
            switch_music_track(reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds), unk24, 0, 0x78);
            resident_sound_stop_all(g_sound, 0);
            FieldClass15B860* next = new (0) FieldClass15B860(source->unk874);
            next->unk54 = this;
            g_update_list->append_node(next, -1);
            g_field_context_ref->context->state_flags.exit_pending = 0;
            state = 3;
        }

        break;
    case 3:
        if (delay_done && handed_over)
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
 * @brief Set the source and mark the field context as busy.
 * @param source Source object.
 */
void FieldObject1573A0::set_source(FieldObject1573A0Source* source)
{
    this->source = source;
    g_field_context_ref->context->exit_requested_by_button = 1;
}

/** @brief Start in state 0 with a five-tick delay, and mark the script as busy. */
FieldObject1573A0::FieldObject1573A0()
{
    state = 0;
    delay = 5.0f;
    handed_over = 0;
    delay_done = 1;
    FieldResidentFlags4* entry = field_resident_flags();
    s32 flags = entry->unk07;
    flags &= ~4;
    entry->unk07 = flags;
    reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->unk59d_2 = 1;
}
