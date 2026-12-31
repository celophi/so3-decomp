#include "include_asm.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/actor_base.h"
#include "angle.h"
#include "ee.h"
#include "main/resident_data.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/transform.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_model.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/vector_load_vu0.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "main/archive.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/field_frame.h"
#include "main/object_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/light_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/white_breath.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "align.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_check_disc_cpp_name[];

/**
 * @brief Report this notice's default list kind.
 * @return Always 3.
 */
s32 FieldDiscNotice::get_default_list_kind()
{
    return 3;
}

FieldDiscNotice::~FieldDiscNotice()
{
}

/**
 * @brief Destroy an attachment's container and widgets, release its resource slot and reset its show delay to 15.
 * @param attachment Attachment to reset.
 */
static inline void release_attachment_widgets(FieldDiscNotice& attachment)
{
    if (attachment.container)
    {
        if (attachment.container)
        {
            static_cast<LibCallbackTransform&>(*attachment.container).destroy();
            attachment.container = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            attachment.panels[i] = 0;
            attachment.lines[i] = 0;
        }
    }

    if (attachment.resource_slot != -1)
    {
        lib_release_resource_slot(g_field_runtime, attachment.resource_slot);
        attachment.resource_slot = -1;
    }

    attachment.hidden = 0;
    attachment.unk34_3 = 0;
    attachment.show_delay = 15.0f;
}

/** @brief Release the widgets and resource slot, then detach and queue the object for release. */
void FieldDiscNotice::release()
{
    release_attachment_widgets(*this);
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Build an attachment's container (once), panel and a fresh text line.
 * @param index Panel and line index, 0 or 1.
 * @return Nonzero when the line was created.
 */
s32 FieldDiscNotice::build_notice(s32 index)
{
    if (resource_slot == -1)
    {
        return 0;
    }

    if (!container)
    {
        container = new (171, g_check_disc_cpp_name) LibContainer(1, 0.0f, 0.0f, 0, 0.0f, 0);

        if (!container)
        {
            debug_report_error(174, g_check_disc_cpp_name, 0xA127, 0, 0, 0, 0);
            return 0;
        }

        lib_queue_display_object(g_field_runtime, container);
    }

    if (!panels[index])
    {
        panels[index] = new (182, g_check_disc_cpp_name) LibPanel;

        if (!panels[index])
        {
            return 0;
        }

        switch (index)
        {
        case 0:
            if (!lib_panel_init_rectangle(panels[index], 0, 64.0f, 208.0f, 512.0f, 44.0f, 88.0f))
            {
                return 0;
            }

            break;
        case 1:
            if (!lib_panel_init_rectangle(panels[index], 0, 159.0f, 17.0f, 448.0f, 135.0f, 88.0f))
            {
                return 0;
            }

            break;
        }

        panels[index]->enabled = 1;
        lib_container_attach_widget(container, panels[index]);
    }

    if (lines[index])
    {
        lines[index]->destroy();
        lines[index] = 0;
    }

    lines[index] = new (197, g_check_disc_cpp_name) LibTextWidget;

    if (!lines[index])
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Make sure the attachment has a resource slot, loading the field's 'SYS' resource into a new one if not.
 * @param attachment Attachment to load for.
 * @return False when the field has no 'SYS' resource.
 */
static inline bool load_attachment_resource(FieldDiscNotice& attachment)
{
    if (attachment.resource_slot == -1)
    {
        u32 size = g_field_context_ref->context->archives->find_entry_size(0x535953, 0);

        if (!size)
        {
            return false;
        }

        attachment.resource_slot = lib_load_resource_slot(g_field_runtime, (void*)align_128(size));
    }

    return true;
}

/**
 * @brief Destroy an attachment's first line and panel.
 * @param attachment Attachment to clear.
 */
static inline void destroy_first_line(FieldDiscNotice& attachment)
{
    if (attachment.lines[0])
    {
        attachment.lines[0]->destroy();
        attachment.lines[0] = 0;
    }

    if (attachment.panels[0])
    {
        attachment.panels[0]->destroy();
        attachment.panels[0] = 0;
    }
}

/**
 * @brief Show or hide the notices: this build shows the two pausing notices while the second controller holds a
 * button, and the archive's flag brings up a third one that doesn't pause.
 */
void FieldDiscNotice::update_notices()
{
    if (hidden)
    {
        release_attachment_widgets(*this);
    }

    if (g_field_context_ref->context->script && g_field_context_ref->context->script->movie)
    {
        return;
    }

    if (!flag_notice_shown)
    {
        if (read_notice_shown)
        {
            if (!(g_field_context_ref->context->input->held[1] & 0x400))
            {
                destroy_first_line(*this);
                read_notice_shown = 0;
                g_field_context_ref->context->time_scale = saved_time_scale;
                field_update_time_step(g_field_context_ref->context, 0.0f);

                if (resource_slot != -1)
                {
                    lib_release_resource_slot(g_field_runtime, resource_slot);
                    resource_slot = -1;
                }

                show_delay = 15.0f;
            }
        }
        else if (g_field_context_ref->context->input->held[1] & 0x400)
        {
            if (show_delay > 0.0f)
            {
                show_delay -= g_frame_ticks;
            }
            else
            {
                if (load_attachment_resource(*this))
                {
                    if (!build_notice(0))
                    {
                        return;
                    }

                    if (!lines[0]->init_resource_rectangle(80.0f, 216.0f, 512.0f, 48.0f,
                                                                       resource_slot, 2, 0))
                    {
                        return;
                    }

                    lib_container_attach_widget(container, lines[0]);
                }

                read_notice_shown = 1;
                saved_time_scale = g_field_context_ref->context->time_scale;
                g_field_context_ref->context->time_scale = 0.0f;
                field_update_time_step(g_field_context_ref->context, 0.0f);
                return;
            }
        }
    }

    if (flag_notice_shown)
    {
        if (!(g_field_context_ref->context->input->held[1] & 0x100))
        {
            destroy_first_line(*this);
            flag_notice_shown = 0;
            g_field_context_ref->context->time_scale = saved_time_scale;
            field_update_time_step(g_field_context_ref->context, 0.0f);

            if (resource_slot != -1)
            {
                lib_release_resource_slot(g_field_runtime, resource_slot);
                resource_slot = -1;
            }

            show_delay = 15.0f;
        }

        return;
    }

    if ((g_field_context_ref->context->input->held[1] & 0x100) && !suppressed)
    {
        if (show_delay > 0.0f)
        {
            show_delay -= g_frame_ticks;
        }
        else
        {
            if (load_attachment_resource(*this))
            {
                if (!build_notice(0))
                {
                    return;
                }

                if (!lines[0]->init_resource_rectangle(80.0f, 216.0f, 512.0f, 48.0f, resource_slot,
                                                                   3, 0))
                {
                    return;
                }

                lib_container_attach_widget(container, lines[0]);
            }

            if (!read_notice_shown)
            {
                saved_time_scale = g_field_context_ref->context->time_scale;
            }

            g_field_context_ref->context->time_scale = 0.0f;
            field_update_time_step(g_field_context_ref->context, 0.0f);
            flag_notice_shown = 1;
            read_notice_shown = 0;

            return;
        }
    }

    if (resident_archive_get_flag_cc(g_resource_archive))
    {
        unk34_2 = 1;
    }

    if (unk34_2 && !unk34_3 && !suppressed)
    {
        if (show_delay > 0.0f)
        {
            show_delay -= g_frame_ticks;
        }
        else
        {
            if (load_attachment_resource(*this))
            {
                if (!build_notice(1))
                {
                    return;
                }

                if (!lines[1]->init_resource_rectangle(171.0f, 29.0f, 456.0f, 443.0f, resource_slot, 29, 0))
                {
                    return;
                }

                lib_container_attach_widget(container, lines[1]);
                unk34_3 = 1;
                resident_sound_play(g_sound, 8, 0, 0, 0x7F, 0x40, 0);
            }

            // TODO: This return is redundant, but only with it does the game's last branch to the exit come out.
            return;
        }
    }
}

/** @brief Start with no container, widgets or resource slot, clear state bits and reset the show delay to 15. */
FieldDiscNotice::FieldDiscNotice()
{
    container = 0;

    for (s32 i = 0; i < 2; i++)
    {
        panels[i] = 0;
        lines[i] = 0;
    }

    resource_slot = -1;
    read_notice_shown = 0;
    flag_notice_shown = 0;
    unk34_2 = 0;
    unk34_3 = 0;
    hidden = 0;
    suppressed = 0;
    show_delay = 15.0f;
}
