#include "include_asm.h"
#include "overlays/1070-00/text_00234310.h"
#include "overlays/1070-00/text_002649B0.h"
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
#include "overlays/1067-00/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/attached_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"

s32 func_0026E770(void* object)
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_sound_commands_disc_notice", func_0026E8E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/script_sound_commands_disc_notice", func_0026EBF0);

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
