#include "include_asm.h"
#include "overlays/1067-00/text_00257750.h"
#include "overlays/1067-00/text_0024DE80.h"
#include "overlays/1067-00/text_0025E420.h"
#include "overlays/1067-00/text_001ED7E0.h"
#include "overlays/1067-00/text_0021DB80.h"
#include "overlays/1067-00/text_0022DC70.h"
#include "overlays/1067-00/text_00202240.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/text_001FD860.h"
#include "overlays/1067-00/field_class_154C10.h"
#include "main/decode.h"
#include "main/system.h"
#include "overlays/lib/renderer.h"
#include "ee.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "main/main.h"
#include "main/heap.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/text_00200710.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/text_002764D0.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/text_0020E4B0.h"
#include "overlays/1067-00/text_0024C4B0.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/renderer.h"

extern "C" s32 func_0025A070(FieldClass153CD0* loader, FieldSceneResourceRequest* record, bool first);

extern "C" void func_0025BC00(FieldClass153CD0* loader);

extern "C" s32 func_0025B9C0(FieldClass153CD0* loader, FieldSceneResourceRequest* record, s8 mode, s32 sync);

extern "C" void* func_00433BE0(u32 alignment, u32 size);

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

    if (record != 0 && !loader->func_00259700((void*)record->buffer_address(), unused, flag, reinterpret_cast<void*>(loader->unkc0)))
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

/** Partial scene entry metadata: the entry kind. */
struct LibEntryMetadata
{
    u8 unk00[0xF];
    u8 kind;
};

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
 * @brief Decode a resource into the overlay slot three past the given index and initialize it there.
 * @param owner Unused.
 * @param source Encoded resource.
 * @param index Overlay index; the slot used is index + 3.
 */
extern "C" void func_002595F0(void* owner, ResidentResourceHeader* source, s32 index)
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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_00259700__16FieldClass153CD0FPvUiUcPv);

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_0025A070);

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

INCLUDE_ASM("build/overlays/1067-00/asm/nonmatchings/text_00257750", func_0025BC00);

extern "C" u8 D_001B65A0;
extern "C" u32 D_001B65B4;
extern "C" u8 D_001B6440;
extern "C" u8 D_001B6518;
extern "C" s32 D_001CFA64[];
extern "C" const char D_31AAC0[];

/** Partial view of the field context's object at offset 0x20. */
struct FieldContextOwner20
{
    u8 unk00[0x34];
    u8 unk34_0_3 : 4;
    u8 unk34_4 : 1;
    u8 unk34_5_7 : 3;
};

/**
 * @brief Step a ring index, wrapping at the ring size.
 * @param index Current index.
 * @return The next index.
 */
static inline s32 ring_next(s32 index)
{
    s32 next = index + 1;

    if (next >= 0x80)
    {
        next = 0;
    }

    return next;
}

/**
 * @brief Test whether either ring holds an entry.
 * @param rings Queue to test.
 * @return True when the delete or the release ring is not empty.
 */
static inline bool rings_pending(const FieldClass153590* rings)
{
    if (rings->delete_write != ring_next(rings->delete_read))
    {
        return true;
    }

    if (rings->release_write != ring_next(rings->release_read))
    {
        return true;
    }

    return false;
}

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
