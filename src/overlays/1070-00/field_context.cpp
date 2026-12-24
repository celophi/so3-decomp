#include "include_asm.h"
#include "overlays/1070-00/text_002C55D0.h"
#include "overlays/1070-00/text_002D55D0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/1070-00/text_00244310.h"
#include "overlays/lib/vector.h"
#include "overlays/1067-00/triangle_overlap_vu0.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "overlays/1067-00/field_context.h"
#include "main/resident_data.h"
#include "main/object.h"
#include "overlays/lib/model_entries.h"
#include "overlays/1067-00/point_velocity_vu0.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/counted_list.h"
#include "vu0.h"
#include "overlays/lib/transform.h"
#include "overlays/1067-00/field_random.h"
#include "overlays/1067-00/plane_intersect_vu0.h"
#include "overlays/1067-00/project_triangle_vu0.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/1067-00/triangle_plane_vu0.h"
#include "ee.h"
#include "overlays/1067-00/ray_sphere_vu0.h"
#include "overlays/1067-00/segment_closest_vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/1067-00/tangent_vu0.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/shape.h"
#include "overlays/lib/shape_vu0.h"
#include "overlays/lib/transform_inlines.h"
#include "overlays/1067-00/rigid_step_vu0.h"
#include "overlays/1067-00/segment_midpoint_vu0.h"
#include "overlays/1067-00/contact_impulse_vu0.h"
#include "overlays/1067-00/rigid_integrate_vu0.h"
#include "overlays/lib/quaternion_vu0.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "sdk/main/libc_0013CA60.h"
#include "overlays/lib/light_random.h"
#include "main/entry_table.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/1067-00/transform_list.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/lib.h"
#include "overlays/lib/save_data.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "clamp.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/packet.h"
#include "main/dma_queue.h"
#include "main/sound_set.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/window_base.h"
#include "overlays/1067-00/screen_transitions.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/light_list.h"
#include "overlays/1067-00/field_light.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/shadow_caster.h"
#include "sdk/main/libgraph_0012EAC8.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/glow_effects.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/lib/camera_context.h"
#include "overlays/1067-00/hit_effects.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/script_message_window.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/1067-00/list_window.h"
#include "overlays/1067-00/vector_curve.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/lib/screen_transitions.h"

extern const char D_336120[];

extern const char D_336110[];
extern const char D_336140[];

extern const char D_336208[];

extern const char D_334988[];
extern const char D_3361F0[];

/** 32-byte keyframe of FieldSlerpQuaternionTrackBase: a key and a value at offset 0x10. */
struct FieldSlerpQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldSlerpQuaternionKey();

    float key;
    FieldVec4B value;
};


extern void* D_001B6620;

void func_121E80(void* owner, void* object);

void field_initialize_context(ResidentContext* context);

void func_4815A0(void);

void func_481620(void);

void func_137F40(void* object, s32 start, s32 size);


void func_4F4840(void* object);

void field_hermite_vector_track_pool_free(LibTrackPool<FieldPooledHermiteVectorTrack>* pool, FieldPooledHermiteVectorTrack* track);

void field_vector_track_pool_free(LibTrackPool<FieldPooledVectorTrack>* pool, FieldPooledVectorTrack* track);

extern LibTrackPool<FieldPooledHermiteVectorTrack>* g_vector_curve_track_pool;
extern LibTrackPool<FieldPooledVectorTrack>* g_vector_track_pool;
extern LibTrackPool<FieldPooledFloatTrack>* g_float_track_pool;
extern LibTrackPool<FieldPooledHermiteTrack>* g_float_curve_track_pool;
extern LibTrackPool<FieldPooledFloatQuaternionTrack>* g_float_quaternion_track_pool;
extern LibTrackPool<FieldPooledQuaternionCurveTrack>* g_quaternion_curve_track_pool;
extern LibTrackPool<FieldPooledPackedQuaternionTrack>* g_quaternion_track_pool;
extern u32 g_link_ground;
extern LibShadowGround* g_floor_query;
extern u32 g_shadow_caster_ground;
extern u32 g_particle_grid_ground;
extern u8 g_single_payload_lists;
extern const char D_3361B0[];
extern const char D_3361D0[];
extern const char D_3347C0[];

extern const char D_336260[];
extern const char D_336258[];
extern const char D_336250[];
extern const char D_336248[];
extern const char D_336240[];
extern const char D_336238[];
extern const char D_336230[];
extern const char D_336228[];
extern const char D_336220[];
extern const char D_336218[];

/** @brief Clear runtime values and restore the default character names. */
inline FieldRuntimeValues::FieldRuntimeValues()
{
    memset(bit_flags, 0, sizeof(bit_flags));
    memset(event_flags, 0, sizeof(event_flags));
    memset(flags, 0, sizeof(flags));
    memset(new_terms, 0, sizeof(new_terms));
    clear_temporary_flags();
    memset(variables, 0, sizeof(variables));
    unkC7A0 = 0;
    map_layout = 0;
    map_flags = 0;
    music_volume = 0x7FFF;
    sound_volume = 100;
    voice_volume = 100;
    memset(names, 0, sizeof(names));
    strcpy(names[0], D_336260);
    strcpy(names[1], D_336258);
    strcpy(names[2], D_336250);
    strcpy(names[3], D_336248);
    strcpy(names[4], D_336240);
    strcpy(names[5], D_336238);
    strcpy(names[6], D_336230);
    strcpy(names[7], D_336228);
    strcpy(names[8], D_336220);
    strcpy(names[9], D_336218);
    memset(reserve_records, 0, sizeof(reserve_records));
    memset(reserve_equipment, 0, sizeof(reserve_equipment));
    LibSystemSettings* record = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS));

    if (record != 0)
    {
        field_set_checked_fol(record, 0);
    }
}

extern u32 g_override_packet_heap;
extern u32 g_payload_heap;
extern ResidentHeap* g_lib_heap;
extern LibImageRegistry* g_image_registry;
extern u8 g_scheduler[];

/** Chunk list built into the overlay. */
extern LibResourceChunkHeader D_3257F0;

extern LibChunkData* D_001B64B4;

/** Heap totals from func_139030; laid out like newlib's struct mallinfo. */
struct FieldHeapUsage
{
    s32 unk00;
    s32 unk04;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 allocated;
    s32 unk20;
    s32 unk24;
};

extern LibDebugListener* g_display_callbacks;
extern LibCamera* g_scene_camera;

void lib_set_screen_clear_color(LibDisplay* display, s32 index, u8 red, u8 green, u8 blue, u8 alpha);

/**
 * @brief Release an object through its native Field node prefix and clear its pointer.
 * @param object Object to release.
 */
template <class T>
static inline void field_release_context_object(T*& object)
{
    if (object != 0)
    {
        reinterpret_cast<FieldListObject*>(object)->release();
        object = 0;
    }
}

/**
 * @brief Detach and release an object through its native Field node prefix.
 * @param object Object to detach and release.
 */
template <class T>
static inline void field_detach_release_context_object(T*& object)
{
    if (object != 0)
    {
        lib_object_detach_owner(object);
        reinterpret_cast<FieldListObject*>(object)->release();
        object = 0;
    }
}

/** @brief Destroy the shutdown sequence. */
FieldShutdownSequence::~FieldShutdownSequence()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 9.
 */
s32 FieldShutdownSequence::get_default_list_kind()
{
    return 9;
}

/** @brief Run the next shutdown stage; after the last one, ask the field to exit and release the sequence. */
void FieldShutdownSequence::update()
{
    field_run_shutdown_stage(g_field_context_ref->context, stage);
    stage++;

    if (stage >= 4)
    {
        g_field_context_ref->context->state_flags.exit_requested = 1;
        g_program_running = 0;
        lib_object_detach_owner(this);
        release();
    }
}

extern u8 D_51E080[];
extern u8 _stack_size[];

/**
 * @brief newlib's mallinfo: count up the C heap.
 * @return The totals.
 */
FieldHeapUsage func_139030();

/**
 * @brief Work out how much memory the C heap could still hand out.
 * @return Size in bytes: main memory above the program and its stack, less what the heap has allocated.
 */
s32 func_002CDB10(void)
{
    FieldHeapUsage usage;
    usage = func_139030();
    u32 stack = (u32)_stack_size + 0x1000;
    u32 size = 0x2000000 - ((u32)D_51E080 + stack + 0x1000);
    return size - usage.allocated;
}

bool ResidentContext::is_disc_notice_shown()
{
    FieldDiscNotice* notice = disc_notice;

    if (notice == 0)
    {
        return false;
    }

    return notice->read_notice_shown || notice->flag_notice_shown;
}



/**
 * @brief Fill the used VRAM with one byte value, one 256x256 32-bit block per 0x40 pages, waiting for each upload.
 * @param context Field context whose display area sizes the fill.
 * @param value Byte to fill with.
 */
void fill_vram(ResidentContext* context, u8 value)
{
    sceGsSyncPath(0, 0);
    LibDisplay* display = context->display;
    s32 half_height = display->display_area.height / 2;
    s32 half_width = display->display_area.width / 2;
    s32 size = (half_width + half_width) * (half_height + half_height) * 8 + 0x118000;
    u8* pixels = static_cast<u8*>(lib_memalign(0x80, 0x40000));

    if (pixels)
    {
        memset(pixels, value, 0x40000);
        s32 count = size / 0x40000 + 1;

        GsLoadImage image;

        for (s32 i = 0; i < count; i++)
        {
            sceGsSetDefLoadImage(&image, (i * 0x10000) / 64, 4, 1, 0, 0, 0x100, 0x100);
            FlushCache(0);
            sceGsExecLoadImage(&image, pixels);
            sceGsSyncPath(0, 0);
        }

        lib_upload_default_palette();
        delete[] pixels;
    }
}

/**
 * @brief Rebuild the field display at 640x224, then the texture cache, the field runtime and the scene camera's
 *        screen bounds, and fill the VRAM.
 * @param context Resident context that keeps the display.
 * @param full_scale Nonzero for the full-height scale, the given clear colour and a smaller texture cache.
 * @param clear_color Clear colour as 0xAABBGGRR; its low byte also fills the VRAM.
 */
void rebuild_field_display(ResidentContext* context, s32 full_scale, u32 clear_color)
{
    delete context->display;
    context->display = 0;

    delete g_texture_cache;
    g_texture_cache = 0;
    delete g_screen_text;
    g_screen_text = 0;
    lib_settle_c_heap();
    context->display = new (1458, D_336110) LibDisplay;

    if (!context->display)
    {
        func_115C20(1461, D_336110, 0xA0C2, 0, 0, 0, 0);
        return;
    }

    context->display->initialize(2);
    context->display->vram_base_page = 0;

    if (full_scale)
    {
        context->display->set_scale(1, 1.0f, 2.0f, -1);
    }
    else
    {
        context->display->set_scale(1, 0.9f, 1.8f, -1);
    }

    context->display->configure_screen(0, 1, 0, 0, 1, 0, 1, 1, 640, 224);
    context->display->configure_screen(1, 1, 0, 0, 1, 1, 0, 1, 640, 224);
    context->display->configure_screen(2, 0, 0, 0, 0, 0, 0, 0, 640, 224);
    context->display->configure_screen(3, 0, 0, 0, 0, 0, 0, 0, 640, 224);

    if (full_scale)
    {
        u32 blue = (clear_color >> 16) & 0xFF;
        u32 green = (clear_color >> 8) & 0xFF;
        u32 red = clear_color & 0xFF;
        lib_set_screen_clear_color(context->display, 0, red, green, blue, 0x7F);
        lib_set_screen_clear_color(context->display, 1, red, green, blue, 0x7F);
    }
    else
    {
        lib_set_screen_clear_color(context->display, 0, 0, 0, 0, 0x7F);
        lib_set_screen_clear_color(context->display, 1, 0, 0, 0, 0x7F);
    }

    context->display->configure_buffers(GS_PSMCT32, 640, 224, GS_DEPTH_TEST_GEQUAL, GS_PSMZ24);
    context->display->configure_display(GS_PSMCT24, 640, 224);
    LibDisplayArea* area = &context->display->display_area;
    context->display->set_screen_view(0, 0, 0, area->width, area->height);
    context->display->set_screen_view(1, 0, 0, area->width, area->height);

    if (full_scale)
    {
        context->display->set_clear_color(clear_color, clear_color >> 8, clear_color >> 16, 0x7F);
    }
    else
    {
        context->display->set_clear_color(0, 0, 0, 0x7F);
    }

    context->display->refresh_scaled_packets();
    s32 size = full_scale ? 0x20000 : 0x3D000;
    g_display = context->display;
    LibDisplay* display = context->display;
    LibRenderer* renderer = static_cast<LibRenderer*>(g_renderer);
    renderer->set_display(display);
    g_display_manager->effect_display = context->display;
    g_display_callbacks->display = context->display;
    resident_input_attach_display(g_input_system, context->display, 1);
    lib_vram_reset(g_vram_allocator, context->display->vram_free_page);
    g_texture_cache = new (0) LibTextureCache(size, 0x20);

    if (!g_texture_cache)
    {
        func_115C20(1529, D_336110, 0xA0C3, 0, 0, 0, 0);
        return;
    }

    FieldDisplayScript* script = context->script;

    if (script && static_cast<s32>(script->resource_slot) > 0)
    {
        lib_release_resource_slot(g_field_runtime, script->resource_slot);
        script->resource_slot = 0;
    }

    delete g_field_runtime;
    g_field_runtime = 0;
    g_field_runtime = new (1539, D_336110) FieldRuntime(640.0f, 480.0f, 0, 0, 1.8f);

    if (!g_field_runtime)
    {
        func_115C20(1542, D_336110, 0xA0C4, 0, 0, 0, 0);
        return;
    }

    g_field_runtime->rate = g_frame_ticks;
    script = context->script;

    if (script)
    {
        if (script->script_data && static_cast<s32>(script->resource_slot) <= 0)
        {
            u32 offset = static_cast<u32*>(script->script_data)[1];

            if (offset)
            {
                script->resource_slot = func_00460B50(g_field_runtime, static_cast<u8*>(script->script_data) + offset);
            }
        }

        g_field_runtime->character_names = context->script;
    }

    g_display_manager->set_display_effect(context->display, false, true, false, 2, 0xFFFFFF);

    if (context->camera)
    {
        queue_named_camera_switch(context->camera, context->camera->camera_name, 0);
    }

    s32 half_height = context->display->display_area.height / 2;
    s32 half_width = context->display->display_area.width / 2;
    LibCamera* camera = g_scene_camera;
    camera->screen_min.x = GS_COORDINATE_CENTRE - half_width;
    camera->screen_min.y = GS_COORDINATE_CENTRE - half_height;
    camera->screen_min.z = 100.0f;
    camera->screen_min.w = 1.0f;
    camera->screen_max.x = GS_COORDINATE_CENTRE + half_width;
    camera->screen_max.y = GS_COORDINATE_CENTRE + half_height;
    camera->screen_max.z = 1800.0f;
    camera->screen_max.w = 1.0f;
    g_scene_camera->pixel_aspect = (1.3333334f * (1.0714285f * (float)context->display->display_area.height)) /
                                   (float)context->display->display_area.width;
    g_scene_camera->set_depth_range(0xFFFF96, 0xFFFFFA);
    lib_set_color_fade_area(LibScreenRect(0, 0, 640, 224), 0xFFFFFA);

    if (!full_scale)
    {
        fill_vram(context, 0);
    }
    else
    {
        fill_vram(context, clear_color);
    }

    for (; resident_input_wait_vblank(g_input_system, 0) == 0;)
    {
    }
}

/**
 * @brief Set display alpha blending, creating or removing its update node as needed.
 *
 * Zero detaches the node and queues its removal. The display blend flag and
 * alpha reset when the queued node is destroyed.
 * @param context Field context retaining the blend node.
 * @param alpha Nonzero alpha enables blending; zero requests removal.
 */
void field_set_display_blend(ResidentContext* context, float alpha)
{
    if (alpha == 0.0f)
    {
        if (context->display_blend_node != 0)
        {
            lib_object_detach_owner(context->display_blend_node);
            context->display_blend_node->release();
            context->display_blend_node = 0;
        }
    }
    else
    {
        if (context->display_blend_node == 0)
        {
            context->display_blend_node = new (1437, D_336110) FieldDisplayBlendNode;

            if (!context->display_blend_node)
            {
                func_115C20(1440, D_336110, 0xA0C1, 0, 0, 0, 0);
                return;
            }

            g_update_list->append_node(context->display_blend_node, -1);
        }

        context->display_blend_node->alpha = alpha;
        LibDisplay* state = g_display;
        state->blend_enabled = 1;
        state->blend_alpha = alpha;
    }
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_002CE640(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/**
 * @brief Release the current update callback and retain its replacement.
 * @param context Field context owning the callback.
 * @param callback Replacement callback, or null.
 */
void field_set_update_callback(ResidentContext* context, FieldMapChange* callback)
{
    if (context->update_callback != 0)
    {
        context->update_callback->release_map_change();
        context->update_callback = 0;
    }

    context->update_callback = callback;
}

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
static inline void field_apply_time_step(ResidentContext* context, float step)
{
    if (!(step <= 0.0f))
    {
        context->time_step = step;
    }

    float scaled_step = context->time_step * context->time_scale;
    g_frame_ticks = scaled_step;
    g_frame_seconds = scaled_step / 60.0f;

    if (g_field_runtime != 0)
    {
        g_field_runtime->rate = scaled_step;
    }
}

/**
 * @brief Recalculate the scaled field increments and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment; ordered values at or below zero retain the current one.
 */
void field_update_time_step(ResidentContext* context, float step)
{
    field_apply_time_step(context, step);
}

/**
 * @brief Adjust the update interval after an overrun and retain it briefly.
 * @param context Field context and timing state.
 * @param overrun Positive overrun measure; nonpositive values advance or release the hold.
 */
void field_adjust_time_step(ResidentContext* context, s32 overrun)
{
    if (overrun > 0)
    {
        FieldObject* object = 0;

        if (context->loader != 0)
        {
            object = context->loader->current_object;
        }

        if (!g_field_context_ref->context->is_suspended && object != 0 && object->is_active())
        {
            if (context->loader != 0 && context->loader->map_ready)
            {
                context->state_flags.time_step_hold_active = true;
                context->time_step_hold = 5.0f;
                s32 level = overrun + 1;

                if (level > 3)
                {
                    level = 3;
                }

                context->time_step_level = level;
                field_apply_time_step(context, (float)level);
            }
        }
    }
    else if (context->state_flags.time_step_hold_active)
    {
        context->time_step_hold -= 1.0f;

        if (context->time_step_hold <= 0.0f)
        {
            context->state_flags.time_step_hold_active = 0;
            context->time_step_hold = 0.0f;
        }
    }
    else
    {
        context->time_step_level = 1;
        context->unkA0 = 5.0f;
        field_apply_time_step(context, 1.0f);
    }
}

/**
 * @brief Get the divisor that turns horizontal blank counts into the debug screen's unit.
 * @return Two in progressive scan, otherwise one.
 */
static inline s8 field_timer_divisor()
{
    return resident_get_system()->progressive ? 2 : 1;
}

/**
 * @brief Set the unscaled increment and recalculate the scaled ones and the runtime update rate.
 * @param context Field context retaining the step and its multiplier.
 * @param step New unscaled increment.
 */
static inline void field_set_time_step(ResidentContext* context, float step)
{
    context->time_step = step;
    float scaled_step = context->time_step * context->time_scale;
    g_frame_ticks = scaled_step;
    g_frame_seconds = scaled_step / 60.0f;

    if (g_field_runtime != 0)
    {
        g_field_runtime->rate = scaled_step;
    }
}

/**
 * @brief Run field rendering and object updates, then finish shutdown after exit.
 * @param context Field context retaining update, display, and timing state.
 */
void field_run_update_loop(ResidentContext* context)
{
    TIMER0_MODE = TIMER_MODE_COUNT_ENABLE | TIMER_MODE_CLOCK_HBLANK;

    for (; resident_input_wait_vblank(g_input_system, 0) == 0;)
    {
    }

    g_display->set_output(true, false);
    printf(D_336120);
    g_program_running = 1;

    for (; !context->state_flags.exit_requested;)
    {
        // TODO: the original reads the timer here and drops the value.
        TIMER0_COUNT;
        context->vblank_count = resident_input_wait_vblank(g_input_system, -1);

        if (!context->skip_render)
        {
            g_display->flip(context->render_count, g_packet_queue);
        }
        else
        {
            context->skip_render = 0;
        }

        context->render_count++;

        if (g_screen_text != 0)
        {
            resident_packet_submit(g_screen_text->packet, 0);
            lib_screen_text_begin(g_screen_text, 16, 16);
        }

        lib_begin_frame_packet();
        static_cast<LibRenderer*>(g_renderer)->begin_frame();

        if (context->debug_state && context->debug_state->is_fast_forwarding())
        {
            for (s32 i = 0; i < 4; i++)
            {
                g_update_list->update_nodes();
                resident_drain_release_queues(g_resident_release_queues);
            }
        }
        else
        {
            g_update_list->update_nodes();
        }

        context->update_count++;

        if (context->update_callback != 0)
        {
            context->update_callback->update_map_change();
        }

        resident_drain_release_queues(g_resident_release_queues);

        if (g_screen_text)
        {
            func_001158F0(g_display);
        }

        ResidentSystem* system = resident_get_system();
        s8 divisor = system->progressive ? 2 : 1;
        s32 overrun = 0;
        void* first_attachment = 0;
        void* second_attachment = 0;

        FieldDisplayScript* script = context->script;

        if (script != 0)
        {
            first_attachment = script->movie;
            second_attachment = script->movie_slot;
        }

        s32 drawer_time = g_frame_drawer->frame_start_line / divisor;
        s32 renderer_time = static_cast<LibRenderer*>(g_renderer)->packet_ticks / divisor;
        u32 update_time = TIMER0_COUNT / field_timer_divisor();
        u32 total_time = TIMER0_COUNT / divisor;

        if ((context->debug_state && (context->debug_state->is_fast_forwarding() || (context->debug_state->get_options() & 0x40000))) ||
            context->wait_skip_count > 0 || first_attachment != 0 || second_attachment != 0)
        {
            context->time_step_level = 1;

            if (context->debug_state->is_fast_forwarding())
            {
                overrun = 4;
            }
            else if (first_attachment != 0 || second_attachment != 0)
            {
                overrun = 1;
            }
            else
            {
                overrun = 0;
            }

            context->display_field = g_display->wait_for_field(context->render_count);
            resident_input_take_vblank_count(g_input_system);

            if (context->wait_skip_count > 0)
            {
                context->wait_skip_count--;
            }
        }
        else
        {
            s32 remaining = context->time_step_level;
            context->display_field = g_display->wait_for_field(context->render_count);

            for (s32 retries = 5; retries >= 0; retries--)
            {
                remaining -= resident_input_take_vblank_count(g_input_system);

                if (remaining <= 0)
                {
                    break;
                }

                context->display_field = resident_input_wait_vblank(g_input_system, 0);
            }

            if (remaining < 0)
            {
                overrun = -remaining;
            }
        }

        u32 wait_end = TIMER0_COUNT / divisor;

        if (context->movie_manager)
        {
            if (context->movie_manager->update_playback())
            {
                field_set_time_step(context, 0.0f);
            }
            else
            {
                field_set_time_step(context, 1.0f);
            }
        }
        else
        {
            field_adjust_time_step(context, overrun);
        }

        total_time += TIMER0_COUNT / divisor - wait_end;

        if (context->debug_state)
        {
            context->debug_state->set_frame_times(drawer_time, renderer_time, update_time, total_time);
        }

        TIMER0_COUNT = 0;
    }

    field_run_shutdown_stage(context, 4);

    if (context->state_flags.battle_starting)
    {
        resident_system_switch_program(resident_get_system(), (ResidentResourceHeader*)context->battle_program, 1);
    }

    if (context->state_flags.exit_pending)
    {
        resident_system_switch_program(resident_get_system(), (ResidentResourceHeader*)context->exit_program, 1);
    }
}

void func_002CEEB0(void* object)
{
    field_initialize_context(static_cast<ResidentContext*>(object));
    field_run_update_loop(static_cast<ResidentContext*>(object));
}

/**
 * @brief Release field objects, resources and heaps for one shutdown stage.
 * @param context Field context owning the retained objects.
 * @param stage Shutdown stage; stages zero, one, three and four perform work.
 */
void field_run_shutdown_stage(ResidentContext* context, s32 stage)
{
    u8 full_release = context->state_flags.exit_pending;

    switch (stage)
    {
    case 0:
        release_link_shapes(1);
        release_link_colliders(1);
        g_physics_substeps = 0;
        g_screen_step_enabled = 0;
        resident_sound_free_read_ahead(g_sound);
        context->disc_notice->hidden = 1;

        if (context->battle_preloader != 0)
        {
            context->battle_preloader->release();
        }

        lib_object_detach_owner(context->object_slots);
        context->object_slots->detach_object_slots();
        lib_object_detach_owner(context->item_panel);
        context->item_panel->release_retained_objects();
        context->status_panel->release_status_widgets();
        lib_object_detach_owner(context->status_panel);
        context->sounds->stop_or_suspend_sounds();
        lib_object_detach_owner(context->sounds);
        lib_object_detach_owner(context->loader_manager);
        lib_object_detach_owner(context->camera);
        context->camera->motion.track->clear();
        context->camera->focus.track->clear();
        lib_object_detach_owner(context->effects);
        context->object_manager->release_character_shadows();
        lib_object_detach_owner(&static_cast<FieldListObject&>(*context->object_manager));
        lib_object_detach_owner(context->controllers);
        field_detach_release_context_object(context->display_blend_node);
        context->event_shapes->func_00236760();
        lib_object_detach_owner(context->loader);

        if (full_release)
        {
            if (context->transition_callback != 0)
            {
                ::operator delete(context->transition_callback);
                context->transition_callback = 0;
            }

            void* directory = resident_get_entry_table(resident_get_system());
            void* storage = reinterpret_cast<void*>(resident_find_entry(directory, 6));
            resident_remove_entry(directory, 6);
            FieldCharacterActor::operator delete(storage);
            storage = reinterpret_cast<void*>(resident_find_entry(directory, 4));
            resident_remove_entry(directory, 4);
            FieldCharacterActor::operator delete(storage);
            FieldSavedState* resource = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, 5));

            if (resource != 0)
            {
                resident_remove_entry(directory, 5);
                delete resource;
            }

            LibBufferOwner* buffers = reinterpret_cast<LibBufferOwner*>(resident_find_entry(directory, 7));

            if (buffers != 0)
            {
                resident_remove_entry(directory, 7);
                delete buffers;
            }

            lib_free_game_tables();
            lib_release_shared_font();
            lib_free_field_block_entry();
            context->object_manager->list_head()->release_objects(0);

            if (context->object_manager != 0)
            {
                context->object_manager->release();
                context->object_manager = 0;
            }

            static_cast<FieldUpdateList&>(*context->controllers).release_nodes();
            field_release_context_object(context->controllers);
            field_release_context_object(context->loader_manager);
            field_release_context_object(context->effects);
            field_release_context_object(context->item_panel);
            delete context->battle_heap;
            context->battle_heap = 0;

            if (context->sound_banks != 0)
            {
                static_cast<ResidentListObject*>(context->sound_banks)->destroy();
                context->sound_banks = 0;
            }

            field_detach_release_context_object(context->status_panel);
            field_release_context_object(context->sounds);
            delete context->event_shapes;
            context->event_shapes = 0;
            field_release_context_object(context->object_slots);
            // TODO: the game deletes the occluders through FieldUpdateList, not FieldOccluderList.
            delete static_cast<FieldUpdateList*>(context->occluders);
            context->occluders = 0;
        }

        break;

    case 1:
        field_detach_release_context_object(context->loader_list);
        field_detach_release_context_object(context->script);
        field_release_slot_object(context->transform_list);
        field_detach_release_context_object(context->menu_camera);
        field_detach_release_context_object(context->archives);
        field_release_context_object(context->loader);
        field_detach_release_context_object(context->debug_state);

        {
            FieldMovieManager* manager = context->movie_manager;

            if (manager != 0)
            {
                g_field_context_ref->context->unkde_3 = 0;
                delete manager;
                context->movie_manager = 0;
            }
        }

        break;

    case 3:
        {
            FieldCamera* owner = context->camera;
            field_release_context_object(owner->camera);
            field_release_context_object(owner->transform);
            owner->motion.delete_zoom_curve();

            if (full_release)
            {
                field_release_context_object(context->camera);
            }
        }

        break;

    case 4:
        field_detach_release_context_object(context->input);
        field_detach_release_context_object(context->disc_notice);
        resident_sync_gs_path(resident_system_get_input(resident_get_system()), 0, 0);
        lib_packet_queue_sync(g_packet_queue, 0);

        ResidentDmaQueue* dma_queue = g_vif1_dma_queue;

        for (; dma_queue->busy != 0;)
        {
        }

        g_link_ground = 0;
        g_floor_query = 0;
        g_shadow_caster_ground = 0;
        g_particle_step_ground = 0;
        g_particle_grid_ground = 0;
        g_display_manager->current_display = 0;
        field_detach_release_context_object(context->release_rings);
        delete g_field_runtime;
        g_field_runtime = 0;
        delete D_001B64B4;
        D_001B64B4 = 0;

        for (s32 pool = 0; pool < 8; pool++)
        {
            s32 leaked;

            switch (pool)
            {
            case 0:
                leaked = func_002D1DE0(reinterpret_cast<FieldBitCountState*>(g_float_track_pool));
                break;

            case 1:
                leaked = func_002D2490(reinterpret_cast<FieldBitCountState*>(g_vector_track_pool));
                break;

            case 2:
                leaked = func_002D2B50(reinterpret_cast<FieldBitCountState*>(g_slerp_quaternion_track_pool));
                break;

            case 3:
                leaked = func_002D3180(reinterpret_cast<FieldBitCountState*>(g_float_curve_track_pool));
                break;

            case 4:
                leaked = func_002D36F0(reinterpret_cast<FieldBitCountState*>(g_vector_curve_track_pool));
                break;

            case 5:
                leaked = func_002D3D30(reinterpret_cast<FieldBitCountState*>(g_float_quaternion_track_pool));
                break;

            case 6:
                leaked = func_002D42B0(reinterpret_cast<FieldBitCountState*>(g_quaternion_curve_track_pool));
                break;

            case 7:
                leaked = func_002D4850(reinterpret_cast<FieldBitCountState*>(g_quaternion_track_pool));
                break;
            }

            if (leaked > 0)
            {
                printf(D_336140, pool, leaked);
            }
        }

        field_float_track_pool_clear(g_float_track_pool);
        field_vector_track_pool_clear(g_vector_track_pool);
        field_slerp_quaternion_track_pool_clear(reinterpret_cast<LibTrackPool<FieldPooledSlerpQuaternionTrack>*>(g_slerp_quaternion_track_pool));
        field_hermite_track_pool_clear(g_float_curve_track_pool);
        field_hermite_vector_track_pool_clear(g_vector_curve_track_pool);
        field_float_quaternion_track_pool_clear(g_float_quaternion_track_pool);
        field_quaternion_curve_track_pool_clear(g_quaternion_curve_track_pool);
        field_packed_quaternion_track_pool_clear(g_quaternion_track_pool);

        if (!g_field_context_ref->context->state_flags.battle_starting)
        {
            resident_input_attach_display(g_input_system, context->display, 0);
        }

        delete g_field_context_ref;
        g_field_context_ref = 0;
        delete context->display;
        context->display = 0;
        delete g_screen_text;
        g_screen_text = 0;

        if (full_release)
        {
            delete g_texture_cache;
            g_texture_cache = 0;
            lib_free_game_state();
            lib_free_value_table();
        }

        if (full_release)
        {
            context->field_heap->report_used_blocks();
            delete context->field_heap;
            context->field_heap = 0;
            lib_shutdown();
            g_sound->unk0c = 0;
        }

        resident_drain_release_queues(g_resident_release_queues);
        context->resident_heap->report_used_blocks();
        s32 free_size;
        s32 used_size;
        context->resident_heap->get_usage(&free_size, &used_size);

        if (used_size > 0)
        {
            FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 6));

            if (storage)
            {
                storage->transition->unk998_1 = 1;
            }
        }

        delete context->resident_heap;
        context->resident_heap = 0;
        resident_exchange_allocation_heap(0);
        LibSystemSettings* resource =
            reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS));
        resource->continue_selected = 0;
        g_program_running = 1;
        g_link_arrays_use_retained = 0;
        g_single_payload_lists = 0;
        break;
    }
}

/** @brief Release the listed objects and destroy the inherited list. */
FieldOccluderList::~FieldOccluderList()
{
    release_nodes();
}

/**
 * @brief Replace a loader's requests with fresh ones.
 * @param loader Loader to change.
 * @param count Number of requests.
 */
static inline void allocate_loader_requests(FieldSceneResourceLoader* loader, s32 count)
{
    if (loader->requests != 0)
    {
        delete[] loader->requests;
    }

    loader->requests = ::new FieldSceneResourceRequest[count];

    if (!loader->requests)
    {
        func_115C20(209, D_3347C0, 0xA119, 0, 0, 0, 0);
        return;
    }

    loader->request_capacity = count;
}

/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;

    load_options = 0;

    load_kind = 1;

    reset_requests();
}

/**
 * @brief Work out how much memory the C heap could still hand out, as func_002CDB10 does.
 * @return Size in bytes.
 */
static inline s32 get_free_heap_size()
{
    FieldHeapUsage usage;
    usage = func_139030();
    // TODO: The game reads the total through a pointer here; I don't know why yet.
    s32* allocated = &usage.allocated;
    u32 stack = (u32)_stack_size + 0x1000;
    u32 size = 0x2000000 - ((u32)D_51E080 + stack + 0x1000);
    return size - *allocated;
}

/**
 * @brief Initialize field objects, runtime resources and pending restore requests, after printing how much heap is left.
 * @param context Field context to initialize.
 */
void field_initialize_context(ResidentContext* context)
{
    s32 size = 0x8000000;
    s32 step = 0x4000000;
    void* block;
    void* last;

    do
    {
        block = malloc(size);

        if (block)
        {
            free(block);
            last = block;
            size += step;
        }
        else
        {
            size -= step;
            step = step / 2;
        }
    } while (step > 0x40);

    printf(D_3361B0, get_free_heap_size(), last, size);
    lib_packet_queue_sync(g_packet_queue, 0);
    g_program_running = 0;
    g_building_object = 0;
    context->state_flags.battle_starting = 0;
    context->state_flags.exit_pending = 0;
    context->state_flags.menu_open = 0;
    context->state_flags.time_step_hold_active = 0;
    context->state_flags.exit_requested = 0;
    context->state_flags.menu_active = 0;
    context->is_suspended = 0;
    context->transition_active = 0;
    context->action_prompt_active = 0;
    context->script_map_flag = 0;
    context->skip_render = 0;
    context->exit_requested_by_button = 0;
    context->single_payload_lists = 1;
    context->action_prompt_disabled = 0;
    context->near_save_point = 0;
    context->state_flags.movie_finished = 0;
    context->state_flags.restore_active = 0;
    context->render_count = 0;
    context->update_count = 0;
    context->wait_skip_count = 5;
    context->unkA0 = 5.0f;
    context->time_step_hold = 0.0f;
    context->time_scale = 1.0f;
    context->time_step = 1.0f;
    context->battle_options = 0;
    context->time_step_level = 1;
    context->update_callback = 0;
    context->display_blend_node = 0;
    context->camera = 0;
    context->transition_callback = 0;
    context->field_heap = 0;
    context->display = 0;
    context->script = 0;
    g_field_context_ref = 0;
    context->resident_heap = 0;
    context->battle_heap = 0;
    context->item_panel = 0;
    context->occluders = 0;
    context->sound_banks = 0;
    context->battle_preloader = 0;
    context->disc_notice = 0;
    context->status_panel = 0;
    context->movie_manager = 0;
    context->unkde_3 = 0;
    context->scripted_battle.resource_index = -1;
    context->scripted_battle.music = -1;
    context->battle_music = -1;
    context->battle_area = 0;
    g_frame_ticks = 1.0f;
    g_frame_seconds = 1.0f / 60.0f;
    field_float_track_pool_clear(g_float_track_pool);
    field_vector_track_pool_clear(g_vector_track_pool);
    field_slerp_quaternion_track_pool_clear(reinterpret_cast<LibTrackPool<FieldPooledSlerpQuaternionTrack>*>(g_slerp_quaternion_track_pool));
    field_hermite_track_pool_clear(g_float_curve_track_pool);
    field_hermite_vector_track_pool_clear(g_vector_curve_track_pool);
    field_float_quaternion_track_pool_clear(g_float_quaternion_track_pool);
    field_quaternion_curve_track_pool_clear(g_quaternion_curve_track_pool);
    field_packed_quaternion_track_pool_clear(g_quaternion_track_pool);
    g_payload_heap = 0;
    g_single_payload_lists = 0;
    g_override_packet_heap = 0;
    delete static_cast<ResidentHeap*>(g_field_allocation_heap);
    g_field_allocation_heap = 0;

    if (g_texture_cache != reinterpret_cast<LibTextureCache*>(EE_SCRATCHPAD))
    {
        ::operator delete(g_texture_cache);
    }

    g_texture_cache = 0;
    delete g_screen_text;
    g_screen_text = 0;
    delete g_field_runtime;
    g_field_runtime = 0;
    lib_object_detach_owner(g_image_registry);

    if (g_image_registry != 0)
    {
        g_image_registry->destroy();
        g_image_registry = 0;
    }

    lib_settle_c_heap();
    g_image_registry = new (225, D_336110) LibImageRegistry(768);

    if (!g_image_registry)
    {
        func_115C20(226, D_336110, 0x57, 0, 0, 0, 0);
        func_001158F0(0);
    }

    g_update_list->append_node(g_image_registry, -1);
    resident_exchange_allocation_heap(0);
    resident_thread_set_running(g_scheduler, 1);
    void* directory = resident_get_entry_table(resident_get_system());
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, 5));

    if (saved == 0)
    {
        resident_input_reset_seconds(g_input_system);
        LibBufferOwner* buffers = new (243, D_336110) LibBufferOwner;

        if (!buffers)
        {
            func_115C20(244, D_336110, 0x57, 0, 0, 0, 0);
            func_001158F0(0);
        }

        lib_load_game_tables();
        resident_store_entry(directory, buffers, 7);
        LibCharacterRecord* output = reinterpret_cast<LibCharacterRecord*>(resident_find_entry(directory, LIB_ENTRY_RECORD_OUTPUTS));
        LibCharacterEquipment* input = reinterpret_cast<LibCharacterEquipment*>(resident_find_entry(directory, LIB_ENTRY_RECORD_INPUTS));
        lib_init_character(output, input, 1);
        context->field_heap = new (253, D_336110) ResidentHeap;

        if (!context->field_heap)
        {
            func_115C20(254, D_336110, 0x57, 0, 0, 0, 0);
            func_001158F0(0);
        }

        if (!context->field_heap->create_memory(0x40000))
        {
            func_115C20(257, D_336110, 0xA039, 0, 0, 0, 0);
            func_001158F0(context->display);
        }

        context->battle_heap = new (263, D_336110) ResidentHeap;

        if (!context->battle_heap)
        {
            func_115C20(264, D_336110, 0x57, 0, 0, 0, 0);
            func_001158F0(0);
        }

        lib_create_value_table();
        create_field_block_entry();
    }
    else
    {
        context->field_heap = saved->field_heap;
        context->battle_heap = saved->battle_heap;
    }

    g_lib_heap = context->field_heap;

    if (saved == 0)
    {
        FieldRuntimeValues* state = new FieldRuntimeValues;

        if (!state)
        {
            func_115C20(279, D_336110, 0x57, 0, 0, 0, 0);
            func_001158F0(0);
        }

        resident_store_entry(directory, state, 4);
    }

    g_screen_step_enabled = 1;
    g_screen_step = 2;
    context->resident_heap = new (291, D_336110) ResidentHeap;

    if (!context->resident_heap)
    {
        func_115C20(292, D_336110, 0x57, 0, 0, 0, 0);
        func_001158F0(0);
    }

    if (!context->resident_heap->create_memory(0x600000))
    {
        func_115C20(295, D_336110, 0xA04A, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    resident_exchange_allocation_heap(context->resident_heap);
    field_float_track_pool_init(g_float_track_pool, 900);
    field_hermite_track_pool_init(g_float_curve_track_pool, 901);
    field_quaternion_curve_track_pool_init(g_quaternion_curve_track_pool, 902);
    field_vector_track_pool_init(g_vector_track_pool, 2300);
    field_slerp_quaternion_track_pool_init(reinterpret_cast<LibTrackPool<FieldPooledSlerpQuaternionTrack>*>(g_slerp_quaternion_track_pool), 2801);
    field_hermite_vector_track_pool_init(g_vector_curve_track_pool, 4702);
    field_float_quaternion_track_pool_init(g_float_quaternion_track_pool, 3703);
    field_packed_quaternion_track_pool_init(g_quaternion_track_pool, 2201);
    rebuild_field_display(context, 0, 0x7F000000);
    g_link_arrays_use_retained = 0;
    g_physics_substeps = 0;
    LibRenderer* display = static_cast<LibRenderer*>(g_renderer);
    display->light_list = g_light_list;
    g_light_list->manager = g_display_manager;
    static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled = 0;
    static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled = 0;
    LibRendererPass* render_pass = static_cast<LibRenderer*>(g_renderer)->blur_pass;

    if (render_pass != 0)
    {
        render_pass->enabled = 1;
    }

    render_pass = static_cast<LibRenderer*>(g_renderer)->glow_pass;

    if (render_pass != 0)
    {
        render_pass->enabled = 1;
    }

    reset_shape_test_matrix();

    if (saved == 0)
    {
        FieldLoaderStorage* state = new FieldLoaderStorage;

        if (!state)
        {
            func_115C20(348, D_336110, 0xA0BF, 0, 0, 0, 0);
            func_001158F0(context->display);
        }

        resident_store_entry(directory, state, 6);
    }

    context->input = new (356, D_336110) FieldInputState;

    if (!context->input)
    {
        func_115C20(359, D_336110, 0xA040, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    func_001E7600(context->input, 1);
    g_update_list->append_node(context->input, -1);
    ResidentContextRef* reference = new (366, D_336110) ResidentContextRef;

    if (reference != 0)
    {
        reference->context = context;
        reference->settings_record = reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS));
    }

    g_field_context_ref = reference;

    if (!g_field_context_ref)
    {
        func_115C20(369, D_336110, 0xA042, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    D_001B64B4 = new (374, D_336110) LibChunkData(&D_3257F0);

    if (!D_001B64B4)
    {
        func_115C20(377, D_336110, 0xA09B, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    context->debug_state = new (383, D_336110) FieldDebugState;

    if (!context->debug_state)
    {
        func_115C20(385, D_336110, 0xA03F, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    static_cast<LibUpdateList*>(g_renderer)->append_node(context->debug_state, -1);

    if (saved != 0)
    {
        context->debug_state->options = saved->debug_options;
    }

    context->archives = new (393, D_336110) FieldArchiveList;

    if (!context->archives)
    {
        func_115C20(396, D_336110, 0xA0B8, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    g_update_list->append_node(context->archives, -1);
    context->loader_list = new (403, D_336110) FieldResourceLoaderList;

    if (!context->loader_list)
    {
        func_115C20(406, D_336110, 0xA051, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    g_update_list->append_node(context->loader_list, -1);
    context->loader = new (416, D_336110) FieldLoader;

    if (!context->loader)
    {
        func_115C20(420, D_336110, 0xA03E, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    g_update_list->append_node(context->loader, -1);

    if (saved == 0)
    {
        context->camera = new FieldCamera;

        if (!context->camera)
        {
            func_115C20(431, D_336110, 0xA041, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->camera = saved->camera;
    }

    g_update_list->append_node(context->camera, -1);
    context->script = new (441, D_336110) FieldDisplayScript;

    if (!context->script)
    {
        func_115C20(444, D_336110, 0xA043, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    if (saved != 0)
    {
        FieldScriptContext* destination = context->script;
        FieldScriptContext* source = &saved->script;
        *destination = *source;
        context->script->owner = 0;
    }

    g_update_list->append_node(context->script, -1);
    g_field_runtime->character_names = context->script;

    if (saved == 0)
    {
        context->object_manager = new FieldObjectManager;

        if (!context->object_manager)
        {
            func_115C20(468, D_336110, 0xA03D, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->object_manager = saved->object_manager;
    }

    g_update_list->append_node(static_cast<FieldListObject*>(context->object_manager), -1);
    context->menu_camera = new (479, D_336110) FieldMenuCamera;

    if (!context->menu_camera)
    {
        func_115C20(482, D_336110, 0xA099, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    FieldMenuCamera* camera_controller = context->menu_camera;
    camera_controller->menu_locked = 0;
    camera_controller->button_delay = 10.0f;
    camera_controller->open_packet_offset = 0;
    camera_controller->close_packet_offset = 0;
    camera_controller->open_requested = 0;
    g_update_list->append_node(context->menu_camera, -1);

    if (saved == 0)
    {
        context->controllers = new FieldControllerList;

        if (!context->controllers)
        {
            func_115C20(495, D_336110, 0xA04F, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->controllers = saved->controllers;
    }

    g_update_list->append_node(context->controllers, -1);

    if (saved == 0)
    {
        context->event_shapes = new FieldEventShapeList;

        if (!context->event_shapes)
        {
            func_115C20(510, D_336110, 0xA085, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->event_shapes = saved->event_shapes;
    }

    if (saved == 0)
    {
        context->loader_manager = new FieldLoaderManager;

        if (!context->loader_manager)
        {
            func_115C20(523, D_336110, 0xA044, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->loader_manager = saved->loader_manager;
    }

    g_update_list->append_node(context->loader_manager, -1);

    if (saved == 0)
    {
        context->sounds = new FieldSoundList;

        if (!context->sounds)
        {
            func_115C20(538, D_336110, 0xA0BC, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->sounds = saved->sounds;
    }

    g_update_list->append_node(context->sounds, -1);
    context->transform_list = new (548, D_336110) FieldTransformList;

    if (!context->transform_list)
    {
        func_115C20(551, D_336110, 0xA0BD, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    static_cast<LibUpdateList*>(g_renderer)->append_node(context->transform_list, -1);
    context->release_rings = new (558, D_336110) FieldReleaseRings;

    if (!context->release_rings)
    {
        func_115C20(561, D_336110, 0xA0BE, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    g_update_list->append_node(context->release_rings, -1);
    context->disc_notice = new (569, D_336110) FieldDiscNotice;

    if (!context->disc_notice)
    {
        func_115C20(572, D_336110, 0xA125, 0, 0, 0, 0);
        func_001158F0(context->display);
    }

    g_update_list->append_node(context->disc_notice, -1);

    if (saved == 0)
    {
        context->object_slots = new FieldObjectSlotOwner;

        if (!context->object_slots)
        {
            func_001158F0(context->display);
        }
    }
    else
    {
        context->object_slots = saved->object_slots;
    }

    g_update_list->append_node(context->object_slots, -1);

    if (saved == 0)
    {
        void* previous_heap = resident_exchange_allocation_heap(context->field_heap);
        context->sound_banks = new (596, D_336110) ResidentSoundBankSet;
        resident_exchange_allocation_heap(previous_heap);

        if (!context->sound_banks)
        {
            func_001158F0(context->display);
        }
    }
    else
    {
        context->sound_banks = saved->sound_banks;
    }

    context->script->refresh_field_character_state();
    s32 extra_budget = resident_sound_bank_set_get_pick_cost(context->sound_banks);

    if (extra_budget > 0)
    {
        resident_sound_bank_set_pick_variants(context->sound_banks, extra_budget + 300);
    }

    if (saved == 0)
    {
        context->effects = new FieldEffectList;

        if (!context->effects)
        {
            func_115C20(623, D_336110, 0xA09F, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->effects = saved->effects;
    }

    g_update_list->append_node(context->effects, -1);

    if (saved == 0)
    {
        context->item_panel = new FieldItemPanel;

        if (!context->item_panel)
        {
            func_115C20(638, D_336110, 0xA0D7, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->item_panel = saved->item_panel;
    }

    g_update_list->append_node(context->item_panel, -1);

    if (saved == 0)
    {
        context->status_panel = new FieldStatusPanel;

        if (!context->status_panel)
        {
            func_115C20(652, D_336110, 0xA084, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->status_panel = saved->status_panel;
    }

    context->status_panel->request_rebuild();
    g_update_list->append_node(context->status_panel, -1);

    if (saved == 0)
    {
        context->occluders = new FieldOccluderList;

        if (!context->occluders)
        {
            func_115C20(669, D_336110, 0xA12A, 0, 0, 0, 0);
            func_001158F0(context->display);
        }
    }
    else
    {
        context->occluders = saved->occluders;
    }

    FieldVec4A initial;
    initial.x = 0.0f;
    initial.y = -320.0f;
    initial.z = 160.0f;
    context->camera->motion.current_position = initial;
    install_default_camera(context->camera);

    if (saved == 0)
    {
        context->player = new FieldPlayerActor;

        if (!context->player)
        {
            func_115C20(691, D_336110, 0xA072, 0, 0, 0, 0);
            func_001158F0(context->display);
        }

        context->player->resource_key = 0;
        context->object_manager->append_node(context->player, LibUpdateList::DEFAULT_NODE_KIND);
    }
    else
    {
        context->player = static_cast<FieldPlayerActor*>(context->object_manager->find_object_by_id(0, 0x10));
        create_object_scene(context->player);
    }

    if (saved == 0)
    {
        start_screen_transition(context->script, 0, 0x80000000, 0, 0, 0, 0, 30.0f, 0.0f, 0.0f);
        void* created = 0;
        LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(directory, LIB_ENTRY_SYSTEM_SETTINGS));

        switch (settings->continue_selected)
        {
        case 0:
            created = start_field_transition(context->loader, 0x57, 1, 1);
            break;
        case 1:
            open_field_menu(g_field_context_ref->context->menu_camera, 7, 2, 0.0f);
            break;
        case 2:
            created = start_field_transition(context->loader, 0, 1, 1);
            break;
        }

        if (created != 0)
        {
            static_cast<FieldContextResourceLoader*>(created)->load_options = LOAD_OPTION_START_AT_CAMERA;
        }
    }
    else
    {
        start_screen_transition(context->script, 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
        FieldLoaderStorage* state = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, 6));

        switch (state->state)
        {
        case 3:
            state->state = 2;
        case 2:
        {
            FieldContextResourceLoader* loader = new FieldContextResourceLoader;

            if (!loader)
            {
                func_115C20(807, D_336110, 0xA0C0, 0, 0, 0, 0);
                func_001158F0(context->display);
            }

            allocate_loader_requests(loader, FIELD_RECORD_KIND_COUNT);
            u8 kinds = 0;
            s32 command_count = state->command_count;

            for (s32 i = 0; i < command_count; i++)
            {
                FieldLoaderCommand* command = &state->commands[i];
                loader->append_loaded_resource(command->buffer_address, command->kind, command->option & 1);

                switch (command->kind)
                {
                case FIELD_RECORD_MAP_FILE:
                    kinds |= 1;
                    break;
                case FIELD_RECORD_BASE_FILE:
                    kinds |= 2;
                    break;
                case FIELD_RECORD_AUXILIARY_FILE:
                    kinds |= 4;
                    break;
                }

                printf(D_3361D0, command->kind, command->buffer_address, command->buffer_address + (s32)state->positions[i].y);
            }

            const u32 present_kinds = kinds;
            s32 added = 0;

            if (!(present_kinds & 2) && (s32)resident_get_resource_size(g_resource_archive, g_field_resources[saved->resource_index].file_key) > 0x800)
            {
                loader->append_file_request(g_field_resources[saved->resource_index].file_key, FIELD_RECORD_BASE_FILE);
                added++;
            }

            if (!(present_kinds & 1))
            {
                FieldSceneResourceRequest* record = loader->append_file_request(g_field_resources[saved->resource_index].file_key + 1, FIELD_RECORD_MAP_FILE);
                added++;
                record->byte_capacity = (g_field_resources[saved->resource_index].byte_count + 0x7FF) & ~0x7FF;
            }

            if (!(present_kinds & 4))
            {
                loader->append_file_request(field_auxiliary_file_key(saved->resource_index, 0), FIELD_RECORD_AUXILIARY_FILE);
                added++;
            }

            loader->completion_callback = static_cast<FieldCallback*>(context->loader);
            loader->resource_index = saved->resource_index;
            loader->load_auxiliary = 1;

            if (added != 0)
            {
                static_cast<LibUpdateList&>(*context->loader_list).append_node(loader, -1);
                return;
            }

            loader->request_state = 1;
            loader->on_notify(0);
            loader->advance_requests();
            loader->finish_requests();
            break;
        }
        }
    }
}

/**
 * @brief Store clamped Fol and refresh its checksum when the saved record is valid.
 * @param record Checked resident record.
 * @param fol Fol value to store, limited to zero through 99,999,999.
 */
void field_set_checked_fol(LibSystemSettings* record, s32 fol)
{
    u16 checksum = record->checksum;
    const u8* end = reinterpret_cast<const u8*>(&record->checksum);
    const u8* data = &record->checksum_start;

    if (checksum == lib_compute_checksum(record->key, data, end - data))
    {
        fol = clamp_biased(fol, 99999999);
        record->encoded_fol = fol ^ LIB_RECORD_XOR_WORD;
        record->key = resident_next_random_word();
        end = reinterpret_cast<const u8*>(&record->checksum);
        data = &record->checksum_start;
        record->checksum = lib_compute_checksum(record->key, data, end - data);
    }
}

/**
 * @brief Clear the 32 temporary flags (script keys 0x5000 and up); every map load clears them too.
 */
void FieldRuntimeValues::clear_temporary_flags()
{
    memset(temporary_flags, 0, sizeof(temporary_flags));
}

/** @brief Disable display blending and restore the default alpha. */
FieldDisplayBlendNode::~FieldDisplayBlendNode()
{
    LibDisplay* state = g_display;
    state->blend_enabled = 0;
    state->blend_alpha = 0.5f;
}

s32 func_002D1C40(void* object)
{
    return 14;
}

void func_002D1C50(void)
{
    func_4F4840(g_display);
}

/**
 * @brief Append an already loaded resource when a request slot remains.
 * @param buffer_address Address of the resource buffer.
 * @param kind Resource kind stored in the request.
 * @param release_buffer Low bit selects whether to free the buffer on release.
 */
void FieldContextResourceLoader::append_loaded_resource(u32 buffer_address, u8 kind, u32 release_buffer)
{
    if (request_count < request_capacity)
    {
        requests[request_count].reset_request();
        FieldSceneResourceRequest* record = &requests[request_count];
        record->buffer_base = buffer_address;
        record->borrows_buffer = 1;
        requests[request_count].release_when_done = release_buffer;
        requests[request_count].is_loaded = 1;
        requests[request_count].slot_index = request_count;
        requests[request_count].kind = kind;
        request_count++;
    }
}

s32 func_002D1DE0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_float_track_pool_init(LibTrackPool<FieldPooledFloatTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (73, D_3361F0) FieldPooledFloatTrack[count];

    if (pool->items == 0)
    {
        func_115C20(75, D_3361F0, 0x40, count, 0, 0, 0);
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (52, D_334988) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledFloatTrack::~FieldPooledFloatTrack()
{
}

/** @brief Construct the track. */
FieldPooledFloatTrack::FieldPooledFloatTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_float_track_pool_clear(LibTrackPool<FieldPooledFloatTrack>* pool)
{
    pool->release();
}

s32 func_002D2490(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_vector_track_pool_init(LibTrackPool<FieldPooledVectorTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (73, D_3361F0) FieldPooledVectorTrack[count];

    if (pool->items == 0)
    {
        func_115C20(75, D_3361F0, 0x40, count, 0, 0, 0);
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (52, D_334988) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledVectorTrack::~FieldPooledVectorTrack()
{
}

/** @brief Construct the track. */
FieldPooledVectorTrack::FieldPooledVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_vector_track_pool_clear(LibTrackPool<FieldPooledVectorTrack>* pool)
{
    pool->release();
}

s32 func_002D2B50(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_slerp_quaternion_track_pool_init(LibTrackPool<FieldPooledSlerpQuaternionTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (73, D_3361F0) FieldPooledSlerpQuaternionTrack[count];

    if (pool->items == 0)
    {
        func_115C20(75, D_3361F0, 0x40, count, 0, 0, 0);
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (52, D_334988) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledSlerpQuaternionTrack::~FieldPooledSlerpQuaternionTrack()
{
}

/** @brief Construct the track. */
FieldPooledSlerpQuaternionTrack::FieldPooledSlerpQuaternionTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_slerp_quaternion_track_pool_clear(LibTrackPool<FieldPooledSlerpQuaternionTrack>* pool)
{
    pool->release();
}

s32 func_002D3180(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_track_pool_init(LibTrackPool<FieldPooledHermiteTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (73, D_3361F0) FieldPooledHermiteTrack[count];

    if (pool->items == 0)
    {
        func_115C20(75, D_3361F0, 0x40, count, 0, 0, 0);
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (52, D_334988) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

/** @brief Construct the keyframe object. */
FieldPooledHermiteTrack::FieldPooledHermiteTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_hermite_track_pool_clear(LibTrackPool<FieldPooledHermiteTrack>* pool)
{
    s32 count = pool->count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        pool->items[index].pooled = false;
    }

    delete[] pool->items;

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
        pool->slots.bits = 0;
    }

    pool->items = 0;
    pool->count = 0;
}

s32 func_002D36F0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_hermite_vector_track_pool_init(LibTrackPool<FieldPooledHermiteVectorTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (73, D_3361F0) FieldPooledHermiteVectorTrack[count];

    if (pool->items == 0)
    {
        func_115C20(75, D_3361F0, 0x40, count, 0, 0, 0);
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (52, D_334988) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledHermiteVectorTrack::~FieldPooledHermiteVectorTrack()
{
}

/** @brief Construct the track. */
FieldPooledHermiteVectorTrack::FieldPooledHermiteVectorTrack()
{
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_hermite_vector_track_pool_clear(LibTrackPool<FieldPooledHermiteVectorTrack>* pool)
{
    pool->release();
}

s32 func_002D3D30(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_float_quaternion_track_pool_init(LibTrackPool<FieldPooledFloatQuaternionTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (73, D_3361F0) FieldPooledFloatQuaternionTrack[count];

    if (pool->items == 0)
    {
        func_115C20(75, D_3361F0, 0x40, count, 0, 0, 0);
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (52, D_334988) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledFloatQuaternionTrack::~FieldPooledFloatQuaternionTrack()
{
}

extern u8 D_17BB30[];

extern u8 D_17ACD0[];

extern u8 D_179540[];

struct FieldPrimaryVTableState
{
    void* vtable;
};

void* func_002D40E0(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D8130(object);
    state->vtable = D_17BB30;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_float_quaternion_track_pool_clear(LibTrackPool<FieldPooledFloatQuaternionTrack>* pool)
{
    pool->release();
}

s32 func_002D42B0(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_quaternion_curve_track_pool_init(LibTrackPool<FieldPooledQuaternionCurveTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (73, D_3361F0) FieldPooledQuaternionCurveTrack[count];

    if (pool->items == 0)
    {
        func_115C20(75, D_3361F0, 0x40, count, 0, 0, 0);
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (52, D_334988) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledQuaternionCurveTrack::~FieldPooledQuaternionCurveTrack()
{
}

void* func_002D4670(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D8B70(object);
    state->vtable = D_17ACD0;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_quaternion_curve_track_pool_clear(LibTrackPool<FieldPooledQuaternionCurveTrack>* pool)
{
    pool->release();
}

s32 func_002D4850(const FieldBitCountState* object)
{
    s32 limit = object->unk00;
    s32 count = 0;

    for (s32 index = 0; index < limit; index++)
    {
        if ((object->unk14[(u32)index >> 6] >> ((u32)index & 0x3F)) & 1)
        {
            count++;
        }
    }

    return count;
}

/**
 * @brief Allocate the pool's tracks, mark them pooled and clear the used bitmap.
 * @param pool Pool to fill.
 * @param count Number of tracks.
 * @return One on success, or zero when the tracks could not be allocated.
 */
s32 field_packed_quaternion_track_pool_init(LibTrackPool<FieldPooledPackedQuaternionTrack>* pool, s32 count)
{
    s32 index;
    s32 words;
    s32 word;
    pool->items = new (73, D_3361F0) FieldPooledPackedQuaternionTrack[count];

    if (pool->items == 0)
    {
        func_115C20(75, D_3361F0, 0x40, count, 0, 0, 0);
        return 0;
    }

    for (index = 0; index < count; index++)
    {
        pool->items[index].state.pooled = true;
    }

    if (!pool->slots.borrowed)
    {
        delete[] pool->slots.bits;
    }

    pool->slots.count = count;
    pool->slots.words = (u32)(count + 63) >> 6;
    pool->slots.bits = new (52, D_334988) u64[pool->slots.words];
    pool->slots.borrowed = false;
    pool->count = count;
    pool->search_index = 0;
    words = pool->slots.words;

    for (word = 0; word < words; word++)
    {
        pool->slots.bits[word] = 0;
    }

    return 1;
}

FieldPooledPackedQuaternionTrack::~FieldPooledPackedQuaternionTrack()
{
}

void* func_002D4C20(void* object)
{
    FieldPrimaryVTableState* state = (FieldPrimaryVTableState*)object;
    func_002D7EF0(object);
    state->vtable = D_179540;
    return object;
}

/**
 * @brief Release every track in the pool and its storage.
 * @param pool Pool to clear.
 */
void field_packed_quaternion_track_pool_clear(LibTrackPool<FieldPooledPackedQuaternionTrack>* pool)
{
    pool->release();
}

void func_002D4E00(void)
{
    func_4815A0();
}

void FieldPooledHermiteVectorTrack::release_track()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

void FieldPooledHermiteVectorTrack::return_to_pool()
{
    free_keys();
    field_hermite_vector_track_pool_free(g_vector_curve_track_pool, this);
}

void func_002D4EB0(void)
{
    func_481620();
}

void FieldPooledVectorTrack::release_track()
{
    if (this != 0)
    {
        if (state.pooled)
        {
            return_to_pool();
        }
        else
        {
            delete this;
        }
    }
}

void FieldPooledVectorTrack::return_to_pool()
{
    free_keys();
    field_vector_track_pool_free(g_vector_track_pool, this);
}

struct ResetVector90_002C55D0 { u8 pad[0x90]; FieldVec4B value; };

void func_002D4F60(void* object)
{
    ((ResetVector90_002C55D0*)object)->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_002D6D10((FieldSequenceState20*)object);
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B track_vector_scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B track_vector_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldVectorTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;

    if (!keys || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldVectorKey*>(keys)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[0].value);
    }

    if (key < static_cast<FieldVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[0].value);
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[state.key_count - 1].value);
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldVec4B* first = lower >= 0 ? &static_cast<FieldVectorKey*>(keys)[lower].value : &single_key;
        history.clear_samples();
        history.push_sample(first->w, reinterpret_cast<const FieldVec4A*>(first));
        s32 last = state.key_count - 1;
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < static_cast<FieldVectorKey*>(keys)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < static_cast<FieldVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldVectorKey* entries = static_cast<FieldVectorKey*>(keys);
            FieldVectorKey* second = entries + upper_index;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&entries[0].value));
        }
        else if (lower < upper_index)
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + upper_index;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&second->value));
        }
        else
        {
            FieldVectorKey* second = static_cast<FieldVectorKey*>(keys) + last;
            history.push_sample(second->value.w, reinterpret_cast<const FieldVec4A*>(&static_cast<FieldVectorKey*>(keys)[upper_index].value));
        }
    }

    FieldVec4B result = history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        FieldVec4B delta = track_vector_difference(static_cast<FieldVectorKey*>(keys)[state.key_count - 1].value, static_cast<FieldVectorKey*>(keys)[0].value);
        result += track_vector_scaled((float)state.cycle_count, delta);
    }

    rate = track_vector_scaled(1.0f / g_frame_ticks, track_vector_difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}

/**
 * @brief Subtract the first three components.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return Difference, keeping the left vector's fourth component.
 */
static inline FieldVec4A sequence_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

void FieldVectorTrack::get_total_change(FieldVec4B* output) const
{
    if (keys != 0)
    {
        *output = sequence_difference(static_cast<const FieldVectorKey*>(keys)[state.key_count - 1].value, static_cast<const FieldVectorKey*>(keys)[0].value);
    }
}

void func_002D5500(const void* object, void* result)
{
    *(FieldVec4B*)result = *(const FieldVec4A*)((const u8*)object + 0xA0);
}

void func_002D5520(void* object)
{
    *(u32*)((u8*)object + 0x48) = 0;
    func_002D71E0((FieldSequenceState10*)object);
}

void func_002D5540(void* object, float* result)
{
    float* values = *(float**)((u8*)object + 4);

    if (values != 0)
    {
        s16 count = *(s16*)((u8*)object + 0x18);
        *result = values[count * 2 - 1] - values[1];
    }
}

void func_002D5570(const FieldFloat4C* object, float* result)
{
    *result = object->unk4c;
}

FieldQuaternionHistory::FieldQuaternionHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Return a vector, or a zeroed fallback when it is missing.
 * @param vector Optional vector.
 * @param zero Storage for the zero vector.
 * @return The vector, or zero after clearing it.
 */
static inline const FieldVec4A* track_vector(const FieldVec4A* vector, FieldVec4A* zero)
{
    if (!vector)
    {
        zero->x = 0.0f;
        zero->y = 0.0f;
        zero->z = 0.0f;
        zero->w = 0.0f;
        return zero;
    }

    return vector;
}

extern u8 D_1752C0[];

/** Partial callback interface with methods at offsets 0x64 through 0x70. */
class FieldCallbackDispatch70
{
public:
    virtual void slot8();

    virtual void slotc();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void slot54();

    virtual void slot58();

    virtual void slot5c();

    virtual void slot60();

    virtual void slot64();

    virtual void slot68();

    virtual void slot6c();

    virtual void slot70();

    virtual void slot74();

    virtual void slot78();

    virtual float slot7c();
};

extern u8 D_1752A0[];

extern u8 D_1752B0[];

extern u8 D_175290[];

extern u8 D_175280[];

extern u8 D_175270[];

void func_121E80(void* owner, void* object);

typedef struct PackedModePair
{
    u8 lowMode : 4;
    u8 highMode : 4;
    u8 hasModeFour : 1;
    u8 unk01_1_7 : 7;
} PackedModePair;

typedef struct PackedModesOwner
{
    u8 unk00[0x22];
    PackedModePair at22;
    u8 unk24[0x1E];
    PackedModePair at42;
    u8 unk44[0xE];
    PackedModePair at52;
} PackedModesOwner;

typedef struct FloatKeyScanEntry_text_002D55D0_08
{
    float key00;
    u8 unk04[0x4];
} FloatKeyScanEntry_text_002D55D0_08;

typedef struct FloatKeyScanOwner_text_002D55D0_08
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_08* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_08;

typedef struct FloatKeyScanEntry_text_002D55D0_10
{
    float key00;
    u8 unk04[0x8];
    float key0c;
} FloatKeyScanEntry_text_002D55D0_10;

typedef struct FloatKeyScanOwner_text_002D55D0_10
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_10* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_10;

typedef struct FloatKeyScanEntry_text_002D55D0_20
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x10];
} FloatKeyScanEntry_text_002D55D0_20;

typedef struct FloatKeyScanOwner_text_002D55D0_20
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_20* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_20;

typedef struct FloatKeyScanEntry_text_002D55D0_30
{
    float key00;
    u8 unk04[0x8];
    float key0c;
    u8 unk10[0x20];
} FloatKeyScanEntry_text_002D55D0_30;

typedef struct FloatKeyScanOwner_text_002D55D0_30
{
    u8 unk00[0x4];
    FloatKeyScanEntry_text_002D55D0_30* entries;
    u8 unk08[0x10];
    s16 count18;
    u8 unk1a[0xE];
    s16 count28;
    u8 unk2a[0xE];
    s16 count38;
    u8 unk3a[0xE];
    s16 count48;
} FloatKeyScanOwner_text_002D55D0_30;

FieldVectorHistory::FieldVectorHistory()
{
    unk00 = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldVectorHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Initialize the secondary receiver pointer and return the object.
 * @param object Receiver to initialize.
 * @return The initialized receiver.
 */
FieldPointerAt10* func_002D56A0(FieldPointerAt10* object)
{
    func_002D66B0(object);
    object->unk10 = D_1752C0;
    *(void**)object = 0;
    return object;
}

s32 FieldVectorKeyTrack::append_key_impl(const FieldVec4A* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldVectorKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldVectorKey*>(keys)[state.key_count].value.w = key;
    state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldVectorKeyTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldVectorKey*>(keys)[index].value = *value;
    static_cast<FieldVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldVectorKeyTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<FieldVectorKey*>(keys)[index].value.w;
    }

    if (value)
    {
        *value = static_cast<const FieldVectorKey*>(keys)[index].value;
    }

    return 1;
}

/** Receiver field initialized by func_002D5890 before resetting its sequence. */
struct FieldSequenceResetReceiver
{
    u8 unk00[0xB0];
    FieldVec4B value;
};

/**
 * @brief Clear the receiver's vector and reset its sequence state.
 * @param object Receiver whose vector and sequence state are reset.
 */
void func_002D5890(FieldSequenceResetReceiver* object)
{
    object->value = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    func_002D78D0((FieldSequenceState40*)object);
}

/**
 * @brief Add the first three components of two vectors.
 * @param left First vector.
 * @param right Vector to add.
 * @return left plus right, keeping left's fourth component.
 */
static inline FieldVec4B sum(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x += right.x;
    value.y += right.y;
    value.z += right.z;
    return value;
}

/**
 * @brief Return a keyframe's key.
 * @param entry Keyframe.
 * @return The key, stored in the value's fourth component.
 */
static inline float key_of(const FieldHermiteVectorKey* entry)
{
    return entry->value.w;
}

/**
 * @brief Return a track's last keyframe.
 * @param track Track with at least one keyframe.
 * @return The last keyframe.
 */
static inline FieldHermiteVectorKey& last_entry(FieldHermiteVectorTrackBase* track)
{
    return static_cast<FieldHermiteVectorKey*>(track->keys)[track->state.key_count - 1];
}

/**
 * @brief Scale all four components of a vector.
 * @param scale Factor to multiply by.
 * @param vector Vector to scale.
 * @return The scaled vector.
 */
static inline FieldVec4B scaled(float scale, const FieldVec4B& vector)
{
    FieldVec4B value(vector);
    return value *= scale;
}

/**
 * @brief Subtract the first three components of one vector from another.
 * @param left Vector to subtract from.
 * @param right Vector to subtract.
 * @return left minus right, keeping left's fourth component.
 */
static inline FieldVec4B difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4B value(left);
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(5)
/**
 * @brief Evaluate the track at a key, extrapolating past either end, and cache the value and its change per frame.
 * @param key Evaluation key.
 * @return Evaluated vector.
 */
FieldVec4A FieldHermiteVectorTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    u8 extrapolate;
    FieldVec4B result;

    if (!keys || !state.key_count)
    {
        return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldHermiteVectorKey*>(keys)[0].value);
    }

    extrapolate = 0;

    if (key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = update_cycle_count(key);

        if (state.cycle_count)
        {
            if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldHermiteVectorKey*>(keys)[0].value);
            }

            if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
            {
                return *reinterpret_cast<FieldVec4A*>(&static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].value);
            }
        }

        extrapolate = find_surrounding_keys(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (!extrapolate)
    {
        if (state.segment_lower != lower || state.segment_upper != upper)
        {
            state.segment_lower = lower;
            state.segment_upper = upper;
            FieldHermiteVectorKey* first = lower >= 0 ? static_cast<FieldHermiteVectorKey*>(keys) + lower : &single_key;
            s32 last = state.key_count - 1;

            if (upper == last && ((!(key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
                                  (key < static_cast<FieldHermiteVectorKey*>(keys)[0].value.w && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
            {
                FieldHermiteVectorKey* entries = static_cast<FieldHermiteVectorKey*>(keys);
                FieldHermiteVectorKey* second = entries + upper;
                segment.set_segment(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&entries[0].value),
                                      reinterpret_cast<const FieldVec4A*>(&entries[0].in_tangent));
            }
            else if (lower < upper)
            {
                FieldHermiteVectorKey* second = static_cast<FieldHermiteVectorKey*>(keys) + upper;
                segment.set_segment(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
            else
            {
                FieldHermiteVectorKey* second = static_cast<FieldHermiteVectorKey*>(keys) + last;
                segment.set_segment(first->value.w, second->value.w, reinterpret_cast<const FieldVec4A*>(&first->value),
                                      reinterpret_cast<const FieldVec4A*>(&first->out_tangent), reinterpret_cast<const FieldVec4A*>(&second->value),
                                      reinterpret_cast<const FieldVec4A*>(&second->in_tangent));
            }
        }

        result = lib_vector_segment_interpolate(&segment, wrapped_key);

        if (state.cycle_count && ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0)))
        {
            FieldVec4B delta =
                difference(static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].value, static_cast<FieldHermiteVectorKey*>(keys)[0].value);
            result += scaled((float)state.cycle_count, delta);
        }
    }
    else
    {
        FieldVec4B slope;

        if (wrapped_key < key)
        {
            slope = scaled(1.0f / (last_entry(this).value.w - key_of(static_cast<FieldHermiteVectorKey*>(keys) + (state.key_count - 2))),
                           static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].in_tangent);
            result = sum(static_cast<FieldHermiteVectorKey*>(keys)[state.key_count - 1].value, scaled(key - last_entry(this).value.w, slope));
        }
        else
        {
            slope = scaled(1.0f / (key_of(static_cast<FieldHermiteVectorKey*>(keys) + 1) - key_of(static_cast<FieldHermiteVectorKey*>(keys))),
                           static_cast<FieldHermiteVectorKey*>(keys)[0].out_tangent);
            result = sum(static_cast<FieldHermiteVectorKey*>(keys)[0].value, scaled(key - static_cast<FieldHermiteVectorKey*>(keys)[0].value.w, slope));
        }
    }

    rate = scaled(g_inverse_frame_ticks, difference(result, last_value));
    last_value = result;
    return *reinterpret_cast<FieldVec4A*>(&result);
}
#pragma pop

/**
 * @brief Append a keyframe.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Sort key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::append_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[state.key_count].value.w = key;
    state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    state.key_count++;
    return 1;
}

void FieldHermiteVectorTrack::add_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    add_tangent_key(value, first, second, key);
}

/**
 * @brief Replace an indexed keyframe.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
bool LibVectorCurveTrack::replace_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    return 1;
}

s32 FieldHermiteVectorTrack::insert_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return insert_tangent_key(index, key, value, first, second);
}

s32 FieldHermiteVectorTrack::set_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return set_tangent_key(index, key, value, first, second);
}

s32 FieldHermiteVectorTrack::append_key(const FieldVec4A* value, const FieldVec4A* first, const FieldVec4A* second, float key)
{
    FieldVec4A zero_first;
    FieldVec4A zero_second;
    second = track_vector(second, &zero_second);
    first = track_vector(first, &zero_first);
    return append_tangent_key(value, first, second, key);
}

/**
 * @brief Read an indexed keyframe.
 * @param index Keyframe index.
 * @param key Receives the sort key.
 * @param value Receives the value.
 * @param first Receives the first auxiliary vector.
 * @param second Receives the second auxiliary vector.
 * @return One when the index is within the capacity, otherwise zero.
 */
s32 LibVectorCurveTrack::read_key(s32 index, float* key, void* value, void* first, void* second) const
{
    if (key_array == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value.w;
    }

    if (value)
    {
        *static_cast<FieldVec4B*>(value) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].value;
    }

    if (first)
    {
        *static_cast<FieldVec4B*>(first) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].in_tangent;
    }

    if (second)
    {
        *static_cast<FieldVec4B*>(second) = static_cast<const LibVectorCurveTrackKey*>(key_array)[index].out_tangent;
    }

    return 1;
}

/** @brief Reset to a single zero keyframe at key zero. */
void LibVectorCurveTrack::reset_keys()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    set_single_key(&zero, &zero, &zero, 0.0f);
}

void func_002D64B0(const void* object, void* result)
{
    *(FieldVec4B*)result = *(const FieldVec4A*)((const u8*)object + 0xC0);
}

/**
 * @brief Return a FieldHermiteVectorTrackBase keyframe.
 * @param object Track.
 * @param index Entry index.
 * @return Entry.
 */
static inline const FieldHermiteVectorKey* track_entry(const FieldHermiteVectorTrackBase* object, s32 index)
{
    return &static_cast<const FieldHermiteVectorKey*>(object->keys)[index];
}

/**
 * @brief Return the difference between the endpoint vectors.
 * @param output Receives the difference; unchanged when there are no entries.
 */
void FieldHermiteVectorTrackBase::get_total_change(FieldVec4B* output) const
{
    if (keys != 0)
    {
        *output = sequence_difference(track_entry(this, state.key_count - 1)->value, track_entry(this, 0)->value);
    }
}

FieldPointerAt4C* func_002D6550(FieldPointerAt4C* object)
{
    object->unk4c = D_1752B0;
    return object;
}

/**
 * @brief Set the segment from the keys, values and tangents at its two ends.
 * @param from_key Key the segment starts at.
 * @param to_key Key the segment ends at.
 * @param from_value Value at the start key.
 * @param from_tangent Tangent at the start key.
 * @param to_value Value at the end key.
 * @param to_tangent Tangent at the end key.
 */
void FieldHermiteVectorSegment::set_segment(float from_key, float to_key, const FieldVec4A* from_value, const FieldVec4A* from_tangent,
                                            const FieldVec4A* to_value, const FieldVec4A* to_tangent)
{
    start_value = *from_value;
    start_key = from_key;
    start_tangent = *from_tangent;
    end_value = *to_value;
    end_key = to_key;
    end_tangent = *to_tangent;
    key_span = to_key - from_key;

    if (key_span == 0.0f)
    {
        key_span = 1.0f;
    }
}

FieldPointerAt1C* func_002D65D0(FieldPointerAt1C* object)
{
    object->unk1c = D_1752A0;
    return object;
}

FieldPointerAt1C* func_002D65F0(FieldPointerAt1C* object)
{
    object->unk1c = D_175290;
    func_002D6630((FieldResetState10*)object);
    return object;
}

void func_002D6630(FieldResetState10* object)
{
    object->unk10 = 0;
    object->unk12 = 0;
    object->unk14 = 0;
    object->unk18 = 0;
}

FieldPointerAt1C* func_002D6650(FieldPointerAt1C* object)
{
    object->unk1c = D_175280;
    func_002D6690((FieldResetState10*)object);
    return object;
}

void func_002D6690(FieldResetState10* object)
{
    object->unk10 = 0;
    object->unk12 = 0;
    object->unk14 = 0;
    object->unk18 = 0;
}

FieldPointerAt10* func_002D66B0(FieldPointerAt10* object)
{
    object->unk10 = D_175270;
    func_002D66F0((FieldResetState04*)object);
    return object;
}

void func_002D66F0(FieldResetState04* object)
{
    object->unk04 = 0;
    object->unk06 = 0;
    object->unk08 = 0;
    object->unk0c = 0;
}

/** @brief Report a pooled track that is destroyed directly, then release the track storage. */
FieldQuaternionCurveTrackBase::~FieldQuaternionCurveTrackBase()
{
    if (state.pooled)
    {
        func_115C20(312, D_336208, 0x42, 0, 0, 0, 0);
    }

    free_keys();
}

/** 48-byte keyframe of FieldQuaternionCurveTrackBase: a key, a rotation and its control rotation. */
struct FieldQuaternionCurveKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldQuaternionCurveKey();

    float key;
    FieldVec4B value;
    FieldVec4B control;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldQuaternionCurveTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    }

    keys = 0;
}

/** @brief Report a pooled track that is destroyed directly, then release the track storage. */
FieldSlerpQuaternionTrackBase::~FieldSlerpQuaternionTrackBase()
{
    if (state.pooled)
    {
        func_115C20(312, D_336208, 0x42, 0, 0, 0, 0);
    }

    // TODO: the key release lives in another unit and is typed for Lib's slerp track, which this class mirrors.
    free_channel_keys(reinterpret_cast<LibTrackRoot*>(this));
}

/** Set the low packed mode at 0x42 and record whether either mode equals four. */
void func_002D68C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the high packed mode at 0x42 and record whether either mode equals four. */
void func_002D6920(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

u32 func_002D6980(const FieldWordAt30* object)
{
    return object->unk30;
}

s16 func_002D6990(const FieldSignedHalfAt38* object)
{
    return object->unk38;
}

void func_002D69A0(FieldWords002D69A0* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldSlerpQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

void* func_002D6A10(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key into the key span and record how many spans it was past the first key.
 * @param key Key to wrap.
 * @return Wrapped key, reflected on odd cycles in ping-pong mode.
 */
float LibVectorTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorTrackKey* last_entry = key_array + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a key, starting from the cached search index.
 * @param key Key to place.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/** @brief Report a pooled track that is destroyed directly, then release the track storage. */
FieldVectorTrackBase::~FieldVectorTrackBase()
{
    if (state.pooled)
    {
        func_115C20(312, D_336208, 0x42, 0, 0, 0, 0);
    }

    free_keys();
}

void func_002D6D10(FieldSequenceState20* object)
{
    object->keys = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibVectorTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->value.w - key_array[0].value.w;
}

void func_002D6DF0(FieldSequenceState20* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void func_002D6E50(FieldSequenceState20* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 func_002D6EB0(const FieldSequenceState20* object)
{
    return object->state.cycle_count;
}

s16 func_002D6EC0(const FieldSequenceState20* object)
{
    return object->state.key_count;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D6ED0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_10* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_10*>(object);
    s16 count = receiver->count28;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

void func_002D6F20(FieldWords002D6F20* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002D6F40(const FieldFloatValueSequence28* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntryC16* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].value.w)
        {
            LibVectorTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldVectorTrackBase::evaluate_to(float key, FieldVec4B* output)
{
    *output = evaluate(key);
}

/**
 * @brief Wrap a key by the first-to-last key span.
 * @param key Key to wrap.
 * @return Key with the whole spans it is past the first key removed.
 */
float LibVectorTrackBase::wrap_key(float key) const
{
    LibVectorTrackKey* last = key_array + (state.key_count - 1);
    float first = key_array[0].value.w;
    float span = last->value.w - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

void* func_002D70D0(const FieldSequenceState10* object)
{
    return object->keys;
}

/** @brief Delete the key storage unless it is external, and clear the key pointer. */
void LibVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] key_array;
    }

    key_array = 0;
}

/** @brief Report a pooled track that is destroyed directly, then release the track storage. */
FieldFloatTrackBase::~FieldFloatTrackBase()
{
    if (state.pooled)
    {
        func_115C20(312, D_336208, 0x42, 0, 0, 0, 0);
    }

    free_keys();
}

void func_002D71E0(FieldSequenceState10* object)
{
    object->keys = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldFloatTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldFloatKey*>(keys);
    keys = new (330, D_336208) FieldFloatKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
        func_115C20(335, D_336208, 0x2C, count, 0, 0, 0);
    }
}

void func_002D7340(FieldSequenceState10* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void func_002D73A0(FieldSequenceState10* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 func_002D7400(const FieldSequenceState10* object)
{
    return object->state.cycle_count;
}

s16 func_002D7410(const FieldSequenceState10* object)
{
    return object->state.key_count;
}

float func_002D7420(void* object)
{
    return 0.0f;
}

/**
 * @brief Store the receiver's virtual float result in the supplied output.
 * @param object Receiver with the float callback at vtable offset 0x7C.
 * @param output Destination for the returned float.
 */
void func_002D7430(void* object, float* output)
{
    *output = ((FieldCallbackDispatch70*)object)->slot7c();
}

void* func_002D7460(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatKey*>(keys);
    }

    keys = 0;
}

/** @brief Report a pooled track that is destroyed directly, then release the track storage. */
FieldFloatQuaternionTrackBase::~FieldFloatQuaternionTrackBase()
{
    if (state.pooled)
    {
        func_115C20(312, D_336208, 0x42, 0, 0, 0, 0);
    }

    free_keys();
}

/** 32-byte keyframe of FieldFloatQuaternionTrackBase: a key, two extra values and a rotation quaternion at offset 0x10. */
struct FieldFloatQuaternionKey
{
    /** @brief Leave the keyframe uninitialized. */
    FieldFloatQuaternionKey();

    float key;
    float first;
    float second;
    FieldVec4B value;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldFloatQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    }

    keys = 0;
}

/**
 * @brief Normalize a key across the cached span and store its signed period count.
 * @param key Key whose period count is representable as a signed 32-bit integer.
 * @return Normalized key, with odd-period reflection selected by the control fields.
 */
float LibVectorCurveTrackBase::update_cycle_count(float key)
{
    float first = static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) || (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibVectorCurveTrackKey* last_entry = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
            float last = last_entry->value.w;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the entries around a key, starting from the cached cursor.
 * @param key Key to place.
 * @param lower Receives the lower entry index.
 * @param upper Receives the upper entry index.
 * @return One when the active end mode extends the first or last segment, otherwise zero.
 */
u8 LibVectorCurveTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < static_cast<LibVectorCurveTrackKey*>(key_array)[next].value.w))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/** @brief Report a pooled track that is destroyed directly, then release the track storage. */
FieldHermiteVectorTrackBase::~FieldHermiteVectorTrackBase()
{
    if (state.pooled)
    {
        func_115C20(312, D_336208, 0x42, 0, 0, 0, 0);
    }

    free_keys();
}

void func_002D78D0(FieldSequenceState40* object)
{
    object->keys = 0;
    object->state.before_mode = 1;
    object->state.after_mode = 1;
    object->state.key_capacity = 0;
    object->state.key_count = 0;
    object->state.search_index = -1;
    object->state.cycle_count = 0;
    object->state.segment_lower = -1;
    object->state.segment_upper = -1;
    object->state.extends_segment = 0;
    object->state.external_keys = 0;
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibVectorCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibVectorCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibVectorCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = static_cast<LibVectorCurveTrackKey*>(key_array) + last_index;
    state.span = last->value.w - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
}

void func_002D79B0(FieldSequenceState40* object, u8 mode)
{
    object->state.before_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

void func_002D7A10(FieldSequenceState40* object, u8 mode)
{
    object->state.after_mode = mode;
    object->state.extends_segment = object->state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT || object->state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT;
}

s32 func_002D7A70(const FieldSequenceState40* object)
{
    return object->state.cycle_count;
}

s16 func_002D7A80(const FieldSequenceState40* object)
{
    return object->state.key_count;
}

s32 func_002D7A90(void* object)
{
    return 0;
}

s32 func_002D7AA0(void* object)
{
    return 0;
}

s32 func_002D7AB0(void* object)
{
    return 0;
}

void func_002D7AC0(void* object)
{
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D7AD0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_30* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key0c)
        {
            return 1;
        }
    }

    return 0;
}

void func_002D7B20(FieldWords002D7B20* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002D7B40(const FieldFloatValueSequence48* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry48* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibVectorCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w)
        {
            LibVectorCurveTrackKey* entry = static_cast<LibVectorCurveTrackKey*>(key_array) + index;
            return *reinterpret_cast<const FieldVec4A*>(entry);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldHermiteVectorTrackBase::evaluate_to(float key, FieldVec4B* output)
{
    *output = evaluate(key);
}

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibVectorCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibVectorCurveTrackKey* entries = static_cast<LibVectorCurveTrackKey*>(key_array);
    LibVectorCurveTrackKey* last = entries + last_index;
    float first = entries[0].value.w;
    float span = last->value.w - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

void* func_002D7CF0(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldHermiteVectorTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldHermiteVectorKey*>(keys);
    }

    keys = 0;
}

/** @brief Report a pooled track that is destroyed directly, then release the track storage. */
FieldPackedQuaternionTrackBase::~FieldPackedQuaternionTrackBase()
{
    if (state.pooled)
    {
        func_115C20(312, D_336208, 0x42, 0, 0, 0, 0);
    }

    free_keys();
}

/** 8-byte packed keyframe of FieldPackedQuaternionTrackBase: three halfword values and a halfword key. */
struct FieldPackedQuaternionKey
{
    /**
     * @brief Copy the values and key.
     * @param entry Entry to copy.
     * @return This entry.
     */
    FieldPackedQuaternionKey& operator=(const FieldPackedQuaternionKey& entry)
    {
        values[0] = entry.values[0];
        values[1] = entry.values[1];
        values[2] = entry.values[2];
        key = entry.key;
        return *this;
    }

    s16 values[3];
    s16 key;
};

/**
 * @brief Release owned keyframe storage and clear the keyframe pointer.
 */
void FieldPackedQuaternionTrackBase::free_keys()
{
    if (!state.external_keys)
    {
        delete[] static_cast<FieldPackedQuaternionKey*>(keys);
    }

    keys = 0;
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void field_vector_track_pool_free(LibTrackPool<FieldPooledVectorTrack>* pool, FieldPooledVectorTrack* track)
{
    pool->free(track);
}

/**
 * @brief Mark a track's pool slot as free.
 * @param pool Pool that owns the track.
 * @param track Track to release.
 */
void field_hermite_vector_track_pool_free(LibTrackPool<FieldPooledHermiteVectorTrack>* pool, FieldPooledHermiteVectorTrack* track)
{
    pool->free(track);
}

FieldPackedQuaternionTrackBase::FieldPackedQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/** @brief Clear the pooled flag and reset the keyframe state. */
FieldHermiteTrackBase::FieldHermiteTrackBase()
{
    pooled = false;
    reset();
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldHermiteVectorTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldHermiteVectorKey*>(keys);
    keys = new (330, D_336208) FieldHermiteVectorKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
        func_115C20(335, D_336208, 0x2C, count, 0, 0, 0);
    }
}

FieldHermiteVectorTrackBase::FieldHermiteVectorTrackBase()
{
    state.pooled = false;
    reset();
}

FieldFloatQuaternionTrackBase::FieldFloatQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibWordTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    float first = key_array[0].key;
    float span = key_array[last_index].key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Read the value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or zero when no key matches.
 */
float LibFloatTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibFloatTrackKey* entry = key_array + index;
            return entry->value;
        }
    }

    return 0.0f;
}

float func_002D8290(const FieldFloatValueSequence18* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry8* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D82E0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_08* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_08*>(object);
    s16 count = receiver->count18;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8330(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002D8360(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8370(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_002D83A0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D83B0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D83E0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D83F0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D8420(void* object)
{
    return 0;
}

void func_002D8430(FieldFloatSequenceState24* object, s32 count, FieldFloatValueEntry8* entries)
{
    object->flags23_1 = 1;
    object->entries = entries;
    object->count1a = count;
    object->count18 = count;
    const FieldFloatValueEntry8* last = object->entries + (count - 1);
    object->range14 = last->value - object->entries[0].value;
}

FieldFloatTrackBase::FieldFloatTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D84F0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002D8520(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8530(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_002D8560(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8570(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D85A0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D85B0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D85E0(void* object)
{
    return 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldVectorTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldVectorKey*>(keys);
    keys = new (330, D_336208) FieldVectorKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
        func_115C20(335, D_336208, 0x2C, count, 0, 0, 0);
    }
}

FieldVectorTrackBase::FieldVectorTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float FieldSlerpQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    FieldSlerpQuaternionKey* entries = static_cast<FieldSlerpQuaternionKey*>(keys);
    FieldSlerpQuaternionKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldSlerpQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldSlerpQuaternionKey*>(keys)[index].key)
        {
            const FieldSlerpQuaternionKey* entry = static_cast<const FieldSlerpQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

float func_002D8830(const FieldFloatValueSequence38* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry32* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D8880(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_20* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D88D0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002D8900(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8910(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

s32 func_002D8940(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8950(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D8980(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D8990(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D89C0(void* object)
{
    return 0;
}

void func_002D89D0(FieldFloatSequenceState44* object, s32 count, FieldFloatValueEntry32* entries)
{
    object->flags43_1 = 1;
    object->entries = entries;
    object->count3a = count;
    object->count38 = count;
    const FieldFloatValueEntry32* last = object->entries + (count - 1);
    object->range34 = last->value - object->entries[0].value;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldSlerpQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldSlerpQuaternionKey*>(keys);
    keys = new (330, D_336208) FieldSlerpQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
        func_115C20(335, D_336208, 0x2C, count, 0, 0, 0);
    }
}

FieldSlerpQuaternionKey::FieldSlerpQuaternionKey()
{
}

FieldSlerpQuaternionTrackBase::FieldSlerpQuaternionTrackBase()
{
    state.pooled = false;
    reset();
}

FieldQuaternionCurveTrackBase::FieldQuaternionCurveTrackBase()
{
    state.pooled = false;
    reset();
}

/**
 * @brief Store a single keyframe in the cached vectors.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @param key Key, stored in the value's fourth component.
 */
void LibVectorCurveTrack::set_single_curve_key(const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent, float key)
{
    set_before_mode(LIB_TRACK_END_USE_PRE_START_KEY);
    single_key.value = *value;
    single_key.in_tangent = *in_tangent;
    single_key.out_tangent = *out_tangent;
    single_key.value.w = key;
}

/**
 * @brief Insert a keyframe at an index.
 * @param index Keyframe index.
 * @param key Sort key.
 * @param value Keyframe value.
 * @param in_tangent Tangent arriving at the key.
 * @param out_tangent Tangent leaving the key.
 * @return Nonzero when the keyframe was stored.
 */
s32 LibVectorCurveTrack::insert_curve_key(s32 index, float key, const FieldVec4A* value, const FieldVec4A* in_tangent, const FieldVec4A* out_tangent)
{
    s32 count;
    s32 i;

    if (key_array == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<LibVectorCurveTrackKey*>(key_array)[i] = static_cast<LibVectorCurveTrackKey*>(key_array)[i - 1];
    }

    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value = *value;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].in_tangent = *in_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].out_tangent = *out_tangent;
    static_cast<LibVectorCurveTrackKey*>(key_array)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<LibVectorCurveTrackKey*>(key_array)[0].value.w;
    }

    state.key_count++;
    return 1;
}

void FieldFloatKeyTrack::add_key_impl(const float* value, float key)
{
    set_before_mode(6);
    single_key.value = *value;
    single_key.key = key;
}

s32 FieldFloatKeyTrack::read_key(s32 index, float* key, float* value, float* first, float* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = keys[index].key;
    }

    if (value)
    {
        const FieldFloatKey* entries = keys;
        *value = entries[index].value;
    }

    return 1;
}

s32 FieldFloatKeyTrack::insert_key_impl(s32 index, float key, const float* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        keys[i] = keys[i - 1];
    }

    FieldFloatKey* entries = keys;
    entries[index].value = *value;
    keys[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - keys[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldFloatKeyTrack::set_key_impl(s32 index, float key, const float* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    FieldFloatKey* entries = keys;
    entries[index].value = *value;
    keys[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - keys[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldFloatKeyTrack::append_key_impl(const float* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    FieldFloatKey* entries = keys;
    entries[state.key_count].value = *value;
    keys[state.key_count].key = key;
    state.span = key - keys[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldVectorKeyTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_key = *value;
    single_key.w = key;
}

s32 FieldVectorKeyTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<FieldVectorKey*>(keys)[i] = static_cast<FieldVectorKey*>(keys)[i - 1];
    }

    static_cast<FieldVectorKey*>(keys)[index].value = *value;
    static_cast<FieldVectorKey*>(keys)[index].value.w = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldVectorKey*>(keys)[0].value.w;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldSlerpQuaternionKeyTrack::add_key_impl(const FieldVec4A* value, float key)
{
    set_before_mode(6);
    single_value = *value;
    single_key = key;
}

s32 FieldSlerpQuaternionKeyTrack::read_key(s32 index, float* key, FieldVec4B* value, FieldVec4B* first, FieldVec4B* second) const
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    if (key)
    {
        *key = static_cast<const FieldSlerpQuaternionKey*>(keys)[index].key;
    }

    if (value)
    {
        *value = static_cast<const FieldSlerpQuaternionKey*>(keys)[index].value;
    }

    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::insert_key_impl(s32 index, float key, const FieldVec4A* value)
{
    s32 count;
    s32 i;

    if (keys == 0)
    {
        return 0;
    }

    count = state.key_count;

    if (index >= count)
    {
        return 0;
    }

    if (count >= state.key_capacity)
    {
        return 0;
    }

    for (i = count; i > index; i--)
    {
        static_cast<FieldSlerpQuaternionKey*>(keys)[i] = static_cast<FieldSlerpQuaternionKey*>(keys)[i - 1];
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::set_key_impl(s32 index, float key, const FieldVec4A* value)
{
    if (keys == 0)
    {
        return 0;
    }

    if (index >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[index].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[index].key = key;

    if (index == state.key_count - 1)
    {
        state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    }

    state.segment_lower = -1;
    state.segment_upper = -1;
    return 1;
}

s32 FieldSlerpQuaternionKeyTrack::append_key_impl(const FieldVec4A* value, float key)
{
    if (keys == 0)
    {
        return 0;
    }

    if (state.key_count >= state.key_capacity)
    {
        return 0;
    }

    static_cast<FieldSlerpQuaternionKey*>(keys)[state.key_count].value = *value;
    static_cast<FieldSlerpQuaternionKey*>(keys)[state.key_count].key = key;
    state.span = key - static_cast<FieldSlerpQuaternionKey*>(keys)[0].key;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.key_count++;
    return 1;
}

void FieldFloatTrack::add_zero_key()
{
    float zero = 0.0f;
    add_key_impl(&zero, 0.0f);
    set_before_mode(1);
}

/**
 * @brief Evaluate the track at a key and cache the value and its change per second.
 * @param key Evaluation key.
 * @return Evaluated value.
 */
float FieldFloatTrack::evaluate(float key)
{
    s32 lower;
    s32 upper;
    float wrapped_key;
    float result;
    u8 extrapolate;

    if (!keys || !state.key_count)
    {
        return 0.0f;
    }

    if (state.search_index >= state.key_capacity)
    {
        state.search_index = 0;
    }

    if (state.key_count == 1 && (!(key < keys[0].key) || state.before_mode != LIB_TRACK_END_USE_PRE_START_KEY))
    {
        return keys[0].value;
    }

    if (key < keys[0].key && state.before_mode == LIB_TRACK_END_USE_PRE_START_KEY)
    {
        upper = 0;
        wrapped_key = key;
        lower = -1;
    }
    else
    {
        wrapped_key = fold_key(key);

        if (state.before_mode == LIB_TRACK_END_HOLD && state.cycle_count < 0)
        {
            return keys[0].value;
        }

        if (state.after_mode == LIB_TRACK_END_HOLD && state.cycle_count > 0)
        {
            return keys[state.key_count - 1].value;
        }

        extrapolate = find_segment(wrapped_key, &lower, &upper);

        if (extrapolate)
        {
            wrapped_key = key;
        }
    }

    if (state.segment_lower != lower || state.segment_upper != upper)
    {
        state.segment_lower = lower;
        state.segment_upper = upper;
        FieldFloatKey* first = lower >= 0 ? keys + lower : &single_key;
        history.sample_count = 0;
        history.next_index = 0;
        history.unk08 = 0;
        history.unk0c = 0;
        history.add_sample(first->key, first->value);
        s32 last = state.key_count - 1;
        // Keep a separate index for the upper key to preserve register allocation.
        s32 upper_index = upper;

        if (upper_index == last && ((!(key < keys[0].key) && state.after_mode == LIB_TRACK_END_CYCLE_TO_FIRST) ||
            (key < keys[0].key && state.before_mode == LIB_TRACK_END_CYCLE_TO_FIRST)))
        {
            FieldFloatKey* entries = keys;
            history.add_sample(entries[upper_index].key, entries[0].value);
        }
        else if (lower < upper_index)
        {
            FieldFloatKey* second = keys + upper_index;
            history.add_sample(second->key, second->value);
        }
        else
        {
            history.add_sample(keys[last].key, keys[upper_index].value);
        }
    }

    result = history.sample(wrapped_key);

    if ((state.before_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count < 0) ||
        (state.after_mode == LIB_TRACK_END_OFFSET_CYCLE && state.cycle_count > 0))
    {
        float delta = keys[state.key_count - 1].value - keys[0].value;
        result += delta * state.cycle_count;
    }

    rate = (result - last_value) / g_frame_ticks;
    last_value = result;
    return result;
}

void FieldVectorTrack::add_zero_key()
{
    FieldVec4A zero(0.0f, 0.0f, 0.0f, 0.0f);
    add_key_impl(&zero, 0.0f);
    set_before_mode(1);
}

/** Set the low packed mode at 0x22 and record whether either mode equals four. */
void func_002D9960(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.lowMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

/** Set the low packed mode at 0x42 and record whether either mode equals four. */
void func_002D99C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.lowMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

/** Set the low packed mode at 0x52 and record whether either mode equals four. */
void func_002D9A20(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.lowMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param key Key to store.
 * @param value Value to store.
 */
void FieldQuaternionHistory::push_sample(float key, const FieldVec4A* value)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

/**
 * @brief Store a value and key in the two-entry history and count it, up to two.
 * @param value Value to store.
 * @param key Key to store.
 */
void LibLinearFloatHistory::push_sample(const float* value, float key)
{
    values[next_index] = *value;
    keys[next_index] = key;

    if (++next_index >= 2)
    {
        next_index = 0;
    }

    if (++sample_count > 2)
    {
        sample_count = 2;
    }
}

void func_002D9B80(void* object)
{
}

void func_002D9B90(void* object)
{
}

void func_002D9BA0(void* object)
{
}

/**
 * @brief Reset 48-byte record storage, counts, packed controls, and cached indices.
 */
void LibVectorCurveTrackBase::reset_state()
{
    static_cast<LibVectorCurveTrackKey*>(key_array) = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldQuaternionCurveTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldQuaternionCurveKey*>(keys);
    keys = new (330, D_336208) FieldQuaternionCurveKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
        func_115C20(335, D_336208, 0x2C, count, 0, 0, 0);
    }
}

/**
 * @brief Bind external 48-byte records and cache their first-to-last key span.
 * @param count Positive entry count representable in the receiver count fields.
 * @param keys External storage containing the specified number of entries.
 */
void LibQuaternionCurveTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionCurveTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionCurveTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = last->key - key_array[0].key;
}

/** Set the high packed mode at 0x52 and record whether either mode equals four. */
void func_002D9D70(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at52.highMode = mode;
    receiver->at52.hasModeFour = receiver->at52.lowMode == 4 || receiver->at52.highMode == 4;
}

s32 func_002D9DD0(const FieldSequenceState40* object)
{
    return object->state.cycle_count;
}

s16 func_002D9DE0(const FieldSequenceState40* object)
{
    return object->state.key_count;
}

s32 func_002D9DF0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9E00(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002D9E30(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9E40(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002D9E70(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9E80(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

void func_002D9EB0(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002D9EC0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002D9EF0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_30* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_30*>(object);
    s16 count = receiver->count48;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

void func_002D9F40(FieldWords002D9F40* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002D9F60(const FieldFloatFirstSequence48* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatFirstEntry48* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/**
 * @brief Read the vector value associated with the first exactly equal key.
 * @param key Key to find.
 * @return Associated value, or a zero vector when no key matches.
 */
FieldVec4A LibQuaternionCurveTrackBase::find_key_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == key_array[index].key)
        {
            LibQuaternionCurveTrackKey* entry = key_array + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldQuaternionCurveTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/**
 * @brief Adjust a scalar key by whole spans determined from the endpoint records.
 * @param key Scalar key whose normalized span quotient must fit in a signed word.
 * @return Key minus the computed number of endpoint spans, or the key for zero spans.
 */
float LibQuaternionCurveTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionCurveTrackKey* entries = key_array;
    LibQuaternionCurveTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float quotient = (key - first) / span;
    s32 periods;

    if (quotient < 0.0f)
    {
        quotient -= 1.0f;
    }

    periods = quotient;

    if (periods != 0)
    {
        return key - (float)periods * span;
    }

    return key;
}

void* func_002DA110(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key across the span and store its signed cycle count.
 * @param key Key position.
 * @return Wrapped key, reflected on odd ping-pong cycles.
 */
float LibWordTrackBase::update_cycle_count(float key)
{
    float first = key_array[0].key;
    float quotient = (key - first) / state.span;

    if (key < first)
    {
        quotient -= 1.0f;
    }

    state.cycle_count = quotient;

    if (state.cycle_count)
    {
        float result = key - (float)state.cycle_count * state.span;

        if ((state.before_mode == LIB_TRACK_END_PING_PONG && state.cycle_count < 0) ||
            (state.after_mode == LIB_TRACK_END_PING_PONG && state.cycle_count > 0))
        {
            s32 last_index = state.key_count - 1;
            LibWordTrackKey* last_entry = key_array + last_index;
            float last = last_entry->key;

            if (state.cycle_count & 1)
            {
                result = first + (last - result);
            }
        }

        return result;
    }

    return key;
}

/**
 * @brief Find the keys around a position, starting from the cached search index.
 * @param key Key position.
 * @param lower Receives the lower key index.
 * @param upper Receives the upper key index.
 * @return One when an end mode extends the first or last segment, otherwise zero.
 */
u8 LibWordTrackBase::find_surrounding_keys(float key, s32* lower, s32* upper)
{
    s32 index;
    s32 count;
    s32 next;

    if (state.extends_segment)
    {
        if (state.before_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count < 0)
        {
            *lower = 0;
            *upper = 1;
            state.search_index = 0;
            return 1;
        }

        if (state.after_mode == LIB_TRACK_END_EXTEND_SEGMENT && state.cycle_count > 0)
        {
            *lower = state.key_count - 2;
            *upper = state.key_count - 1;
            state.search_index = state.key_count - 2;
            return 1;
        }
    }

    index = state.search_index;
    count = state.key_count;

    while (index > 0 && key < key_array[index].key)
    {
        index--;
    }

    index = clamp_low(index, 0);

    while ((next = index + 1) < count && !(key < key_array[next].key))
    {
        index++;
    }

    if (index >= count - 1)
    {
        *lower = count - 2;
        *upper = count - 1;
    }
    else
    {
        *lower = index;
        *upper = index + 1;
    }

    state.search_index = index;
    return 0;
}

/** @brief Reset the sequence: no keys, both end modes cycling, the search indices cleared. */
void FieldFloatQuaternionTrackBase::reset()
{
    keys = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldFloatQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldFloatQuaternionKey*>(keys);
    keys = new (330, D_336208) FieldFloatQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
        func_115C20(335, D_336208, 0x2C, count, 0, 0, 0);
    }
}

/** Set the high packed mode at 0x42 and record whether either mode equals four. */
void func_002DA4C0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at42.highMode = mode;
    receiver->at42.hasModeFour = receiver->at42.lowMode == 4 || receiver->at42.highMode == 4;
}

u32 func_002DA520(const FieldWordAt30* object)
{
    return object->unk30;
}

s16 func_002DA530(const FieldSignedHalfAt38* object)
{
    return object->unk38;
}

s32 func_002DA540(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA550(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002DA580(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA590(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002DA5C0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA5D0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

void func_002DA600(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA610(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

void func_002DA640(FieldWords002DA640* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldFloatQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

void* func_002DA6B0(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA6C0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA6F0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA720(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA750(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

/** @brief Reset the keys, counts, modes and cached indices. */
void LibWordTrackBase::reset_state()
{
    key_array = 0;
    state.before_mode = LIB_TRACK_END_CYCLE;
    state.after_mode = LIB_TRACK_END_CYCLE;
    state.key_capacity = 0;
    state.key_count = 0;
    state.search_index = -1;
    state.cycle_count = 0;
    state.segment_lower = -1;
    state.segment_upper = -1;
    state.extends_segment = 0;
    state.external_keys = 0;
}

/**
 * @brief Allocate storage for the requested keyframe count.
 * @param count Requested keyframe count.
 */
void FieldPackedQuaternionTrackBase::allocate_keys(s32 count)
{
    state.external_keys = 0;
    delete[] static_cast<FieldPackedQuaternionKey*>(keys);
    keys = new (330, D_336208) FieldPackedQuaternionKey[count];
    state.key_capacity = count;

    if (!keys)
    {
        state.key_capacity = 0;
        func_115C20(335, D_336208, 0x2C, count, 0, 0, 0);
    }
}

/**
 * @brief Bind an external keyframe array and cache its first-to-last key span.
 * @param count Keyframe count.
 * @param keys External keyframe storage.
 */
void LibQuaternionTrackBase::bind_keys(s32 count, void* keys)
{
    s32 last_index = count - 1;
    LibQuaternionTrackKey* last;
    state.external_keys = 1;
    key_array = static_cast<LibQuaternionTrackKey*>(keys);
    state.key_capacity = count;
    state.key_count = count;
    last = key_array + last_index;
    state.span = (float)last->key - (float)key_array[0].key;
}

/** Set the high packed mode at 0x22 and record whether either mode equals four. */
void func_002DA940(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at22.highMode = mode;
    receiver->at22.hasModeFour = receiver->at22.lowMode == 4 || receiver->at22.highMode == 4;
}

s32 func_002DA9A0(const FieldWordAt10* object)
{
    return object->unk10;
}

s16 func_002DA9B0(const FieldSignedHalfAt18* object)
{
    return object->unk18;
}

s32 func_002DA9C0(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x64.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DA9D0(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot64();
}

s32 func_002DAA00(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x68.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DAA10(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot68();
}

s32 func_002DAA40(void* object)
{
    return 0;
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x6C.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DAA50(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot6c();
}

void func_002DAA80(void* object)
{
}

/**
 * @brief Invoke the receiver's callback at vtable offset 0x70.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_002DAA90(void* object)
{
    ((FieldCallbackDispatch70*)object)->slot70();
}

/**
 * @brief Test whether the track has a keyframe at a key.
 * @param key Key to find.
 * @return One when a keyframe sits at the key, otherwise zero.
 */
s32 LibQuaternionTrackBase::has_key(float key) const
{
    s16 count = state.key_count;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == key_array[index].key)
        {
            return 1;
        }
    }

    return 0;
}

void func_002DAB20(FieldWords002DAB20* object)
{
    object->words[0] = 0;
    object->words[1] = 0;
    object->words[2] = 0;
    object->words[3] = 0;
}

float func_002DAB40(const FieldSignedValueSequence18* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldSignedValueEntry8* last = object->entries + lastIndex;
    return (float)last->value - (float)object->entries[0].value;
}

/**
 * @brief Read the result pointer back after the copy, as the game does.
 * @param out Result pointer.
 */
static inline void reread_result(FieldVec4A*& out)
{
    // TODO: The game reads the result pointer back through its address after the copy and never uses it. Every
    // non-volatile form I tried gets optimised away, so I'm not sure yet what the original wrote here.
    FieldVec4A* volatile* slot = &out;
    (void)*slot;
}

/**
 * @brief FieldPackedQuaternionTrackBase's field_packed_track_find_value slot: return the value of the keyframe with the supplied key.
 * @param out Receives the keyframe value, or zero when the key is absent.
 * @param track Track to search.
 * @param key Key to find.
 */
void field_packed_track_find_value(FieldVec4A* out, const FieldPackedQuaternionTrackBase* track, float key)
{
    s32 index;

    for (index = 0; index < track->state.key_count; index++)
    {
        const FieldPackedQuaternionKey* entry = static_cast<const FieldPackedQuaternionKey*>(track->keys) + index;

        if (key == entry->key)
        {
            FieldVec4A value;
            vu0_decode_short_quaternion(entry);
            vu0_store_decoded_quaternion(&value);
            *out = value;
            reread_result(out);
            return;
        }
    }

    FieldVec4A* result = out;
    result->x = 0.0f;
    result->y = 0.0f;
    result->z = 0.0f;
    result->w = 0.0f;
}

/**
 * @brief Evaluate the track at a key.
 * @param key Evaluation key.
 * @param output Receives the evaluated vector.
 */
void FieldPackedQuaternionTrackBase::evaluate_to(float key, FieldVec4B* output) const
{
    *output = evaluate(key);
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float LibQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    LibQuaternionTrackKey* entries = key_array;
    LibQuaternionTrackKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

void* func_002DAD80(const FieldPointerAt04* object)
{
    return object->unk04;
}

/**
 * @brief Wrap a key by whole spans between the first and last keys.
 * @param key Key position.
 * @return Wrapped key.
 */
float FieldFloatQuaternionTrackBase::wrap_key(float key) const
{
    s32 last_index = state.key_count - 1;
    FieldFloatQuaternionKey* entries = static_cast<FieldFloatQuaternionKey*>(keys);
    FieldFloatQuaternionKey* last = entries + last_index;
    float first = entries[0].key;
    float span = last->key - first;
    float position = (key - first) / span;
    s32 cycles;

    if (position < 0.0f)
    {
        position -= 1.0f;
    }

    cycles = (s32)position;

    if (cycles != 0)
    {
        return key - cycles * span;
    }

    return key;
}

/**
 * @brief Return the value of the first keyframe at exactly a key.
 * @param key Key to find.
 * @return Keyframe value, or a zero vector when no key matches.
 */
FieldVec4A FieldFloatQuaternionTrackBase::find_value(float key)
{
    s32 index;

    for (index = 0; index < state.key_count; index++)
    {
        if (key == static_cast<const FieldFloatQuaternionKey*>(keys)[index].key)
        {
            const FieldFloatQuaternionKey* entry = static_cast<const FieldFloatQuaternionKey*>(keys) + index;
            return *reinterpret_cast<const FieldVec4A*>(&entry->value);
        }
    }

    return FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
}

float func_002DAE80(const FieldFloatValueSequence38* object)
{
    if (object->count < 2)
    {
        return 0.0f;
    }

    s32 lastIndex = object->count - 1;
    const FieldFloatValueEntry32* last = object->entries + lastIndex;
    return last->value - object->entries[0].value;
}

/** Find a key in the receiver's fixed-size entry array. */
/** Find a key in the receiver's fixed-size entry array. */
s32 func_002DAED0(void* object, float key)
{
    FloatKeyScanOwner_text_002D55D0_20* receiver = static_cast<FloatKeyScanOwner_text_002D55D0_20*>(object);
    s16 count = receiver->count38;
    s32 index;

    for (index = 0; index < count; index++)
    {
        if (key == receiver->entries[index].key00)
        {
            return 1;
        }
    }

    return 0;
}

void func_002DAF20(FieldFloatSequenceState44* object, s32 count, FieldFloatValueEntry32* entries)
{
    object->flags43_1 = 1;
    object->entries = entries;
    object->count3a = count;
    object->count38 = count;
    const FieldFloatValueEntry32* last = object->entries + (count - 1);
    object->range34 = last->value - object->entries[0].value;
}

FieldFloatQuaternionKey::FieldFloatQuaternionKey()
{
}

FieldQuaternionCurveKey::FieldQuaternionCurveKey()
{
}
