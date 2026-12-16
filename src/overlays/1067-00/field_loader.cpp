#include "include_asm.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_object.h"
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

extern "C" s32 func_0025B9C0(FieldClass153CD0* loader, FieldSceneResourceRequest* record, s8 mode, s32 sync);

extern "C" void* func_00433BE0(u32 alignment, u32 size);

extern "C" const char D_31AAB0[];

/** Partial holder of a field target. */
struct FieldTargetHolderE0
{
    u8 unk00[0xE0];
    FieldOwner24E860* target;
};

/** @brief Destroy the worker thread. */
FieldClass153A80::~FieldClass153A80()
{
}

/**
 * @brief Load the loader's first usable record of a kind and store the result code.
 * @param loader Loader to load through.
 * @param kind Record kind to load.
 * @param unused Second argument for func_00259700.
 * @param flag Flag argument for func_00259700.
 * @param loaded Result code when the load succeeds or there is no record.
 * @param failed Result code when the load fails.
 */
static inline void load_record(FieldClass153CD0* loader, u8 kind, u32 unused, u8 flag, s8 loaded, s8 failed)
{
    FieldSceneResourceRequest* record = func_0025F240(loader->unkc4, kind);

    if (record != 0 && !loader->func_00259700((void*)record->buffer_address(), unused, flag, loader->unkc0))
    {
        loader->unkf2 = failed;
        loader->unk60_3 = false;
        return;
    }

    loader->unkf2 = loaded;
    loader->unk60_3 = false;
}

/** @brief Load the record selected by the mode through the owning loader, store the result code and sleep. */
void FieldClass153A80::run()
{
    FieldClass153CD0* loader = reinterpret_cast<FieldClass153CD0*>(g_field_context_ref->context->unk08);

    switch (mode)
    {
    case 0:
        load_record(loader, 2, 0, 1, 1, -2);
        break;
    case 1:
        load_record(loader, 1, 0, 0, 3, -3);
        break;
    case 2:
        load_record(loader, 0, 1, 0, 4, -4);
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
s32 FieldClass153CA0::test(const FieldVec4A* point, float* height, float* depth)
{
    FieldClass154C10* owner = static_cast<FieldClass154C10*>(g_field_context_ref->context->unk08->current_object);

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

        if (func_0026EEE0(entry, point, &ground, 50))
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
 * @param loader Loader whose thread is deleted.
 */
extern "C" void func_00257B60(FieldClass153CD0* loader)
{
    delete loader->unk58;
    loader->unk58 = 0;
}

extern "C" void func_004D1320(LibRenderer* renderer);

/** Scene entry model with its image model at 0x3E4. */
class FieldEntryModel3E4 : public LibTransformOwner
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
static inline FieldClass1516A0* field_display()
{
    return reinterpret_cast<FieldClass1516A0*>(g_field_context_ref->context->unk38);
}

/**
 * @brief Wait out the countdown, then step the current object's animation through its first 128 frames, updating its
 * kind-10 entry models, while the frame time allows; once every loader is idle, fade in, restore the hold flag and
 * release the object.
 */
void FieldClass153CB0::update()
{
    g_field_context_ref->context->unk38->unk14 = 1.0f;
    unk14 -= g_frame_ticks;

    if (unk14 > 0.0f)
    {
        return;
    }

    if (!unk1c_2)
    {
        FieldClass150F90* current;

        if (g_field_context_ref->context->unk08)
        {
            current = g_field_context_ref->context->unk08->current_object;
        }
        else
        {
            current = 0;
        }

        if (!current)
        {
            unk1c_2 = 1;
            return;
        }

        LibScene* scene = static_cast<LibScene*>(current->unk7c);
        LibAnimation* animation = reinterpret_cast<FieldObjectD8*>(current)->animation_owner->animation;

        if (scene && animation)
        {
            s32 count = scene->header->count;

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entry = &scene->entries[i];

                if (!entry->unk00 && entry->metadata->kind == 10)
                {
                    LibObject1751A0* image = static_cast<FieldEntryModel3E4*>(entry->handle)->image;

                    if (image)
                    {
                        image->update_transform_matrix();
                    }
                }
            }

            for (s32 frame = unk18; frame < 128; frame++)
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
                        FieldEntryModel3E4* model = static_cast<FieldEntryModel3E4*>(entry->handle);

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
                    unk18 = frame;
                    return;
                }
            }
        }

        unk1c_2 = 1;
    }

    FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);

    FieldResourceLoadTask* task = reinterpret_cast<FieldResourceLoadTask*>(&owner->sentinel);

    for (;;)
    {
        task = static_cast<FieldResourceLoadTask*>(task->unk08);

        if (static_cast<void*>(&owner->sentinel) == task)
        {
            break;
        }

        if (task->get_load_kind() == 0)
        {
            return;
        }
    }

    if (unk1c_1)
    {
        func_0020F230(field_display(), 0, 0x80000000, 0, 0, 0, 0, 30.0f, 0.0f, 0.0f);
    }

    g_field_context_ref->context->unk38->unk4c8_0 = unk1c_0;
    g_field_context_ref->context->unk08->unkf5_5 = 1;

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 10)
    {
        context->wait_skip_count = 10;
    }

    lib_object_detach_owner(this);
    func_001DD7B0();
}

/** @brief Delete the object through its virtual destructor. */
void FieldClass153CB0::func_001DD7B0()
{
    delete this;
}

FieldClass153CB0::~FieldClass153CB0()
{
}

// TODO: func_0025BC00 inlines this constructor yet it keeps its out-of-line copy, same as func_0025B8C0.
#pragma push
#pragma auto_inline on
/** @brief Start the countdown and save then set the context's hold flag. */
FieldClass153CB0::FieldClass153CB0()
{
    unk14 = 2.0f;
    unk18 = 0;
    unk1c_0 = g_field_context_ref->context->unk38->unk4c8_0 != 0;
    g_field_context_ref->context->unk38->unk4c8_0 = 1;
    g_field_context_ref->context->unk38->unk14 = 1.0f;
    unk1c_2 = 0;
    unk1c_1 = 0;
}
#pragma pop

/**
 * @brief Start without a font, with a text packet of the given size.
 * @param quadwords Packet size in quadwords.
 */
inline FieldPacketDrawer::FieldPacketDrawer(s32 quadwords)
    : shared_font(0), font_image(0), packet(new (0) FieldClass1525F0(quadwords))
{
    unk18 = 0;
    depth = 0xFFFF;
}

/**
 * @brief Create the screen text drawer if the system font resource is loaded and none exists yet.
 * @param object Unused.
 */
void func_00258170(ResidentContext08* object)
{
    void* font = func_00201EA0(g_field_context_ref->context->unk2c, 0x535953, 1, 0);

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
 * @param holder Target holder.
 * @return One when the target and its state object exist and the flag is set.
 */
extern "C" s32 func_002582F0(FieldTargetHolderE0* holder)
{
    FieldOwner24E860* target = holder->target;

    if (target == 0)
    {
        return 0;
    }

    return func_0024E830(target);
}

/**
 * @brief Load the loader's record of kind 0 and store the result code.
 * @param loader Loader to load through.
 */
extern "C" void func_00258320(FieldClass153CD0* loader)
{
    load_record(loader, 0, 1, 0, 4, -4);
}

/**
 * @brief Load the loader's record of kind 1 and store the result code.
 * @param loader Loader to load through.
 */
extern "C" void func_00258400(FieldClass153CD0* loader)
{
    load_record(loader, 1, 0, 0, 3, -3);
}

/**
 * @brief Load the loader's record of kind 2 and store the result code.
 * @param loader Loader to load through.
 */
extern "C" void func_002584E0(FieldClass153CD0* loader)
{
    load_record(loader, 2, 0, 1, 1, -2);
}

/**
 * @brief Replace the loader's packet batch with a new one drawing from an image file and register it for rendering.
 * @param loader Loader owning the batch.
 * @param buffer Image file to draw from, or null to keep the current batch.
 */
extern "C" void func_002585C0(FieldClass153CD0* loader, void* buffer)
{
    if (buffer == 0)
    {
        return;
    }

    if (loader->unke0 != 0)
    {
        lib_object_detach_owner(loader->unke0);
        loader->unke0->destroy();
        loader->unke0 = 0;
    }

    loader->unke0 = new (0) FieldClass153730;
    loader->unke0->func_00253580(0xC00);
    loader->unke0->func_00253600(buffer, loader->unkb8);
    static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, loader->unke0, -1);
}

/**
 * @brief Set the target position, or start moving towards it over a duration.
 * @param loader Loader holding the position.
 * @param duration Time to reach the target; zero jumps there.
 * @param target Target position.
 */
extern "C" void func_00258680(FieldClass153CD0* loader, float duration, const FieldVec4B* target)
{
    if (duration == 0.0f)
    {
        loader->unk70.set(*target);
        return;
    }

    loader->unkbc = duration;
    loader->unk90 = (*target - loader->unk70) * (1.0f / duration);
    loader->unka0.set(*target);
}

/** Kind-10 scene entry: its draw state with flag word 0x6A. */
struct FieldEntryDrawState6A
{
    u8 unk00[0x6A];
    u16 flags;
};

/** Kind-10 scene entry object holding its draw state. */
struct FieldEntryObject3E4
{
    u8 unk00[0x3E4];
    FieldEntryDrawState6A* state;
};

/**
 * @brief Show or hide the current field object's scene, and clear or set flag 0 on its kind-10 entries.
 * @param loader Loader holding the current field object.
 * @param visible Nonzero shows the scene and clears the flag.
 */
extern "C" void func_00258750(FieldClass153CD0* loader, s32 visible)
{
    FieldClass150F90* current = loader->current_object;

    if (current == 0)
    {
        return;
    }

    func_00472A00(static_cast<LibEntryManager*>(current->unk7c), !visible);
    LibScene* scene = static_cast<LibScene*>(current->unk7c);
    s32 count = scene->header->count;

    for (s32 i = 0; i < count; i++)
    {
        if (scene->entries[i].metadata->kind == 10)
        {
            FieldEntryDrawState6A* state = static_cast<FieldEntryObject3E4*>(scene->entries[i].handle)->state;

            if (!visible)
            {
                state->flags |= 1;
            }
            else
            {
                state->flags &= ~1;
            }
        }
    }
}

extern "C" void func_0025D400(FieldClass153CD0* loader, FieldContextResourceLoader* request, const FieldVec4A* position,
                              const char* name, float value);

/**
 * @brief Handle a completed request and set state bit 2 at offset 0x60.
 * @param request Completed request.
 */
void FieldClass153CD0::func_001DDB30(void* request)
{
    func_0025D400(this, static_cast<FieldContextResourceLoader*>(request), 0, 0, 0.0f);
    unk60_2 = true;
}

/** Current field object view holding the buffers the loader can take over. */
struct FieldReleasedBuffers1D8
{
    u8 unk00[0x1D8];
    u8* unk1d8;
    u8* unk1dc;
    u8 unk1e0[0x1A];
    u8 unk1fa_0_2 : 3;
    u8 unk1fa_3 : 1;
    u8 unk1fa_4_7 : 4;
};

/**
 * @brief Release the loader's current field object and its attached objects.
 * @param loader Loader to release.
 * @param option_a Nonzero only passes the current object to func_0026F3A0.
 * @param option_b Nonzero takes over the current object's two buffers after freeing the loader's own.
 */
extern "C" void func_00258860(FieldClass153CD0* loader, s32 option_a, s32 option_b)
{
    FieldClass150F90* current = loader->current_object;

    if (option_a)
    {
        if (current != 0)
        {
            func_0026F3A0(static_cast<FieldClass154C10*>(current));
        }
    }
    else
    {
        delete loader->unke8;
        loader->unke8 = 0;
        delete loader->unkec;
        loader->unkec = 0;

        if (option_b && current != 0)
        {
            FieldReleasedBuffers1D8* buffers = reinterpret_cast<FieldReleasedBuffers1D8*>(current);
            buffers->unk1fa_3 = 1;
            loader->unke8 = buffers->unk1d8;
            loader->unkec = buffers->unk1dc;
        }

        for (s32 i = 0; i < 4; i++)
        {
            if (loader->unkcc[i] != 0)
            {
                loader->unkcc[i]->func_001DD7B0();
                loader->unkcc[i] = 0;
            }
        }

        if (loader->unke0 != 0)
        {
            lib_object_detach_owner(loader->unke0);
            loader->unke0->destroy();
            loader->unke0 = 0;
        }
    }

    loader->current_object = 0;
    loader->unke4 = 0;
}

/**
 * @brief Keep the context loader that already loads a resource with a policy, asking every other context loader to
 * stop, or start a new one.
 * @param loader Field loader.
 * @param resource_index Resource the context loader must load.
 * @param policy Auxiliary policy the context loader must use.
 * @return The kept or new context loader.
 */
extern "C" FieldContextResourceLoader* func_00258980(FieldClass153CD0* loader, s32 resource_index, u8 policy)
{
    FieldContextResourceLoader* found = 0;
    FieldResourceLoaderList* owner = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
    FieldResourceLoadTask* task;
    FieldResourceLoadTask* next;

    for (next = reinterpret_cast<FieldResourceLoadTask*>(owner->sentinel.next);;)
    {
        task = next;

        if (!next || static_cast<void*>(&owner->sentinel) == next)
        {
            break;
        }

        next = static_cast<FieldResourceLoadTask*>(next->unk08);

        if (task->get_load_kind() == 1)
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
        found = static_cast<FieldContextResourceLoader*>(func_00258C90(reinterpret_cast<ResidentContext08*>(loader), resource_index, 0, policy));
    }
    else
    {
        loader->unkf5_1 = 1;
        loader->unk54 = 30.0f;
    }

    return found;
}

/**
 * @brief Start the battle transition: create the battle preloader if there is none, then select its resources.
 * @param manager Field manager whose transition flag and timer are set.
 * @param id Battle resource id.
 * @param level Area level.
 * @param mode Resource kind.
 * @param offset Selection mode passed to the preloader.
 * @return The battle preloader, or null when it could not be created.
 */
extern "C" FieldBattleResourcePreloader* func_00258AC0(ResidentContext08* manager, u32 id, s32 level, u8 mode, s8 offset)
{
    manager->unkf5_1 = 1;
    manager->unk54 = 30.0f;
    field_request_loader_removal(static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30), 1);
    FieldBattleResourcePreloader* preloader =
        static_cast<FieldBattleResourcePreloader*>(g_field_context_ref->context->unk1c);

    if (!preloader)
    {
        preloader = new (0) FieldBattleResourcePreloader;

        if (!preloader)
        {
            return 0;
        }

        g_field_context_ref->context->unk1c = preloader;
        static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30)->insert(preloader);
    }

    if (id != preloader->unk7c8 || level != preloader->unk7cc || mode != preloader->unk7d4)
    {
        preloader->set_resource_selection(id, level, mode, offset, false);
    }

    return preloader;
}

/** @brief Clear the retained resource selection and reset the loader. */
inline FieldContextResourceLoader::FieldContextResourceLoader()
{
    resource_index = 0;

    unk40 = 0;

    load_kind = 1;

    reset_requests();
}

/**
 * @brief Start a field transition: create a context resource loader for a resource and queue it.
 * @param manager Field manager whose transition flag and timer are set.
 * @param value Resource index.
 * @param option_a Nonzero makes the manager the loader's completion callback.
 * @param policy Auxiliary-file policy.
 * @return The new loader, or null when it could not be created.
 */
void* func_00258C90(ResidentContext08* manager, u32 value, u32 option_a, u8 policy)
{
    manager->unkf5_1 = 1;
    manager->unk54 = 30.0f;
    field_request_loader_removal(static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30), 1);
    FieldContextResourceLoader* loader = new FieldContextResourceLoader;

    if (loader->unk30_0)
    {
        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[3];
    }
    else
    {
        void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);

        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[3];
        resident_exchange_allocation_heap(previous_heap);
    }

    loader->request_capacity = 3;
    func_00271C60(loader, value, policy);

    if (option_a)
    {
        loader->completion_callback = static_cast<FieldClass1DD400*>(reinterpret_cast<FieldClass153CD0*>(manager));
    }

    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30)->insert(loader);
    return loader;
}

extern "C" void* __vt__20FieldResourceRequest[];
extern "C" void* __vt__25FieldSceneResourceRequest[];

// TODO: An unreferenced second copy of FieldSceneResourceRequest's constructor; nothing here calls it. A
// constructor can't be defined twice, so this one writes the vtable pointers itself.
/**
 * @brief Initialize a scene-resource request's record state.
 * @param request Request to initialize.
 * @return The request.
 */
extern "C" FieldSceneResourceRequest* func_00258EA0(FieldSceneResourceRequest* request)
{
    *reinterpret_cast<void***>(reinterpret_cast<u8*>(request) + 0x18) = __vt__20FieldResourceRequest;
    request->reset_request();
    *reinterpret_cast<void***>(reinterpret_cast<u8*>(request) + 0x18) = __vt__25FieldSceneResourceRequest;
    return request;
}

/**
 * @brief Find a named camera entry in the current field object's scene.
 * @param loader Loader holding the current field object.
 * @param name Entry name.
 * @return The entry, or null when there is no current object or scene.
 */
extern "C" void* func_00258F30(FieldClass153CD0* loader, const char* name)
{
    FieldClass150F90* current = loader->current_object;

    if (current != 0 && current->unk7c != 0)
    {
        return lib_find_camera_entry(static_cast<LibEntryManager*>(current->unk7c), name);
    }

    return 0;
}

extern "C" s32 func_00270190(FieldClass150F90* object, const FieldVec4A* point, float* heights, s32 option_a, bool option_b);

/**
 * @brief Return the lowest ground height the current field object reports under a point.
 * @param loader Loader holding the current field object.
 * @param position Point to test.
 * @return The lowest height, the point's own height when none is reported, or zero without a current object.
 */
extern "C" float func_00258F80(FieldClass153CD0* loader, const FieldVec4A* position)
{
    if (loader->current_object == 0)
    {
        return 0.0f;
    }

    float heights[8];
    FieldVec4A point = *position;
    s32 count = func_00270190(loader->current_object, &point, heights, 0, 0);
    float lowest = 3.4028235e38f;

    for (s32 i = 0; i < count; i++)
    {
        lowest = ee_min(lowest, heights[i]);
    }

    if (lowest != 3.4028235e38f)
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
 * @param loader Loader holding the current field object.
 * @param position Point to test.
 * @return The nearest height, the point's own height when none is reported, or zero without a current object.
 */
extern "C" float func_00259040(FieldClass153CD0* loader, const FieldVec4A* position)
{
    if (loader->current_object == 0)
    {
        return 0.0f;
    }

    float heights[8];
    FieldVec4A point = *position;
    s32 count = func_00270190(loader->current_object, &point, heights, 0, 1);
    float nearest = 3.4028235e38f;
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

    if (nearest != 3.4028235e38f)
    {
        return nearest;
    }

    float lowest = 3.4028235e38f;

    for (s32 i = 0; i < count; i++)
    {
        lowest = ee_min(lowest, heights[i]);
    }

    if (lowest != 3.4028235e38f)
    {
        return lowest;
    }

    return point.y;
}

/**
 * @brief Find the lowest ground height under a point within one frame's step of the point's height.
 * @param loader Loader holding the current field object.
 * @param position Point to test.
 * @param height Receives the height when one is found.
 * @return Nonzero when a height was found.
 */
extern "C" bool func_00259170(FieldClass153CD0* loader, const FieldVec4A* position, float* height)
{
    float heights[8];
    bool found;
    s32 count;
    s32 i;
    float lowest;

    if (loader->current_object == 0)
    {
        return false;
    }

    found = false;
    count = func_00270190(loader->current_object, position, heights, 50, 0);

    if (count != 0)
    {
        lowest = 3.4028235e38f;

        for (i = 0; i < count; i++)
        {
            if (ee_abs(position->y - heights[i]) < 50.0f * field_frame_ticks())
            {
                lowest = ee_min(lowest, heights[i]);
            }
        }

        if (lowest != 3.4028235e38f)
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
float FieldClass153CD0::func_00259270(const FieldVec4B* position, LibClass172000* object)
{
    FieldClass150F90* current = current_object;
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
                if (parent == current->unk80)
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

    s32 count = func_00270190(current, reinterpret_cast<FieldVec4A*>(&point), heights, 0, all);
    float result = 3.4028235e38f;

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

    if (result != 3.4028235e38f)
    {
        return result;
    }

    for (s32 i = 0; i < count; i++)
    {
        result = ee_min(result, heights[i]);
    }

    if (result != 3.4028235e38f)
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
extern "C" void func_002595F0(void* owner, ResidentResourceHeader* source, s32 index)
{
    load_program(owner, source, index);
}

extern "C" void func_0026F780(FieldClass150F90* object, u32 buffer, u32 key);

/**
 * @brief Pass every listed 'AAM' resource's aligned buffer and key to func_0026F780 for the current field object.
 * @param loader Loader holding the current field object.
 */
extern "C" void func_00259670(FieldClass153CD0* loader)
{
    FieldResourceList14* list = g_field_context_ref->context->unk2c;
    FieldResourceListNode* node = &list->unk14;

    for (;;)
    {
        node = node->next;

        if (&list->unk14 == node)
        {
            break;
        }

        FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

        if (entry->unk1c == 0x4D4141)
        {
            func_0026F780(loader->current_object, RESIDENT_ALIGN_RESOURCE(entry->unk14), entry->unk20);
        }
    }
}

/**
 * @brief Copy or decode every block of a loaded archive into the buffers set aside for it, and hand the blocks over.
 *
 * The buffers were allocated by func_0025A070 and are taken in the same order.
 * @param resource Loaded archive.
 * @param unused Unused.
 * @param flag Zero copies 'ATRC' blocks packed, to be decoded later.
 * @param flags Scene load flags passed on with each map.
 * @return One, or zero when a block could not be decoded.
 */
s32 FieldClass153CD0::func_00259700(void* resource, u32 unused, u8 flag, u32 flags)
{
    FieldArchive* archive = (FieldArchive*)resource;
    // TODO: The stack layout only matches with these shared by every case, so I guess the original declared them up here.
    void* destination;
    ResidentResourceHeader* source;
    u8* buffer;
    s32 i;
    FieldClass150DF0* loader;
    bool raw;
    s32 slot = 0;
    FieldClass150EB0* player = (FieldClass150EB0*)g_field_context_ref->context->unk18;
    FieldClass150E10* list = reinterpret_cast<FieldClass150E10*>(g_field_context_ref->context->unk2c);
    FieldListObject** objects = unkcc;

    for (i = 0; i < archive->entry_count; i++)
    {
        switch (archive->entries[i].kind)
        {
        case 'MAP':
        {
            source = archive->block(i);

            for (s32 j = 0; j < unkf1; j++)
            {
                buffer = unk4c[slot++];

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(buffer), j))
                {
                    return 0;
                }

                func_00270EE0(reinterpret_cast<FieldState270EE0*>(objects[j]), reinterpret_cast<u32>(buffer), flags);
            }

            break;
        }
        case 'ATRM':
        {
            source = archive->block(i);

            for (s32 j = 0; j < unkf1; j++)
            {
                buffer = unk4c[slot++];

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(buffer), j))
                {
                    return 0;
                }

                func_0026F670(objects[j], buffer, 0, 0);
            }

            break;
        }
        case 'MAPA':
        {
            source = archive->block(i);

            for (s32 j = 0; j < unkf1; j++)
            {
                buffer = unk4c[slot++];

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(buffer), j))
                {
                    return 0;
                }

                static_cast<FieldClass154C10*>(objects[j])->unk1d4 = buffer;
            }

            break;
        }
        case 'MAA':
        {
            if (objects[0])
            {
                source = archive->block(i);
                loader = (FieldClass150DF0*)unk4c[slot++];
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
            destination = unk4c[slot++];
            source = archive->block(i);

            if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(destination), 0))
            {
                return 0;
            }

            break;
        }
        case 'ANIM':
        {
            loader = (FieldClass150DF0*)unk4c[slot++];

            if (loader)
            {
                list->append_node(loader, -1);
                u32 key = archive->entries[i].key;
                u32 id = (key & 0x7FFFFFFF) >> 16;

                if ((key & 0xFFFF) || id >= 0x40 || !player->unk3bb_1)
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
            loader = (FieldClass150DF0*)unk4c[slot++];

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
            loader = (FieldClass150DF0*)unk4c[slot++];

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
            buffer = unk4c[slot++];
            memcpy_guess((void*)RESIDENT_ALIGN_RESOURCE(buffer), archive->block(i), archive->entries[i].size);
            func_0027BAF0(reinterpret_cast<FieldState2BAF0*>(g_field_context_ref->context->unk58), reinterpret_cast<u32>(buffer), 7);
            break;
        }
        case 'SCE':
        {
            source = archive->block(i);

            for (s32 j = 0; j < unkf1; j++)
            {
                buffer = unk4c[slot++];

                if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(buffer), j))
                {
                    return 0;
                }

                static_cast<FieldClass154C10*>(objects[j])->unk1d8 = reinterpret_cast<u32>(buffer);
            }

            FlushCache(0);
            break;
        }
        case 'SMCD':
        {
            if (archive->entries[i].key == g_field_context_ref->context->unkdc)
            {
                source = archive->block(i);

                for (s32 j = 0; j < unkf1; j++)
                {
                    u8* raw_buffer = unk4c[slot++];

                    if (!resident_decode_resource_block(g_resident_resource_decoder, source, (void*)RESIDENT_ALIGN_RESOURCE(raw_buffer), j))
                    {
                        return 0;
                    }

                    if (!lib_compare_bounded_strings((const char*)RESIDENT_ALIGN_RESOURCE(raw_buffer), D_31AAB0, 8))
                    {
                        static_cast<FieldClass154C10*>(unkcc[j])->unk1dc = reinterpret_cast<u32>(raw_buffer);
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
            unkf5_2 = true;
            break;
        }
        case 'ITEM':
        case 'SYS':
        {
            loader = (FieldClass150DF0*)unk4c[slot++];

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
 * @param loader Loader whose buffer table is filled.
 * @param record Request that holds the archive.
 * @param first True for the first archive of a scene; its blocks are kept when the scene changes.
 * @return One, or zero when an allocation failed.
 */
extern "C" s32 func_0025A070(FieldClass153CD0* loader, FieldSceneResourceRequest* record, bool first)
{
    u8* buffer;
    s32 i;
    // TODO: These two only get the right stack slots when they're declared up here, not in their loops.
    s32 atrm_index;
    s32 mapa_index;
    FieldArchive* archive = (FieldArchive*)record->buffer_address();
    FieldClass150EB0* player = (FieldClass150EB0*)g_field_context_ref->context->unk18;
    FieldResourceList14* list = (FieldResourceList14*)g_field_context_ref->context->unk2c;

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

            for (s32 j = 0; j < loader->unkf1; j++)
            {
                buffer = allocate_decode_buffer(source, j);

                if (!buffer)
                {
                    if (*(FieldSpareBufferOwner**)((u8*)g_field_context_ref->context->unk38 + 0x5C4))
                    {
                        release_spare_buffer(*(FieldSpareBufferOwner**)((u8*)g_field_context_ref->context->unk38 + 0x5C4));
                        buffer = allocate_decode_buffer(source, j);
                    }

                    if (!buffer)
                    {
                        return 0;
                    }
                }

                loader->unk4c[loader->unkc8++] = buffer;
            }

            break;
        }
        case 'ATRM':
        {
            ResidentResourceHeader* source = archive->block(i);
            ResidentHeap* heap = g_field_context_ref->context->unk78;
            ResidentResourceHeader* header = source;

            for (atrm_index = 0; atrm_index < loader->unkf1; atrm_index++)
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
                loader->unk4c[loader->unkc8++] = buffer;
            }

            break;
        }
        case 'MAPA':
        {
            ResidentResourceHeader* source = archive->block(i);
            ResidentHeap* heap = g_field_context_ref->context->unk78;
            ResidentResourceHeader* header = source;

            for (mapa_index = 0; mapa_index < loader->unkf1; mapa_index++)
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
                loader->unk4c[loader->unkc8++] = buffer;
            }

            break;
        }
        case 'MAA':
        {
            if (loader->unkcc[0])
            {
                ResidentResourceHeader* source = archive->block(i);
                buffer = allocate_decode_buffer(source, 0);

                if (!buffer)
                {
                    return 0;
                }

                FieldClass150DF0* block = new (0) FieldClass150DF0;

                if (!block)
                {
                    return 0;
                }

                u32 key = archive->entries[i].key;
                u32 block_kind = archive->entries[i].kind;
                block->allocation = buffer;
                block->kind = block_kind;
                block->resource_key = key & 0x0FFFFFFF;
                block->unk49_0 = false;
                block->started = false;
                block->key = -1;
                loader->unk4c[loader->unkc8++] = (u8*)block;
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

            loader->ground.unk48 = (u32)buffer;
            loader->unk4c[loader->unkc8++] = buffer;
            break;
        }
        case 'ANIM':
        {
            if (func_00201EA0(list, 'ANIM', archive->entries[i].key, 0))
            {
                loader->unk4c[loader->unkc8++] = 0;
                break;
            }

            u32 key = archive->entries[i].key;
            u32 id = (key & 0x7FFFFFFF) >> 16;

            if (!(key & 0xFFFF) && id < 0x40 && player->unk3bb_1)
            {
                loader->unk4c[loader->unkc8++] = 0;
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

            FieldClass150DF0* block = new (0) FieldClass150DF0;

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
            block->unk49_0 = first;
            block->started = streamed;
            block->key = -1;
            loader->unk4c[loader->unkc8++] = (u8*)block;
            break;
        }
        case 'CHAR':
        case 'ATRC':
        {
            if (func_00201EA0(list, kind, archive->entries[i].key, 0))
            {
                loader->unk4c[loader->unkc8++] = 0;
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

            FieldClass150DF0* block = new (0) FieldClass150DF0;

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
            block->unk49_0 = first;
            block->started = streamed;
            block->key = -1;
            loader->unk4c[loader->unkc8++] = (u8*)block;
            break;
        }
        case 'PSIF':
        {
            if (func_00201EA0(list, kind, archive->entries[i].key, 0))
            {
                loader->unk4c[loader->unkc8++] = 0;
                break;
            }

            u32 key = archive->entries[i].key;

            if ((key & 0x01000000) && ((key >> 16) & 0xFF) != g_field_context_ref->context->unkdc)
            {
                loader->unk4c[loader->unkc8++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            FieldClass150DF0* block = 0;
            buffer = 0;
            ResidentHeap* heap = g_field_context_ref->context->unk78;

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
                block = new (0) FieldClass150DF0;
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
                block = new (0) FieldClass150DF0;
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
            block->unk49_0 = first;
            block->started = false;
            block->key = -1;
            loader->unk4c[loader->unkc8++] = (u8*)block;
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

            loader->unk4c[loader->unkc8++] = buffer;
            break;
        }
        case 'SCE':
        {
            ResidentResourceHeader* header = archive->block(i);
            ResidentHeap* heap = g_field_context_ref->context->unk78;

            for (s32 j = 0; j < loader->unkf1; j++)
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

                loader->unk4c[loader->unkc8++] = buffer;
                header = (ResidentResourceHeader*)((u8*)header + header->next_offset);
            }

            break;
        }
        case 'SMCD':
        {
            if (archive->entries[i].key == g_field_context_ref->context->unkdc)
            {
                ResidentHeap* heap = g_field_context_ref->context->unk78;
                ResidentResourceHeader* header = archive->block(i);

                for (s32 j = 0; j < loader->unkf1; j++)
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

                    loader->unk4c[loader->unkc8++] = buffer;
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
            if (func_00201EA0(list, kind, archive->entries[i].key, 0))
            {
                loader->unk4c[loader->unkc8++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            buffer = allocate_decode_buffer(source, 0);

            if (!buffer)
            {
                return 0;
            }

            FieldClass150DF0* block = new (0) FieldClass150DF0;

            if (!block)
            {
                return 0;
            }

            u32 key = archive->entries[i].key;
            u32 block_kind = archive->entries[i].kind;
            block->allocation = buffer;
            block->kind = block_kind;
            block->resource_key = key & 0x0FFFFFFF;
            block->unk49_0 = first;
            block->started = false;
            block->key = -1;
            loader->unk4c[loader->unkc8++] = (u8*)block;
            break;
        }
        case 'SYS':
        {
            if (func_00201EA0(list, kind, archive->entries[i].key, 0))
            {
                loader->unk4c[loader->unkc8++] = 0;
                break;
            }

            u32 key = archive->entries[i].key;

            if ((key & 0x01000000) && ((key >> 16) & 0xFF) != g_field_context_ref->context->unkdc)
            {
                loader->unk4c[loader->unkc8++] = 0;
                break;
            }

            ResidentResourceHeader* source = archive->block(i);
            FieldClass150DF0* block = 0;
            buffer = 0;
            ResidentHeap* heap = g_field_context_ref->context->unk78;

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
                block = new (0) FieldClass150DF0;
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
                block = new (0) FieldClass150DF0;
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
            block->unk49_0 = first;
            block->started = false;
            block->key = -1;
            loader->unk4c[loader->unkc8++] = (u8*)block;
            break;
        }
        }
    }

    return 1;
}

/**
 * @brief Read the loader's buffers through its record handler, then free the buffer table.
 * @param loader Loader to update.
 * @param record Request whose buffer is read.
 * @param unused Second argument for func_00259700.
 * @param flag Flag argument for func_00259700.
 */
extern "C" void func_0025B800(FieldClass153CD0* loader, FieldSceneResourceRequest* record, u32 unused, u8 flag)
{
    func_0025B9C0(loader, record, 0, 1);
    loader->func_00259700((void*)record->buffer_address(), unused, flag, 0);
    delete[] loader->unk4c;
    loader->unk4c = 0;
}

// TODO: func_0025B9C0 inlines this yet it keeps its out-of-line copy; a scoped auto_inline is the only way I've
// found to get both.
#pragma push
#pragma auto_inline on
/**
 * @brief Replace the loader's worker thread with a new one for a load mode and start it.
 * @param loader Loader that owns the thread.
 * @param mode Load mode for the thread.
 */
extern "C" void func_0025B8C0(FieldClass153CD0* loader, s8 mode)
{
    loader->unk60_3 = true;
    loader->unkf2 = 0xFF - mode;
    delete loader->unk58;
    loader->unk58 = 0;
    FlushCache(0);
    loader->unk58 = new (0) FieldClass153A80;
    loader->unk58->mode = mode;
    resident_sliced_thread_create(loader->unk58, 300, 0x4000);
    loader->unk58->start_sliced();
    loader->unk5c = 0;
}
#pragma pop

/**
 * @brief Allocate the loader's buffer table and read a record's buffers into it.
 * @param loader Loader to update.
 * @param record Request to read, or null.
 * @param mode Load mode; zero selects the first read form.
 * @param sync Nonzero to return without starting the worker thread.
 * @return One when the record was read, otherwise zero.
 */
extern "C" s32 func_0025B9C0(FieldClass153CD0* loader, FieldSceneResourceRequest* record, s8 mode, s32 sync)
{
    if (!record)
    {
        return 0;
    }

    if (!loader->unk4c)
    {
        loader->unk4c = (u8**)resident_heap_allocate(g_field_context_ref->context->unk6c, 0x800);
    }

    if (!loader->unk4c)
    {
        loader->unk4c = (u8**)resident_heap_allocate(g_field_context_ref->context->unk70, 0x800);
    }

    if (!loader->unk4c)
    {
        loader->unk4c = (u8**)func_00433BE0(0x80, 0x800);
    }

    if (!loader->unk4c)
    {
        return 0;
    }

    memset_guess(loader->unk4c, 0, 0x800);
    loader->unkc8 = 0;

    if (!func_0025A070(loader, record, mode == 0))
    {
        for (s32 i = 0; i < 0x200; i++)
        {
            if (loader->unk4c[i])
            {
                delete loader->unk4c[i];
            }
        }

        delete loader->unk4c;
        loader->unk4c = 0;
        return 0;
    }

    if (sync)
    {
        return 1;
    }

    func_0025B8C0(loader, mode);
    return 1;
}

extern "C" s16 D_30CE00[][4];
extern "C" u8 D_001B6294;
extern "C" u8 D_001B61BC;
extern "C" LibShadowGround* D_001B65AC;
extern "C" void* D_001B651C;
extern "C" void* D_001B6548;
extern "C" u32 D_001B6544;

extern "C" void func_00222930(FieldClass152350* actor);

extern "C" void func_00220DB0(FieldClass152350* player, s32 keep);

extern "C" void func_00270F30(FieldClass154C10* object, s32 mode, s32 skip_script);

extern "C" void func_001FF7F0(void* object, u32 value);

extern "C" void func_00200710(FieldClass150DB0* resource);

extern "C" void func_002007B0(FieldClass150DB0* resource);

extern "C" void func_0027BFC0(ResidentContextObject58* object);

extern "C" void func_00272230(void* object);

extern "C" void func_32B880();

/** Partial context object at offset 0x20: the flag bits at 0x34. */
struct FieldContextOwner20
{
    u8 unk00[0x34];
    u8 unk34_0_1 : 2;
    u8 unk34_2 : 1;
    u8 unk34_3 : 1;
    u8 unk34_4 : 1;
    u8 unk34_5_7 : 3;
};

/**
 * @brief Step the scene load: load each record in turn on the worker thread, build the scene objects, then restore the
 *        saved field state or start the scene fresh and hand control back.
 * @param loader Scene loader; while its worker is busy only the failure countdown advances.
 */
extern "C" void func_0025BC00(FieldClass153CD0* loader)
{
    if (loader->unk60_3)
    {
        switch (loader->unkf2)
        {
        case -1:
            loader->unk5c++;

            if (loader->unk5c >= 600)
            {
                func_0025B8C0(loader, 0);
            }

            break;
        case -2:
            loader->unk5c++;

            if (loader->unk5c >= 600)
            {
                func_0025B8C0(loader, 1);
            }

            break;
        case -3:
            loader->unk5c++;

            if (loader->unk5c >= 600)
            {
                func_0025B8C0(loader, 2);
            }

            break;
        }

        return;
    }

    FieldContextResourceLoader* request = static_cast<FieldContextResourceLoader*>(loader->unkc4);
    void* table = resident_get_entry_table(resident_get_system());
    FieldLoaderStorage* storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(table, 6));
    FieldClass150DB0* saved = reinterpret_cast<FieldClass150DB0*>(resident_find_entry(table, 5));
    FieldRuntimeValues* values = (FieldRuntimeValues*)resident_find_entry(table, 4);
    bool fade_from_black;
    bool show_title;
    FieldResourceListNode* node;
    FieldClass152350* player = static_cast<FieldClass152350*>(g_field_context_ref->context->unk18);

    switch (loader->unkf2)
    {
    case 0:
        if (request->load_auxiliary)
        {
            func_0025B9C0(loader, func_0025F240(request, 2), 0, 0);
            return;
        }

        loader->unkf2 = 1;
    case 1:
    {
        FieldSceneResourceRequest* record = func_0025F240(loader->unkc4, 2);

        if (record)
        {
            record->release_buffer();
        }

        if (request->load_auxiliary)
        {
            func_00222930(player);
            player->unk3ac = player->unk74;
            player->func_00202580();
        }

        func_00220DB0(player, (loader->unkc0 & 0x8000) != 0);

        if (!loader->unk60_1 || (loader->unkc0 & 0x4000000))
        {
            loader->unkf2 = 2;
        }
        else
        {
            loader->unkf2 = 4;
            return;
        }
    }
    case 2:
    {
        loader->unkf1 = 1;

        s16 id = D_30CE00[0][0];

        for (s16* row = D_30CE00[0]; id != -1; row += 4, id = *row)
        {
            if (loader->unkb8 == id)
            {
                loader->unke4 = (u32)row;

                for (s32 j = 1; j < 4; j++)
                {
                    if (row[j] == -1)
                    {
                        break;
                    }

                    loader->unkf1++;
                }

                break;
            }
        }

        for (s32 i = 0; i < loader->unkf1; i++)
        {
            loader->unkcc[i] = new (0) FieldClass154C10;

            if (!loader->unkcc[i])
            {
                return;
            }
        }

        loader->unkf2 = 5;
    }
    case 5:
    {
        delete loader->unk58;
        loader->unk58 = 0;

        if (func_0025B9C0(loader, func_0025F240(request, 1), 1, 0))
        {
            return;
        }

        FieldListObject* capture = field_display()->unk5c4;

        if (capture)
        {
            capture->func_001DD7B0();
        }

        request->release_requests();
        request->request_removal();
        FieldClass150C10* callback = new FieldClass150C10;

        if (!(loader->unkc0 & 0x8000))
        {
            FieldClass150C10* current = g_field_context_ref->context->update_callback;
            func_001FC400(callback, current->unk1c, reinterpret_cast<const FieldVec4B*>(&current->unk20), current->unk30, current->unk34, current->unk3c,
                          current->unk08, 1);
        }
        else
        {
            FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);
            func_001FC400(callback, loader->unkb8, reinterpret_cast<const FieldVec4B*>(&player->unk20),
                          360.0f * (camera->unk30.unk140.y - camera->unk30.unk130) / TWO_PI, 0.0f, loader->unkc0, camera->camera_name, 1);
        }

        field_set_update_callback(g_field_context_ref->context, callback);
        loader->unk60_0 = 0;
        loader->unk60_3 = 0;
        loader->unkf2 = 0;
        return;
    }
    case 3:
    {
        FieldSceneResourceRequest* record = func_0025F240(loader->unkc4, 1);

        if (record)
        {
            record->release_buffer();
        }

        delete loader->unk58;
        loader->unk58 = 0;

        if (func_0025B9C0(loader, func_0025F240(request, 0), 2, 0))
        {
            return;
        }

        loader->unkf2 = 4;
    }
    case 4:
    {
        FieldSceneResourceRequest* record = func_0025F240(loader->unkc4, 0);

        if (record)
        {
            record->release_buffer();
        }

        delete loader->unk58;
        loader->unk58 = 0;
        func_004DBEE0(g_packet_queue, 0);
    }
    case 16:
    {
        request->release_requests();
        loader->current_object = static_cast<FieldClass150F90*>(loader->unkcc[static_cast<s8>(loader->unkf0)]);
        FieldClass154C10* object = static_cast<FieldClass154C10*>(loader->current_object);
        func_00270F30(object, (loader->unkc0 & 0x8000) != 0, 0);
        void* ground = (void*)loader->ground.unk48;

        if (ground)
        {
            if (loader->unke0)
            {
                lib_object_detach_owner(loader->unke0);
                loader->unke0->destroy();
                loader->unke0 = 0;
            }

            loader->unke0 = new (0) FieldClass153730;
            loader->unke0->func_00253580(0xC00);
            loader->unke0->func_00253600(ground, loader->unkb8);
            static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, loader->unke0, -1);
        }

        {
            FieldResourceList14* list = g_field_context_ref->context->unk2c;
            node = &list->unk14;

            for (;;)
            {
                node = node->next;

                if (&list->unk14 == node)
                {
                    break;
                }

                FieldResourceListEntry* entry = (FieldResourceListEntry*)node;

                if (entry->unk1c == 0x4D4141)
                {
                    func_0026F780(loader->current_object, RESIDENT_ALIGN_RESOURCE(entry->unk14), entry->unk20);
                }
            }
        }

        if (loader->unkc0 & 0x8000)
        {
            FieldClass151640* script = reinterpret_cast<FieldClass151640*>(object->unkA8);
            func_0020DEF0(script, &saved->list4);
            func_0020DE80(script);

            if (loader->unke0)
            {
                func_0024E860(reinterpret_cast<FieldOwner24E860*>(loader->unke0), saved->unk8c0);
            }
        }

        FieldClass152410* camera = static_cast<FieldClass152410*>(g_field_context_ref->context->unk14);

        if (loader->unkc0 & 0x8000)
        {
            func_00225790(camera, camera->camera_name, 3);
        }
        else
        {
            func_00225790(camera, loader->name, 3);
        }

        func_00225420(camera);
        FieldClass1514D0* motion = &camera->unk30;
        motion->func_00208AB0();
        FieldClass150D00* follow = &camera->unk250;
        follow->func_00208AB0();

        if ((loader->unkc0 & 0x4000) && object)
        {
            u8* entry = (u8*)lib_find_camera_entry(static_cast<LibEntryManager*>(object->unk7c), loader->name);

            if (entry && *(u8**)(entry + 0x210))
            {
                player->func_00205710((const FieldVec4A*)(*(u8**)(entry + 0x210) + 0x20));
            }
        }
        else if (!(loader->unkc0 & 0x8000))
        {
            player->func_00205710(&loader->unk30);
            func_00227610(player, loader->unk50, 0.0f);
        }

        func_001FF7F0(follow, 1);
        g_display->set_clear_color(0, 0, 0, 0x7F);
        memset_guess(values->flags_5000, 0, sizeof(values->flags_5000));
        D_001B6294 = 4;
        D_001B65AC = reinterpret_cast<LibShadowGround*>(static_cast<FieldClass153AA8*>(loader));
        D_001B61BC = 4;
        D_001B651C = static_cast<FieldClass153AA8*>(loader);
        reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->clear(0);
        g_field_context_ref->context->time_scale = 1.0f;
        D_001B6540 = reinterpret_cast<LibGridCollider*>(&D_001B6544);
        D_001B654C = reinterpret_cast<LibGridGround*>(static_cast<FieldClass153AA8*>(loader));
        D_001B6548 = static_cast<FieldClass153AA8*>(loader);
        fade_from_black = true;
        show_title = fade_from_black;

        if (loader->unkc0 & 0x8000)
        {
            ResidentContext* context = g_field_context_ref->context;
            FieldClass152410* controller = static_cast<FieldClass152410*>(context->unk14);

            if (storage->unk17e4 == 1 && !(saved->unk8c8 & 0x100))
            {
                func_00254230(context->unk44, 7, 2, 0.0f);
                void* entries = resident_get_entry_table(resident_get_system());
                LibSystemSettings* settings = reinterpret_cast<LibSystemSettings*>(resident_find_entry(entries, 1));
                settings->continue_selected = 1;
                resident_find_entry(entries, 3);
                func_0020F230(field_display(), 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);

                if (g_field_context_ref->context->unk64)
                {
                    *(float*)((u8*)g_field_context_ref->context->unk64 + 0x28) = -140.0f;
                }

                controller->unk36e = 0;
                func_00200710(saved);
                show_title = false;
            }
            else
            {
                func_002007B0(saved);
                g_field_context_ref->context->unkaa = saved->unk8d6;

                if (!(loader->unkc0 & 0x4000000))
                {
                    switch (storage->unk17e4)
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
                        player->unk638 = 200.0f;
                        break;
                    }

                    LibClass3F5B80Buffer* battle = storage->buffer.buffer;

                    if (!(battle->unk0DC & 4))
                    {
                        if (saved && saved->unk8d4 == -1)
                        {
                            ResidentContextObject58* music = g_field_context_ref->context->unk58;

                            if (music->unk1b8 >= 0)
                            {
                                music->music_stopped = 0;
                                music->unk1ea_2 = 1;
                                music->unk1c4 = 120;
                            }
                            else
                            {
                                func_0027CB50(reinterpret_cast<FieldClass1557B0*>(music), -1, 60, 0);
                            }
                        }
                        else
                        {
                            g_field_context_ref->context->unk58->unk1b4 = -1;
                            func_0027CB20(g_field_context_ref->context->unk58, 120);
                        }
                    }
                    else if (!(battle->unk0DC & 2))
                    {
                        s16 track = battle->unk668;

                        if (track == -1)
                        {
                            track = 55;
                        }

                        g_field_context_ref->context->unk58->unk1b4 = track;
                        g_field_context_ref->context->unk58->unk1bc = track;
                    }

                    if (saved)
                    {
                        static_cast<FieldContextOwner20*>(g_field_context_ref->context->unk20)->unk34_2 = saved->unk8ed_7;
                    }
                }

                func_0027BFC0(g_field_context_ref->context->unk58);
                loader->unkf3 = saved->unk8ea;
                loader->unkf4 = saved->unk8eb;
                field_display()->unk59c = saved->unk8ec;
                func_00270100(reinterpret_cast<FieldRoot26FF70*>(object), reinterpret_cast<const LibVector4*>(&saved->unk7b0));
                object->unk1cc = reinterpret_cast<u32>(saved->unk8a0);
                object->unk1fa_1 = saved->unk8ee_1 != 0;
                func_00270EB0(reinterpret_cast<FieldState270EE0*>(object), saved->unk8c4);

                if (controller->unk36e == 1)
                {
                    reinterpret_cast<LibUpdateList*>(controller->unk30.unk04)->append_node(new FieldClass151440(0, saved->unk7d0), -1);
                    reinterpret_cast<LibUpdateList*>(controller->unk250.unk04)->append_node(new FieldClass151440(0, saved->unk7e0), -1);
                }
                else if (loader->unkc0 & 0x4000000)
                {
                    u32 flags = player->unk204;
                    player->unk204 = flags | 2;
                    player->func_00205710(&saved->unk7f0);
                    player->unk204 = flags;
                    memcpy_guess(player->unk4a8, saved->unk830, 0x40);
                    func_001FF7F0(&controller->unk250, 1);

                    if (saved->unk8e9 == 3)
                    {
                        controller->unk36e = 3;
                        motion->unk50 = saved->unk800;
                        follow->unk50 = saved->unk810;
                    }

                    if (saved->unk8e9 == 1)
                    {
                        controller->unk36e = 1;
                        reinterpret_cast<LibUpdateList*>(controller->unk30.unk04)->append_node(new FieldClass151440(0, saved->unk7d0), -1);
                        reinterpret_cast<LibUpdateList*>(controller->unk250.unk04)->append_node(new FieldClass151440(0, saved->unk7e0), -1);
                    }
                }

                if (saved)
                {
                    FieldClass1516A0* display = field_display();
                    float unk600 = saved->unk870;
                    display->unk5e0 = saved->unk7c0;
                    display->unk5f0 = saved->unk820;
                    display->unk600 = unk600;
                    g_field_context_ref->context->unkde_4 = saved->unk8ed_5;
                }

                loader->unkf5_4 = saved->unk8ed_6;

                if (loader->unkf5_4)
                {
                    u32 color = *(u32*)((u8*)object->unk7c + 0x98);
                    g_display->set_clear_color(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, 0x7F);
                }

                g_field_context_ref->context->unkde_3 = saved->unk8ee_0;

                if (loader->unkc0 & 0x4000000)
                {
                    func_001E95B0(1);
                }

                func_0020F230(field_display(), 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
                reinterpret_cast<FieldClass154E90*>(g_field_context_ref->context->unk54)->reset_objects();
                func_0021F860(static_cast<FieldClass1522C0*>(g_field_context_ref->context->unk34));
            }

            static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = saved->unk8ee_2;
            static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = saved->unk8ee_3;
            ResidentContextObject52* fade = g_field_context_ref->context->unk44;
            fade->unk34 = saved->receiver.unk00;
            fade->unk38 = saved->receiver.unk04;
            fade->unk3c = saved->receiver.unk08;
            fade->unk40 = saved->receiver.unk0c;

            if (saved)
            {
                resident_remove_entry(table, 5);
                delete saved;
            }
        }
        else
        {
            ResidentContextObject52* fade = g_field_context_ref->context->unk44;
            fade->unk51_0 = 0;
            fade->unk20 = 10.0f;
            fade->unk34 = 0;
            fade->unk3c = 0;
            fade->unk51_2 = 0;
            g_field_context_ref->context->unkaa = 0;

            if (loader->unkf5_2)
            {
                func_32B880();
            }

            loader->unkf3 = 0;
            loader->unkf4 = 0;
            loader->unkf5_4 = 0;
            func_001E95B0(1);

            if (loader->current_object && static_cast<FieldClass154C10*>(loader->current_object)->unk1d8)
            {
                fade_from_black = false;
                FieldClass1516A0* display = field_display();

                if (!display->effects.transition)
                {
                    func_0020F230(display, 0, 0x80000000, 0x80000000, 0, 0, 0, 0.0f, 0.0f, 0.0f);
                }
            }
        }

        g_field_context_ref->context->unkde_2 = 0;

        if (show_title)
        {
            loader->unkf5_5 = 0;
            FieldClass153CB0* hold = new (0) FieldClass153CB0;
            hold->unk1c_1 = fade_from_black;
            g_update_list->append_node(hold, -1);
        }
        else
        {
            loader->unkf5_5 = 1;
        }

        func_00272230(g_field_context_ref->context->unk4c);
        static_cast<LibRenderer*>(g_renderer)->unk4458->unk9d = 1;
        ResidentContext* context = g_field_context_ref->context;
        g_frame_ticks = 1.0f;
        g_frame_seconds = 1.0f / 60.0f;
        context->time_step = 1.0f;
        context->unkA0 = 5.0f;
        context->unkdd.time_step_hold_active = 0;
        g_field_runtime->rate = g_frame_ticks;
        reinterpret_cast<FieldVec4A&>(loader->unk70) = reinterpret_cast<FieldVec4A&>(loader->unk80) =
            reinterpret_cast<FieldVec4A&>(g_light_list->unk310);
        loader->unkbc = 0.0f;
        loader->ground.unk44 = 10.0f;
        func_00258170(reinterpret_cast<ResidentContext08*>(loader));

        if (g_field_context_ref->context->unk64)
        {
            reinterpret_cast<FieldClass15B0E0*>(g_field_context_ref->context->unk64)->func_002D1FD0();
        }

        func_002D84F0(static_cast<FieldClass15B800*>(g_field_context_ref->context->unk28));
        g_field_context_ref->context->unk44->unk20 = 15.0f;

        if (loader->unk60_2)
        {
            request->request_removal();
        }

        delete[] loader->unk4c;
        loader->unk4c = 0;
        loader->unk60_0 = 0;
        break;
    }
    }
}

extern "C" u8 D_001B65A0;
extern "C" u32 D_001B65B4;
extern "C" s32 D_001CFA64[];
extern "C" const char D_31AAC0[];

/**
 * @brief Start loading a scene: reset or restore the field context's state for it, stop sounds, flush the release
 *        queues and record the request, start position and camera name.
 * @param loader Scene loader; nothing happens while it is busy.
 * @param request Context resource loader for the scene.
 * @param position Start position, or null for the player's.
 * @param name Camera name, or null for the default.
 * @param value Value kept at offset 0x50.
 */
extern "C" void func_0025D400(FieldClass153CD0* loader, FieldContextResourceLoader* request, const FieldVec4A* position,
                              const char* name, float value)
{
    if (loader->unk60_0)
    {
        return;
    }

    func_004DBEE0(g_packet_queue, 0);
    loader->unkf5_1 = 0;
    loader->unk54 = 0;
    loader->unkb8 = request->resource_index;
    loader->ground.unk48 = 0;
    FieldLoaderStorage* storage;
    FieldClass150DB0* saved;
    ResidentContext* context = g_field_context_ref->context;
    void* directory = resident_get_entry_table(resident_get_system());
    storage = reinterpret_cast<FieldLoaderStorage*>(resident_find_entry(directory, 6));
    saved = reinterpret_cast<FieldClass150DB0*>(resident_find_entry(directory, 5));
    loader->unkc0 = request->unk40;
    loader->unkf0 = D_303CB0[loader->unkb8].unk10;
    loader->unk60_1 = 0;

    if (storage->state == 2 || storage->state == 6)
    {
        loader->unkf5_2 = 0;
        loader->unkc0 |= 0x8000;

        if (storage->state == 6)
        {
            loader->unkc0 |= 0x4000000;
            storage->state = 5;
        }
        else
        {
            g_field_context_ref->context->unk38->unk424 = storage->unk17e4;
        }

        D_001B65A0 = context->unkdf_0 != 0;
        g_field_context_ref->context->unkd0 = saved->unk8cc;

        if (g_field_context_ref->context->unk64)
        {
            reinterpret_cast<FieldClass15B0E0*>(g_field_context_ref->context->unk64)->func_002D23B0();
        }

        field_register_object_slots(g_field_context_ref->context->object_slots);
        func_002D4930(reinterpret_cast<FieldClass150A20*>(g_field_context_ref->context->unk68));
        g_fixed_frame_step = saved->unk8ed_0 != 0;
        D_001B65B4 = saved->unk8bc;
        g_field_context_ref->context->unkd4 = saved->unk8bc;
        g_field_context_ref->context->unk5c = saved->unk8b0;
        strcpy_guess(loader->name, D_31AAC0);
        g_field_context_ref->context->unkde_5 = saved->unk8ed_1;
        g_field_context_ref->context->unkdf_1 = saved->unk8ed_2;
    }
    else
    {
        if ((request->unk40 >> 16) & 0xFF)
        {
            loader->unk60_1 = 1;
        }
        else
        {
            loader->unkf5_2 = 0;
        }

        loader->unkc0 &= ~0x8000;
        context->unkdf_0 = !(loader->unkc0 & 1);
        D_001B65A0 = context->unkdf_0 != 0;
        static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c)->func_001DD730();
        field_clear_object_slots(g_field_context_ref->context->object_slots);

        if (g_field_context_ref->context->unk64)
        {
            reinterpret_cast<FieldClass15B0E0*>(g_field_context_ref->context->unk64)
                ->func_002D2210((loader->unkc0 & 0x40) != 0);
        }

        g_field_context_ref->context->unk68->func_001DD730();
        g_field_context_ref->context->unk4c->func_001DD730();
        reinterpret_cast<FieldClass1557B0*>(g_field_context_ref->context->unk58)->func_001DD730();
        ResidentContext* current = g_field_context_ref->context;
        ::operator delete(current->unk5c);
        current->unk5c = 0;
        reinterpret_cast<FieldClass151D40*>(g_field_context_ref->context->unk38)->func_00217AD0(0, 0, 0);
        field_set_display_blend(g_field_context_ref->context, 0.0f);
        g_field_context_ref->context->unkde_5 = 0;
        func_0027C180(g_field_context_ref->context->unk58, 100.0f, 0.0f);
        g_field_context_ref->context->unkd0 = 0;
        g_field_context_ref->context->unkde_4 = 0;
        D_001B65B4 = 0;
        g_field_context_ref->context->unkd4 = 0;
        D_001B6440 = 0;
        g_fixed_frame_step = 0;
        static_cast<LibRenderer*>(g_renderer)->unk4464->unkaf = 0;
        static_cast<LibRenderer*>(g_renderer)->unk4468->unkaf = 0;

        if (name)
        {
            strncpy_guess(loader->name, name, 0x10);
        }
        else
        {
            strcpy_guess(loader->name, D_31AAC0);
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
    func_00258860(loader, loader->unk60_1, 0);

    if (!loader->unk60_1)
    {
        // TODO: The game passes the inverted flag as an int with no byte mask, which only this spelling gives; a plain
        // `!` adds one.
        func_00201FF0(g_field_context_ref->context->unk2c, (request->load_auxiliary != 0) ^ 1);
        static_cast<FieldContextOwner20*>(g_field_context_ref->context->unk20)->unk34_4 = 1;
    }

    s32 i;
    FieldClass150EB0* player = static_cast<FieldClass150EB0*>(g_field_context_ref->context->unk18);
    FieldClass1502E0* motion = player->unk3a0;

    if (motion)
    {
        motion->unk7c = 0;

        for (i = 0; i < 2; i++)
        {
            if (motion->unk80[i])
            {
                motion->unk80[i]->func_001DD7B0();
                motion->unk80[i] = 0;
            }
        }
    }

    resident_drain_release_queues(g_resident_release_queues);

    do
    {
        func_0024CC40(static_cast<FieldClass153590*>(g_field_context_ref->context->unk40), 1);

        for (s32 i = 0; i < 9; i++)
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    } while (rings_pending(static_cast<FieldClass153590*>(g_field_context_ref->context->unk40)));

    func_00433AA0();
    FlushCache(0);

    if (request->load_auxiliary)
    {
        func_00204DC0(player);
    }

    if (position)
    {
        loader->unk30 = *position;
    }
    else
    {
        loader->unk30 = player->unk20;
    }

    loader->unk50 = value;
    loader->unkc4 = request;
    loader->unk60_0 = 1;
    loader->unk60_2 = 0;
    D_001CFA64[0] = 0;
    loader->unkf2 = 0;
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
struct FieldPreloadArea : public FieldClass150060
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
        void* previous_heap = resident_exchange_allocation_heap(g_field_context_ref->context->unk6c);

        if (loader->requests != 0)
        {
            delete[] loader->requests;
        }

        loader->requests = new (0) FieldSceneResourceRequest[count];
        resident_exchange_allocation_heap(previous_heap);
    }

    loader->request_capacity = count;
}

/** @brief Run the loader: track the nearest preload area and keep its scene loaded, and fade the light colour. */
void FieldClass153CD0::update()
{
    if (unk60_0)
    {
        func_0025BC00(this);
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

    unkf5_3 = 0;
    ResidentContext* context = g_field_context_ref->context;

    if (!context->unkdd.unk4 && !context->unkde_7 && !context->unkde_1 && !context->unkdd.unk5 && !context->unkdd.unk6)
    {
        ResidentContextObject38* script = context->unk38;

        if (unkf5_1 && !(unk54 <= 0.0f) && !script->unk4c8_0)
        {
            float ticks = g_frame_ticks;
            unk54 -= ticks;

            if (unk54 <= 0.0f)
            {
                unk54 = 0.0f;
                unkf5_1 = 0;
            }
        }

        FieldClass1505F0* shapes = static_cast<FieldClass1505F0*>(g_field_context_ref->context->unk3c);

        if (!unkf5_1 && shapes && shapes->node_count)
        {
            FieldVec4B player = static_cast<FieldClass150F90*>(g_field_context_ref->context->unk18)->unk20;
            s32 count = shapes->node_count;
            resident_heap_do_nothing();
            FieldPreloadArea** areas = reinterpret_cast<FieldPreloadArea**>(EE_SCRATCHPAD) + count;
            float* distances = reinterpret_cast<float*>(areas + count);
            float nearest = 3.4028235e38f;
            FieldPreloadArea* area = reinterpret_cast<FieldPreloadArea*>(shapes);
            s32 found = 0;

            for (;;)
            {
                area = static_cast<FieldPreloadArea*>(area->unk08);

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

                if ((unke0 && (unke0->values->flags & 1)) ||
                    (static_cast<FieldClass154C10*>(current_object)->unk1e0 & 0x1000))
                {
                    inside = true;
                    bool marked = false;
                    FieldClass150060* objects = static_cast<FieldClass150060*>(g_field_context_ref->context->unk04);
                    FieldClass150060* object = objects;

                    for (;;)
                    {
                        object = object->unk08;

                        if (list_end(objects, object))
                        {
                            break;
                        }

                        if (static_cast<FieldClass150F90*>(object)->unk78 & 0x20)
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
                        unkf5_3 = 1;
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
                    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
                FieldPreloadArea* closest = areas[0];
                FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*loaders));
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
                    node = node->unk08;

                    if (!node || list_end(&static_cast<LibUpdateList&>(*loaders), node))
                    {
                        break;
                    }

                    FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(static_cast<FieldListObject*>(node));

                    if (task->get_load_kind() == 1 && index == static_cast<FieldContextResourceLoader*>(task)->resource_index)
                    {
                        lib_object_detach_owner(task);
                        // TODO: guessed. The walk's node is reused as the insert position; insert() gives other
                        // saved registers.
                        node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*loaders));
                        static_cast<LibUpdateList&>(*loaders).insert_node_after(node, task, LibUpdateList::DEFAULT_NODE_KIND);
                        changed = true;
                        break;
                    }
                }

                if (!changed)
                {
                    FieldContextResourceLoader* loader = new FieldContextResourceLoader;

                    allocate_requests(loader, 3);
                    func_00271C60(loader, index, 0);
                    loader->unk38 = areas[0];
                    node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*loaders));
                    static_cast<LibUpdateList&>(*loaders).insert_node_after(node, loader, LibUpdateList::DEFAULT_NODE_KIND);
                }
            }
            else
            {
                FieldResourceLoaderList* loaders =
                    static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
                FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*loaders));

                for (;;)
                {
                    node = node->unk08;

                    if (!node || list_end(&static_cast<LibUpdateList&>(*loaders), node))
                    {
                        break;
                    }

                    FieldResourceLoadTask* task = static_cast<FieldResourceLoadTask*>(static_cast<FieldListObject*>(node));

                    if (task->get_load_kind() == 2)
                    {
                        lib_object_detach_owner(task);
                        loaders->insert(task);
                        break;
                    }
                }
            }
        }
    }

    if (!(unkbc <= 0.0f))
    {
        float ticks = g_frame_ticks;
        unkbc -= ticks;
        unk70 += unk90;

        if (unkbc <= 0.0f)
        {
            unkbc = 0.0f;
            unk70.set(unka0);
        }

        float red;
        float green;
        float blue;
        red = unk70.x;
        blue = unk70.z;
        green = unk70.y;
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
 * @brief Ask every listed type-1 loader to remove itself.
 * @return True when every type-1 loader was queued for removal.
 */
extern "C" bool func_0025E420()
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(g_field_context_ref->context->unk30);
    FieldClass150060* current;
    FieldClass150060* node = reinterpret_cast<FieldClass150060*>(&static_cast<LibUpdateList&>(*manager))->unk08;
    bool result = true;

    for (;;)
    {
        current = node;

        if (null_node(node) || static_cast<void*>(&static_cast<LibUpdateList&>(*manager)) == node)
        {
            break;
        }

        node = node->unk08;

        if (static_cast<FieldResourceLoadTask*>(current)->get_load_kind() == 1 &&
            !static_cast<FieldResourceLoadTask*>(current)->request_removal())
        {
            result = false;
        }
    }

    return result;
}

extern "C" FieldLinkGround* D_001B61B4;

/** @brief Stop the loader, release its buffers and worker thread, and clear the global ground hooks. */
FieldClass153CD0::~FieldClass153CD0()
{
    func_00258860(this, 0, 0);
    delete[] unk4c;
    unk4c = 0;
    delete unk58;
    unk58 = 0;
    D_001B61B4 = 0;
    D_001B65AC = 0;
    D_001B651C = 0;
    D_001B6548 = 0;
    D_001B654C = 0;
}

/** @brief Clear the loader state, create its semaphore and install its ground test as the link-system hook. */
FieldClass153CD0::FieldClass153CD0()
{
    current_object = 0;
    unke0 = 0;
    unke4 = 0;
    unke8 = 0;
    unkec = 0;
    unk4c = 0;
    unk58 = 0;
    unkcc[0] = 0;
    unkcc[1] = 0;
    unkcc[2] = 0;
    unkcc[3] = 0;
    unkf5_1 = false;
    unkf5_2 = false;
    unkf5_1 = false;
    unkf5_0 = false;
    unk60_0 = false;
    unk60_3 = false;
    unkf5_4 = false;
    unkf5_5 = false;
    unkb8 = 0;
    unkbc = 0;
    unkf3 = 0;
    unkf4 = 0;
    ground.unk44 = 0;
    unk54 = 0;
    unkf1 = 0;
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
s32 FieldClass153CB0::get_default_list_kind()
{
    return 16;
}

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass153CD0::get_default_list_kind()
{
    return 4;
}

/** @brief Detach this object and add it to the resident release queue. */
void FieldClass153CD0::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::start_current_read; the class it belonged to
// here is unknown.
/**
 * @brief Start the request for the current record when its buffer address is nonzero.
 * @param loader Receiver of the copied method.
 */
extern "C" void func_0025E960(FieldSceneResourceLoader* loader)
{
    FieldSceneResourceRequest* record = &loader->requests[loader->current_request];

    if (record->buffer_address())
    {
        FieldClass1DD400* owner = loader;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), 0x80000000, loader->unk28, owner, submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
        loader->request_state = 1;
        loader->callback_ready = 0;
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
 * queue the object immediately through func_001DD7B0.
 * @param preloader Receiver of the copied method.
 * @return One after queuing the preloader for removal, otherwise zero.
 */
extern "C" s32 func_0025EBC0(FieldResourcePreloader* preloader)
{
    switch (preloader->request_state)
    {
    case 1:
    {
        FieldPreloadRequest* record = preloader->requests;

        for (s32 i = 0; i < preloader->request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->unk08_0)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        preloader->request_state = 7;
        break;
    }
    case 9:
    case 10:
        preloader->request_state = 7;
        break;
    case 7:
        break;
    default:
        preloader->func_001DD7B0();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 * @param object Loader view containing the request array and slot capacity.
 */
extern "C" void func_0025ED00(FieldLateNodes* object)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldLateNode20* node = &object->nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param object Loader view containing the callback-ready flag.
 */
extern "C" void func_0025ED80(FieldLateFlag30* object)
{
    if (!object->unk30_1)
    {
        FlushCache(0);
        object->unk30_1 = 1;
    }
}

// TODO: An unreferenced second copy of FieldResourcePreloader::start_current_read; the class it belonged to
// here is unknown.
/**
 * @brief Queue a read into the current request's buffer.
 *
 * A missing buffer leaves the request unchanged. Otherwise keeps the resident
 * queue slot in request_address, enters state 1 and clears callback_ready.
 * @param preloader Receiver of the copied method.
 */
extern "C" void func_0025EDD0(FieldResourcePreloader* preloader)
{
    FieldPreloadRequest* record = &preloader->requests[preloader->current_request];

    if (record->buffer_address())
    {
        FieldClass1DD400* owner = preloader;
        u32 submitted_byte_count = record->byte_capacity;
        resident_queue_resource_request(g_resource_queue, record->file_key, (void*)record->buffer_address(), 0x80000000, preloader->request_priority, owner, submitted_byte_count, 0, 1);
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();
        record->request_address = resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
        preloader->request_state = 1;
        preloader->callback_ready = 0;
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
 * queue the object immediately through func_001DD7B0.
 * @param preloader Receiver of the copied method.
 * @return One after queuing the preloader for removal, otherwise zero.
 */
extern "C" s32 func_0025F030(FieldResourcePreloader* preloader)
{
    switch (preloader->request_state)
    {
    case 1:
    {
        FieldPreloadRequest* record = preloader->requests;

        for (s32 i = 0; i < preloader->request_count; i++, record++)
        {
            const FieldResourceRequest* entry = record;

            if (!entry->unk08_0)
            {
                u32 byte_count = entry->byte_capacity;
                u32 buffer_address = entry->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, entry->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        preloader->request_state = 7;
        break;
    }
    case 9:
    case 10:
        preloader->request_state = 7;
        break;
    case 7:
        break;
    default:
        preloader->func_001DD7B0();
        return 1;
    }

    return 0;
}

/**
 * @brief Release resources in every allocated request slot.
 * @param object Loader view containing the request array and slot capacity.
 */
extern "C" void func_0025F170(FieldLateNodes* object)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldLateNode20* node = &object->nodes[i];
        node->unk00();
    }
}

/**
 * @brief Flush the cache once and mark the request callback ready.
 * @param object Loader view containing the callback-ready flag.
 */
extern "C" void func_0025F1F0(FieldLateFlag30* object)
{
    if (!object->unk30_1)
    {
        FlushCache(0);
        object->unk30_1 = 1;
    }
}

/**
 * @brief Find the first record of a kind whose buffer address is nonzero.
 * @param loader Loader whose records are searched.
 * @param kind Record kind to find.
 * @return The record, or null when none qualifies.
 */
extern "C" FieldSceneResourceRequest* func_0025F240(FieldSceneResourceLoader* loader, u8 kind)
{
    for (s32 i = 0; i < loader->request_count; i++)
    {
        if (loader->requests[i].kind == kind && loader->requests[i].buffer_address())
        {
            return &loader->requests[i];
        }
    }

    return 0;
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::poll_request_release; the class it belonged to
// here is unknown.
/**
 * @brief Finish or cancel pending records.
 * @param loader Receiver of the copied method.
 * @return One if a buffer was present before cleanup, two if a buffer remains pending, otherwise zero.
 */
extern "C" s32 func_0025F2F0(FieldSceneResourceLoader* loader)
{
    s32 result = 0;
    FieldSceneResourceRequest* records = loader->requests;

    switch (loader->request_state)
    {
    case 1:
    {
        for (s32 i = 0; i < loader->request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->unk08_0)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        loader->request_state = 10;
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
        for (s32 i = 0; i < loader->request_count; i++)
        {
            FieldSceneResourceRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < loader->request_capacity; i++)
        {
            records[i].release_buffer();
        }

        loader->request_state = 0;
        loader->current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < loader->request_count; i++)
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
 * @param loader Receiver of the copied method.
 * @param cancel_request One requests cancellation; zero advances reads.
 */
extern "C" void func_0025F5A0(FieldSceneResourceLoader* loader, s32 cancel_request)
{
    switch (loader->request_state)
    {
    case 0:
        if (!cancel_request && loader->requests)
        {
            FlushCache(0);
            FieldSceneResourceRequest* record = &loader->requests[loader->current_request];
            void* buffer = field_allocate_scene_buffer(loader, (record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->unk08_0 = 0;
                loader->start_current_read();
            }
        }

        break;
    case 1:
        if (cancel_request == 1)
        {
            for (s32 i = 0; i < loader->request_count; i++)
            {
                FieldSceneResourceRequest* record = &loader->requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }

            loader->request_state = 9;
        }
        else
        {
            FieldSceneResourceRequest* record = &loader->requests[loader->current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0) && !field_records_blocked())
            {
                loader->func_001DDB30(0);
            }
        }

        break;
    case 9:
        if (!cancel_request)
        {
            loader->start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldSceneResourceRequest* records = loader->requests;

        for (s32 i = 0; i < loader->request_count; i++)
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
            for (s32 i = 0; i < loader->request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            loader->current_request = 0;
            loader->request_state = 0;
        }

        break;
    }

    case 7:
    {
        bool done = true;
        FieldSceneResourceRequest* record = loader->requests;

        for (s32 i = 0; i < loader->request_count; i++, record++)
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
            loader->func_001DD7B0();
        }

        break;
    }
    }

    loader->advance_requests();
}

// TODO: An unreferenced second copy of FieldSceneResourceLoader::advance_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance the current request and skip marked records after it finishes.
 * @param loader Receiver of the copied method.
 */
extern "C" void func_0025FAB0(FieldSceneResourceLoader* loader)
{
    if (!loader->request_ready())
    {
        return;
    }

    if (loader->request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldSceneResourceRequest* record = &loader->requests[loader->current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0))
        {
            return;
        }

        for (; loader->current_request < loader->request_count; )
        {
            loader->current_request++;

            if (!loader->requests[loader->current_request].unk16_0)
            {
                break;
            }
        }

        if (loader->current_request >= loader->request_count)
        {
            loader->request_state = 5;
        }
        else
        {
            loader->request_state = 0;
        }
    }

    loader->callback_ready = 0;
}

// TODO: An unreferenced second copy of FieldResourcePreloader::poll_request_release; the class it belonged to
// here is unknown.
/**
 * @brief Finish or cancel pending record requests and report their remaining state.
 * @param preloader Receiver of the copied method.
 * @return One when cancelled storage remains, two when requests remain, or zero otherwise.
 */
extern "C" s32 func_0025FC50(FieldResourcePreloader* preloader)
{
    s32 result = 0;
    FieldPreloadRequest* records = preloader->requests;

    switch (preloader->request_state)
    {
    case 1:
    {
        for (s32 i = 0; i < preloader->request_count; i++)
        {
            const FieldResourceRequest* record = records + i;

            if (!record->unk08_0)
            {
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }
        }

        preloader->request_state = 10;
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
        for (s32 i = 0; i < preloader->request_count; i++)
        {
            FieldPreloadRequest* record = records + i;

            if (record->buffer_address())
            {
                result = 1;
                break;
            }
        }

        for (s32 i = 0; i < preloader->request_capacity; i++)
        {
            records[i].release_buffer();
        }

        preloader->request_state = 0;
        preloader->current_request = 0;
        break;
    }
    }

    if (result != 1)
    {
        for (s32 i = 0; i < preloader->request_count; i++)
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
 * @param preloader Receiver of the copied method.
 * @param flag One to request cancellation, zero to continue loading.
 */
extern "C" void func_0025FF00(FieldResourcePreloader* preloader, s32 flag)
{
    switch (preloader->request_state)
    {
    case 0:
        if (!flag && preloader->requests)
        {
            FlushCache(0);
            FieldPreloadRequest* record = &preloader->requests[preloader->current_request];
            void* buffer = field_allocate_preload_buffer(preloader, (record->byte_capacity + 0x7FF) & ~0x7FF, 1);

            if (buffer)
            {
                record->buffer_base = (u32)buffer;
                record->unk08_0 = 0;
                preloader->start_current_read();
            }
        }

        break;
    case 1:
        if (flag == 1)
        {
            for (s32 i = 0; i < preloader->request_count; i++)
            {
                FieldPreloadRequest* record = &preloader->requests[i];
                u32 byte_count = record->byte_capacity;
                u32 buffer_address = record->buffer_address();
                resident_cancel_resource_requests(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0);
            }

            preloader->request_state = 9;
        }
        else
        {
            FieldPreloadRequest* record = &preloader->requests[preloader->current_request];
            u32 byte_count = record->byte_capacity;
            u32 buffer_address = record->buffer_address();

            if (!resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0) && !field_records_blocked())
            {
                preloader->func_001DDB30(0);
            }
        }

        break;
    case 9:
        if (!flag)
        {
            preloader->start_current_read();
        }

        break;
    case 10:
    {
        bool done = true;
        FieldPreloadRequest* records = preloader->requests;

        for (s32 i = 0; i < preloader->request_count; i++)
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
            for (s32 i = 0; i < preloader->request_capacity; i++, records++)
            {
                records->release_buffer();
            }

            preloader->current_request = 0;
            preloader->request_state = 0;
        }

        break;
    }
    case 7:
    {
        bool done = true;
        FieldPreloadRequest* record = preloader->requests;

        for (s32 i = 0; i < preloader->request_count; i++, record++)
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
            preloader->func_001DD7B0();
        }

        break;
    }
    }

    preloader->advance_requests();
}

// TODO: An unreferenced second copy of FieldResourcePreloader::advance_requests; the class it belonged to
// here is unknown.
/**
 * @brief Advance past the completed read and skip requests marked as finished.
 * @param preloader Receiver of the copied method.
 */
extern "C" void func_00260410(FieldResourcePreloader* preloader)
{
    if (!preloader->callback_ready)
    {
        return;
    }

    if (preloader->request_state == 1)
    {
        if (field_records_blocked())
        {
            return;
        }

        FieldPreloadRequest* record = &preloader->requests[preloader->current_request];
        u32 byte_count = record->byte_capacity;
        u32 buffer_address = record->buffer_address();

        if (resident_find_resource_request(g_resource_queue, record->file_key, buffer_address, 0x80000000, byte_count, 0))
        {
            return;
        }

        for (; preloader->current_request < preloader->request_count;)
        {
            preloader->current_request++;

            if (!preloader->requests[preloader->current_request].unk16_0)
            {
                break;
            }
        }

        if (preloader->current_request >= preloader->request_count)
        {
            preloader->request_state = 5;
        }
        else
        {
            preloader->request_state = 0;
        }
    }

    preloader->callback_ready = 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
extern "C" void* func_002605B0(FieldListObject* loader, u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(loader->owner);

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

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, loader))
        {
            break;
        }
    }

    return 0;
}

/**
 * @brief Allocate a 128-byte-aligned buffer, retrying after other listed loaders release storage.
 * @param loader Loader attached to the resource list.
 * @param size Requested buffer size in bytes.
 * @param mode Nonzero for the library allocator, zero for the resident allocator.
 * @return Allocated buffer, or null when allocation or recovery fails after at most eight attempts.
 */
extern "C" void* func_00260690(FieldListObject* loader, u32 size, s32 mode)
{
    FieldResourceLoaderList* manager = static_cast<FieldResourceLoaderList*>(loader->owner);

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

        if (manager->node_count == 1 || !field_reclaim_loader_buffers(manager, loader))
        {
            break;
        }
    }

    return 0;
}
