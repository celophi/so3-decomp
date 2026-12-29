#include "include_asm.h"
#include "overlays/1067-00/movie_player.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/script_list_window.h"
#include "overlays/1067-00/retained_resource_loader.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "main/resident_data.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation_channels.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/actor_commands.h"
#include "overlays/1067-00/light_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/track_actor.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/light_random.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/script_actor_commands.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/release_rings.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/lib/transform_vu0.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/lod_controller.h"
#include "overlays/1067-00/record_selection.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "main/system.h"
#include "main/utility.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/map_effects.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/input_state.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "ee.h"
#include "overlays/lib/renderer.h"
#include "main/sound_stream.h"
#include "overlays/lib/save_data.h"
#include "main/entry_table.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/lights.h"
#include "overlays/1070-00/debug_build.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/1067-00/text_transform.h"
#include "overlays/1067-00/button_wait.h"

extern const char g_battle_camp_init_cpp_name[];

/** 0x5C-byte zeroed record stored in the resident entry table under RESIDENT_ENTRY_BATTLE_MENU_POSITIONS, which lib frees again. */
struct FieldBlockEntry
{
    u8 unk00[0x5C];
};

/**
 * @brief Allocate a zeroed record and store it in the resident entry table.
 * @return The entry table's store result.
 */
u32 create_field_block_entry()
{
    FieldBlockEntry* entry = ::new (17, g_battle_camp_init_cpp_name) FieldBlockEntry;
    memset(entry, 0, sizeof(FieldBlockEntry));
    return resident_store_entry(resident_get_entry_table(resident_get_system()), entry, RESIDENT_ENTRY_BATTLE_MENU_POSITIONS);
}

/** @brief Destroy the context loader. */
inline FieldContextResourceLoader::~FieldContextResourceLoader()
{
}

/** @brief Destroy the invention info loader. */
FieldInventionInfoLoader::~FieldInventionInfoLoader()
{
}

/**
 * @brief Release request buffers and delay the next read when cleanup found a buffer.
 * @return The inherited request-release result.
 */
s32 FieldContextResourceLoader::poll_request_release()
{
    s32 result = FieldSceneResourceLoader::poll_request_release();

    if (result == 1)
    {
        start_delay = 10;
    }

    return result;
}

/**
 * @brief Mark the field context busy once, then start reads only while the field is idle.
 * @param cancel_request One requests cancellation; zero advances loading.
 */
void FieldInventionInfoLoader::update_requests(s32 cancel_request)
{
    if (!paused_preload)
    {
        g_field_context_ref->context->loader->preload_paused = 1;
        paused_preload = 1;
    }

    switch (request_state)
    {
    case FIELD_REQUEST_IDLE:
    {
        if (cancel_request)
        {
            break;
        }

        if (!(g_field_context_ref->context->sounds->music_delay <= 0.0f))
        {
            break;
        }

        if (g_resource_archive->read_busy || resident_update_resource_queue(g_resource_queue))
        {
            break;
        }

        for (; current_request < request_count; current_request++)
        {
            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        lib_settle_c_heap();
        FlushCache(0);
        void* buffer = lib_allocate_highest(requests[current_request].byte_capacity + 0x80, 0);
        FieldSceneResourceRequest* record = &requests[current_request];
        record->buffer_base = (u32)buffer;
        record->borrows_buffer = 0;
        start_current_read();
        break;
    }

    case 2:
        request_state = FIELD_REQUEST_COMPLETE;
        break;
    default:
        FieldSceneResourceLoader::update_requests(cancel_request);
        break;
    case FIELD_REQUEST_COMPLETE:
        break;
    }
}

extern const char g_read_file_adr_format_5[];
extern const char g_read_data_text_5[];
extern const char g_read_data_destruction_text_17[];
extern const char g_read_data_destruction_text_18[];
extern const char g_read_data_destruction_text_19[];
extern const char g_read_data_destruction_text_20[];

#define FIELD_LOADER_READ_MESSAGE g_read_file_adr_format_5
#define FIELD_LOADER_WATCH_NAME g_read_data_text_5
#define FIELD_LOADER_RECLAIMED_MESSAGE g_read_data_destruction_text_17
#define FIELD_LOADER_REMOVED_MESSAGE g_read_data_destruction_text_18
#define FIELD_LOADER_RELEASED_MESSAGE g_read_data_destruction_text_19
#define FIELD_LOADER_DELETED_MESSAGE g_read_data_destruction_text_20
#define FIELD_LOADER FieldSceneResourceLoader
#define FIELD_LOADER_REQUEST FieldSceneResourceRequest
#define FIELD_LOADER_ALLOCATE allocate_scene_buffer
#include "overlays/1070-00/resource_loader_methods.h"
#include "overlays/1070-00/resource_loader_allocate.h"
