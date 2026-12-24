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
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/scene.h"
#include "main/system.h"
#include "ee.h"
#include "main/main.h"
#include "main/heap.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "angle.h"
#include "overlays/lib/save_data.h"

/** @brief Clear the field context's pointer to this object, then destroy it. */
FieldBattleResourcePreloader::~FieldBattleResourcePreloader()
{
    ResidentContext* context = g_field_context_ref->context;

    if (this == context->battle_preloader)
    {
        context->battle_preloader = 0;
    }
}

/**
 * @brief Reset request slots, counts, and the completion callback.
 * Existing buffer addresses are cleared without freeing their storage.
 */
void FieldResourceLoader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldResourceRequest* record = &requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    completion_callback = 0;
    unk2f = 0;
    request_count = 0;
    current_request = 0;
}

/** @brief Forget the finished reads of the requests that have no buffer any more. */
void FieldBattleResourcePreloader::forget_unbuffered_reads()
{
    s32 index;

    for (index = 0; index < BATTLE_PRELOAD_REQUEST_COUNT; index++)
    {
        if (requests[index].buffer_base == 0)
        {
            requests[index].read_complete = 0;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021B180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021B290);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021B490);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021B940);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", set_resource_selection__28FieldBattleResourcePreloaderFiiUcScb);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021BC00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021BFC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021C200);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021C310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021C7B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021CA40);

#pragma push
#pragma inline_depth(5)
/**
 * @brief Release resources in every allocated request slot.
 */
void FieldSceneResourceLoader::release_requests_copy()
{
    for (s32 index = 0; index < request_capacity; index++)
    {
        requests[index].release_buffer();
    }
}
#pragma pop

void func_0021CBD0(void* object)
{
    FieldByteFlags34* state = (FieldByteFlags34*)object;
    state->unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021CBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021CCC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/battle_resource_preloader", func_0021CDA0);
