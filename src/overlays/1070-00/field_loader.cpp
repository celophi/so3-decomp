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

/** Handle of a kind-10 scene entry: a transform owner with an image model. */
class FieldSceneImageEntry : public LibTransformOwner
{
public:
    u8 unk90[0x354];
    LibImageModel* image;
};

static const float NO_HEIGHT = 3.4028235e38f;

s32 func_0025C620(void* object);

extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/** @brief Destroy the thread. */
LibMovieThread::~LibMovieThread()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_0024EC40);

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

void func_0024F480(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_0024F630);

/** Partial receiver containing an optional object pointer at offset 0xE0. */
struct FieldPointerAtE0
{
    u8 pad00[0xE0];
    void* unkE0;
};

/**
 * @brief Return the helper result for the optional pointer at offset 0xE0.
 * @param object Receiver containing the optional pointer.
 * @return Zero when the pointer is null, otherwise the helper result.
 */
s32 func_0024F760(void* object)
{
    FieldPointerAtE0* state = (FieldPointerAtE0*)object;

    if (state->unkE0 == 0)
    {
        return 0;
    }

    return func_0025C620(state->unkE0);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_0024F790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_0024F890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_0024F990);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_0024FA90);

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_0024FB90(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_0024FDA0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_0024FFE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_002501B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_002503C0);

/**
 * @brief Find a named camera entry in the current field object's scene.
 * @param loader Loader holding the current field object.
 * @param name Entry name.
 * @return The entry, or null when there is no current object or scene.
 */
void* func_00250440(FieldLoader* loader, const char* name)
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00250780);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00250C20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00251480);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00252710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00252960);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00253F90);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00254730);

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

extern void* g_particle_grid_ground;

extern void* g_shadow_caster_ground;

extern LibShadowGround* g_floor_query;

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00255180);

bool func_002553D0(void* object, const void* input, float* zero_output, float* small_output)
{
    const FieldScalar04* state = (const FieldScalar04*)input;

    if (!(state->unk04 <= 0.0f))
    {
        *zero_output = 0.0f;
        *small_output = 0.05f;
        return true;
    }

    return false;
}

s32 func_00255410(void* object)
{
    return 16;
}

s32 func_00255420(void* object)
{
    return 4;
}

/**
 * @brief Initialize the receiver, then pass it to the shared owner.
 * @param object Receiver to initialize and process.
 */
void func_00255430(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00255460);

void func_002556A0(FieldRecordQueue* object)
{
    advance_record_queue(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00255770);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00255880);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00255D20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00255FB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_002560D0);

void func_00256140(void* object)
{
    FieldByteFlags34* state = (FieldByteFlags34*)object;

    state->unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00256160);

void func_002563A0(void* object)
{
    FieldAdvanceQueue34* state = (FieldAdvanceQueue34*)object;

    advance_record_queue(state);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00256470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00256580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00256A20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00256CB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00256DD0);

void func_00256E40(void* object)
{
    FieldByteFlags34* state = (FieldByteFlags34*)object;

    state->unk34_0 = 1;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00256F20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00257000);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00257100);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/field_loader", func_00257110);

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
