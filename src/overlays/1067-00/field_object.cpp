#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "vu0.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/light_list.h"
#include "main/decode.h"
#include "main/heap.h"
#include "main/object.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/field_object.h"

/**
 * @brief Report this object's default list kind.
 * @return Always 4.
 */
s32 FieldClass150F90::get_default_list_kind()
{
    return 4;
}

FieldClass150F50::~FieldClass150F50()
{
}

/**
 * @brief Report this object's default list kind.
 * @return Always 5.
 */
s32 FieldClass150F50::get_default_list_kind()
{
    return 5;
}

/** Partial scene entry handle with the float each entry kind takes from func_002040E0. */
struct FieldEntryValues2040E0
{
    u8 unk00[0x50];
    float unk50;
    u8 unk54[0x1DC];
    float unk230;
    u8 unk234[0xC];
    float unk240;
    u8 unk244[0x2C];
    float unk270;
};

/**
 * @brief Advance the keyed object's kind-0x17 scene entries by the stored time at 30 or 60 frames a second, then
 * detach and destroy this object; a non-negative float at 0x90 leaves it in place.
 */
void FieldClass150F50::update()
{
    FieldClass150F90* object = reinterpret_cast<FieldClass150F90*>(
        func_001DEE30(static_cast<FieldFlaggedListObject*>(g_field_context_ref->context->unk04), unk14, -1));

    if (object)
    {
        if (!(object->unk90 < 0.0f))
        {
            return;
        }

        LibEntryManager* manager = static_cast<LibEntryManager*>(object->unk7c);

        if (manager)
        {
            s32 count = manager->header->count;
            float frame_seconds = g_frame_seconds;

            if (unk1c & 1)
            {
                g_frame_seconds = 1.0f / 60.0f;
            }
            else
            {
                g_frame_seconds = 1.0f / 30.0f;
            }

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entries = manager->entries;

                if (entries[i].metadata->kind == 0x17)
                {
                    FieldListObject* entry = static_cast<FieldListObject*>(entries[i].handle);
                    static_cast<FieldEntryValues2040E0*>(entries[i].handle)->unk50 = 0.0f;

                    for (float remaining = unk18; remaining > 0.0f; remaining -= 60.0f * g_frame_seconds)
                    {
                        entry->update();
                    }
                }
            }

            g_frame_seconds = frame_seconds;
        }
    }

    lib_object_detach_owner(this);
    func_001DD7B0();
}

/** Request that reloads its owner object once the field allows it, with vtable D_150F70 in main data. */
class FieldClass150F70 : public FieldListObject
{
public:
    /** @brief Destroy the request. */
    virtual ~FieldClass150F70();

    /**
     * @brief Report this request's list kind.
     * @return Fourteen.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the request and queue it for release. */
    virtual void func_001DD7B0();

    /** @brief Reload the owner when it is still listed and the field allows it, then release the request. */
    virtual void update();

    FieldClass150F90* unk14;
};

/** @brief Reload the owner when it is still listed and the field allows it, then release the request. */
void FieldClass150F70::update()
{
    bool found;
    FieldClass150060* head;
    ResidentContext* context = g_field_context_ref->context;
    ResidentContextFlagsDD* flags = &context->unkdd;
    u8 held = flags->unk4;
    FieldClass150060* node;

    if (!held)
    {
        head = static_cast<FieldClass150060*>(context->unk04);
        node = head;
        found = false;

        for (;;)
        {
            node = node->unk08;

            if (head == node)
            {
                break;
            }

            if (node == unk14)
            {
                found = true;
                break;
            }
        }

        if (found)
        {
            if (unk14->unk8c_0)
            {
                if (!held && !flags->unk6 && context->unk08->unkf5_5)
                {
                    if (!unk14->func_00205140())
                    {
                        return;
                    }

                    resident_drain_release_queues(g_resident_release_queues);
                }
                else
                {
                    return;
                }
            }

            FieldClass150F90* owner = unk14;
            owner->unk8c_0 = false;
            owner->unk8c_1 = false;
        }
    }

    lib_object_detach_owner(this);
    func_001DD7B0();
}

/** @brief Detach the request and queue it for release. */
void FieldClass150F70::func_001DD7B0()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** Partial item flags with the enable bit word at offset 0x6A. */
struct FieldItemFlags
{
    u8 unk00[0x6A];
    u16 unk6a;
};

/** Partial item kind with its mode byte at offset 0xF. */
struct FieldItemKind
{
    u8 unk00[0xF];
    u8 unk0f;
};

/** Sixteen-byte item record. */
struct FieldItemRecord
{
    u8 unk00;
    u8 unk01[7];
    FieldItemFlags* unk08;
    FieldItemKind* unk0c;
};

/** Partial item count holder. */
struct FieldItemCount
{
    u32 unk00;
    s32 unk04;
};

/** Partial item table: records at offset 0x18 and their count holder at offset 0x20. */
struct FieldItemState
{
    u8 unk00[0x18];
    FieldItemRecord* unk18;
    u32 unk1c;
    FieldItemCount* unk20;
};

/** Partial owner of the item table at offset 0x7C (FieldClass150F90 layout). */
struct FieldItemOwner
{
    u8 unk00[0x7C];
    FieldItemState* unk7c;
};

/**
 * @brief Set or clear bit 12 of the flags of every unused mode-one item.
 * @param object Owner of the item table.
 * @param enabled True to set the bit, false to clear it.
 */
extern "C" void func_00203E20(FieldItemOwner* object, bool enabled)
{
    if (!object->unk7c)
    {
        return;
    }

    s32 count = object->unk7c->unk20->unk04;

    for (s32 index = 0; index < count; ++index)
    {
        FieldItemRecord* records = object->unk7c->unk18;
        FieldItemFlags* flags = records[index].unk08;

        if (records[index].unk00 == 0 && records[index].unk0c->unk0f == 1)
        {
            if (enabled)
            {
                flags->unk6a |= 0x1000;
            }
            else
            {
                flags->unk6a &= 0xEFFF;
            }
        }
    }
}

/**
 * @brief Store a byte at offset 0x83C of every kind-0x120 renderable entry of the object.
 * @param object Object owning the renderable entries.
 * @param value Byte to store.
 */
extern "C" void func_00203EB0(FieldClass150F90* object, u8 value)
{
    for (LibTransformOwner* entry =
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), entry)))
    {
        if (entry->type_id == 0x120)
        {
            static_cast<LibClass173380*>(entry)->unk83c = value;
        }
    }
}

/**
 * @brief Store a flag at offset 0x83E of every kind-0x120 renderable entry of the object, and make each rebuild.
 * @param object Object owning the renderable entries.
 * @param enabled Flag to store.
 */
extern "C" void func_00203F30(FieldClass150F90* object, u8 enabled)
{
    if (object->unk7c == 0)
    {
        return;
    }

    for (LibTransformOwner* entry =
             static_cast<LibTransformOwner*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), 0));
         entry != 0;
         entry = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), entry)))
    {
        if (entry->type_id == 0x120)
        {
            LibClass173380* model = static_cast<LibClass173380*>(entry);
            model->unk83e = enabled;

            if (model->unk793 < 4)
            {
                model->unk793++;
            }

            model->unk795 = 1;

            for (s32 i = 0; i < 0x20; i++)
            {
                model->unk728[i] = 0;
            }

            model->unk797_1 = 1;
        }
    }
}

/** @brief Detach the object and drop its pending requests from the field context. */
void FieldClass150F90::func_001DD7B0()
{
    lib_object_detach_owner(this);
    func_0027B640(g_field_context_ref->context->unk58, unk70);
    func_0024CE80(g_field_context_ref->context->unk40, this);
}

/**
 * @brief Set the light mask of every renderable entry of the object.
 * @param object Object owning the renderable entries.
 * @param value Light mask.
 */
extern "C" void func_00204070(FieldClass150F90* object, u32 value)
{
    if (object->unk7c == 0)
    {
        return;
    }

    for (LibColorModel* entry =
             static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), 0));
         entry != 0;
         entry = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), entry)))
    {
        entry->light_mask = value;
    }
}

/**
 * @brief Store a float on the scene entries of kinds 0x17-0x1A and 0x1E, recording in bit 7 at 0x8C whether it is
 * negative.
 * @param object FieldClass150F90 receiver with the scene.
 * @param value Float to apply.
 */
void func_002040E0(void* object, float value)
{
    FieldClass150F90* owner = static_cast<FieldClass150F90*>(object);
    LibEntryManager* manager = static_cast<LibEntryManager*>(owner->unk7c);

    if (!manager)
    {
        return;
    }

    if (value < 0.0f)
    {
        owner->unk8c_7 = 1;
    }
    else
    {
        owner->unk8c_7 = 0;
    }

    s32 count = manager->header->count;

    for (s32 i = 0; i < count; i++)
    {
        switch (manager->entries[i].metadata->kind)
        {
        case 0x17:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk50 = value;
            break;
        case 0x18:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk270 = value;
            break;
        case 0x19:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk240 = value;
            break;
        case 0x1A:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk240 = value;
            break;
        case 0x1E:
            static_cast<FieldEntryValues2040E0*>(manager->entries[i].handle)->unk230 = value;
            break;
        }
    }
}

/** @brief Re-apply the enable state stored in bits 5 and 6 at offset 0x8C to a loaded scene. */
void FieldClass150F90::func_00204210()
{
    if (unk7c && unk78 != 0x80)
    {
        if (!unk8c_5)
        {
            func_00204370(1, 0);
        }

        if (unk8c_6)
        {
            func_002042A0(0);
        }
    }
}

/**
 * @brief Store !enable in bit 6 at offset 0x8C, then show or hide the scene's kind-1 models of type 0x110 or 0x120.
 * @param enable Nonzero to show.
 */
void FieldClass150F90::func_002042A0(u8 enable)
{
    unk8c_6 = !enable;

    if (unk7c)
    {
        s32 count = static_cast<LibEntryManager*>(unk7c)->header->count;

        for (s32 i = 0; i < count; i++)
        {
            LibManagedEntry* entries = static_cast<LibEntryManager*>(unk7c)->entries;

            if (entries[i].metadata->kind == 1)
            {
                LibTransformOwner* object = static_cast<LibTransformOwner*>(entries[i].handle);

                if (object->type_id == 0x110 || object->type_id == 0x120)
                {
                    if (!enable)
                    {
                        object->draw_flags |= 1;
                    }
                    else
                    {
                        object->draw_flags &= ~1;
                    }
                }
            }
        }
    }
}

/**
 * @brief Show or hide the scene and, when showing, re-apply bit 6 at offset 0x8C; optionally store the setting in bit 5.
 * @param enable Nonzero to show.
 * @param update Nonzero to store !enable in bit 5 at offset 0x8C.
 */
void FieldClass150F90::func_00204370(u8 enable, s32 update)
{
    if (unk7c)
    {
        func_00472A00(static_cast<LibEntryManager*>(unk7c), !enable);

        if (enable)
        {
            func_002042A0(!unk8c_6);
        }
    }

    if (update)
    {
        unk8c_5 = !enable;
    }
}

bool FieldClass150F90::func_00204420()
{
    if (unk7c == 0)
    {
        return false;
    }

    if (unk8c_0)
    {
        return false;
    }

    return !(unk90 > 0.0f);
}

extern "C" s32 func_46F910(LibEntryManager* scene, LibEntryManager* source, s32 flag);

extern "C" void func_4A3A30(LibTransformOwner* object);

extern "C" const char D_31A828[];

/**
 * @brief Create the object's scene if it has none.
 * @param object Object to check.
 * @return True when the object has a scene.
 */
static inline bool field_object_ensure_scene(FieldClass150F90* object)
{
    if (!object->unk7c)
    {
        object->unk7c = new (0) FieldClass158820;

        if (!object->unk7c)
        {
            return false;
        }
    }

    return true;
}

/**
 * @brief Bind the object to its scene's 'POS' transform and push its orientation and position to it.
 * @param object Object to bind.
 * @return True when the scene has the transform.
 */
static inline bool field_object_bind_transform(FieldClass150F90* object)
{
    object->unk80 = lib_find_transform_entry(static_cast<LibEntryManager*>(object->unk7c), D_31A828);

    if (object->unk80)
    {
        static_cast<LibTransformOwner*>(object->unk80)->set_orientation(
            reinterpret_cast<const LibVector4*>(&object->unk30));
        object->unk20.w = 1.0f;
        static_cast<LibTransformOwner*>(object->unk80)->set_translation_vector(
            reinterpret_cast<const LibVector4*>(&object->unk20));

        if (object->unk40.x != 1.0f || object->unk40.y != 1.0f || object->unk40.z != 1.0f)
        {
            object->unk8c_4 = 1;
        }

        static_cast<LibTransformOwner*>(object->unk80)->update_transform_matrix();
    }
    else
    {
        return false;
    }

    return true;
}

/**
 * @brief Copy another object's scene into this one through a temporary renderer and bind the copy.
 * @param other Object whose scene is copied.
 * @return One on success, zero when the scene cannot be created, copied or bound.
 */
s32 FieldClass150F90::func_00204480(void* other)
{
    FieldClass150F90* source = static_cast<FieldClass150F90*>(other);

    if (!field_object_ensure_scene(this))
    {
        return 0;
    }

    unk74 = source->unk74;
    LibRenderer* renderer = new (0) LibRenderer(g_display);
    static_cast<LibScene*>(source->unk7c)->renderer = renderer;

    if (!func_46F910(static_cast<LibEntryManager*>(unk7c), static_cast<LibEntryManager*>(source->unk7c), 1))
    {
        return 0;
    }

    LibListSentinel* entry;
    LibListSentinel* next = renderer->sentinel.previous;

    for (;;)
    {
        if (&renderer->sentinel == next)
        {
            break;
        }

        entry = next;
        next = next->previous;
        lib_object_detach_owner(entry);
        static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, entry, -1);
    }

    delete renderer;
    static_cast<LibScene*>(unk7c)->renderer = static_cast<LibRenderer*>(g_renderer);
    static_cast<LibScene*>(source->unk7c)->renderer = static_cast<LibRenderer*>(g_renderer);

    s32 count = static_cast<LibEntryManager*>(unk7c)->header->count;

    for (s32 i = 0; i < count; i++)
    {
        LibTransformOwner* object =
            static_cast<LibTransformOwner*>(static_cast<LibEntryManager*>(unk7c)->entries[i].handle);

        if (object && object->type_id == 0x100)
        {
            func_4A3A30(object);
        }
    }

    for (LibTransformOwner* object = static_cast<LibTransformOwner*>(
             lib_find_renderable_entry(static_cast<LibEntryManager*>(unk7c), 0));
         object != 0;
         object = static_cast<LibTransformOwner*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(unk7c), object)))
    {
        func_4A3A30(object);
    }

    unk84 = source;
    unk8c_2 = 1;
    unk8c_3 = 1;
    func_004728A0(static_cast<LibEntryManager*>(unk7c),
                  static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk308->fog_enabled, 0);

    if (!field_object_bind_transform(this))
    {
        return 0;
    }

    return 1;
}

extern LibRenderer* D_001B6598;

/**
 * @brief Build an object's scene objects, either straight into the main renderer or through a temporary one.
 *
 * With a temporary renderer the build runs in the resident heap when the field heap has less than 256 KB free, and
 * the built objects are moved into the main renderer afterwards. Kind-0x120 entries then get mode 2.
 * @param object Object whose scene is built.
 * @param separate True to build through a temporary renderer.
 * @param flag Build flag.
 * @return 1 on success, 0 when the renderer or the build fails.
 */
extern "C" s32 func_002047D0(FieldClass150F90* object, bool separate, s32 flag)
{
    FlushCache(0);

    if (separate)
    {
        void* heap = resident_exchange_allocation_heap(0);
        LibRenderer* renderer = new (0) LibRenderer(g_display);
        resident_exchange_allocation_heap(heap);

        if (!renderer)
        {
            return 0;
        }

        heap = resident_get_allocation_heap();
        s32 free_bytes;
        s32 used_bytes;
        resident_heap_measure(static_cast<ResidentHeap*>(g_field_context_ref->context->unk70), &free_bytes, &used_bytes);

        if (free_bytes < 0x40000)
        {
            resident_exchange_allocation_heap(0);
        }

        D_001B6598 = renderer;

        if (!lib_scene_build_objects(static_cast<LibScene*>(object->unk7c), g_display, g_update_list, g_light_list,
                                     g_display_manager, renderer, flag != 0))
        {
            D_001B6598 = 0;
            resident_exchange_allocation_heap(heap);
            return 0;
        }

        resident_exchange_allocation_heap(heap);
        D_001B6598 = 0;

        LibListSentinel* entry;
        LibListSentinel* next = renderer->sentinel.previous;

        for (;;)
        {
            if (&renderer->sentinel == next)
            {
                break;
            }

            entry = next;
            next = next->previous;
            lib_object_detach_owner(entry);
            static_cast<LibRenderer*>(g_renderer)->insert_node_after(g_renderer, entry, -1);
        }

        static_cast<LibScene*>(object->unk7c)->renderer = static_cast<LibRenderer*>(g_renderer);
        delete renderer;
    }
    else if (!lib_scene_build_objects(static_cast<LibScene*>(object->unk7c), g_display, g_update_list, g_light_list,
                                      g_display_manager, static_cast<LibRenderer*>(g_renderer), flag != 0))
    {
        return 0;
    }

    func_472720(static_cast<LibEntryManager*>(object->unk7c), 1);

    for (LibColorModel* model =
             static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), 0));
         model != 0;
         model = static_cast<LibColorModel*>(
             lib_find_next_renderable_entry(static_cast<LibEntryManager*>(object->unk7c), model)))
    {
        if (model->type_id == 0x120)
        {
            model->unk59c = 2;
            model->unk59d_0 = 1;
        }
    }

    return 1;
}

extern "C" void func_473AA0(LibEntryManager* scene);

extern FieldClass150F90* D_001B6434;

/**
 * @brief Set the scene's fog setting, when the object has a scene.
 * @param object Object to update.
 * @param enabled Nonzero to enable fog.
 */
static inline void field_object_apply_fog(FieldClass150F90* object, s32 enabled)
{
    if (object->unk7c)
    {
        func_004728A0(static_cast<LibEntryManager*>(object->unk7c), enabled != 0, 0);
    }
}

/**
 * @brief Load the actor resource selected by its key into a fresh scene and bind the scene.
 *
 * The global light colour is kept across the build, clamped to non-negative values.
 * @param key Resource key, or -1 for no resource.
 * @return One on success or for key -1, zero when the resource, the scene build or the binding fails.
 */
s32 FieldClass150F90::func_00204A10(s32 key)
{
    if (unk7c)
    {
        func_473AA0(static_cast<LibEntryManager*>(unk7c));
    }

    unk74 = key;

    if (unk74 == -1)
    {
        return 1;
    }

    void* resource = func_00201EA0(g_field_context_ref->context->unk2c, 0x43484152, key, 0);

    if (!resource)
    {
        return 0;
    }

    if (!field_object_ensure_scene(this))
    {
        return 0;
    }

    lib_scene_use_data(static_cast<LibEntryManager*>(unk7c), (u8*)RESIDENT_ALIGN_RESOURCE(resource));
    float red = g_light_list->unk310.x;
    float green = g_light_list->unk310.y;
    float blue = g_light_list->unk310.z;
    u8 saved = D_001B655C;
    s32 flag = (unk78 & 0x90) != 0;
    D_001B6434 = this;

    if (!func_002047D0(this, !(unk78 & 0x10), flag))
    {
        return 0;
    }

    if (!(unk78 & 0x10))
    {
        func_00204370(0, 0);
    }

    D_001B6434 = 0;
    unk8c_3 = 1;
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
    static_cast<LibRenderer*>(g_renderer)->unk4458->unk9d = saved;
    field_object_apply_fog(this, static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk308->fog_enabled);

    FieldClass154C10* focus = static_cast<FieldClass154C10*>(g_field_context_ref->context->unk08->current_object);

    if (focus && (focus->unk1e0 & 0x10) && !(unk78 & 0x10))
    {
        func_004724A0(static_cast<LibEntryManager*>(unk7c));
    }

    ResidentContext* context = g_field_context_ref->context;

    if (context->wait_skip_count < 2)
    {
        context->wait_skip_count = 2;
    }

    func_004728A0(static_cast<LibEntryManager*>(unk7c),
                  static_cast<FieldClass152410*>(g_field_context_ref->context->unk14)->unk308->fog_enabled, 0);

    if (!field_object_bind_transform(this))
    {
        return 0;
    }

    return 1;
}

/** @brief Create the object's scene if it has none. */
extern "C" u32 func_00204DC0(void* object)
{
    FieldClass150F90* owner = static_cast<FieldClass150F90*>(object);

    if (!owner->unk7c)
    {
        owner->unk7c = new (0) FieldClass158820;

        if (!owner->unk7c)
        {
            return 0;
        }
    }

    return 1;
}

/**
 * @brief Destroy the scene, mark the object as unloaded, clear bit 3 and reset the timer to 3.0.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass150F90::func_00204E40(s32 value)
{
    if (unk7c)
    {
        static_cast<LibEntryManager*>(unk7c)->destroy();
        unk7c = 0;
    }

    unk8c_0 = 1;
    unk8c_3 = false;
    unk80 = 0;
    unk90 = 3.0f;
}

/**
 * @brief Store the blend mode unless it is -1, then apply the blend mode and color at offset 0x50 to every renderable
 *        entry of the scene; LibClass1788B0 entries only take the color's w.
 * @param arg Blend mode, or -1 to keep the stored one.
 */
void FieldClass150F90::func_00204EC0(void* arg)
{
    if ((s32)arg != -1)
    {
        unk88 = (u32)arg;
    }

    if (unk7c)
    {
        for (LibColorModel* model =
                 static_cast<LibColorModel*>(lib_find_renderable_entry(static_cast<LibEntryManager*>(unk7c), 0));
             model;
             model = static_cast<LibColorModel*>(
                 lib_find_next_renderable_entry(static_cast<LibEntryManager*>(unk7c), model)))
        {
            if (model->type_id == 0x110)
            {
                static_cast<LibClass1788B0*>(model)->unk834 = unk50.w;
            }
            else
            {
                model->set_blend_mode(unk88);
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&unk50));
                model->update_combined_color_factor();
            }
        }
    }
}

/** @brief Store the component product of the base color factor and the modulation. */
void LibColorModel::update_combined_color_factor()
{
    vu0_multiply_xyzw(&combined_color_factor, &base_color_factor, &color_modulation);
}

/**
 * @brief Push the object's position, rotation and scale to its bound transform.
 * @param object Object to sync.
 */
void func_00204FC0(FieldClass150F90* object)
{
    if (object->unk80)
    {
        static_cast<LibTransformOwner*>(object->unk80)->set_orientation(
            reinterpret_cast<const LibVector4*>(&object->unk30));
        object->unk20.w = 1.0f;
        static_cast<LibTransformOwner*>(object->unk80)->set_translation_vector(
            reinterpret_cast<const LibVector4*>(&object->unk20));

        if (object->unk8d_0)
        {
            static_cast<LibTransformOwner*>(object->unk80)->set_scale_vector(
                reinterpret_cast<const LibVector4*>(&object->unk40));
        }
        else if (object->unk8c_4 && object->unk7c)
        {
            if (object->unk40.x == 1.0f && object->unk40.y == 1.0f && object->unk40.z == 1.0f)
            {
                object->unk8c_4 = 0;
            }

            s32 count = static_cast<LibEntryManager*>(object->unk7c)->header->count;

            for (s32 i = 0; i < count; i++)
            {
                LibManagedEntry* entries = static_cast<LibEntryManager*>(object->unk7c)->entries;

                if (entries[i].metadata->kind == 1)
                {
                    LibTransformOwner* entry = static_cast<LibTransformOwner*>(entries[i].handle);

                    if (entry)
                    {
                        entry->set_scale_vector(reinterpret_cast<const LibVector4*>(&object->unk40));
                    }
                }
            }
        }
    }
}

/**
 * @brief Load the object again, from the source object at offset 0x84 when bit 2 at offset 0x8C is set or from its
 *        resource key otherwise, then re-apply the stored blend mode and visibility settings.
 * @return One on success, zero when the source is not ready or loading fails.
 */
s32 FieldClass150F90::func_00205140()
{
    if (unk8c_2)
    {
        if (!(unk84->unk90 <= 0.0f))
        {
            return 0;
        }

        if (!func_00204480(unk84))
        {
            return 0;
        }
    }
    else if (!func_00204A10(unk74))
    {
        return 0;
    }

    func_00204EC0((void*)unk88);

    if (unk8c_5)
    {
        func_00204370(0, 0);
    }

    if (unk8c_6)
    {
        func_002042A0(0);
    }

    if (unk8c_7)
    {
        func_002040E0(this, -1.0f);
    }

    return 1;
}

/**
 * @brief Queue a reload request once the object is marked unloaded, then count the timer at offset 0x90 down and run
 *        slot 5 when it runs out.
 */
void FieldClass150F90::update()
{
    if (unk8c_0 && !unk8c_1 && !unk8d_1 && !g_field_context_ref->context->unkdd.unk6 &&
        !g_field_context_ref->context->unkdd.unk5)
    {
        unk8c_1 = 1;
        FieldClass150F70* request = new (0) FieldClass150F70;
        request->unk14 = this;
        g_update_list->append_node(request, -1);
    }

    if (unk8c_3)
    {
        if (unk90 > 0.0f)
        {
            unk90 -= g_frame_ticks;

            if (unk90 <= 0.0f)
            {
                unk90 = 0.0f;
                func_00204210();
            }
        }
        else
        {
            unk90 -= g_frame_ticks;
        }
    }
}

/** @brief Destroy the scene, then the list object. */
FieldClass150F90::~FieldClass150F90()
{
    if (unk7c)
    {
        static_cast<LibEntryManager*>(unk7c)->destroy();
        unk7c = 0;
    }
}

FieldClass150F90::FieldClass150F90()
{
    unk7c = 0;
    unk80 = 0;
    unk84 = 0;
    unk20 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk40 = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    unk30 = FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f);
    unk60 = unk50 = FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
    unk88 = 0;
    unk78 = 0;
    unk74 = -1;
    unk90 = 3.0f;
    unk8c_2 = 0;
    unk8c_0 = 0;
    unk8c_1 = 0;
    unk8c_3 = false;
    unk8c_4 = 0;
    unk8c_5 = 0;
    unk8c_6 = 0;
    unk8c_7 = 0;
    unk8d_0 = 0;
    unk8d_1 = 0;
}

/** @brief Destroy the request. */
FieldClass150F70::~FieldClass150F70()
{
}

/**
 * @brief Report this request's list kind.
 * @return Fourteen.
 */
s32 FieldClass150F70::get_default_list_kind()
{
    return 14;
}

/**
 * @brief Copy a vector to offset 0x20.
 * @param value Vector to copy.
 */
void FieldClass150F90::func_00205710(const FieldVec4A* value)
{
    unk20 = *value;
}
