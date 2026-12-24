#include "include_asm.h"
#include "clamp.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00213F40.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"

extern void* __vt__7LibLink;

extern u8 D_16CF78[];

extern u8 D_16D0B0[];

extern u8 D_16D0A0[];

void func_459DB0(void* object);

void func_459960(void* object);

void func_00216870(void* object)
{
}

void func_00216880(void* object)
{
}

s32 func_00216890(void* object)
{
    return 4;
}

void FieldEffect::release()
{
    lib_object_detach_owner(this);

    if (!released)
    {
        release_model_and_grid();
        resident_enqueue_object(g_resident_release_queues, this);
        released = 1;
    }
}

s32 func_00216910(void* object)
{
    return 300;
}

void FieldEffect::release_model_and_grid()
{
    if (image_model != 0)
    {
        lib_image_model_release(image_model);

        if (image_model != 0)
        {
            image_model->destroy();
            image_model = 0;
        }
    }

    if (particle_grid != 0 && particle_grid->borrowed == 0)
    {
        delete particle_grid;
        particle_grid = 0;
    }
}

void func_00216A20(void* object)
{
    func_459DB0((u8*)object + 0x5A4);
    func_459960(object);
}

void func_00216A50(FieldFlagMirrorAt20* object)
{
    object->unk20_2 = 0;
    object->unk20_0 = object->unk20_1;
}

void FieldEffect::clear_cells()
{
    if (particle_grid != 0)
    {
        particle_grid->get_live_cells()->clear();
    }
}

void FieldEffect::set_hidden(s32 hidden)
{
    if (image_model != 0)
    {
        if (hidden)
        {
            image_model->draw_flags |= LIB_DRAW_HIDDEN;
        }
        else
        {
            image_model->draw_flags = image_model->draw_flags & ~LIB_DRAW_HIDDEN;
        }
    }
}

s32 func_00216C30(void* object)
{
    return -1;
}

/** @brief Destroy the object. */
FieldParticleEffect::~FieldParticleEffect()
{
}

void func_00216CA0(void* object)
{
}

void func_00216CB0(void* object)
{
}

void* func_00216CC0(void* receiver)
{
    *(void**)receiver = &__vt__7LibLink;
    *(void**)receiver = D_16CF78;
    *(void**)receiver = D_16D0B0;
    *(void**)receiver = D_16D0A0;
    return receiver;
}

FieldGridSubElement::~FieldGridSubElement()
{
}

FieldGridBitset::~FieldGridBitset()
{
    if (!borrowed)
    {
        delete[] bits;
    }
}
