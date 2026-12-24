#include "include_asm.h"
#include "overlays/1070-00/text_00223F90.h"
#include "overlays/1070-00/text_00284BF0.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/cell_drift_vu0.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "main/object.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/field_random.h"
#include "main/utility.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "overlays/1067-00/field_change.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "angle.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/foot_placement.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/shape_channel.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene_objects.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/model.h"
#include "overlays/1067-00/animated_actor.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/actor_face.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "clamp.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_flow_commands.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/field_script.h"
#include "main/input.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/camera_shake.h"
#include "overlays/1067-00/pad_vibration.h"
#include "overlays/lib/character.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/system.h"
#include "main/entry_table.h"
#include "overlays/lib/image_capture.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/1067-00/script_camera_commands.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/decode_stream.h"
#include "overlays/1067-00/field_archive.h"
#include "main/heap.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_334B98[];
extern void* D_001B6620;

void func_121E80(void* owner, void* object);

s32 func_00224DF0(void* object)
{
    return 4;
}

void func_00224E00(void* object)
{
    func_121E80(D_001B6620, object);
}

/**
 * @brief Cancel the listed keyed loaders, initialize the request, and append its new loader.
 * @param file_key File key to request.
 * @param mode FIELD_REQUEST_MODE_OVERLAY decodes the file into the overlay area and starts it; other values
 *        retain the completed loader for the menu.
 * @return Created loader, or null when allocation fails.
 */
FieldKeyedResourceLoader* FieldResourceRequestHandler::start_keyed_resource_request(s32 file_key, u8 mode)
{
    g_field_context_ref->context->loader_list->request_loader_removal(FIELD_LOAD_KIND_KEYED);
    notification_pending = 1;
    this->file_key = file_key;
    request_completed = 0;
    request_mode = mode;

    if (mode == FIELD_REQUEST_MODE_OVERLAY)
    {
        overlay_ready = 0;
    }
    else
    {
        overlay_ready = 1;
        overlay_was_ready = 1;
    }

    request_loader = new (951, D_334B98) FieldKeyedResourceLoader(this->file_key);

    if (!request_loader)
    {
        func_115C20(953, D_334B98, 0xea85, 0, 0, 0, 0);
        return 0;
    }

    request_loader->completion_callback = static_cast<FieldCallback*>(this);
    g_field_context_ref->context->loader_list->append_node(request_loader, -1);
    return request_loader;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_00224F40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_002250D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_00225B20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_00226320);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_00226640);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_00226CE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_002272B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_00227430);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_002277F0);

extern void* g_menu_overlay_slot[];

/**
 * @brief Decode an overlay request into the overlay area and start it, or retain the loader for the menu.
 * @param arg Completed record loader.
 */
void FieldResourceRequestHandler::on_notify(void* arg)
{
    if (request_mode == FIELD_REQUEST_MODE_OVERLAY)
    {
        FieldResourceLoader* loader = static_cast<FieldResourceLoader*>(arg);
        ResidentResourceHeader* source = loader->requests->resource_header();
        void* destination = g_menu_overlay_slot[0];

        if (destination)
        {
            resident_decode_resource_block(g_resident_resource_decoder, source, destination, 0);
            FlushCache(0);
            resident_system_init_overlay(resident_get_system(), destination, 4, source->decoded_size);
        }

        request_mode = 0;

        if (loader)
        {
            lib_object_detach_owner(loader);
            loader->release();
        }

        overlay_was_ready = 1;
        overlay_ready = 1;

        if (next_file_key)
        {
            start_keyed_resource_request(next_file_key, next_request_mode);
        }
    }
    else
    {
        completed_loader = static_cast<FieldResourceLoader*>(arg);
        request_completed = 1;
    }
}

void func_002279E0(FieldWordByteState30* object, u32 value, u8 state)
{
    object->unk30 = value;
    object->unk34 = state;
}

/** @brief Release the owned buffers and destroy the request handler. */
FieldResourceRequestHandler::~FieldResourceRequestHandler()
{
    s32 i;

    for (i = 0; i < FIELD_OWNED_BUFFER_COUNT; i++)
    {
        if (owned_buffers[i])
        {
            delete[] owned_buffers[i];
            owned_buffers[i] = 0;
        }
    }
}

/**
 * @brief Set the key to -1 and clear the request state, parallel arrays, and loader pointers.
 */
FieldResourceRequestHandler::FieldResourceRequestHandler()
{
    file_key = -1;
    request_mode = 0;
    request_completed = 0;
    overlay_ready = 0;
    notification_pending = 0;
    overlay_was_ready = 0;
    unk24 = 0;
    menu = 0;
    receiver = 0;
    unk38 = 0;
    completed_loader = 0;
    next_file_key = 0;
    next_request_mode = 0;
    unk40 = 0;

    for (s32 index = 0; index < FIELD_OWNED_BUFFER_COUNT; index++)
    {
        owned_buffers[index] = 0;
        unk6c[index] = 0;
    }

    buffer_slots = 0;
    request_loader = 0;
    prefetch_loader = 0;
}

void func_00227BC0(void* object)
{
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_00227BE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_00227F40);

void func_00228020(void* object)
{
    ((u8*)object)[0x48] = 1;
}

/**
 * @brief Reset request slots, restore the start delay, and clear the initial slot index.
 * Existing buffer addresses are cleared without freeing their storage.
 */
void FieldKeyedResourceLoader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            // TODO: this build's base loader records are four bytes longer, but the keyed loader steps by a plain
            // request; maybe its array had its own type here.
            FieldResourceRequest* record = &((FieldResourceRequest*)requests)[i];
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
    load_kind = FIELD_LOAD_KIND_KEYED;
    unk2f = 0;
    start_delay = 2;
    initial_request_slot = -1;
}

/**
 * @brief Detach the keyed loader, then destroy its record-loader base.
 */
FieldKeyedResourceLoader::~FieldKeyedResourceLoader()
{
    lib_object_detach_owner(this);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_00228190);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/resource_requests", func_002283A0);
