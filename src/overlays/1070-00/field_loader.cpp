#include "include_asm.h"
#include "overlays/1070-00/text_00244310.h"
#include "overlays/1070-00/text_002E55F0.h"
#include "overlays/1070-00/text_001E2B40.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/panel.h"
#include "main/utility.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/scene.h"
#include "main/decode.h"
#include "main/system.h"
#include "overlays/lib/renderer.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "main/main.h"
#include "main/heap.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "angle.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_field_commands.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/model.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "main/sound.h"
#include "vu0.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "main/entry_table.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/script_command_tables.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/credits.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/menu_windows.h"
#include "overlays/1067-00/resource_buffer_loader.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "overlays/1067-00/status_camera.h"
#include "overlays/lib/character.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1070-00/text_00254730.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/animation.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_message_windows.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/lib/shape.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_0013C6D0.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "overlays/1067-00/animation_channels.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "main/object_list.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/sound_set.h"
#include "main/resource_queue.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_334548[];
extern const char D_3347C0[];
extern const char D_334DE8[];

/** Handle of a kind-10 scene entry: a transform owner with an image model. */
class FieldSceneImageEntry : public LibTransformOwner
{
public:
    u8 unk90[0x354];
    LibImageModel* image;
};

static const float NO_HEIGHT = 3.4028235e38f;

s32 func_0025C620(void* object);

/** @brief Destroy the thread. */
LibMovieThread::~LibMovieThread()
{
}

enum
{
    BUFFER_TABLE_CAPACITY = 512
};

/**
 * @brief Load the loader's first usable record of a kind and store the result code.
 * @param loader Loader to load through.
 * @param kind Record kind to load.
 * @param unused Second argument for install_archive_blocks.
 * @param flag Flag argument for install_archive_blocks.
 * @param loaded Result code when the load succeeds or there is no record.
 * @param failed Result code when the load fails.
 */
static inline void load_record(FieldLoader* loader, u8 kind, u32 unused, u8 flag, s8 loaded, s8 failed)
{
    FieldSceneResourceRequest* record = loader->resource_loader->find_first_record_of_kind(kind);

    if (record != 0)
    {
        if (!loader->install_archive_blocks((void*)record->buffer_address(), unused, flag, loader->load_options))
        {
            loader->load_stage = failed;
            loader->thread_active = false;
            return;
        }

        record->release_buffer();
    }

    loader->load_stage = loaded;
    loader->thread_active = false;
}

/**
 * @brief Return the field context's loader.
 * @return The loader.
 */
static inline FieldLoader* current_loader()
{
    return g_field_context_ref->context->loader;
}

/** @brief Load the record selected by the mode through the owning loader, store the result code and sleep. */
void FieldLoaderThread::run()
{
    FieldLoader* loader = current_loader();

    switch (mode)
    {
    case 0:
        load_record(loader, FIELD_RECORD_AUXILIARY_FILE, 0, 1, 1, -2);
        break;
    case 1:
        load_record(loader, FIELD_RECORD_MAP_FILE, 0, 0, 3, -3);
        break;
    case 2:
        load_record(loader, FIELD_RECORD_BASE_FILE, 1, 0, 4, -4);
        break;
    }

    resident_thread_sleep();
}

/**
 * @brief Test a point against the current field object's collision entries.
 * @param point Point to test.
 * @param height Receives the ground height.
 * @param depth Receives the push depth.
 * @return One when the first entry that reports ground has it below the point, otherwise zero.
 */
s32 FieldMapGroundTest::test(const FieldVec4A* point, float* height, float* depth)
{
    FieldMapObject* owner = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (owner == 0)
    {
        return 0;
    }

    s32 i;
    FieldHeightEntry* entry = owner->height_entries;

    if (entry == 0)
    {
        return 0;
    }

    s32 count = owner->height_entry_count;

    for (i = 0; i < count; i++, entry++)
    {
        float ground;

        if (entry->query_height(point, &ground, 50))
        {
            if (ground < point->y)
            {
                *height = ground;
                *depth = 0.5f;
                return 1;
            }

            return 0;
        }
    }

    return 0;
}

/**
 * @brief Delete the loader's worker thread.
 */
void FieldLoader::delete_worker_thread()
{
    delete thread;
    thread = 0;
}

/**
 * @brief Return the field object that owns the screen effects.
 * @return Field display object.
 */
static inline FieldDisplayScript* field_display()
{
    return g_field_context_ref->context->script;
}

/**
 * @brief Wait out the countdown, then step the current object's animation through its first 128 frames, updating its
 * kind-10 entry models, while the frame time allows; once every loader is idle, fade in, restore the hold flag and
 * release the object.
 */
void FieldLoaderStart::update()
{
    g_field_context_ref->context->script->delay = 1.0f;
    delay -= g_frame_ticks;

    if (delay > 0.0f)
    {
        return;
    }

    if (!warmup_done)
    {
        FieldObject* current;

        if (g_field_context_ref->context->loader)
        {
            current = g_field_context_ref->context->loader->current_object;
        }
        else
        {
            current = 0;
        }

        if (!current)
        {
            warmup_done = 1;
            return;
        }

        LibScene* scene = static_cast<LibScene*>(current->scene);
        LibAnimation* animation = static_cast<FieldMapObject*>(current)->animations->animation;

        if (scene && animation)
        {
            s32 count = scene->header->count;

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entry = &scene->entries[i];

                if (!entry->unk00 && entry->metadata->kind == 10)
                {
                    LibImageModel* image = static_cast<FieldSceneImageEntry*>(entry->handle)->image;

                    if (image)
                    {
                        image->update_transform_matrix();
                    }
                }
            }

            for (s32 frame = warmup_frame; frame < 128; frame++)
            {
                lib_animation_apply(animation, frame, 2);

                if (frame % 4 == 0)
                {
                    lib_renderer_update_lights(static_cast<LibRenderer*>(g_renderer));
                }

                for (s32 j = 0; j < count; j++)
                {
                    LibManagedEntry* entry = &scene->entries[j];

                    if (!entry->unk00 && entry->metadata->kind == 10)
                    {
                        FieldSceneImageEntry* model = static_cast<FieldSceneImageEntry*>(entry->handle);

                        if (model)
                        {
                            LibImageModel* image = model->image;

                            if (image && (image->draw_flags & 0x10) && frame >= 60)
                            {
                                image->set_phase_period(2);
                            }
                            else
                            {
                                model->update();

                                if (image)
                                {
                                    image->update();
                                }
                            }
                        }
                    }
                }

                if ((s32)(TIMER0_COUNT / (s8)(resident_get_system()->progressive ? 2 : 1)) > 240)
                {
                    warmup_frame = frame;
                    return;
                }
            }
        }

        warmup_done = 1;
    }

    FieldResourceLoaderList* owner = g_field_context_ref->context->loader_list;

    FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&owner->sentinel);

    for (;;)
    {
        task = static_cast<FieldResourceLoadTask*>(task->next);

        if (static_cast<void*>(&owner->sentinel) == task)
        {
            break;
        }

        if (task->get_load_kind() == FIELD_LOAD_KIND_SCRIPT)
        {
            return;
        }
    }

    if (fade_in)
    {
        start_screen_transition(field_display(), 0, 0x80000000, 0, 0, 0, 0, 30.0f, 0.0f, 0.0f);
    }

    g_field_context_ref->context->script->event_active = saved_event_active;
    g_field_context_ref->context->loader->map_ready = 1;

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 10)
    {
        context->wait_skip_count = 10;
    }

    lib_object_detach_owner(this);
    release();
}

/** @brief Destroy the start task. */
void FieldLoaderStart::release()
{
    delete this;
}

FieldLoaderStart::~FieldLoaderStart()
{
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(5)
#pragma auto_inline on
/** @brief Start the countdown and save then set the context's hold flag. */
FieldLoaderStart::FieldLoaderStart()
{
    delay = 2.0f;
    warmup_frame = 0;
    saved_event_active = g_field_context_ref->context->script->event_active != 0;
    g_field_context_ref->context->script->event_active = 1;
    g_field_context_ref->context->script->delay = 1.0f;
    warmup_done = 0;
    fade_in = 0;
}
#pragma pop

/**
 * @brief Start without a font, with a text packet of the given size.
 * @param quadwords Packet size in quadwords.
 */
inline FieldPacketDrawer::FieldPacketDrawer(s32 quadwords)
    : shared_font(0), font_image(0), packet(reinterpret_cast<FieldGsPacket*>(new (38, D_334548) LibPacketBuffer(quadwords)))
{
    unk18 = 0;
    depth = 0xFFFF;
}

// TODO: the scene load has this function inlined, which only happens with these settings.
#pragma push
#pragma auto_inline on
/**
 * @brief Create the screen text drawer if the system font resource is loaded and none exists yet.
 * @param object Unused.
 */
void create_screen_text_drawer(FieldLoader* object)
{
    void* font = g_field_context_ref->context->archives->find_entry_data('SYS', 1, 0);

    if (font != 0 && g_screen_text == 0)
    {
        g_screen_text = new (1854, D_334DE8) FieldPacketDrawer(0x2000);
        g_screen_text->unk18 = 1;
        FieldPacketDrawer* text = g_screen_text;
        text->shared_font = 1;
        text->font_image = static_cast<u8*>(font);
        g_screen_text->load_font();
        g_screen_text->depth = g_screen_overlay_depth;
        lib_screen_text_begin(g_screen_text, 0x10, 0x10);
    }
}
#pragma pop

/**
 * @brief Test whether the map window only shows the cells the player has explored.
 * @return One when there is a map window and its map image shows only explored cells.
 */
s32 FieldLoader::map_window_shows_explored_cells()
{
    FieldMapWindow* window = map_window;

    if (window == 0)
    {
        return 0;
    }

    return window->shows_explored_cells();
}

/**
 * @brief Load the base file record and store the result code.
 */
void FieldLoader::load_base_file()
{
    load_record(this, FIELD_RECORD_BASE_FILE, 1, 0, 4, -4);
}

/**
 * @brief Load the map file record and store the result code.
 */
void FieldLoader::load_map_file()
{
    load_record(this, FIELD_RECORD_MAP_FILE, 0, 0, 3, -3);
}

/**
 * @brief Load the auxiliary file record and store the result code.
 */
void FieldLoader::load_auxiliary_file()
{
    load_record(this, FIELD_RECORD_AUXILIARY_FILE, 0, 1, 1, -2);
}

/**
 * @brief Replace the loader's packet batch with a new one drawing from an image file and register it for rendering.
 * @param buffer Image file to draw from, or null to keep the current batch.
 */
void FieldLoader::replace_packet_batch(void* buffer)
{
    if (buffer == 0)
    {
        return;
    }

    if (map_window != 0)
    {
        lib_object_detach_owner(map_window);
        map_window->destroy();
        map_window = 0;
    }

    map_window = new (1766, D_334DE8) FieldMapWindow;

    if (!map_window)
    {
        func_002BB300(g_field_context_ref->context->debug_state, 0x37, 0, 0);
        return;
    }

    map_window->allocate_packet(0xC00);
    map_window->setup_image(buffer, map_index);
    static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, map_window, -1);
}

/**
 * @brief Detach an object and add it to the resident release queue. Nothing in the module calls it directly.
 * @param object Object to release.
 */
void func_0024FB90(void* object)
{
    lib_object_detach_owner(object);
    resident_enqueue_object(g_resident_release_queues, object);
}

/**
 * @brief Set the map's light scale, or start moving it to a target over a duration.
 * @param loader Field loader holding the light scale.
 * @param duration Time to reach the target; zero sets it at once.
 * @param target Light scale to reach.
 */
void move_light_scale(FieldLoader* loader, float duration, const FieldVec4B* target)
{
    if (duration == 0.0f)
    {
        loader->light_scale.set(*target);
        return;
    }

    loader->light_scale_time = duration;
    loader->light_scale_rate = (*target - loader->light_scale) * (1.0f / duration);
    loader->light_scale_target.set(*target);
}

/**
 * @brief Show or hide the current field object's scene, and clear or set flag 0 on its kind-10 entries.
 * @param visible Nonzero shows the scene and clears the flag.
 */
void FieldLoader::set_scene_visible(s32 visible)
{
    FieldObject* current = current_object;

    if (current == 0)
    {
        return;
    }

    lib_scene_set_hidden(static_cast<LibEntryManager*>(current->scene), !visible);
    LibScene* scene = static_cast<LibScene*>(current->scene);
    s32 count = scene->header->count;

    for (s32 i = 0; i < count; i++)
    {
        if (scene->entries[i].metadata->kind == 10)
        {
            LibImageModel* image = static_cast<FieldSceneImageEntry*>(scene->entries[i].handle)->image;

            if (!visible)
            {
                image->draw_flags |= 1;
            }
            else
            {
                image->draw_flags &= ~1;
            }
        }
    }
}

/**
 * @brief Handle a completed request and set state bit 2 at offset 0x60.
 * @param request Completed request.
 */
void FieldLoader::on_notify(void* request)
{
    start_scene(static_cast<FieldContextResourceLoader*>(request), 0, 0, 0.0f);
    request_complete = true;
}

/**
 * @brief Release the loader's current field object and its attached objects.
 * @param loader Loader to release.
 * @param reset_only Nonzero only resets and releases the current map object.
 * @param take_scripts Nonzero takes over the current map object's script buffers after freeing the loader's own.
 */
void release_resource_buffers(FieldLoader* loader, s32 reset_only, s32 take_scripts)
{
    FieldObject* current = loader->current_object;

    if (reset_only)
    {
        if (current != 0)
        {
            static_cast<FieldMapObject*>(current)->reset_and_release();
        }
    }
    else
    {
        if (take_scripts)
        {
            FieldMapObject* map_object = static_cast<FieldMapObject*>(current);
            map_object->script_buffers_taken = 1;
            loader->taken_script_data = reinterpret_cast<u8*>(map_object->script_data);
        }
        else
        {
            delete loader->taken_script_data;
            loader->taken_script_data = 0;
        }

        for (s32 i = 0; i < 4; i++)
        {
            if (loader->map_objects[i] != 0)
            {
                loader->map_objects[i]->release();
                loader->map_objects[i] = 0;
            }
        }

        if (loader->map_window != 0)
        {
            lib_object_detach_owner(loader->map_window);
            loader->map_window->destroy();
            loader->map_window = 0;
        }
    }

    loader->current_object = 0;
    loader->map_variant_row = 0;
}

static const float PRELOAD_PAUSE_TICKS = 30.0f;

/**
 * @brief Keep the context loader that already loads a resource with a policy, asking every other context loader to
 * stop, or start a new one.
 * @param resource_index Resource the context loader must load.
 * @param policy Auxiliary policy the context loader must use.
 * @return The kept or new context loader.
 */
FieldContextResourceLoader* FieldLoader::acquire_context_loader(s32 resource_index, u8 policy)
{
    FieldContextResourceLoader* found = 0;
    FieldResourceLoaderList* owner = g_field_context_ref->context->loader_list;
    FieldResourceLoadTask* task;
    FieldResourceLoadTask* next;

    for (next = reinterpret_cast<FieldResourceLoadTask*>(owner->sentinel.next);;)
    {
        task = next;

        if (!next || static_cast<void*>(&owner->sentinel) == next)
        {
            break;
        }

        next = static_cast<FieldResourceLoadTask*>(next->next);

        if (task->get_load_kind() == FIELD_LOAD_KIND_CONTEXT)
        {
            FieldContextResourceLoader* context_loader = static_cast<FieldContextResourceLoader*>(task);

            if (resource_index == context_loader->resource_index && policy == context_loader->auxiliary_policy)
            {
                found = context_loader;
            }
            else
            {
                task->request_removal();
            }
        }
    }

    if (!found)
    {
        found = static_cast<FieldContextResourceLoader*>(start_field_transition(this, resource_index, 0, policy));
    }
    else
    {
        preload_paused = 1;
        preload_pause_time = PRELOAD_PAUSE_TICKS;
    }

    return found;
}

/**
 * @brief Start the battle transition: create the battle preloader if there is none, then select its resources.
 * @param loader Field loader whose preload pause is started.
 * @param id Battle resource id.
 * @param level Area level.
 * @param mode Resource kind.
 * @param offset Selection mode passed to the preloader.
 * @return The battle preloader, or null when it could not be created.
 */
FieldBattleResourcePreloader* preload_battle_resources(FieldLoader* loader, u32 id, s32 level, u8 mode, s8 offset)
{
    loader->preload_paused = 1;
    loader->preload_pause_time = PRELOAD_PAUSE_TICKS;
    g_field_context_ref->context->loader_list->request_loader_removal(1);
    FieldBattleResourcePreloader* preloader = g_field_context_ref->context->battle_preloader;

    if (!preloader)
    {
        preloader = new (1643, D_334DE8) FieldBattleResourcePreloader;

        if (!preloader)
        {
            return 0;
        }

        g_field_context_ref->context->battle_preloader = preloader;
        g_field_context_ref->context->loader_list->insert(preloader);
    }

    if (id != preloader->battle_id || level != preloader->battle_level || mode != preloader->battle_formation)
    {
        preloader->set_resource_selection(id, level, mode, offset, false);
    }

    return preloader;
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

/**
 * @brief Create a context resource loader.
 * @return The new loader, or null when there is no memory for it.
 */
static inline FieldContextResourceLoader* create_context_loader()
{
    return new FieldContextResourceLoader;
}

/**
 * @brief Start a field transition: create a context resource loader for a resource and queue it.
 * @param loader Field loader whose preload pause is started.
 * @param resource_index Field resource index.
 * @param notify_loader Nonzero makes the field loader the new loader's completion callback.
 * @param policy Auxiliary-file policy.
 * @return The new loader, or null when it could not be created.
 */
void* start_field_transition(FieldLoader* loader, u32 resource_index, u32 notify_loader, u8 policy)
{
    loader->preload_paused = 1;
    loader->preload_pause_time = PRELOAD_PAUSE_TICKS;
    g_field_context_ref->context->loader_list->request_loader_removal(1);
    FieldContextResourceLoader* context_loader = create_context_loader();
    
    if (!context_loader)
    {
        func_115C20(1619, D_334DE8, 0xA050, 0, 0, 0, 0);
        return 0;
    }

    allocate_loader_requests(context_loader, FIELD_RECORD_KIND_COUNT);
    context_loader->queue_field_requests(resource_index, policy);

    if (notify_loader)
    {
        context_loader->completion_callback = static_cast<FieldCallback*>(loader);
    }

    g_field_context_ref->context->loader_list->insert(context_loader);
    return context_loader;
}

/**
 * @brief Initialize a scene-resource request's record state.
 * @return The request.
 */
FieldSceneResourceRequest* FieldSceneResourceRequest::init_record()
{
    reset_request();
    return this;
}

/**
 * @brief Find a named camera entry in the current field object's scene.
 * @param loader Loader holding the current field object.
 * @param name Entry name.
 * @return The entry, or null when there is no current object or scene.
 */
void* find_scene_camera_entry(FieldLoader* loader, const char* name)
{
    FieldObject* current = loader->current_object;

    if (current != 0 && current->scene != 0)
    {
        return lib_find_camera_entry(static_cast<LibEntryManager*>(current->scene), name);
    }

    return 0;
}

/**
 * @brief Return the lowest ground height the current field object reports under a point.
 * @param position Point to test.
 * @return The lowest height, the point's own height when none is reported, or zero without a current object.
 */
float FieldLoader::lowest_ground_height(const FieldVec4A* position)
{
    if (current_object == 0)
    {
        return 0.0f;
    }

    float heights[8];
    FieldVec4A point = *position;
    s32 count = static_cast<FieldMapObject*>(current_object)->collect_heights(&point, heights, 0, 0);
    float lowest = NO_HEIGHT;

    for (s32 i = 0; i < count; i++)
    {
        lowest = ee_min(lowest, heights[i]);
    }

    if (lowest != NO_HEIGHT)
    {
        return lowest;
    }

    return point.y;
}

/**
 * @brief Return the absolute value of a float.
 * @param value Operand.
 * @return Absolute value.
 */
static inline float abs_float(float value)
{
    return __s_abs(value);
}

/**
 * @brief Return the ground height nearest a point's height, falling back to the lowest one.
 * @param position Point to test.
 * @return The nearest height, the point's own height when none is reported, or zero without a current object.
 */
float FieldLoader::nearest_ground_height(const FieldVec4A* position)
{
    if (current_object == 0)
    {
        return 0.0f;
    }

    float heights[8];
    FieldVec4A point = *position;
    s32 count = static_cast<FieldMapObject*>(current_object)->collect_heights(&point, heights, 0, 1);
    float nearest = NO_HEIGHT;
    float best = nearest;

    for (s32 i = 0; i < count; i++)
    {
        float distance = abs_float(point.y - heights[i]);

        if (distance < best)
        {
            best = distance;
            nearest = heights[i];
        }
    }

    if (nearest != NO_HEIGHT)
    {
        return nearest;
    }

    float lowest = NO_HEIGHT;

    for (s32 i = 0; i < count; i++)
    {
        lowest = ee_min(lowest, heights[i]);
    }

    if (lowest != NO_HEIGHT)
    {
        return lowest;
    }

    return point.y;
}

/**
 * @brief Find the lowest ground height under a point within one frame's step of the point's height.
 * @param position Point to test.
 * @param height Receives the height when one is found.
 * @return Nonzero when a height was found.
 */
bool FieldLoader::ground_height_within_step(const FieldVec4A* position, float* height)
{
    float heights[8];
    bool found;
    s32 count;
    s32 i;
    float lowest;

    if (current_object == 0)
    {
        return false;
    }

    found = false;
    count = static_cast<FieldMapObject*>(current_object)->collect_heights(position, heights, 50, 0);

    if (count != 0)
    {
        lowest = NO_HEIGHT;

        for (i = 0; i < count; i++)
        {
            if (ee_abs(position->y - heights[i]) < 50.0f * field_frame_ticks())
            {
                lowest = ee_min(lowest, heights[i]);
            }
        }

        if (lowest != NO_HEIGHT)
        {
            *height = lowest;
            found = true;
        }
    }

    return found;
}

/**
 * @brief Return the ground height under a position, snapping toward a model's attachment point when one is given.
 * @param position Point to test.
 * @param object Model whose attachment decides the search, or null.
 * @return The chosen height, or zero without a current object.
 */
float FieldLoader::ground_height_at(const FieldVec4B* position, LibSecondPassTransform* object)
{
    FieldObject* current = current_object;
    float heights[8];

    if (!current)
    {
        return 0.0f;
    }

    FieldVec4B point(*position);
    bool all;

    if (object
        && (object->type_id == LIB_SHADOW_MODEL_COPY_TYPE || object->type_id == LIB_SHADOW_COPY_LIGHT_MODEL_TYPE
            || object->type_id == LIB_SHADOW_MODEL_TYPE || object->type_id == LIB_SHADOW_LIGHT_MODEL_TYPE))
    {
        LibTransform* node = reinterpret_cast<LibTransform*>(object);

        for (;;)
        {
            LibTransform* parent = node->parent_transform;

            if (!parent->parent_transform)
            {
                if (parent == current->transform)
                {
                    node = reinterpret_cast<LibTransform*>(object)->parent_transform;
                }

                break;
            }

            node = parent;
        }

        FieldVec4B origin;
        origin.x = node->transform.m[0][3];
        origin.y = node->transform.m[1][3];
        origin.z = node->transform.m[2][3];
        origin.w = 1.0f;
        point.y = origin.y;

        if (object->type_id == LIB_SHADOW_MODEL_COPY_TYPE || object->type_id == LIB_SHADOW_COPY_LIGHT_MODEL_TYPE)
        {
            FieldVec4B offset(point);
            offset -= origin;

            if (ee_sqrt_in_place(offset.x * offset.x + offset.z * offset.z) > 50.0f)
            {
                offset.w = 1.0f;
                lib_normalize4(&offset.x);
                offset *= 50.0f;
                point.x = origin.x + offset.x;
                point.z = origin.z + offset.z;
            }
        }

        all = false;
    }
    else
    {
        all = true;
    }

    s32 count = static_cast<FieldMapObject*>(current)->collect_heights(reinterpret_cast<FieldVec4A*>(&point), heights, 0, all);
    float result = NO_HEIGHT;

    if (object && (((u32)object->type_id >> 4) & 0xF) == 1)
    {
        float best = result;

        for (s32 i = 0; i < count; i++)
        {
            float drop = point.y - heights[i];

            if (heights[i] < best && drop < 75.0f && drop > -150.0f)
            {
                best = heights[i];
                result = heights[i];
            }
        }
    }
    else
    {
        for (s32 i = 0; i < count; i++)
        {
            if (abs_float(point.y - heights[i]) < 150.0f)
            {
                result = ee_min(result, heights[i]);
            }
        }
    }

    if (result != NO_HEIGHT)
    {
        return result;
    }

    for (s32 i = 0; i < count; i++)
    {
        result = ee_min(result, heights[i]);
    }

    result = result != NO_HEIGHT ? result : point.y;

    if (!object)
    {
        heights[0] = result;
    }

    return result;
}

/**
 * @brief Decode a program block into an overlay slot and initialize it.
 * @param owner Unused.
 * @param source Packed program block.
 * @param index Program number; its overlay slot is three further on.
 */
static inline void load_program(void* owner, ResidentResourceHeader* source, s32 index)
{
    void* destination;
    s32 slot = index + 3;

    destination = g_overlay_slots[slot];

    if (destination)
    {
        resident_decode_resource_block(g_resident_resource_decoder, source, destination, 0);
        FlushCache(0);
        resident_system_init_overlay(resident_get_system(), destination, slot, source->decoded_size);
    }
}

/**
 * @brief Decode a resource into the overlay slot three past the given index and initialize it there.
 * @param owner Unused.
 * @param source Encoded resource.
 * @param index Overlay index; the slot used is index + 3.
 */
void load_program_overlay(void* owner, ResidentResourceHeader* source, s32 index)
{
    load_program(owner, source, index);
}

/**
 * @brief Add every listed 'MAA' resource to the current map object's animations, under its key.
 */
void FieldLoader::register_aam_resources()
{
    FieldArchiveList* list = g_field_context_ref->context->archives;
    LibListSentinel* node = &list->sentinel;

    for (;;)
    {
        node = node->next;

        if (&list->sentinel == node)
        {
            break;
        }

        FieldArchiveLoader* entry = reinterpret_cast<FieldArchiveLoader*>(node);

        if (entry->kind == 'MAA')
        {
            static_cast<FieldMapObject*>(current_object)->add_animation(reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(entry->allocation)), entry->resource_key);
        }
    }
}

/**
 * @brief Copy or decode every block of a loaded archive into the buffers set aside for it, and hand the blocks over.
 *
 * The buffers were allocated by allocate_block_loaders and are taken in the same order.
 * @param resource Loaded archive.
 * @param unused Unused.
 * @param flag Zero copies 'ATRC' blocks packed, to be decoded later.
 * @param flags Scene load flags passed on with each map.
 * @return One, or zero when a block could not be decoded.
 */
s32 FieldLoader::install_archive_blocks(void* resource, u32 unused, u8 flag, u32 flags)
{
    FieldArchive* archive = (FieldArchive*)resource;
    // TODO: The stack layout only matches with these shared by every case, so I guess the original declared them up here.
    void* destination;
    ResidentResourceHeader* source;
    u8* buffer;
    s32 i;
    FieldArchiveLoader* loader;
    bool raw;
    s32 slot = 0;
    FieldAnimatedActor* player = g_field_context_ref->context->player;
    FieldArchiveList* list = g_field_context_ref->context->archives;
    FieldListObject** objects = map_objects;

    for (i = 0; i < archive->entry_count; i++)
    {
        switch (archive->entries[i].kind)
        {
        case 'MAP':
        {
            source = archive->block(i);

            for (s32 j = 0; j < map_object_count; j++)
            {
                buffer = buffers[slot++];

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(buffer), j))
                {
                    return 0;
                }

                set_map_data(static_cast<FieldMapObject*>(objects[j]), reinterpret_cast<u32>(buffer), flags);
            }

            break;
        }
        case 'ATRM':
        {
            source = archive->block(i);

            for (s32 j = 0; j < map_object_count; j++)
            {
                buffer = buffers[slot++];

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(buffer), j))
                {
                    return 0;
                }

                set_map_shape_resource(objects[j], buffer, 0, 0);
            }

            break;
        }
        case 'MAPA':
        {
            source = archive->block(i);

            for (s32 j = 0; j < map_object_count; j++)
            {
                buffer = buffers[slot++];

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(buffer), j))
                {
                    return 0;
                }

                static_cast<FieldMapObject*>(objects[j])->animation_data = buffer;
            }

            break;
        }
        case 'MAA':
        {
            if (objects[0])
            {
                source = archive->block(i);
                loader = (FieldArchiveLoader*)buffers[slot++];
                list->append_node(loader, -1);

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(loader->data()), 0))
                {
                    return 0;
                }
            }

            break;
        }
        case 'MMAP':
        {
            destination = buffers[slot++];
            source = archive->block(i);

            if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(destination), 0))
            {
                return 0;
            }

            break;
        }
        case 'ANIM':
        {
            loader = (FieldArchiveLoader*)buffers[slot++];

            if (loader)
            {
                list->append_node(loader, -1);
                u32 key = archive->entries[i].key;
                u32 id = (key & 0x7FFFFFFF) >> 16;

                if ((key & 0xFFFF) || id >= 0x40 || !player->base_motions_loaded)
                {
                    source = archive->block(i);
                    raw = (key & 0x80000000) != 0;
                    destination = loader->data();

                    if (raw)
                    {
                        memcpy(destination, source, archive->entries[i].size);
                    }
                    else if (!resident_decode_resource_block(g_resident_resource_decoder, source,
                                                             (void*)RESIDENT_ALIGN_RESOURCE(destination), 0))
                    {
                        return 0;
                    }
                }
            }

            break;
        }
        case 'CHAR':
        case 'ATRC':
        {
            source = archive->block(i);
            raw = (archive->entries[i].key & 0x80000000) != 0;
            loader = (FieldArchiveLoader*)buffers[slot++];

            if (loader)
            {
                list->append_node(loader, -1);
                destination = loader->data();

                if ((archive->entries[i].kind == 'ATRC' && !flag) || raw)
                {
                    memcpy(destination, source, archive->entries[i].size);
                }
                else if (!resident_decode_resource_block(g_resident_resource_decoder, source,
                                                         (void*)RESIDENT_ALIGN_RESOURCE(destination), 0))
                {
                    return 0;
                }
            }

            break;
        }
        case 'PSIF':
        {
            loader = (FieldArchiveLoader*)buffers[slot++];

            if (loader)
            {
                list->append_node(loader, -1);
                source = archive->block(i);

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(loader->data()), 0))
                {
                    return 0;
                }
            }

            break;
        }
        case 'MSE':
        {
            buffer = buffers[slot++];
            memcpy((void*)RESIDENT_ALIGN_RESOURCE(buffer), archive->block(i), archive->entries[i].size);
            upload_sound_file(g_field_context_ref->context->sounds, buffer, 7);
            break;
        }
        case 'SCE':
        {
            source = archive->block(i);

            for (s32 j = 0; j < map_object_count; j++)
            {
                buffer = buffers[slot++];

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(buffer), j))
                {
                    return 0;
                }

                static_cast<FieldMapObject*>(objects[j])->script_data = reinterpret_cast<u32>(buffer);
            }

            break;
        }
        case 'PRG':
        {
            load_program(this, (ResidentResourceHeader*)((u8*)archive + archive->entries[i].offset), (u16)archive->entries[i].key);
            has_scripts = true;
            break;
        }
        case 'ITEM':
        case 'SYS':
        {
            loader = (FieldArchiveLoader*)buffers[slot++];

            if (loader)
            {
                list->append_node(loader, -1);
                source = archive->block(i);

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(loader->data()), 0))
                {
                    return 0;
                }
            }

            break;
        }
        }
    }

    return 1;
}

/**
 * @brief Allocate a buffer for a packed block from the default heap.
 * @param source Packed block.
 * @param index Number of blocks to skip in the chain.
 * @return The buffer, or null when it could not be allocated.
 */
static inline u8* allocate_decode_buffer(ResidentResourceHeader* source, s32 index)
{
    void* heap = resident_exchange_allocation_heap(0);
    u8* buffer = resident_allocate_decode_buffer(g_resident_resource_decoder, source, index, 1);
    resident_exchange_allocation_heap(heap);
    return buffer;
}

/**
 * @brief Report on the debug screen that there was no memory for a block.
 * @param kind The block's kind, a four-character code.
 */
static inline void report_no_memory(const u32* kind)
{
    func_002BB0E0(g_field_context_ref->context->debug_state, 0x69, reinterpret_cast<const char*>(kind));
}

/**
 * @brief Allocate a buffer or block loader for every block of a loaded archive, in archive order.
 *
 * Blocks that are already listed get an empty entry.
 * @param record Request that holds the archive.
 * @param first True for the first archive of a scene; its blocks are kept when the scene changes.
 * @return One, or zero when an allocation failed.
 */
s32 FieldLoader::allocate_block_loaders(FieldSceneResourceRequest* record, bool first)
{
    u8* buffer;
    lib_settle_c_heap();
    FieldArchive* archive = reinterpret_cast<FieldArchive*>(record->buffer_address());
    FieldAnimatedActor* player = g_field_context_ref->context->player;
    FieldArchiveList* list = g_field_context_ref->context->archives;

    for (s32 i = 0; i < archive->entry_count; i++)
    {
        FlushCache(0);
        lib_settle_c_heap();
        u32 kind;

        switch (kind = archive->entries[i].kind)
        {
        case 'MAP':
        {
            ResidentResourceHeader* source = archive->block(i);

            for (s32 j = 0; j < map_object_count; j++)
            {
                buffer = allocate_decode_buffer(source, j);

                if (!buffer)
                {
                    if (g_field_context_ref->context->script->texture_transition)
                    {
                        g_field_context_ref->context->script->texture_transition->release_buffer();
                        buffer = allocate_decode_buffer(source, j);
                    }

                    if (!buffer)
                    {
                        report_no_memory(&kind);
                        return 0;
                    }
                }

                buffers[buffer_count++] = buffer;
            }

            break;
        }
        case 'ATRM':
        {
            ResidentResourceHeader* source = archive->block(i);

            for (s32 j = 0; j < map_object_count; j++)
            {
                buffer = allocate_decode_buffer(source, j);

                if (!buffer)
                {
                    report_no_memory(&kind);
                    return 0;
                }

                buffers[buffer_count++] = buffer;
            }

            break;
        }
        case 'MAPA':
        {
            ResidentResourceHeader* source = archive->block(i);

            for (s32 j = 0; j < map_object_count; j++)
            {
                buffer = allocate_decode_buffer(source, j);

                if (!buffer)
                {
                    report_no_memory(&kind);
                    return 0;
                }

                buffers[buffer_count++] = buffer;
            }

            break;
        }
        case 'MAA':
        {
            if (!map_objects[0])
            {
                func_002BB300(g_field_context_ref->context->debug_state, 12, archive->entries[i].key, 0);
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            buffer = allocate_decode_buffer(source, 0);

            if (!buffer)
            {
                report_no_memory(&kind);
                return 0;
            }

            FieldArchiveLoader* block = new (1049, D_334DE8) FieldArchiveLoader;

            if (!block)
            {
                return 0;
            }

            u32 block_key = archive->entries[i].key;
            u32 block_kind = archive->entries[i].kind;
            block->allocation = buffer;
            block->kind = block_kind;
            block->resource_key = block_key & 0x0FFFFFFF;
            block->persistent = false;
            block->started = false;
            block->key = -1;
            buffers[buffer_count++] = reinterpret_cast<u8*>(block);
            break;
        }
        case 'MMAP':
        {
            ResidentResourceHeader* source = archive->block(i);
            buffer = allocate_decode_buffer(source, 0);

            if (!buffer)
            {
                report_no_memory(&kind);
                return 0;
            }

            ground.map_image = reinterpret_cast<u32>(buffer);
            buffers[buffer_count++] = buffer;
            break;
        }
        case 'ANIM':
        {
            if (list->find_entry_data('ANIM', archive->entries[i].key, 0))
            {
                buffers[buffer_count++] = 0;
                break;
            }

            u32 key = archive->entries[i].key;
            u32 id = (key & 0x7FFFFFFF) >> 16;

            if (!(key & 0xFFFF) && id < 0x40 && player->base_motions_loaded)
            {
                buffers[buffer_count++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            bool streamed = (key & 0x80000000) != 0;

            if (streamed)
            {
                void* previous = resident_exchange_allocation_heap(0);
                buffer = new (1084, D_334DE8) u8[archive->entries[i].size];
                resident_exchange_allocation_heap(previous);

                if (!buffer)
                {
                    report_no_memory(&kind);
                    return 0;
                }
            }
            else
            {
                buffer = allocate_decode_buffer(source, 0);

                if (!buffer)
                {
                    report_no_memory(&kind);
                    return 0;
                }
            }

            FieldArchiveLoader* block = new (1096, D_334DE8) FieldArchiveLoader;

            if (!block)
            {
                return 0;
            }

            u32 block_key = archive->entries[i].key & 0x7FFFFFFF;
            u32 block_kind = archive->entries[i].kind;

            if (streamed)
            {
                block->buffer = buffer;
            }
            else
            {
                block->allocation = buffer;
            }

            block->kind = block_kind;
            block->resource_key = block_key & 0x0FFFFFFF;
            block->persistent = first;
            block->started = streamed;
            block->key = -1;
            buffers[buffer_count++] = reinterpret_cast<u8*>(block);
            break;
        }
        case 'CHAR':
        case 'ATRC':
        {
            if (list->find_entry_data(archive->entries[i].kind, archive->entries[i].key, 0))
            {
                buffers[buffer_count++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            bool raw = (archive->entries[i].key & 0x80000000) != 0;
            bool streamed;

            if ((kind == 'ATRC' && !first) || raw)
            {
                streamed = true;
                void* previous = resident_exchange_allocation_heap(0);
                buffer = new (1114, D_334DE8) u8[archive->entries[i].size];
                resident_exchange_allocation_heap(previous);

                if (!buffer)
                {
                    report_no_memory(&kind);
                    return 0;
                }
            }
            else
            {
                streamed = false;
                buffer = allocate_decode_buffer(source, 0);

                if (!buffer)
                {
                    report_no_memory(&kind);
                    return 0;
                }
            }

            FieldArchiveLoader* block = new (1127, D_334DE8) FieldArchiveLoader;

            if (!block)
            {
                return 0;
            }

            u32 block_key = (u16)archive->entries[i].key;
            u32 block_kind = archive->entries[i].kind;

            if (streamed)
            {
                block->buffer = buffer;
            }
            else
            {
                block->allocation = buffer;
            }

            block->kind = block_kind;
            block->resource_key = block_key & 0x0FFFFFFF;
            block->persistent = first;
            block->started = streamed;
            block->key = -1;
            buffers[buffer_count++] = reinterpret_cast<u8*>(block);
            break;
        }
        case 'PSIF':
        {
            if (list->find_entry_data(archive->entries[i].kind, archive->entries[i].key, 0))
            {
                buffers[buffer_count++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            buffer = allocate_decode_buffer(source, 0);

            if (!buffer)
            {
                report_no_memory(&kind);
                return 0;
            }

            FieldArchiveLoader* block = new (1146, D_334DE8) FieldArchiveLoader;

            if (!block)
            {
                return 0;
            }

            u32 block_key = archive->entries[i].key;
            u32 block_kind = archive->entries[i].kind;
            block->allocation = buffer;
            block->kind = block_kind;
            block->resource_key = block_key & 0x0FFFFFFF;
            block->persistent = first;
            block->started = false;
            block->key = -1;
            buffers[buffer_count++] = reinterpret_cast<u8*>(block);
            break;
        }
        case 'MSE':
        {
            void* previous = resident_exchange_allocation_heap(0);
            buffer = new (1155, D_334DE8) u8[archive->entries[i].size + 0x80];
            resident_exchange_allocation_heap(previous);

            if (!buffer)
            {
                report_no_memory(&kind);
                return 0;
            }

            buffers[buffer_count++] = buffer;
            break;
        }
        case 'SCE':
        {
            ResidentResourceHeader* header = archive->block(i);

            for (s32 j = 0; j < map_object_count; j++)
            {
                buffer = static_cast<u8*>(lib_allocate_highest(header->decoded_size + 0x80, 0));

                if (!buffer)
                {
                    report_no_memory(&kind);
                    return 0;
                }

                buffers[buffer_count++] = buffer;
                header = reinterpret_cast<ResidentResourceHeader*>(reinterpret_cast<u8*>(header) + header->next_offset);
            }

            break;
        }
        case 'PRG':
        {
            break;
        }
        case 'ITEM':
        case 'SYS':
        {
            if (list->find_entry_data(archive->entries[i].kind, archive->entries[i].key, 0))
            {
                buffers[buffer_count++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            buffer = allocate_decode_buffer(source, 0);

            if (!buffer)
            {
                report_no_memory(&kind);
                return 0;
            }

            FieldArchiveLoader* block = new (1213, D_334DE8) FieldArchiveLoader;

            if (!block)
            {
                return 0;
            }

            u32 block_key = archive->entries[i].key;
            u32 block_kind = archive->entries[i].kind;
            block->allocation = buffer;
            block->kind = block_kind;
            block->resource_key = block_key & 0x0FFFFFFF;
            block->persistent = first;
            block->started = false;
            block->key = -1;
            buffers[buffer_count++] = reinterpret_cast<u8*>(block);
            break;
        }
        }
    }

    return 1;
}

/**
 * @brief Read the loader's buffers through its record handler, then free the buffer table.
 * @param record Request whose buffer is read.
 * @param unused Second argument for install_archive_blocks.
 * @param flag Flag argument for install_archive_blocks.
 */
void FieldLoader::read_buffers(FieldSceneResourceRequest* record, u32 unused, u8 flag)
{
    read_record_buffers(record, 0, 1);
    install_archive_blocks((void*)record->buffer_address(), unused, flag, 0);
    delete[] buffers;
    buffers = 0;
}

/**
 * @brief Replace the loader's worker thread with a new one for a load mode and start it.
 * @param mode Load mode for the thread.
 */
inline void FieldLoader::restart_worker_thread(s8 mode)
{
    thread_active = true;
    load_stage = 0xFF - mode;
    delete thread;
    thread = 0;
    FlushCache(0);
    thread = new (970, D_334DE8) FieldLoaderThread;
    thread->mode = mode;
    resident_sliced_thread_create(thread, 300, 0x4000);
    thread->start_sliced();
}

/**
 * @brief Allocate the loader's buffer table and read a record's buffers into it.
 * @param record Request to read, or null.
 * @param mode Load mode; zero selects the first read form.
 * @param sync Nonzero to return without starting the worker thread.
 * @return One when the record was read, otherwise zero.
 */
s32 FieldLoader::read_record_buffers(FieldSceneResourceRequest* record, s8 mode, s32 sync)
{
    if (!record)
    {
        return 0;
    }

    if (!buffers)
    {
        buffers = (u8**)g_field_context_ref->context->field_heap->allocate(BUFFER_TABLE_CAPACITY * sizeof(u8*), 0);
    }

    if (!buffers)
    {
        buffers = (u8**)g_field_context_ref->context->resident_heap->allocate(BUFFER_TABLE_CAPACITY * sizeof(u8*), 0);
    }

    if (!buffers)
    {
        buffers = (u8**)lib_memalign(0x80, BUFFER_TABLE_CAPACITY * sizeof(u8*));
    }

    if (!buffers)
    {
        return 0;
    }

    memset(buffers, 0, BUFFER_TABLE_CAPACITY * sizeof(u8*));
    buffer_count = 0;

    if (!allocate_block_loaders(record, mode == 0))
    {
        for (s32 i = 0; i < BUFFER_TABLE_CAPACITY; i++)
        {
            if (buffers[i])
            {
                delete buffers[i];
            }
        }

        delete buffers;
        buffers = 0;
        return 0;
    }

    if (sync)
    {
        return 1;
    }

    restart_worker_thread(mode);
    return 1;
}

extern s16 D_3249A0[][4];
extern LibShadowGround* g_floor_query;
extern u8 D_1B6228;
extern u8 D_1B616C;
extern void* g_shadow_caster_ground;
extern void* g_particle_grid_ground;
extern u32 D_1B65A4;

extern const char D_334E00[];

void setup_map_object(FieldMapObject* object, s32 mode, s32 skip_script);

void field_controllers_clear_state_bit(void* object);

s32 func_002CDB10(ResidentContext* context);

void func_00345200();

/**
 * @brief Step the scene load: load each record in turn on the worker thread, build the scene objects, then restore the
 *        saved field state or start the scene fresh and hand control back.
 */
void FieldLoader::step_scene_load()
{
    if (thread_active)
    {
        return;
    }

    FieldContextResourceLoader* request = static_cast<FieldContextResourceLoader*>(resource_loader);
    void* table = resident_get_entry_table(resident_get_system());
    FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(table, 6));
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(table, 5));
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(table, 4);
    bool fade_from_black;
    bool show_title;
    LibListSentinel* node;
    FieldPlayerActor* player = g_field_context_ref->context->player;

    switch (load_stage)
    {
    case 0:
        if (request->load_auxiliary)
        {
            read_record_buffers(request->find_first_record_of_kind(FIELD_RECORD_AUXILIARY_FILE), 0, 0);
            return;
        }

        load_stage = 1;
    case 1:
    {
        if (request->load_auxiliary)
        {
            player->load_scene_with_shadows();
            player->motion_set = player->resource_key;
            player->play_idle_motion();
        }

        player->reset_state((load_options & LOAD_OPTION_KEEP_STATE) != 0);

        if (!fades_in)
        {
            load_stage = 2;
        }
        else
        {
            load_stage = 4;
            return;
        }
    }
    case 2:
    {
        map_object_count = 1;

        s16 id = D_3249A0[0][0];

        for (s16* row = D_3249A0[0]; id != -1; row += 4, id = *row)
        {
            if (map_index == id)
            {
                map_variant_row = (u32)row;

                for (s32 j = 1; j < 4; j++)
                {
                    if (row[j] == -1)
                    {
                        break;
                    }

                    map_object_count++;
                }

                break;
            }
        }

        for (s32 i = 0; i < map_object_count; i++)
        {
            map_objects[i] = new (526, D_334DE8) FieldMapObject;

            if (!map_objects[i])
            {
                func_115C20(528, D_334DE8, 0xA04B, 0, 0, 0, 0);
                return;
            }
        }

        load_stage = 5;
    }
    case 5:
    {
        delete thread;
        thread = 0;

        if (!(g_field_context_ref->context->input->held[1] & 0x200) &&
            read_record_buffers(request->find_first_record_of_kind(FIELD_RECORD_MAP_FILE), 1, 0))
        {
            return;
        }

        FieldTextureTransition* capture = g_field_context_ref->context->script->texture_transition;

        if (capture)
        {
            capture->destroy();
        }

        request->release_requests();
        request->request_removal();

        if (!(load_options & LOAD_OPTION_KEEP_STATE))
        {
            FieldMapChange* callback = new FieldMapChange;
            FieldMapChange* current = g_field_context_ref->context->update_callback;
            callback->start_map_change(current->map_index, reinterpret_cast<const FieldVec4B*>(&current->position), current->heading, current->start_heading,
                                       current->mode, current->camera_name, 1);
            field_set_update_callback(g_field_context_ref->context, callback);
        }

        is_loading = 0;
        thread_active = 0;
        load_stage = 0;
        return;
    }
    case 3:
    {
        delete thread;
        thread = 0;

        if (read_record_buffers(request->find_first_record_of_kind(FIELD_RECORD_BASE_FILE), 2, 0))
        {
            return;
        }

        load_stage = 4;
    }
    case 4:
    {
        delete thread;
        thread = 0;
        lib_packet_queue_sync(g_packet_queue, 0);
    }
    case 16:
    {
        request->release_requests();
        current_object = static_cast<FieldObject*>(map_objects[static_cast<s8>(map_object_index)]);
        FieldMapObject* object = static_cast<FieldMapObject*>(current_object);
        setup_map_object(object, (load_options & LOAD_OPTION_KEEP_STATE) != 0, 0);
        void* ground = (void*)this->ground.map_image;

        if (ground)
        {
            if (map_window)
            {
                lib_object_detach_owner(map_window);
                map_window->destroy();
                map_window = 0;
            }

            map_window = new (1766, D_334DE8) FieldMapWindow;

            if (!map_window)
            {
                func_002BB300(g_field_context_ref->context->debug_state, 55, 0, 0);
            }
            else
            {
                map_window->allocate_packet(0xC00);
                map_window->setup_image(ground, map_index);
                static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, map_window, -1);
            }
        }

        {
            FieldArchiveList* list = g_field_context_ref->context->archives;
            node = &list->sentinel;

            for (;;)
            {
                node = node->next;

                if (&list->sentinel == node)
                {
                    break;
                }

                FieldArchiveLoader* entry = reinterpret_cast<FieldArchiveLoader*>(node);

                if (entry->kind == 'MAA')
                {
                    static_cast<FieldMapObject*>(current_object)->add_animation(reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(entry->allocation)), entry->resource_key);
                }
            }
        }

        if (load_options & LOAD_OPTION_KEEP_STATE)
        {
            FieldMapShapeChannel* script = reinterpret_cast<FieldMapShapeChannel*>(object->shape_channel);
            script->move_source_nodes(&saved->list4);
            script->refresh_named_transforms();

            if (map_window)
            {
                map_window->set_caption(saved->map_caption);
            }
        }

        FieldCamera* camera = g_field_context_ref->context->camera;

        if (load_options & LOAD_OPTION_KEEP_STATE)
        {
            queue_named_camera_switch(camera, camera->camera_name, 3);
        }
        else
        {
            queue_named_camera_switch(camera, camera_name, 3);
        }

        reset_depth_range(camera);
        FieldCameraMotion* motion = &camera->motion;
        motion->reset_motion();
        FieldFollowMotion* follow = &camera->focus;
        follow->reset_motion();

        if ((load_options & LOAD_OPTION_START_AT_CAMERA) && object)
        {
            u8* entry = (u8*)lib_find_camera_entry(static_cast<LibEntryManager*>(object->scene), camera_name);

            if (entry && *(u8**)(entry + 0x210))
            {
                player->set_position((const FieldVec4A*)(*(u8**)(entry + 0x210) + 0x20));
            }
        }
        else if (!(load_options & LOAD_OPTION_KEEP_STATE))
        {
            player->set_position(&start_position);
            update_heading(player, start_heading, 0.0f);
        }

        follow->move_to_target(1);
        g_display->set_clear_color(0, 0, 0, 0x7F);
        memset(values->temporary_flags, 0, sizeof(values->temporary_flags));
        D_1B6228 = 4;
        g_floor_query = reinterpret_cast<LibShadowGround*>(static_cast<FieldGroundQuery*>(this));
        D_1B616C = 4;
        g_shadow_caster_ground = static_cast<FieldGroundQuery*>(this);
        g_field_context_ref->context->input->clear(0);
        g_field_context_ref->context->time_scale = 1.0f;
        g_grid_collider = reinterpret_cast<LibGridCollider*>(&D_1B65A4);
        g_particle_step_ground = reinterpret_cast<LibGridGround*>(static_cast<FieldGroundQuery*>(this));
        g_particle_grid_ground = static_cast<FieldGroundQuery*>(this);
        fade_from_black = true;
        show_title = fade_from_black;

        if (load_options & LOAD_OPTION_KEEP_STATE)
        {
            ResidentContext* context = g_field_context_ref->context;
            FieldCamera* controller = context->camera;

            if (storage->battle_result == 1 && !(saved->battle_flags & 0x100))
            {
                open_field_menu(context->menu_camera, 7, 2, 0.0f);
                LibSystemSettings* settings =
                    reinterpret_cast<LibSystemSettings*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
                settings->continue_selected = 1;
                start_screen_transition(g_field_context_ref->context->script, 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);

                g_field_context_ref->context->item_panel->slide_x = -140.0f;

                controller->mode = 0;
                saved->release_retained_resource();
                show_title = false;
            }
            else
            {
                saved->return_object_lists();
                g_field_context_ref->context->battle_area = saved->battle_area;

                if (!(load_options & LOAD_OPTION_RESTORED))
                {
                    switch (storage->battle_result)
                    {
                    case 0:
                    {
                        s32 flag = saved->enemy_battle_flag;

                        if (flag >= 0)
                        {
                            bool value = true;
                            values->temporary_flags[flag / 8] = (values->temporary_flags[flag / 8] & ~(1 << (flag % 8))) | ((value != 0) << (flag % 8));
                        }

                        break;
                    }
                    case 2:
                        player->repel_time = 200.0f;
                        break;
                    }

                    LibBattleSetupData* battle = storage->battle_setup.buffer;

                    if (!(battle->unk0DC & 4))
                    {
                        if (saved && saved->battle_music == -1)
                        {
                            FieldSoundList* music = g_field_context_ref->context->sounds;

                            if (music->pending_music >= 0)
                            {
                                music->music_stopped = 0;
                                music->fade_queued = 1;
                                music->music_start_value = 120;
                            }
                            else
                            {
                                switch_music_track(music, -1, 60, 0);
                            }
                        }
                        else
                        {
                            g_field_context_ref->context->sounds->music = -1;
                            restore_previous_music(g_field_context_ref->context->sounds, 120);
                        }
                    }
                    else if (!(battle->unk0DC & 2))
                    {
                        s16 track = battle->music;

                        if (track == -1)
                        {
                            track = 55;
                        }

                        g_field_context_ref->context->sounds->music = track;
                        g_field_context_ref->context->sounds->previous_music = track;
                    }

                    if (saved)
                    {
                        g_field_context_ref->context->disc_notice->unk34_2 = saved->unk8ed_7;
                    }
                }
                else
                {
                    FieldSoundList* music = g_field_context_ref->context->sounds;

                    if (music->pending_music >= 0)
                    {
                        music->music_stopped = 0;
                        music->fade_queued = 1;
                        music->music_start_value = 120;
                    }
                    else
                    {
                        switch_music_track(music, -1, 60, 0);
                    }
                }

                g_field_context_ref->context->sounds->restart_sounds();
                step_ground_kind = saved->step_ground_kind;
                step_sound_bank = saved->step_sound_bank;
                object->set_colour_modulation(reinterpret_cast<const LibVector4*>(&saved->player_color_modulation));
                object->door_settings = saved->door_settings;
                object->shape_heights = saved->shape_heights != 0;
                set_map_flags(object, saved->player_map_flags);

                if (controller->mode == 1)
                {
                    controller->motion.commands->append_node(new FieldSetTargetPositionCommand(0, saved->camera_position), -1);
                    controller->focus.commands->append_node(new FieldSetTargetPositionCommand(0, saved->focus_position), -1);
                }
                else if (load_options & LOAD_OPTION_RESTORED)
                {
                    u32 flags = player->actor_flags;
                    player->actor_flags = flags | 2;
                    player->set_position(&saved->player_position);
                    player->actor_flags = flags;
                    memcpy(player->shape_contacts, saved->player_shape_contacts, 0x40);
                    controller->focus.move_to_target(1);

                    if (saved->camera_mode == 3)
                    {
                        controller->mode = 3;
                        motion->target_offset = saved->camera_offset;
                        follow->target_offset = saved->focus_offset;
                    }

                    if (saved->camera_mode == 1)
                    {
                        controller->mode = 1;
                        controller->motion.commands->append_node(new FieldSetTargetPositionCommand(0, saved->camera_position), -1);
                        controller->focus.commands->append_node(new FieldSetTargetPositionCommand(0, saved->focus_position), -1);
                    }
                }

                if (saved)
                {
                    FieldDisplayScript* display = g_field_context_ref->context->script;
                    float camera_heading = saved->return_camera_heading;
                    display->return_position = saved->return_position;
                    display->return_rotation = saved->return_rotation;
                    display->return_camera_heading = camera_heading;
                    g_field_context_ref->context->action_prompt_disabled = saved->action_prompt_disabled;
                }

                uses_scene_clear_color = saved->uses_scene_clear_color;

                if (uses_scene_clear_color)
                {
                    u32 color = static_cast<LibScene*>(object->scene)->unk98;
                    g_display->set_clear_color(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, 0x7F);
                }

                g_field_context_ref->context->action_prompt_active = saved->action_prompt_active;

                if (load_options & LOAD_OPTION_RESTORED)
                {
                    create_action_prompt(1);
                }

                start_screen_transition(g_field_context_ref->context->script, 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
                g_field_context_ref->context->effects->reset_objects();
                g_field_context_ref->context->loader_manager->retire_loaders();
            }

            static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled = saved->blur_enabled;
            static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled = saved->glow_enabled;
            FieldMenuCamera* fade = g_field_context_ref->context->menu_camera;
            fade->open_packet_offset = saved->menu_packets.open_packet_offset;
            fade->open_packet = saved->menu_packets.open_packet;
            fade->close_packet_offset = saved->menu_packets.close_packet_offset;
            fade->close_packet = saved->menu_packets.close_packet;

            if (saved)
            {
                resident_remove_entry(table, 5);
                delete saved;
            }
        }
        else
        {
            FieldMenuCamera* fade = g_field_context_ref->context->menu_camera;
            fade->menu_locked = 0;
            fade->button_delay = 10.0f;
            fade->open_packet_offset = 0;
            fade->close_packet_offset = 0;
            fade->open_requested = 0;
            g_field_context_ref->context->battle_area = 0;

            if (has_scripts)
            {
                func_00345200();
            }

            step_ground_kind = 0;
            step_sound_bank = 0;
            uses_scene_clear_color = 0;
            create_action_prompt(1);

            if (current_object && static_cast<FieldMapObject*>(current_object)->script_data)
            {
                fade_from_black = false;
                FieldDisplayScript* display = g_field_context_ref->context->script;

                if (!display->effects.transition)
                {
                    start_screen_transition(display, 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
                }
            }
        }

        g_field_context_ref->context->transition_active = 0;

        if (show_title)
        {
            map_ready = 0;
            FieldLoaderStart* hold = new (820, D_334DE8) FieldLoaderStart;
            hold->fade_in = fade_from_black;
            g_update_list->append_node(hold, -1);
        }
        else
        {
            map_ready = 1;
        }

        field_controllers_clear_state_bit(g_field_context_ref->context->controllers);
        static_cast<LibRenderer*>(g_renderer)->unk4458->unk9d = 1;
        ResidentContext* context = g_field_context_ref->context;
        g_frame_ticks = 1.0f;
        g_frame_seconds = 1.0f / 60.0f;
        context->time_step = 1.0f;
        context->unkA0 = 5.0f;
        context->state_flags.time_step_hold_active = 0;
        g_field_runtime->rate = g_frame_ticks;
        reinterpret_cast<FieldVec4A&>(light_scale) = reinterpret_cast<FieldVec4A&>(base_light_scale) =
            reinterpret_cast<FieldVec4A&>(g_light_list->ambient);
        light_scale_time = 0.0f;
        this->ground.sync_load_ticks = 10.0f;
        create_screen_text_drawer(this);
        g_field_context_ref->context->item_panel->load_level_table();
        deactivate_and_release(g_field_context_ref->context->status_panel);
        g_field_context_ref->context->menu_camera->button_delay = 10.0f;

        if (request_complete)
        {
            request->request_removal();
        }

        delete[] buffers;
        buffers = 0;
        is_loading = 0;
        FieldDebugState* debug_state = g_field_context_ref->context->debug_state;
        debug_state->renderer_time_peak = 0;
        debug_state->update_time_peak = 0;
        debug_state->drawer_time_peak = 0;
        debug_state->total_time_peak = 0;
        debug_state->peak_delay = 10.0f;

        if (debug_watch != -1)
        {
            g_field_context_ref->context->debug_state->remove_watch(debug_watch);
        }

        printf(D_334E00, map_index, func_002CDB10(g_field_context_ref->context));
        break;
    }
    }
}

extern s32 D_1D5204[];

extern const char D_334E28[];

extern const char g_loader_default_camera_name[];

extern u8 g_single_payload_lists;

/**
 * @brief Start loading a scene: reset or restore the field context's state for it, stop sounds, flush the release
 *        queues and record the request, start position and camera name.
 * @param request Context resource loader for the scene.
 * @param position Start position, or null for the player's.
 * @param name Camera name, or null for the default.
 * @param heading Start heading.
 */
void FieldLoader::start_scene(FieldContextResourceLoader* request, const FieldVec4A* position, const char* name, float heading)
{
    lib_packet_queue_sync(g_packet_queue, 0);
    preload_paused = 0;
    preload_pause_time = 0;
    map_index = request->resource_index;
    ground.map_image = 0;
    FieldLoaderStorage* storage;
    FieldSavedState* saved;
    ResidentContext* context = g_field_context_ref->context;
    void* directory = resident_get_entry_table(resident_get_system());
    storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, 6));
    saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(directory, 5));
    load_options = request->load_options;
    map_object_index = g_field_resources[map_index].map_variant;
    fades_in = 0;

    if (storage->state == 2 || storage->state == 6)
    {
        has_scripts = 0;
        load_options |= LOAD_OPTION_KEEP_STATE;

        if (storage->state == 6)
        {
            load_options |= LOAD_OPTION_RESTORED;
            storage->state = 5;
        }
        else
        {
            g_field_context_ref->context->script->result = storage->battle_result;
        }

        g_single_payload_lists = context->single_payload_lists != 0;
        g_field_context_ref->context->battle_options = saved->battle_options;

        g_field_context_ref->context->item_panel->step_timer();
        g_field_context_ref->context->object_slots->register_object_slots();
        g_field_context_ref->context->event_shapes->func_002366D0();
        g_field_context_ref->context->occluders->rebuild_occluders();
        g_fixed_frame_step = saved->fixed_frame_step != 0;
        g_screen_step = saved->screen_step;
        g_field_context_ref->context->screen_step = saved->screen_step;
        g_field_context_ref->context->transition_callback = saved->transition_callback;
        strcpy(this->camera_name, g_loader_default_camera_name);
        g_field_context_ref->context->script_map_flag = saved->script_map_flag;
        g_field_context_ref->context->near_save_point = saved->near_save_point;
    }
    else
    {
        if (request->load_options >> 16)
        {
            fades_in = 1;
        }
        else
        {
            has_scripts = 0;
        }

        load_options &= ~LOAD_OPTION_KEEP_STATE;
        context->single_payload_lists = !(load_options & 1);
        g_single_payload_lists = context->single_payload_lists != 0;
        g_field_context_ref->context->event_shapes->release_nodes();
        g_field_context_ref->context->object_slots->clear_object_slots();
        g_field_context_ref->context->item_panel->on_map_load((load_options & 0x40) != 0);
        g_field_context_ref->context->occluders->release_nodes();
        g_field_context_ref->context->controllers->release_nodes();
        g_field_context_ref->context->sounds->release_nodes();
        ResidentContext* current = g_field_context_ref->context;
        ::operator delete(current->transition_callback);
        current->transition_callback = 0;
        g_field_context_ref->context->script->load_script(0, 0);
        field_set_display_blend(g_field_context_ref->context, 0.0f);
        g_field_context_ref->context->script_map_flag = 0;
        move_level(g_field_context_ref->context->sounds, 100.0f, 0.0f);
        g_field_context_ref->context->battle_options = 0;
        g_field_context_ref->context->action_prompt_disabled = 0;
        g_screen_step = 0;
        g_field_context_ref->context->screen_step = 0;
        g_ignore_object_hits = 0;
        g_fixed_frame_step = 0;
        static_cast<LibRenderer*>(g_renderer)->blur_pass->enabled = 0;
        static_cast<LibRenderer*>(g_renderer)->glow_pass->enabled = 0;

        if (name)
        {
            strncpy(this->camera_name, name, 0x10);
        }
        else
        {
            strcpy(this->camera_name, g_loader_default_camera_name);
        }

        g_field_context_ref->context->near_save_point = 0;
    }

    LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
    extra->enabled = 0;
    extra->display = 0;
    g_renderer_extra_enabled = 0;
    static_cast<LibRenderer*>(g_renderer)->unk4458->unk9c = 0;
    resident_sound_free_read_ahead(g_sound);
    release_link_shapes(1);
    release_link_colliders(1);
    g_physics_substeps = 0;
    g_field_context_ref->context->debug_state->start_delay = 10.0f;
    release_resource_buffers(this, fades_in, 0);

    if (!fades_in)
    {
        // TODO: The game passes the inverted flag as an int with no byte mask, which only this spelling gives; a plain
        // `!` adds one.
        g_field_context_ref->context->archives->destroy_listed((request->load_auxiliary != 0) ^ 1);
        g_field_context_ref->context->disc_notice->hidden = 1;
    }

    s32 i;
    FieldAnimatedActor* player = g_field_context_ref->context->player;
    FieldMotionList* motion = player->motion_list;

    if (motion)
    {
        motion->current = 0;

        for (i = 0; i < 2; i++)
        {
            if (motion->cache[i])
            {
                motion->cache[i]->release();
                motion->cache[i] = 0;
            }
        }
    }

    resident_drain_release_queues(g_resident_release_queues);

    do
    {
        g_field_context_ref->context->release_rings->release_queued(1);

        for (s32 i = 0; i < 9; i++)
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    } while (rings_pending(g_field_context_ref->context->release_rings));

    lib_settle_c_heap();
    FlushCache(0);

    debug_watch = g_field_context_ref->context->debug_state->add_watch(D_334E28, &load_stage, 1);

    if (request->load_auxiliary)
    {
        create_object_scene(player);
    }

    if (position)
    {
        start_position = *position;
    }
    else
    {
        start_position = player->position;
    }

    start_heading = heading;
    resource_loader = request;
    is_loading = 1;
    request_complete = 0;
    D_1D5204[0] = 0;
    load_stage = 0;
}

void func_121E80(void* owner, void* object);

/** Minimal observed input prefix containing a float at offset 0x04. */
struct FieldScalar04
{
    u8 unk00[4];
    float unk04;
};

/** Observed 28-byte record containing the advancement flag. */
struct FieldAdvanceRecord1C
{
    u8 unk00[0x16];
    u8 unk16_0 : 1;
    u8 unk16_1_7 : 7;
    u8 unk17[5];
};

/** Observed queue prefix containing the update flag, state, limit and index. */
struct FieldAdvanceQueue34
{
    u8 unk00[0x15];
    u8 unk15;
    u8 unk16[6];
    FieldAdvanceRecord1C* unk1c;
    u8 unk20[0x11];
    u8 unk31;
    u8 unk32;
    u8 unk33;
    union
    {
        u8 raw;
        struct
        {
            u8 bit0 : 1;
            u8 bits1_7 : 7;
        } bits;
    } unk34;
};

/**
 * @brief Test whether a list walk is back at its sentinel.
 * @param list Sentinel.
 * @param node Current node.
 * @return True at the sentinel.
 */
static inline bool list_end(const void* list, const void* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test whether an event shape's triggers include a script position, the map it leads to.
 * @param triggers The shape's trigger flags.
 * @return True when EVENT_TRIGGER_SCRIPT_POSITION is set.
 */
static inline bool leads_to_map(const u8* triggers)
{
    if (*triggers & EVENT_TRIGGER_SCRIPT_POSITION)
    {
        return true;
    }

    return false;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Test the option lock of a debug state.
 * @param state Debug state.
 * @return One when its options are locked, otherwise zero.
 */
// TODO: The shared inline tests this with one comparison; only this split with a u8 matches here.
static inline u8 options_are_locked(const FieldDebugState* state)
{
    return state->options_locked <= 0 ? 0 : 1;
}

/**
 * @brief Test whether the debug options are locked.
 * @param state Debug state, or null.
 * @return Whether there is a debug state with its options locked.
 */
static inline bool debug_options_locked(const FieldDebugState* state)
{
    return state ? options_are_locked(state) : 0;
}

/** @brief Run the loader: preload the map behind the nearest map-exit shape, and fade the light colour. */
void FieldLoader::update()
{
    if (is_loading)
    {
        step_scene_load();
        return;
    }

    if (!current_object)
    {
        return;
    }

    if (!(ground.sync_load_ticks <= 0.0f))
    {
        ground.sync_load_ticks -= g_frame_ticks;
    }

    shapes_hold_objects = 0;

    if (!g_field_context_ref->context->state_flags.battle_starting &&
        !debug_options_locked(g_field_context_ref->context->debug_state) && !g_field_context_ref->context->unkde_2 &&
        !g_field_context_ref->context->exit_requested_by_button && !g_field_context_ref->context->is_suspended &&
        !g_field_context_ref->context->state_flags.menu_open)
    {
        FieldDisplayScript* script = g_field_context_ref->context->script;

        if (preload_paused && !(preload_pause_time <= 0.0f) && !script->event_active)
        {
            float ticks = g_frame_ticks;
            preload_pause_time -= ticks;

            if (preload_pause_time <= 0.0f)
            {
                preload_pause_time = 0.0f;
                preload_paused = 0;
            }
        }

        FieldEventShapeList* shapes = g_field_context_ref->context->event_shapes;

        if (!preload_paused && shapes && shapes->node_count)
        {
            FieldVec4B player = g_field_context_ref->context->player->position;
            s32 count = shapes->node_count;
            resident_heap_do_nothing();
            FieldEventShape** areas = reinterpret_cast<FieldEventShape**>(EE_SCRATCHPAD) + count;
            float* distances = reinterpret_cast<float*>(areas + count);
            float nearest = 3.4028235e38f;
            FieldEventShape* area = reinterpret_cast<FieldEventShape*>(shapes);
            s32 found = 0;

            for (;;)
            {
                area = static_cast<FieldEventShape*>(area->next);

                if (list_end(shapes, area))
                {
                    break;
                }

                if (area->shape_kind & EVENT_SHAPE_CONDITIONAL)
                {
                    continue;
                }

                if (area->shape_kind & EVENT_SHAPE_RECT)
                {
                    FieldScriptRectShape* rect = static_cast<FieldScriptRectShape*>(area);

                    if (!leads_to_map(&rect->triggers) || rect->skip_preload)
                    {
                        continue;
                    }
                }
                else
                {
                    FieldScriptCylinderShape* cylinder = static_cast<FieldScriptCylinderShape*>(area);

                    if (!leads_to_map(&cylinder->triggers) || cylinder->skip_preload)
                    {
                        continue;
                    }
                }

                FieldVec4B offset = area->centre;
                offset -= player;
                float distance = field_length(offset);
                bool inside = false;

                if ((map_window && (map_window->map_image->flags & 1)) ||
                    (static_cast<FieldMapObject*>(current_object)->map_flags & 0x1000))
                {
                    inside = true;
                }

                if (!(nearest <= distance))
                {
                    if ((!inside && distance < 2500.0f) || (inside && distance < 500.0f))
                    {
                        shapes_hold_objects = 1;
                        areas[found] = area;
                        distances[found] = distance;
                        found++;
                        nearest = distance;
                    }
                }
            }

            if (found)
            {
                bool changed = true;

                while (changed)
                {
                    changed = false;

                    for (s32 i = 0; i < found - 1; i++)
                    {
                        float distance = distances[i];

                        if (!(distance <= distances[i + 1]))
                        {
                            changed = true;
                            FieldEventShape* swap = areas[i];
                            areas[i] = areas[i + 1];
                            distances[i] = distances[i + 1];
                            areas[i + 1] = swap;
                            distances[i + 1] = distance;
                        }
                    }
                }

                changed = false;
                FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;
                FieldEventShape* closest = areas[0];
                FieldListLinks* node = loaders->list_head();
                s32 index;

                if (closest->shape_kind & EVENT_SHAPE_RECT)
                {
                    index = static_cast<FieldScriptRectShape*>(closest)->destination_map;
                }
                else
                {
                    index = static_cast<FieldScriptCylinderShape*>(closest)->destination_map;
                }

                for (;;)
                {
                    node = node->next;

                    if (!node || list_end(&static_cast<LibUpdateList&>(*loaders), node))
                    {
                        break;
                    }

                    FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(static_cast<FieldListObject*>(node));

                    if (task->get_load_kind() == FIELD_LOAD_KIND_CONTEXT && index == static_cast<FieldContextResourceLoader*>(task)->resource_index)
                    {
                        lib_object_detach_owner(task);
                        // TODO: guessed. The walk's node is reused as the insert position; insert() gives other
                        // saved registers.
                        node = loaders->list_head();
                        static_cast<LibUpdateList&>(*loaders).insert_node_after(node, task, LibUpdateList::DEFAULT_NODE_KIND);
                        changed = true;
                        break;
                    }
                }

                if (!changed)
                {
                    FieldContextResourceLoader* loader = new FieldContextResourceLoader;

                    if (!loader)
                    {
                        func_115C20(260, D_334DE8, 0xA0D5, 0, 0, 0, 0);
                        return;
                    }

                    allocate_loader_requests(loader, FIELD_RECORD_KIND_COUNT);
                    loader->queue_field_requests(index, 0);
                    loader->preload_area = areas[0];
                    node = loaders->list_head();
                    static_cast<LibUpdateList&>(*loaders).insert_node_after(node, loader, LibUpdateList::DEFAULT_NODE_KIND);
                }
            }
            else
            {
                FieldResourceLoaderList* loaders = g_field_context_ref->context->loader_list;
                FieldListLinks* node = loaders->list_head();

                for (;;)
                {
                    node = node->next;

                    if (!node || list_end(&static_cast<LibUpdateList&>(*loaders), node))
                    {
                        break;
                    }

                    FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(static_cast<FieldListObject*>(node));

                    if (task->get_load_kind() == FIELD_LOAD_KIND_BATTLE)
                    {
                        lib_object_detach_owner(task);
                        loaders->insert(task);
                        break;
                    }
                }
            }
        }
    }

    if (!(light_scale_time <= 0.0f))
    {
        float ticks = g_frame_ticks;
        light_scale_time -= ticks;
        light_scale += light_scale_rate;

        if (light_scale_time <= 0.0f)
        {
            light_scale_time = 0.0f;
            light_scale.set(light_scale_target);
        }

        float red;
        float green;
        float blue;
        red = light_scale.x;
        blue = light_scale.z;
        green = light_scale.y;
        LibLightList* lights = g_light_list;

        if (red < 0.0f)
        {
            red = 0.0f;
        }

        if (green < 0.0f)
        {
            green = 0.0f;
        }

        if (blue < 0.0f)
        {
            blue = 0.0f;
        }

        lights->ambient.x = red;
        lights->ambient.y = green;
        lights->ambient.z = blue;
    }

    if (current_object)
    {
        current_object->update();
    }
}

/**
 * @brief Ask every listed context resource loader to remove itself.
 * @return True when every context resource loader was queued for removal.
 */
bool remove_context_loaders()
{
    FieldResourceLoaderList* manager = g_field_context_ref->context->loader_list;
    FieldListLinks* current;
    FieldListLinks* node = manager->list_head()->next;
    bool result = true;

    for (;;)
    {
        current = node;

        if (null_node(node) || static_cast<void*>(&static_cast<LibUpdateList&>(*manager)) == node)
        {
            break;
        }

        node = node->next;

        if (static_cast<FieldResourceLoadTask*>(current)->get_load_kind() == FIELD_LOAD_KIND_CONTEXT &&
            !static_cast<FieldResourceLoadTask*>(current)->request_removal())
        {
            result = false;
        }
    }

    return result;
}

extern FieldLinkGround* g_link_ground;

/** @brief Stop the loader, release its buffers and worker thread, and clear the global ground hooks. */
FieldLoader::~FieldLoader()
{
    release_resource_buffers(this, 0, 0);
    delete[] buffers;
    buffers = 0;
    delete thread;
    thread = 0;
    g_link_ground = 0;
    g_floor_query = 0;
    g_shadow_caster_ground = 0;
    g_particle_grid_ground = 0;
    g_particle_step_ground = 0;
}

/** @brief Clear the loader state, create its semaphore and install its ground test as the link-system hook. */
FieldLoader::FieldLoader()
{
    current_object = 0;
    map_window = 0;
    map_variant_row = 0;
    taken_script_data = 0;
    buffers = 0;
    thread = 0;
    map_objects[0] = 0;
    map_objects[1] = 0;
    map_objects[2] = 0;
    map_objects[3] = 0;
    preload_paused = false;
    has_scripts = false;
    preload_paused = false;
    unkf5_0 = false;
    is_loading = false;
    thread_active = false;
    uses_scene_clear_color = false;
    map_ready = false;
    map_index = 0;
    light_scale_time = 0;
    step_ground_kind = 0;
    step_sound_bank = 0;
    ground.sync_load_ticks = 0;
    preload_pause_time = 0;
    debug_watch = -1;
    semaphore.create(1, 1);
    g_link_ground = &ground;
}

/**
 * @brief Report ground at height zero under any raised point, with a fixed push depth.
 * @param point Point to test.
 * @param height Receives zero when the point is raised or NaN.
 * @param depth Receives 0.05 when the point is raised or NaN.
 * @return One for a raised or NaN point, otherwise zero.
 */
s32 FieldLinkGround::test(const FieldVec4A* point, float* height, float* depth)
{
    if (!(point->y <= 0.0f))
    {
        *height = 0.0f;
        *depth = 0.05f;
        return 1;
    }

    return 0;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 16.
 */
s32 FieldLoaderStart::get_default_list_kind()
{
    return 16;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldLoader::get_default_list_kind()
{
    return 4;
}

/** @brief Detach this object and add it to the resident release queue. */
void FieldLoader::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

extern const char D_334E40[];
extern const char D_334E60[];
extern const char D_334E70[];
extern const char D_334E90[];
extern const char D_334EB0[];
extern const char D_334ED0[];

#define FIELD_LOADER_READ_MESSAGE D_334E40
#define FIELD_LOADER_WATCH_NAME D_334E60
#define FIELD_LOADER_RECLAIMED_MESSAGE D_334E70
#define FIELD_LOADER_REMOVED_MESSAGE D_334E90
#define FIELD_LOADER_RELEASED_MESSAGE D_334EB0
#define FIELD_LOADER_DELETED_MESSAGE D_334ED0
#define FIELD_LOADER FieldResourcePreloader
#define FIELD_LOADER_REQUEST FieldPreloadRequest
#define FIELD_LOADER_ALLOCATE allocate_preload_buffer
#include "overlays/1070-00/resource_loader_methods.h"

#undef FIELD_LOADER
#undef FIELD_LOADER_REQUEST
#undef FIELD_LOADER_ALLOCATE
#define FIELD_LOADER FieldSceneResourceLoader
#define FIELD_LOADER_REQUEST FieldSceneResourceRequest
#define FIELD_LOADER_ALLOCATE allocate_scene_buffer
#include "overlays/1070-00/resource_loader_methods.h"

/**
 * @brief Find the first record of a kind whose buffer address is nonzero.
 * @param kind Record kind to find.
 * @return The record, or null when none qualifies.
 */
FieldSceneResourceRequest* FieldSceneResourceLoader::find_first_record_of_kind(u8 kind)
{
    for (s32 i = 0; i < request_count; i++)
    {
        if (requests[i].kind == kind && requests[i].buffer_address())
        {
            return &requests[i];
        }
    }

    return 0;
}

#include "overlays/1070-00/resource_loader_allocate.h"

#undef FIELD_LOADER
#undef FIELD_LOADER_REQUEST
#undef FIELD_LOADER_ALLOCATE
#define FIELD_LOADER FieldResourcePreloader
#define FIELD_LOADER_REQUEST FieldPreloadRequest
#define FIELD_LOADER_ALLOCATE allocate_preload_buffer
#include "overlays/1070-00/resource_loader_allocate.h"

/**
 * @brief Build the map's line colour with the fade as its alpha.
 * @param map Map with the fade and the colour mode.
 * @param highlighted Nonzero for the highlighted colour.
 * @return Packed colour; undefined for the hidden layout.
 */
static inline u32 map_colour(const FieldMapWindow* map, s32 highlighted)
{
    u32 colour;

    switch (map->drawn_layout)
    {
    case FIELD_MAP_LAYOUT_CORNER:
        if (highlighted)
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    case FIELD_MAP_LAYOUT_FULL:
        if (highlighted)
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    }

    return colour;
}
