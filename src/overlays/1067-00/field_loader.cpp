#include "include_asm.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_object.h"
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
#include "overlays/1067-00/field_runtime.h"
#include "angle.h"
#include "overlays/lib/heap_probe.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/save_data.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/player_actor.h"

void* func_00433BE0(u32 alignment, u32 size);

extern const char g_smcd_library_signature[];

static const float PRELOAD_PAUSE_TICKS = 30.0f;
static const float NO_HEIGHT = 3.4028235e38f;

enum
{
    BUFFER_TABLE_CAPACITY = 512
};

/** Partial holder of a field target. */
struct FieldTargetHolderE0
{
    /**
     * @brief Test the first flag of the held target's state object.
     * @return One when the target and its state object exist and the flag is set.
     */
    s32 map_window_shows_explored_cells();

    u8 unk00[0xE0];
    FieldMapWindowTexts* target;
};

/** @brief Destroy the worker thread. */
FieldLoaderThread::~FieldLoaderThread()
{
}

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

    if (record != 0 && !loader->install_archive_blocks((void*)record->buffer_address(), unused, flag, loader->load_options))
    {
        loader->load_stage = failed;
        loader->thread_active = false;
        return;
    }

    loader->load_stage = loaded;
    loader->thread_active = false;
}

/** @brief Load the record selected by the mode through the owning loader, store the result code and sleep. */
void FieldLoaderThread::run()
{
    FieldLoader* loader = reinterpret_cast<FieldLoader*>(g_field_context_ref->context->loader);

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

void func_004D1320(LibRenderer* renderer);

/** Handle of a kind-10 scene entry: a transform owner with an image model. */
class FieldSceneImageEntry : public LibTransformOwner
{
public:
    u8 unk90[0x354];
    LibObject1751A0* image;
};

/** Partial owner of the current field object's warm-up animation. */
struct FieldAnimationOwner8C
{
    u8 unk00[0x8C];
    LibAnimation* animation;
};

/** Partial current field object: the animation owner at 0xD8. */
struct FieldObjectD8
{
    u8 unk00[0xD8];
    FieldAnimationOwner8C* animation_owner;
};

/**
 * @brief Return the field object that owns the screen effects.
 * @return Field display object.
 */
static inline FieldDisplayScript* field_display()
{
    return reinterpret_cast<FieldDisplayScript*>(g_field_context_ref->context->script);
}

/**
 * @brief Wait out the countdown, then step the current object's animation through its first 128 frames, updating its
 * kind-10 entry models, while the frame time allows; once every loader is idle, fade in, restore the hold flag and
 * release the object.
 */
void FieldLoaderStart::update()
{
    g_field_context_ref->context->script->wait_timer = 1.0f;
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
        LibAnimation* animation = reinterpret_cast<FieldObjectD8*>(current)->animation_owner->animation;

        if (scene && animation)
        {
            s32 count = scene->header->count;

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entry = &scene->entries[i];

                if (!entry->unk00 && entry->metadata->kind == 10)
                {
                    LibObject1751A0* image = static_cast<FieldSceneImageEntry*>(entry->handle)->image;

                    if (image)
                    {
                        image->update_transform_matrix();
                    }
                }
            }

            for (s32 frame = warmup_frame; frame < 128; frame++)
            {
                func_004B43C0(animation, frame, 2);

                if (frame % 4 == 0)
                {
                    func_004D1320(static_cast<LibRenderer*>(g_renderer));
                }

                for (s32 j = 0; j < count; j++)
                {
                    LibManagedEntry* entry = &scene->entries[j];

                    if (!entry->unk00 && entry->metadata->kind == 10)
                    {
                        FieldSceneImageEntry* model = static_cast<FieldSceneImageEntry*>(entry->handle);

                        if (model)
                        {
                            LibObject1751A0* image = model->image;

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

    FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);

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

/** @brief Delete the object through its virtual destructor. */
void FieldLoaderStart::release()
{
    delete this;
}

FieldLoaderStart::~FieldLoaderStart()
{
}

// TODO: func_0025BC00 inlines this constructor yet it keeps its out-of-line copy, same as func_0025B8C0.
#pragma push
#pragma auto_inline on
/** @brief Start the countdown and save then set the context's hold flag. */
FieldLoaderStart::FieldLoaderStart()
{
    delay = 2.0f;
    warmup_frame = 0;
    saved_event_active = g_field_context_ref->context->script->event_active != 0;
    g_field_context_ref->context->script->event_active = 1;
    g_field_context_ref->context->script->wait_timer = 1.0f;
    warmup_done = 0;
    fade_in = 0;
}
#pragma pop

/**
 * @brief Start without a font, with a text packet of the given size.
 * @param quadwords Packet size in quadwords.
 */
inline FieldPacketDrawer::FieldPacketDrawer(s32 quadwords)
    : shared_font(0), font_image(0), packet(new (0) FieldGsPacket(quadwords))
{
    unk18 = 0;
    depth = 0xFFFF;
}

/**
 * @brief Create the screen text drawer if the system font resource is loaded and none exists yet.
 * @param object Unused.
 */
void create_screen_text_drawer(ResidentContextLoader* object)
{
    void* font = g_field_context_ref->context->archives->find_entry_data('SYS', 1, 0);

    if (font != 0 && g_screen_text == 0)
    {
        void* heap = resident_get_allocation_heap();

        if (heap)
        {
            s32 free_bytes;
            s32 used_bytes;

            if (resident_heap_measure(static_cast<ResidentHeap*>(heap), &free_bytes, &used_bytes) < 0x20100)
            {
                resident_exchange_allocation_heap(0);
            }
        }

        g_screen_text = new (0) FieldPacketDrawer(0x1000);
        resident_exchange_allocation_heap(heap);

        if (g_screen_text)
        {
            g_screen_text->unk18 = 1;
            FieldPacketDrawer* text = g_screen_text;
            text->shared_font = 1;
            text->font_image = static_cast<u8*>(font);
            g_screen_text->load_font();
            g_screen_text->depth = D_001B6694;
            func_4D76C0(g_screen_text, 0x10, 0x10);
        }
    }
}

/**
 * @brief Test the first flag of the held target's state object.
 * @return One when the target and its state object exist and the flag is set.
 */
s32 FieldTargetHolderE0::map_window_shows_explored_cells()
{
    FieldMapWindowTexts* target = this->target;

    if (target == 0)
    {
        return 0;
    }

    return field_map_shows_explored_cells(target);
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

    map_window = new (0) FieldMapWindow;
    map_window->allocate_packet(0xC00);
    map_window->setup_image(buffer, map_index);
    static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, map_window, -1);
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

    func_00472A00(static_cast<LibEntryManager*>(current->scene), !visible);
    LibScene* scene = static_cast<LibScene*>(current->scene);
    s32 count = scene->header->count;

    for (s32 i = 0; i < count; i++)
    {
        if (scene->entries[i].metadata->kind == 10)
        {
            LibObject1751A0* image = static_cast<FieldSceneImageEntry*>(scene->entries[i].handle)->image;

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
 * @brief Start the scene of a completed context loader and mark the request complete.
 * @param request Completed context resource loader.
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
        delete loader->taken_script_data;
        loader->taken_script_data = 0;
        delete loader->taken_script_messages;
        loader->taken_script_messages = 0;

        if (take_scripts && current != 0)
        {
            FieldMapObject* map_object = static_cast<FieldMapObject*>(current);
            map_object->script_buffers_taken = 1;
            loader->taken_script_data = reinterpret_cast<u8*>(map_object->script_data);
            loader->taken_script_messages = reinterpret_cast<u8*>(map_object->script_messages);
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
    FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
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
        found = static_cast<FieldContextResourceLoader*>(start_field_transition(reinterpret_cast<ResidentContextLoader*>(this), resource_index, 0, policy));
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
FieldBattleResourcePreloader* preload_battle_resources(ResidentContextLoader* loader, u32 id, s32 level, u8 mode, s8 offset)
{
    loader->preload_paused = 1;
    loader->preload_pause_time = PRELOAD_PAUSE_TICKS;
    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->field_request_loader_removal(1);
    FieldBattleResourcePreloader* preloader =
        static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->battle_preloader);

    if (!preloader)
    {
        preloader = new (0) FieldBattleResourcePreloader;

        if (!preloader)
        {
            return 0;
        }

        g_field_context_ref->context->battle_preloader = preloader;
        static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->insert(preloader);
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
 * @brief Replace a context loader's request array.
 * @param loader Loader whose requests are replaced.
 * @param count Number of requests.
 */
static inline void allocate_requests(FieldContextResourceLoader* loader, s32 count)
{
    if (loader->unk30_0)
    {
        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[count];
    }
    else
    {
        void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->field_heap);

        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[count];
        resident_exchange_allocation_heap(previous_heap);
    }

    loader->request_capacity = count;
}

/**
 * @brief Start a field transition: create a context resource loader for a resource and queue it.
 * @param loader Field loader whose preload pause is started.
 * @param resource_index Field resource index.
 * @param notify_loader Nonzero makes the field loader the new loader's completion callback.
 * @param policy Auxiliary-file policy.
 * @return The new loader, or null when it could not be created.
 */
void* start_field_transition(ResidentContextLoader* loader, u32 resource_index, u32 notify_loader, u8 policy)
{
    loader->preload_paused = 1;
    loader->preload_pause_time = PRELOAD_PAUSE_TICKS;
    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->field_request_loader_removal(1);
    FieldContextResourceLoader* context_loader = new FieldContextResourceLoader;
    allocate_requests(context_loader, FIELD_RECORD_KIND_COUNT);
    context_loader->queue_field_requests(resource_index, policy);

    if (notify_loader)
    {
        context_loader->completion_callback = static_cast<FieldCallback*>(reinterpret_cast<FieldLoader*>(loader));
    }

    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list)->insert(context_loader);
    return context_loader;
}

extern void* __vt__20FieldResourceRequest[];
extern void* __vt__25FieldSceneResourceRequest[];

// TODO: An unreferenced second copy of FieldSceneResourceRequest's constructor; nothing here calls it. A
// constructor can't be defined twice, so this one writes the vtable pointers itself.
/**
 * @brief Initialize a scene-resource request's record state.
 * @return The request.
 */
FieldSceneResourceRequest* FieldSceneResourceRequest::init_record()
{
    *reinterpret_cast<void***>(reinterpret_cast<u8*>(this) + 0x18) = __vt__20FieldResourceRequest;
    reset_request();
    *reinterpret_cast<void***>(reinterpret_cast<u8*>(this) + 0x18) = __vt__25FieldSceneResourceRequest;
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
float FieldLoader::ground_height_at(const FieldVec4B* position, LibClass172000* object)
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
        && (object->type_id == 0x110 || object->type_id == 0x111 || object->type_id == 0x120
            || object->type_id == 0x121))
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

        if (object->type_id == 0x110 || object->type_id == 0x111)
        {
            FieldVec4B offset(point);
            offset -= origin;

            if (ee_sqrt_in_place(offset.x * offset.x + offset.z * offset.z) > 50.0f)
            {
                offset.w = 1.0f;
                func_004CF640(&offset.x);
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

    if (result != NO_HEIGHT)
    {
        return result;
    }

    return point.y;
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
    FieldArchiveListView* list = g_field_context_ref->context->archives;
    FieldResourceListNode* node = &list->sentinel;

    for (;;)
    {
        node = node->next;

        if (&list->sentinel == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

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
    FieldAnimatedActor* player = (FieldAnimatedActor*)g_field_context_ref->context->player;
    FieldArchiveList* list = reinterpret_cast<FieldArchiveList*>(g_field_context_ref->context->archives);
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

                set_map_data(reinterpret_cast<FieldMapObjectDataView*>(objects[j]), reinterpret_cast<u32>(buffer), flags);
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
                        memcpy_guess(destination, source, archive->entries[i].size);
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
                    memcpy_guess(destination, source, archive->entries[i].size);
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
            memcpy_guess((void*)RESIDENT_ALIGN_RESOURCE(buffer), archive->block(i), archive->entries[i].size);
            upload_sound_file(reinterpret_cast<FieldSoundUploadView*>(g_field_context_ref->context->sounds), reinterpret_cast<u32>(buffer), 7);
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

            FlushCache(0);
            break;
        }
        case 'SMCD':
        {
            if (archive->entries[i].key == g_field_context_ref->context->language)
            {
                source = archive->block(i);

                for (s32 j = 0; j < map_object_count; j++)
                {
                    u8* raw_buffer = buffers[slot++];

                    if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(raw_buffer), j))
                    {
                        return 0;
                    }

                    if (!lib_compare_bounded_strings((const char*)RESIDENT_ALIGN_RESOURCE(raw_buffer), g_smcd_library_signature, 8))
                    {
                        static_cast<FieldMapObject*>(map_objects[j])->script_messages = reinterpret_cast<u32>(raw_buffer);
                    }
                    else
                    {
                        delete raw_buffer;
                    }
                }

                FlushCache(0);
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

/** Partial view of the display's object at offset 0x5C4, whose buffer can be given up when memory runs out. */
struct FieldSpareBufferOwner
{
    u8 unk00[0x9C4];
    void* spare_buffer;
};

/**
 * @brief Free the owner's spare buffer.
 * @param owner Owner of the buffer.
 */
static inline void release_spare_buffer(FieldSpareBufferOwner* owner)
{
    delete owner->spare_buffer;
    owner->spare_buffer = 0;
}

/**
 * @brief Allocate a buffer or block loader for every block of a loaded archive, in archive order.
 *
 * Blocks that are already listed, or that belong to another character, get an empty entry.
 * @param record Request that holds the archive.
 * @param first True for the first archive of a scene; its blocks are kept when the scene changes.
 * @return One, or zero when an allocation failed.
 */
s32 FieldLoader::allocate_block_loaders(FieldSceneResourceRequest* record, bool first)
{
    u8* buffer;
    s32 i;
    // TODO: These two only get the right stack slots when they're declared up here, not in their loops.
    s32 atrm_index;
    s32 mapa_index;
    FieldArchive* archive = (FieldArchive*)record->buffer_address();
    FieldAnimatedActor* player = (FieldAnimatedActor*)g_field_context_ref->context->player;
    FieldArchiveListView* list = (FieldArchiveListView*)g_field_context_ref->context->archives;

    for (i = 0; i < archive->entry_count; i++)
    {
        FlushCache(0);
        func_00433AA0();
        u32 kind = archive->entries[i].kind;

        switch (kind)
        {
        case 'MAP':
        {
            ResidentResourceHeader* source = archive->block(i);

            for (s32 j = 0; j < this->map_object_count; j++)
            {
                buffer = allocate_decode_buffer(source, j);

                if (!buffer)
                {
                    if (*(FieldSpareBufferOwner**)((u8*)g_field_context_ref->context->script + 0x5C4))
                    {
                        release_spare_buffer(*(FieldSpareBufferOwner**)((u8*)g_field_context_ref->context->script + 0x5C4));
                        buffer = allocate_decode_buffer(source, j);
                    }

                    if (!buffer)
                    {
                        return 0;
                    }
                }

                this->buffers[this->buffer_count++] = buffer;
            }

            break;
        }
        case 'ATRM':
        {
            ResidentResourceHeader* source = archive->block(i);
            ResidentHeap* heap = g_field_context_ref->context->spare_heap;
            ResidentResourceHeader* header = source;

            for (atrm_index = 0; atrm_index < this->map_object_count; atrm_index++)
            {
                buffer = 0;

                if (heap)
                {
                    s32 size = header->decoded_size + 0x80;
                    s32 free_bytes;
                    s32 used_bytes;

                    if (size < resident_heap_measure(heap, &free_bytes, &used_bytes))
                    {
                        buffer = (u8*)resident_heap_allocate(heap, size);
                    }
                }

                if (!buffer)
                {
                    buffer = allocate_decode_buffer(source, 0);

                    if (!buffer)
                    {
                        return 0;
                    }
                }

                header = (ResidentResourceHeader*)((u8*)header + header->next_offset);
                this->buffers[this->buffer_count++] = buffer;
            }

            break;
        }
        case 'MAPA':
        {
            ResidentResourceHeader* source = archive->block(i);
            ResidentHeap* heap = g_field_context_ref->context->spare_heap;
            ResidentResourceHeader* header = source;

            for (mapa_index = 0; mapa_index < this->map_object_count; mapa_index++)
            {
                buffer = 0;

                if (heap)
                {
                    s32 size = header->decoded_size + 0x80;
                    s32 free_bytes;
                    s32 used_bytes;

                    if (size < resident_heap_measure(heap, &free_bytes, &used_bytes))
                    {
                        buffer = (u8*)resident_heap_allocate(heap, size);
                    }
                }

                if (!buffer)
                {
                    buffer = allocate_decode_buffer(source, 0);

                    if (!buffer)
                    {
                        return 0;
                    }
                }

                header = (ResidentResourceHeader*)((u8*)header + header->next_offset);
                this->buffers[this->buffer_count++] = buffer;
            }

            break;
        }
        case 'MAA':
        {
            if (this->map_objects[0])
            {
                ResidentResourceHeader* source = archive->block(i);
                buffer = allocate_decode_buffer(source, 0);

                if (!buffer)
                {
                    return 0;
                }

                FieldArchiveLoader* block = new (0) FieldArchiveLoader;

                if (!block)
                {
                    return 0;
                }

                u32 key = archive->entries[i].key;
                u32 block_kind = archive->entries[i].kind;
                block->allocation = buffer;
                block->kind = block_kind;
                block->resource_key = key & 0x0FFFFFFF;
                block->persistent = false;
                block->started = false;
                block->key = -1;
                this->buffers[this->buffer_count++] = (u8*)block;
            }

            break;
        }
        case 'MMAP':
        {
            ResidentResourceHeader* source = archive->block(i);
            buffer = allocate_decode_buffer(source, 0);

            if (!buffer)
            {
                return 0;
            }

            this->ground.map_image = (u32)buffer;
            this->buffers[this->buffer_count++] = buffer;
            break;
        }
        case 'ANIM':
        {
            if (list->find_entry_data('ANIM', archive->entries[i].key, 0))
            {
                this->buffers[this->buffer_count++] = 0;
                break;
            }

            u32 key = archive->entries[i].key;
            u32 id = (key & 0x7FFFFFFF) >> 16;

            if (!(key & 0xFFFF) && id < 0x40 && player->base_motions_loaded)
            {
                this->buffers[this->buffer_count++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            bool streamed = (key & 0x80000000) != 0;

            if (streamed)
            {
                void* previous = resident_exchange_allocation_heap(0);
                buffer = new (0) u8[archive->entries[i].size];
                resident_exchange_allocation_heap(previous);

                if (!buffer)
                {
                    return 0;
                }
            }
            else
            {
                buffer = allocate_decode_buffer(source, 0);

                if (!buffer)
                {
                    return 0;
                }
            }

            FieldArchiveLoader* block = new (0) FieldArchiveLoader;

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
            this->buffers[this->buffer_count++] = (u8*)block;
            break;
        }
        case 'CHAR':
        case 'ATRC':
        {
            if (list->find_entry_data(kind, archive->entries[i].key, 0))
            {
                this->buffers[this->buffer_count++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            bool raw = (archive->entries[i].key & 0x80000000) != 0;
            bool streamed;

            if ((kind == 'ATRC' && !first) || raw)
            {
                streamed = true;
                void* previous = resident_exchange_allocation_heap(0);
                buffer = new (0) u8[archive->entries[i].size];
                resident_exchange_allocation_heap(previous);

                if (!buffer)
                {
                    return 0;
                }
            }
            else
            {
                streamed = false;
                buffer = allocate_decode_buffer(source, 0);

                if (!buffer)
                {
                    return 0;
                }
            }

            FieldArchiveLoader* block = new (0) FieldArchiveLoader;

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
            this->buffers[this->buffer_count++] = (u8*)block;
            break;
        }
        case 'PSIF':
        {
            if (list->find_entry_data(kind, archive->entries[i].key, 0))
            {
                this->buffers[this->buffer_count++] = 0;
                break;
            }

            u32 key = archive->entries[i].key;

            if ((key & 0x01000000) && ((key >> 16) & 0xFF) != g_field_context_ref->context->language)
            {
                this->buffers[this->buffer_count++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            FieldArchiveLoader* block = 0;
            buffer = 0;
            ResidentHeap* heap = g_field_context_ref->context->spare_heap;

            if (heap)
            {
                s32 size = source->decoded_size + 0x80;
                s32 free_bytes;
                s32 used_bytes;

                if (size < resident_heap_measure(heap, &free_bytes, &used_bytes))
                {
                    buffer = (u8*)resident_heap_allocate(heap, size);
                }

                void* previous = resident_exchange_allocation_heap(heap);
                block = new (0) FieldArchiveLoader;
                resident_exchange_allocation_heap(previous);
            }

            if (!buffer)
            {
                buffer = allocate_decode_buffer(source, 0);

                if (!buffer)
                {
                    return 0;
                }
            }

            if (!block)
            {
                block = new (0) FieldArchiveLoader;
            }

            if (!block)
            {
                return 0;
            }

            u32 block_key = (u16)archive->entries[i].key;
            u32 block_kind = archive->entries[i].kind;
            block->allocation = buffer;
            block->kind = block_kind;
            block->resource_key = block_key;
            block->persistent = first;
            block->started = false;
            block->key = -1;
            this->buffers[this->buffer_count++] = (u8*)block;
            break;
        }
        case 'MSE':
        {
            void* previous = resident_exchange_allocation_heap(0);
            buffer = new (0) u8[archive->entries[i].size + 0x80];
            resident_exchange_allocation_heap(previous);

            if (!buffer)
            {
                return 0;
            }

            this->buffers[this->buffer_count++] = buffer;
            break;
        }
        case 'SCE':
        {
            ResidentResourceHeader* header = archive->block(i);
            ResidentHeap* heap = g_field_context_ref->context->spare_heap;

            for (s32 j = 0; j < this->map_object_count; j++)
            {
                s32 size = header->decoded_size + 0x80;
                buffer = 0;

                if (heap)
                {
                    s32 free_bytes;
                    s32 used_bytes;

                    if (size < resident_heap_measure(heap, &free_bytes, &used_bytes))
                    {
                        buffer = (u8*)resident_heap_allocate(heap, size);
                    }
                }

                if (!buffer)
                {
                    buffer = (u8*)func_00433880(size, 0);
                }

                if (!buffer)
                {
                    return 0;
                }

                this->buffers[this->buffer_count++] = buffer;
                header = (ResidentResourceHeader*)((u8*)header + header->next_offset);
            }

            break;
        }
        case 'SMCD':
        {
            if (archive->entries[i].key == g_field_context_ref->context->language)
            {
                ResidentHeap* heap = g_field_context_ref->context->spare_heap;
                ResidentResourceHeader* header = archive->block(i);

                for (s32 j = 0; j < this->map_object_count; j++)
                {
                    s32 size = header->decoded_size + 0x80;
                    buffer = 0;

                    if (heap)
                    {
                        s32 free_bytes;
                        s32 used_bytes;

                        if (size < resident_heap_measure(heap, &free_bytes, &used_bytes))
                        {
                            buffer = (u8*)resident_heap_allocate(heap, size);
                        }
                    }

                    if (!buffer)
                    {
                        buffer = (u8*)func_00433880(size, 0);
                    }

                    if (!buffer)
                    {
                        return 0;
                    }

                    this->buffers[this->buffer_count++] = buffer;
                    header = (ResidentResourceHeader*)((u8*)header + header->next_offset);
                }
            }

            break;
        }
        case 'PRG':
        {
            break;
        }
        case 'ITEM':
        {
            if (list->find_entry_data(kind, archive->entries[i].key, 0))
            {
                this->buffers[this->buffer_count++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            buffer = allocate_decode_buffer(source, 0);

            if (!buffer)
            {
                return 0;
            }

            FieldArchiveLoader* block = new (0) FieldArchiveLoader;

            if (!block)
            {
                return 0;
            }

            u32 key = archive->entries[i].key;
            u32 block_kind = archive->entries[i].kind;
            block->allocation = buffer;
            block->kind = block_kind;
            block->resource_key = key & 0x0FFFFFFF;
            block->persistent = first;
            block->started = false;
            block->key = -1;
            this->buffers[this->buffer_count++] = (u8*)block;
            break;
        }
        case 'SYS':
        {
            if (list->find_entry_data(kind, archive->entries[i].key, 0))
            {
                this->buffers[this->buffer_count++] = 0;
                break;
            }

            u32 key = archive->entries[i].key;

            if ((key & 0x01000000) && ((key >> 16) & 0xFF) != g_field_context_ref->context->language)
            {
                this->buffers[this->buffer_count++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            FieldArchiveLoader* block = 0;
            buffer = 0;
            ResidentHeap* heap = g_field_context_ref->context->spare_heap;

            if (heap)
            {
                s32 size = source->decoded_size + 0x80;
                s32 free_bytes;
                s32 used_bytes;

                if (size < resident_heap_measure(heap, &free_bytes, &used_bytes))
                {
                    buffer = (u8*)resident_heap_allocate(heap, size);
                }

                void* previous = resident_exchange_allocation_heap(heap);
                block = new (0) FieldArchiveLoader;
                resident_exchange_allocation_heap(previous);
            }

            if (!buffer)
            {
                buffer = allocate_decode_buffer(source, 0);

                if (!buffer)
                {
                    return 0;
                }
            }

            if (!block)
            {
                block = new (0) FieldArchiveLoader;
            }

            if (!block)
            {
                return 0;
            }

            u32 block_key = (u16)archive->entries[i].key;
            u32 block_kind = archive->entries[i].kind;
            block->allocation = buffer;
            block->kind = block_kind;
            block->resource_key = block_key;
            block->persistent = first;
            block->started = false;
            block->key = -1;
            this->buffers[this->buffer_count++] = (u8*)block;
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

// TODO: func_0025B9C0 inlines this yet it keeps its out-of-line copy; a scoped auto_inline is the only way I've
// found to get both.
#pragma push
#pragma auto_inline on
/**
 * @brief Replace the loader's worker thread with a new one for a load mode and start it.
 * @param mode Load mode for the thread.
 */
void FieldLoader::restart_worker_thread(s8 mode)
{
    thread_active = true;
    load_stage = 0xFF - mode;
    delete thread;
    thread = 0;
    FlushCache(0);
    thread = new (0) FieldLoaderThread;
    thread->mode = mode;
    resident_sliced_thread_create(thread, 300, 0x4000);
    thread->start_sliced();
    load_frames = 0;
}
#pragma pop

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
        buffers = (u8**)resident_heap_allocate(g_field_context_ref->context->field_heap, BUFFER_TABLE_CAPACITY * sizeof(u8*));
    }

    if (!buffers)
    {
        buffers = (u8**)resident_heap_allocate(g_field_context_ref->context->resident_heap, BUFFER_TABLE_CAPACITY * sizeof(u8*));
    }

    if (!buffers)
    {
        buffers = (u8**)func_00433BE0(0x80, BUFFER_TABLE_CAPACITY * sizeof(u8*));
    }

    if (!buffers)
    {
        return 0;
    }

    memset_guess(buffers, 0, BUFFER_TABLE_CAPACITY * sizeof(u8*));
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

extern s16 g_map_variant_rows[][4];
extern LibShadowGround* g_floor_query;
extern u8 D_001B6294;
extern u8 D_001B61BC;
extern void* D_001B651C;
extern void* D_001B6548;
extern u32 D_001B6544;

void setup_map_object(FieldMapObject* object, s32 mode, s32 skip_script);


void field_controllers_clear_state_bit(void* object);

void func_32B880();

/**
 * @brief Step the scene load: load each record in turn on the worker thread, build the scene objects, then restore the
 *        saved field state or start the scene fresh and hand control back.
 */
void FieldLoader::step_scene_load()
{
    if (thread_active)
    {
        switch (load_stage)
        {
        case -1:
            load_frames++;

            if (load_frames >= 600)
            {
                restart_worker_thread(0);
            }

            break;
        case -2:
            load_frames++;

            if (load_frames >= 600)
            {
                restart_worker_thread(1);
            }

            break;
        case -3:
            load_frames++;

            if (load_frames >= 600)
            {
                restart_worker_thread(2);
            }

            break;
        }

        return;
    }

    FieldContextResourceLoader* request = static_cast<FieldContextResourceLoader*>(resource_loader);
    void* table = resident_get_entry_table(resident_get_system());
    FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(table, 6));
    FieldSavedState* saved = reinterpret_cast<FieldSavedState*>(resident_find_entry(table, 5));
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(table, 4);
    bool fade_from_black;
    bool show_title;
    FieldResourceListNode* node;
    FieldPlayerActor* player = static_cast<FieldPlayerActor*>(g_field_context_ref->context->player);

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
        FieldSceneResourceRequest* record = resource_loader->find_first_record_of_kind(FIELD_RECORD_AUXILIARY_FILE);

        if (record)
        {
            record->release_buffer();
        }

        if (request->load_auxiliary)
        {
            player->load_scene_with_outline();
            player->motion_set = player->resource_key;
            player->play_idle_motion();
        }

        player->reset_state((load_options & LOAD_OPTION_KEEP_STATE) != 0);

        if (!fades_in || (load_options & LOAD_OPTION_RESTORED))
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

        s16 id = g_map_variant_rows[0][0];

        for (s16* row = g_map_variant_rows[0]; id != -1; row += 4, id = *row)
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
            map_objects[i] = new (0) FieldMapObject;

            if (!map_objects[i])
            {
                return;
            }
        }

        load_stage = 5;
    }
    case 5:
    {
        delete thread;
        thread = 0;

        if (read_record_buffers(request->find_first_record_of_kind(FIELD_RECORD_MAP_FILE), 1, 0))
        {
            return;
        }

        FieldListObject* capture = field_display()->texture_transition;

        if (capture)
        {
            capture->release();
        }

        request->release_requests();
        request->request_removal();
        FieldMapChange* callback = new FieldMapChange;

        if (!(load_options & LOAD_OPTION_KEEP_STATE))
        {
            FieldMapChange* current = g_field_context_ref->context->update_callback;
            callback->start_map_change(current->map_index, reinterpret_cast<const FieldVec4B*>(&current->position), current->heading, current->start_heading,
                                            current->mode, current->camera_name, 1);
        }
        else
        {
            FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);
            callback->start_map_change(map_index, reinterpret_cast<const FieldVec4B*>(&player->position),
                          360.0f * (camera->motion.rotation.y - camera->motion.heading) / TWO_PI, 0.0f, load_options, camera->camera_name, 1);
        }

        field_set_update_callback(g_field_context_ref->context, callback);
        is_loading = 0;
        thread_active = 0;
        load_stage = 0;
        return;
    }
    case 3:
    {
        FieldSceneResourceRequest* record = resource_loader->find_first_record_of_kind(FIELD_RECORD_MAP_FILE);

        if (record)
        {
            record->release_buffer();
        }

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
        FieldSceneResourceRequest* record = resource_loader->find_first_record_of_kind(FIELD_RECORD_BASE_FILE);

        if (record)
        {
            record->release_buffer();
        }

        delete thread;
        thread = 0;
        func_004DBEE0(g_packet_queue, 0);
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

            map_window = new (0) FieldMapWindow;
            map_window->allocate_packet(0xC00);
            map_window->setup_image(ground, map_index);
            static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, map_window, -1);
        }

        {
            FieldArchiveListView* list = g_field_context_ref->context->archives;
            node = &list->sentinel;

            for (;;)
            {
                node = node->next;

                if (&list->sentinel == node)
                {
                    break;
                }

                FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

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
                field_map_set_caption(reinterpret_cast<FieldMapWindowTexts*>(map_window), saved->map_caption_key);
            }
        }

        FieldCamera* camera = static_cast<FieldCamera*>(g_field_context_ref->context->camera);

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
        memset_guess(values->flags_5000, 0, sizeof(values->flags_5000));
        D_001B6294 = 4;
        g_floor_query = reinterpret_cast<LibShadowGround*>(static_cast<FieldGroundQuery*>(this));
        D_001B61BC = 4;
        D_001B651C = static_cast<FieldGroundQuery*>(this);
        reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->clear(0);
        g_field_context_ref->context->time_scale = 1.0f;
        g_grid_collider = reinterpret_cast<LibGridCollider*>(&D_001B6544);
        D_001B654C = reinterpret_cast<LibGridGround*>(static_cast<FieldGroundQuery*>(this));
        D_001B6548 = static_cast<FieldGroundQuery*>(this);
        fade_from_black = true;
        show_title = fade_from_black;

        if (load_options & LOAD_OPTION_KEEP_STATE)
        {
            ResidentContext* context = g_field_context_ref->context;
            FieldCamera* controller = static_cast<FieldCamera*>(context->camera);

            if (storage->battle_result == 1 && !(saved->unk8c8 & 0x100))
            {
                open_field_menu(context->menu_camera, 7, 2, 0.0f);
                void* entries = resident_get_entry_table(resident_get_system());
                LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(entries, 1));
                settings->continue_selected = 1;
                resident_find_entry(entries, 3);
                start_screen_transition(field_display(), 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);

                if (g_field_context_ref->context->item_panel)
                {
                    reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->slide_x = -140.0f;
                }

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
                        s32 flag = saved->unk8d0;

                        if (flag >= 0)
                        {
                            bool value = true;
                            values->flags_5000[flag / 8] = (values->flags_5000[flag / 8] & ~(1 << (flag % 8))) | ((value != 0) << (flag % 8));
                        }

                        break;
                    }
                    case 2:
                        player->repel_time = 200.0f;
                        break;
                    }

                    LibClass3F5B80Buffer* battle = storage->battle_setup.buffer;

                    if (!(battle->unk0DC & 4))
                    {
                        if (saved && saved->battle_music == -1)
                        {
                            ResidentContextSounds* music = g_field_context_ref->context->sounds;

                            if (music->previous_track >= 0)
                            {
                                music->music_stopped = 0;
                                music->fade_queued = 1;
                                music->fade_time = 120;
                            }
                            else
                            {
                                switch_music_track(reinterpret_cast<FieldSoundList*>(music), -1, 60, 0);
                            }
                        }
                        else
                        {
                            g_field_context_ref->context->sounds->music_track = -1;
                            restore_previous_music(g_field_context_ref->context->sounds, 120);
                        }
                    }
                    else if (!(battle->unk0DC & 2))
                    {
                        s16 track = battle->unk668;

                        if (track == -1)
                        {
                            track = 55;
                        }

                        g_field_context_ref->context->sounds->music_track = track;
                        g_field_context_ref->context->sounds->default_track = track;
                    }

                    if (saved)
                    {
                        static_cast<FieldDiscNotice*>(g_field_context_ref->context->disc_notice)->unk34_2 = saved->unk8ed_7;
                    }
                }

                reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->restart_sounds();
                step_ground_kind = saved->step_ground_kind;
                step_sound_bank = saved->step_sound_bank;
                field_display()->unk59c = saved->unk8ec;
                reinterpret_cast<FieldMapObjectShapeView*>(object)->set_colour_modulation(reinterpret_cast<const LibVector4*>(&saved->player_color_modulation));
                object->door_settings = reinterpret_cast<u32>(saved->saved_markers);
                object->shape_heights = saved->shape_heights != 0;
                set_map_flags(reinterpret_cast<FieldMapObjectDataView*>(object), saved->player_map_flags);

                if (controller->mode == 1)
                {
                    reinterpret_cast<LibUpdateList*>(controller->motion.commands)->append_node(new FieldSetTargetPositionCommand(0, saved->unk7d0), -1);
                    reinterpret_cast<LibUpdateList*>(controller->focus.commands)->append_node(new FieldSetTargetPositionCommand(0, saved->unk7e0), -1);
                }
                else if (load_options & LOAD_OPTION_RESTORED)
                {
                    u32 flags = player->actor_flags;
                    player->actor_flags = flags | 2;
                    player->set_position(&saved->player_position);
                    player->actor_flags = flags;
                    memcpy_guess(player->shape_contacts, saved->player_shape_contacts, 0x40);
                    controller->focus.move_to_target(1);

                    if (saved->camera_mode == 3)
                    {
                        controller->mode = 3;
                        motion->target_offset = saved->unk800;
                        follow->target_offset = saved->unk810;
                    }

                    if (saved->camera_mode == 1)
                    {
                        controller->mode = 1;
                        reinterpret_cast<LibUpdateList*>(controller->motion.commands)->append_node(new FieldSetTargetPositionCommand(0, saved->unk7d0), -1);
                        reinterpret_cast<LibUpdateList*>(controller->focus.commands)->append_node(new FieldSetTargetPositionCommand(0, saved->unk7e0), -1);
                    }
                }

                if (saved)
                {
                    FieldDisplayScript* display = field_display();
                    float unk600 = saved->return_camera_heading;
                    display->return_position = saved->return_position;
                    display->return_rotation = saved->return_rotation;
                    display->return_camera_heading = unk600;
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

                start_screen_transition(field_display(), 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
                reinterpret_cast<FieldEffectList*>(g_field_context_ref->context->effects)->reset_objects();
                static_cast<FieldLoaderManager*>(g_field_context_ref->context->loader_manager)->retire_loaders();
            }

            static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = saved->unk8ee_2;
            static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = saved->unk8ee_3;
            ResidentContextMenuCamera* fade = g_field_context_ref->context->menu_camera;
            fade->open_packet_offset = saved->receiver.unk00;
            fade->open_packet = saved->receiver.unk04;
            fade->close_packet_offset = saved->receiver.unk08;
            fade->close_packet = saved->receiver.unk0c;

            if (saved)
            {
                resident_remove_entry(table, 5);
                delete saved;
            }
        }
        else
        {
            ResidentContextMenuCamera* fade = g_field_context_ref->context->menu_camera;
            fade->menu_locked = 0;
            fade->close_delay = 10.0f;
            fade->open_packet_offset = 0;
            fade->close_packet_offset = 0;
            fade->unk51_2 = 0;
            g_field_context_ref->context->battle_area = 0;

            if (has_scripts)
            {
                func_32B880();
            }

            step_ground_kind = 0;
            step_sound_bank = 0;
            uses_scene_clear_color = 0;
            create_action_prompt(1);

            if (current_object && static_cast<FieldMapObject*>(current_object)->script_data)
            {
                fade_from_black = false;
                FieldDisplayScript* display = field_display();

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
            FieldLoaderStart* hold = new (0) FieldLoaderStart;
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
            reinterpret_cast<FieldVec4A&>(g_light_list->unk310);
        light_scale_time = 0.0f;
        this->ground.unk44 = 10.0f;
        create_screen_text_drawer(reinterpret_cast<ResidentContextLoader*>(this));

        if (g_field_context_ref->context->item_panel)
        {
            reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->load_level_table();
        }

        deactivate_and_release(static_cast<FieldStatusPanel*>(g_field_context_ref->context->status_panel));
        g_field_context_ref->context->menu_camera->close_delay = 15.0f;

        if (request_complete)
        {
            request->request_removal();
        }

        delete[] buffers;
        buffers = 0;
        is_loading = 0;
        break;
    }
    }
}

extern u8 D_001B65A0;
extern u32 D_001B65B4;
extern s32 D_001CFA64[];
extern const char g_loader_default_camera_name[];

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
    if (is_loading)
    {
        return;
    }

    func_004DBEE0(g_packet_queue, 0);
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
            g_field_context_ref->context->script->list_window_result = storage->battle_result;
        }

        D_001B65A0 = context->unkdf_0 != 0;
        g_field_context_ref->context->battle_options = saved->unk8cc;

        if (g_field_context_ref->context->item_panel)
        {
            reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)->step_timer();
        }

        g_field_context_ref->context->object_slots->field_register_object_slots();
        reinterpret_cast<FieldOccluder*>(g_field_context_ref->context->occluders)->rebuild_occluders();
        g_fixed_frame_step = saved->fixed_frame_step != 0;
        D_001B65B4 = saved->unk8bc;
        g_field_context_ref->context->unkd4 = saved->unk8bc;
        g_field_context_ref->context->transition_callback = saved->transition_callback;
        strcpy_guess(this->camera_name, g_loader_default_camera_name);
        g_field_context_ref->context->unkde_5 = saved->unk8ed_1;
        g_field_context_ref->context->unkdf_1 = saved->unk8ed_2;
    }
    else
    {
        if ((request->load_options >> 16) & 0xFF)
        {
            fades_in = 1;
        }
        else
        {
            has_scripts = 0;
        }

        load_options &= ~LOAD_OPTION_KEEP_STATE;
        context->unkdf_0 = !(load_options & 1);
        D_001B65A0 = context->unkdf_0 != 0;
        static_cast<FieldEventShapeList*>(g_field_context_ref->context->event_shapes)->release_nodes();
        g_field_context_ref->context->object_slots->field_clear_object_slots();

        if (g_field_context_ref->context->item_panel)
        {
            reinterpret_cast<FieldItemPanel*>(g_field_context_ref->context->item_panel)
                ->on_map_load((load_options & 0x40) != 0);
        }

        g_field_context_ref->context->occluders->release_nodes();
        g_field_context_ref->context->controllers->release_nodes();
        reinterpret_cast<FieldSoundList*>(g_field_context_ref->context->sounds)->release_nodes();
        ResidentContext* current = g_field_context_ref->context;
        ::operator delete(current->transition_callback);
        current->transition_callback = 0;
        reinterpret_cast<FieldScript*>(g_field_context_ref->context->script)->load_script(0, 0, 0);
        field_set_display_blend(g_field_context_ref->context, 0.0f);
        g_field_context_ref->context->unkde_5 = 0;
        move_level(g_field_context_ref->context->sounds, 100.0f, 0.0f);
        g_field_context_ref->context->battle_options = 0;
        g_field_context_ref->context->action_prompt_disabled = 0;
        D_001B65B4 = 0;
        g_field_context_ref->context->unkd4 = 0;
        D_001B6440 = 0;
        g_fixed_frame_step = 0;
        static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
        static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;

        if (name)
        {
            strncpy_guess(this->camera_name, name, 0x10);
        }
        else
        {
            strcpy_guess(this->camera_name, g_loader_default_camera_name);
        }

        g_field_context_ref->context->unkdf_1 = 0;
    }

    LibRendererExtra* extra = static_cast<LibRenderer*>(g_renderer)->extra;
    extra->enabled = 0;
    extra->display = 0;
    D_001B6550 = 0;
    static_cast<LibRenderer*>(g_renderer)->unk4458->unk9c = 0;
    resident_sound_free_read_ahead(g_sound);
    resident_sound_stop_all(g_sound, 0);
    func_00428B90(1);
    func_004288C0(1);
    D_001B6518 = 0;
    release_resource_buffers(this, fades_in, 0);

    if (!fades_in)
    {
        // TODO: The game passes the inverted flag as an int with no byte mask, which only this spelling gives; a plain
        // `!` adds one.
        g_field_context_ref->context->archives->destroy_listed((request->load_auxiliary != 0) ^ 1);
        static_cast<FieldDiscNotice*>(g_field_context_ref->context->disc_notice)->hidden = 1;
    }

    s32 i;
    FieldAnimatedActor* player = static_cast<FieldAnimatedActor*>(g_field_context_ref->context->player);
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
        static_cast<FieldReleaseRings*>(g_field_context_ref->context->release_rings)->release_queued(1);

        for (s32 i = 0; i < 9; i++)
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    } while (rings_pending(static_cast<FieldReleaseRings*>(g_field_context_ref->context->release_rings)));

    func_00433AA0();
    FlushCache(0);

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
    D_001CFA64[0] = 0;
    load_stage = 0;
}

/** Preload settings of a field area: the scene resource to keep loaded while the player is near. */
struct FieldPreloadRecord
{
    u8 unk00[0x10];
    u8 flags;
    u8 unk11[0x1F];
    s32 resource_index;
    u8 state;
    u8 unk35[0xB];
};

/** Area in the field's shape list; extended areas keep their preload settings 0x40 bytes later. */
struct FieldPreloadArea : public FieldListLinks
{
    u8 unk0c[0x10];
    u8 kind;
    u8 unk1d[3];
    FieldVec4A position;
    u8 unk30[0x10];
    FieldPreloadRecord records[2];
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
 * @brief Test whether a preload record is enabled.
 * @param record Record to test.
 * @return True when flag 0x10 is set.
 */
static inline bool preload_enabled(const FieldPreloadRecord* record)
{
    if (record->flags & 0x10)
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

/** @brief Run the loader: track the nearest preload area and keep its scene loaded, and fade the light colour. */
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

    if (!(ground.unk44 <= 0.0f))
    {
        ground.unk44 -= g_frame_ticks;
    }

    shapes_hold_objects = 0;
    ResidentContext* context = g_field_context_ref->context;

    if (!context->state_flags.battle_starting && !context->exit_requested_by_button && !context->is_suspended && !context->state_flags.exit_pending &&
        !context->state_flags.menu_open)
    {
        ResidentContextScript* script = context->script;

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

        FieldEventShapeList* shapes = static_cast<FieldEventShapeList*>(g_field_context_ref->context->event_shapes);

        if (!preload_paused && shapes && shapes->node_count)
        {
            FieldVec4B player = static_cast<FieldObject*>(g_field_context_ref->context->player)->position;
            s32 count = shapes->node_count;
            resident_heap_do_nothing();
            FieldPreloadArea** areas = reinterpret_cast<FieldPreloadArea**>(EE_SCRATCHPAD) + count;
            float* distances = reinterpret_cast<float*>(areas + count);
            float nearest = 3.4028235e38f;
            FieldPreloadArea* area = reinterpret_cast<FieldPreloadArea*>(shapes);
            s32 found = 0;

            for (;;)
            {
                area = static_cast<FieldPreloadArea*>(area->next);

                if (list_end(shapes, area))
                {
                    break;
                }

                if (area->kind & 1)
                {
                    continue;
                }

                if (area->kind & 2)
                {
                    if (!preload_enabled(&area->records[1]) || (area->records[1].state & 1))
                    {
                        continue;
                    }
                }
                else
                {
                    if (!preload_enabled(&area->records[0]) || (area->records[0].state & 1))
                    {
                        continue;
                    }
                }

                FieldVec4B offset = area->position;
                offset -= player;
                float distance = field_length(offset);
                bool inside = false;

                if ((map_window && (map_window->map_image->flags & 1)) ||
                    (static_cast<FieldMapObject*>(current_object)->map_flags & 0x1000))
                {
                    inside = true;
                    bool marked = false;
                    FieldListLinks* objects = static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager);
                    FieldListLinks* object = objects;

                    for (;;)
                    {
                        object = object->next;

                        if (list_end(objects, object))
                        {
                            break;
                        }

                        if (static_cast<FieldObject*>(object)->type_flags & FIELD_TYPE_ENEMY)
                        {
                            marked = true;
                            break;
                        }
                    }

                    if (!marked)
                    {
                        inside = false;
                    }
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
                            FieldPreloadArea* swap = areas[i];
                            areas[i] = areas[i + 1];
                            distances[i] = distances[i + 1];
                            areas[i + 1] = swap;
                            distances[i + 1] = distance;
                        }
                    }
                }

                changed = false;
                FieldResourceLoaderList* loaders =
                    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
                FieldPreloadArea* closest = areas[0];
                FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*loaders));
                s32 index;

                if (closest->kind & 2)
                {
                    index = closest->records[1].resource_index;
                }
                else
                {
                    index = closest->records[0].resource_index;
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
                        node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*loaders));
                        static_cast<LibUpdateList&>(*loaders).insert_node_after(node, task, LibUpdateList::DEFAULT_NODE_KIND);
                        changed = true;
                        break;
                    }
                }

                if (!changed)
                {
                    FieldContextResourceLoader* loader = new FieldContextResourceLoader;

                    allocate_requests(loader, FIELD_RECORD_KIND_COUNT);
                    loader->queue_field_requests(index, 0);
                    loader->preload_area = areas[0];
                    node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*loaders));
                    static_cast<LibUpdateList&>(*loaders).insert_node_after(node, loader, LibUpdateList::DEFAULT_NODE_KIND);
                }
            }
            else
            {
                FieldResourceLoaderList* loaders =
                    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
                FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*loaders));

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

        lights->unk310.x = red;
        lights->unk310.y = green;
        lights->unk310.z = blue;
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
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->loader_list);
    FieldListLinks* current;
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&static_cast<LibUpdateList&>(*manager))->next;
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

extern FieldLinkGround* D_001B61B4;

/** @brief Stop the loader, release its buffers and worker thread, and clear the global ground hooks. */
FieldLoader::~FieldLoader()
{
    release_resource_buffers(this, 0, 0);
    delete[] buffers;
    buffers = 0;
    delete thread;
    thread = 0;
    D_001B61B4 = 0;
    g_floor_query = 0;
    D_001B651C = 0;
    D_001B6548 = 0;
    D_001B654C = 0;
}

/** @brief Clear the loader state, create its semaphore and install its ground test as the link-system hook. */
FieldLoader::FieldLoader()
{
    current_object = 0;
    map_window = 0;
    map_variant_row = 0;
    taken_script_data = 0;
    taken_script_messages = 0;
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
    ground.unk44 = 0;
    preload_pause_time = 0;
    map_object_count = 0;
    semaphore.create(1, 1);
    D_001B61B4 = &ground;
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

/** @brief Free the font image unless it is shared, then the packet. */
FieldPacketDrawer::~FieldPacketDrawer()
{
    if (!shared_font)
    {
        delete font_image;
    }

    delete packet;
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

// TODO: An unreferenced second copy of FieldSceneResourceLoader::start_current_read; the class it belonged to
// here is unknown.
/**
 * @brief Start the request for the current record when its buffer address is nonzero.
 */
void FieldSceneResourceLoader::func_0025E960()
{
    FieldSceneResourceRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldCallback* owner = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), 0x80000000, unk28, owner, submitted_byte_count, 0,
                                        1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
        request_state = 1;
        callback_ready = 0;
    }
}

// TODO: An unreferenced second copy of FieldResourcePreloader's destructor; nothing here calls it. The game kept a second
// copy of the class's members in this file, and this one brings the vtable whose thunk copies end the file.
/** @brief Release the request records, then destroy the preloader. */
FieldResourcePreloader::~FieldResourcePreloader()
{
    if (requests)
    {
        release_requests();
        delete[] requests;
        requests = 0;
    }
}

// TODO: An unreferenced second copy of FieldResourcePreloader::request_removal; the class it belonged to
// here is unknown.
/**
 * @brief Cancel pending reads or queue the preloader for removal.
 *
 * State 1 cancels reads for records that do not borrow their buffers and
 * enters state 7. States 9 and 10 also enter state 7. That state waits for
 * update_requests to finish the reads and queue removal; other states
 * queue the object immediately through release.
 * @return One after queuing the preloader for removal, otherwise zero.
 */
s32 FieldResourcePreloader::func_0025EBC0()
{
    switch (request_state)
    {
    case 1:
    {
        FieldPreloadRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->borrows_buffer)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 7;
        break;
    }
    case 9:
    case 10:
        request_state = 7;
        break;
    case 7:
        break;
    default:
        release();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 */
void FieldLateNodes::func_0025ED00()
{
    for (int i = 0; i < count; i++)
    {
        FieldLateNode20* node = &nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 */
void FieldLateFlag30::func_0025ED80()
{
    if (!unk30_1)
    {
        FlushCache(0);
        unk30_1 = 1;
    }
}

// TODO: An unreferenced second copy of FieldResourcePreloader::start_current_read; the class it belonged to
// here is unknown.
/**
 * @brief Queue a read into the current request's buffer.
 *
 * A missing buffer leaves the request unchanged. Otherwise keeps the resident
 * queue slot in request_address, enters state 1 and clears callback_ready.
 */
void FieldResourcePreloader::func_0025EDD0()
{
    FieldPreloadRequest* record = &requests[current_request];

    if (record->buffer_address())
    {
        FieldCallback* owner = this;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), 0x80000000, request_priority, owner,
                                        submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
        request_state = 1;
        callback_ready = 0;
    }
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader's destructor; nothing here calls it. The game kept a second
// copy of the class's members in this file, and this one brings the vtable whose thunk copies end the file.
/** @brief Release the request records, then destroy the loader. */
FieldSceneResourceLoader::~FieldSceneResourceLoader()
{
    if (requests)
    {
        release_requests();
        delete[] requests;
        requests = 0;
    }
}

// TODO: An unreferenced second copy of FieldResourcePreloader::request_removal; the class it belonged to
// here is unknown.
/**
 * @brief Cancel pending reads or queue the preloader for removal.
 *
 * State 1 cancels reads for records that do not borrow their buffers and
 * enters state 7. States 9 and 10 also enter state 7. That state waits for
 * update_requests to finish the reads and queue removal; other states
 * queue the object immediately through release.
 * @return One after queuing the preloader for removal, otherwise zero.
 */
s32 FieldResourcePreloader::func_0025F030()
{
    switch (request_state)
    {
    case 1:
    {
        FieldPreloadRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->borrows_buffer)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 7;
        break;
    }
    case 9:
    case 10:
        request_state = 7;
        break;
    case 7:
        break;
    default:
        release();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 */
void FieldLateNodes::func_0025F170()
{
    for (int i = 0; i < count; i++)
    {
        FieldLateNode20* node = &nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 */
void FieldLateFlag30::func_0025F1F0()
{
    if (!unk30_1)
    {
        FlushCache(0);
        unk30_1 = 1;
    }
}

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

// TODO: An unreferenced second copy of FieldSceneResourceLoader::poll_request_release; the class it belonged to
// here is unknown.
/**
 * @brief Finish or cancel pending records.
 * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
 */
s32 FieldSceneResourceLoader::func_0025F2F0()
{
    s32 result = 0;
    FieldSceneResourceRequest* records = requests;

    switch (request_state)
    {
    case 1:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->borrows_buffer)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 10;
        break;
    }

    case 10:
        break;
    case 9:
        if (field_records_blocked())
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < request_capacity; i++)
        {
            records[i].release_buffer();
        }

        request_state = 0;
        current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    return result;
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::update_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance record requests or handle a requested cancellation.
 * @param cancel_request One requests cancellation; zero advances reads.
 */
void FieldSceneResourceLoader::func_0025F5A0(s32 cancel_request)
{
    switch (request_state)
    {
    case 0:
        if (!cancel_request && requests)
        {
            FlushCache(0);
            FieldSceneResourceRequest* record = &requests[current_request];
            void* buffer = field_allocate_scene_buffer((record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->borrows_buffer = 0;
                start_current_read();
            }
        }

        break;
    case 1:
        if (cancel_request == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FieldSceneResourceRequest* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }

            request_state = 9;
        }
        else
        {
            FieldSceneResourceRequest* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0) && !field_records_blocked())
            {
                on_notify(0);
            }
        }

        break;
    case 9:
        if (!cancel_request)
        {
            start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldSceneResourceRequest* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FieldSceneResourceRequest* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            for (s32 i = 0; i < request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            current_request = 0;
            request_state = 0;
        }

        break;
    }

    case 7:
    {
        bool done = true;
        FieldSceneResourceRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            release();
        }

        break;
    }
    }

    advance_requests();
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::advance_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance the current request and skip marked records after it finishes.
 */
void FieldSceneResourceLoader::func_0025FAB0()
{
    if (!request_ready())
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldSceneResourceRequest* record = &requests[current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0))
        {
            return;
        }

        for (; current_request < request_count; )
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

// TODO: An unreferenced second copy of FieldResourcePreloader::poll_request_release; the class it belonged to
// here is unknown.
/**
 * @brief Finish or cancel pending record requests and report their remaining state.
 * @return One when cancelled storage remains, two when requests remain, or zero otherwise.
 */
s32 FieldResourcePreloader::func_0025FC50()
{
    s32 result = 0;
    FieldPreloadRequest* records = requests;

    switch (request_state)
    {
    case 1:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->borrows_buffer)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        request_state = 10;
        break;
    }
    case 10:
        break;
    case 9:
        if (field_records_blocked())
        {
            break;
        }
    default:
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldPreloadRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < request_capacity; i++)
        {
            records[i].release_buffer();
        }

        request_state = 0;
        current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < request_count; i++)
        {
            FieldPreloadRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 2;
                break;
            }
        }
    }

    return result;
}

// TODO: An unreferenced second copy of FieldResourcePreloader::update_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance resource reads or wait for their cancellation and cleanup.
 * @param flag One to request cancellation, zero to continue loading.
 */
void FieldResourcePreloader::func_0025FF00(s32 flag)
{
    switch (request_state)
    {
    case 0:
        if (!flag && requests)
        {
            FlushCache(0);
            FieldPreloadRequest* record = &requests[current_request];
            void* buffer = field_allocate_preload_buffer((record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->borrows_buffer = 0;
                start_current_read();
            }
        }

        break;
    case 1:
        if (flag == 1)
        {
            for (s32 i = 0; i < request_count; i++)
            {
                FieldPreloadRequest* record = &requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }

            request_state = 9;
        }
        else
        {
            FieldPreloadRequest* record = &requests[current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0) && !field_records_blocked())
            {
                on_notify(0);
            }
        }

        break;
    case 9:
        if (!flag)
        {
            start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldPreloadRequest* records = requests;

        for (s32 i = 0; i < request_count; i++)
        {
            FieldPreloadRequest* record = &records[i];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            for (s32 i = 0; i < request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            current_request = 0;
            request_state = 0;
        }

        break;
    }
    case 7:
    {
        bool done = true;
        FieldPreloadRequest* record = requests;

        for (s32 i = 0; i < request_count; i++, record++)
        {
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();
            record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);

            if (record->request_address)
            {
                done = false;
            }
        }

        if (field_records_blocked())
        {
            done = false;
        }

        if (done)
        {
            release();
        }

        break;
    }
    }

    advance_requests();
}

// TODO: An unreferenced second copy of FieldResourcePreloader::advance_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance past the completed read and skip requests marked as finished.
 */
void FieldResourcePreloader::func_00260410()
{
    if (!callback_ready)
    {
        return;
    }

    if (request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldPreloadRequest* record = &requests[current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0))
        {
            return;
        }

        for (; current_request < request_count;)
        {
            current_request++;

            if (!requests[current_request].is_loaded)
            {
                break;
            }
        }

        if (current_request >= request_count)
        {
            request_state = 5;
        }
        else
        {
            request_state = 0;
        }
    }

    callback_ready = 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::func_002605B0(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            func_00433AA0();
            result = func_00433880(size, 128);
        }
        else
        {
            result = memalign(128, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, this))
        {
            break;
        }
    }

    return 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
void* FieldListObject::func_00260690(u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(owner);

    for (s32 attempt = 0; attempt < 8; attempt++)
    {
        void* result;

        if (mode)
        {
            func_00433AA0();
            result = func_00433880(size, 128);
        }
        else
        {
            result = memalign(128, size);
        }

        if (result)
        {
            return result;
        }

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, this))
        {
            break;
        }
    }

    return 0;
}
