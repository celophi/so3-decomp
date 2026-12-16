#include "include_asm.h"
#include "types.h"


#include "overlays/1067-00/text_0024C4B0.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/animation_channels.h"
#include "main/resident_data.h"
#include "main/release_queue.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/text_0026EE10.h"
#include "overlays/lib/animation.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/bounds_sphere_vu0.h"
#include "vu0.h"
// TODO: The game calls FieldVec4B's assignment out of line for the spheres only, which needs the volume's assignment
// one inline level below this helper; I don't know what the original wrapper was.
/**
 * @brief Copy a channel's volume.
 * @param channel Channel receiving the copy.
 * @param source Channel to copy.
 */
static inline void field_copy_volume(FieldClass153570* channel, const FieldClass153570* source)
{
    channel->volume = source->volume;
}

extern "C" {
void func_0024D2A0(FieldClass1535B0* object, LibTransform* target, u8 enable);

void func_0024D8B0(FieldClass1535B0* object, LibTransform* node);

void func_00226B90(void* object, u32 flags, s32 index, void* table);

/** @brief Destroy the object. */
FieldClass153570::~FieldClass153570()
{
}

/** @brief Do nothing. */
void FieldClass153570::func_0020BDA0()
{
}

// TODO: Only an inline depth of two keeps the sphere copies out of line while every other vector copy stays inline.
#pragma push
#pragma inline_depth(2)
/**
 * @brief Copy the source channel.
 * @param other Source channel.
 */
void FieldClass153570::func_0020BD00(FieldClass154D20* other)
{
    FieldClass153570* source = static_cast<FieldClass153570*>(other);
    field_copy_volume(this, source);
    unk90.prefix.unk00 = source->unk90.prefix.unk00;
    unk90.prefix.flags = source->unk90.prefix.flags;
    unk90.prefix.shape_count = source->unk90.prefix.shape_count;
    unk90.prefix.unk04 = source->unk90.prefix.unk04;
    unk90.prefix.unk08 = source->unk90.prefix.unk08;
    unk90.prefix.unk0c = source->unk90.prefix.unk0c;
    unk90.min = source->unk90.min;
    unk90.max = source->unk90.max;
    unkC0 = source->unkC0;
    unkC4 = source->unkC4;
    unkC8 = source->unkC8;
    unkC9 = source->unkC9;
    unkCA = source->unkCA;
    unkCB = source->unkCB;
    unkCC = source->unkCC;
    unkCE = source->unkCE;
    reinterpret_cast<FieldVec4B&>(unkD0) = reinterpret_cast<const FieldVec4B&>(source->unkD0);

    for (s32 i = 0; i < 3; i++)
    {
        reinterpret_cast<FieldVec4B&>(unke0[i]) = reinterpret_cast<const FieldVec4B&>(source->unke0[i]);
        reinterpret_cast<FieldVec4B&>(unke0[i].unk10) = reinterpret_cast<const FieldVec4B&>(source->unke0[i].unk10);
    }
}
#pragma pop

/**
 * @brief Copy the corners, the sphere and the half size.
 * @param other Box to copy.
 * @return This box.
 */
FieldBounds40& FieldBounds40::operator=(const FieldBounds40& other)
{
    min = other.min;
    max = other.max;
    sphere = other.sphere;
    half_size = other.half_size;
    return *this;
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
 * @brief Read a sphere's radius.
 * @param sphere Sphere with the radius as w.
 * @return The radius.
 */
static inline float field_sphere_radius(const FieldVec4B* sphere)
{
    return sphere->w;
}

/**
 * @brief Find one of a channel's spheres.
 * @param spheres First sphere.
 * @param index Sphere index.
 * @return The sphere.
 */
static inline FieldVec4B* field_sphere_at(FieldVec4B* spheres, s32 index)
{
    return &spheres[index];
}

/**
 * @brief Store the sphere around a channel's three spheres.
 * @param channel Channel to update.
 * @param sphere Centre with the radius as w.
 */
static inline void field_store_sphere(FieldClass153570* channel, const FieldVec4B& sphere)
{
    reinterpret_cast<FieldVec4B&>(channel->unkD0) = sphere;
}

/**
 * @brief Put three spheres of one radius at the origin.
 * @param spheres First of the three spheres.
 * @param radius Radius for each.
 */
static inline void field_reset_spheres(FieldVec4B* spheres, float radius)
{
    for (s32 i = 0; i < 3; i++)
    {
        spheres[i] = FieldVec4B(0.0f, 0.0f, 0.0f, radius);
    }
}

/**
 * @brief Fit three spheres along the channel shape's box, describe them as shape records, then store the sphere
 *        around all three.
 * @param channel Channel to update.
 */
void func_0024C6E0(FieldClass153570* channel)
{
    FieldShapeData30* shape = channel->unk00;
    func_0024CA20(&channel->volume.bounds, reinterpret_cast<const FieldVec4A*>(&shape->min),
                  reinterpret_cast<const FieldVec4A*>(&shape->max));

    float radius = channel->volume.bounds.half_size.x > channel->volume.bounds.half_size.z ? channel->volume.bounds.half_size.x
                                                                               : channel->volume.bounds.half_size.z;

    field_reset_spheres(channel->volume.spheres, radius);

    channel->volume.spheres[0].y = channel->volume.bounds.sphere.y - 0.5f * channel->volume.bounds.half_size.y;
    channel->volume.spheres[1].y = channel->volume.bounds.sphere.y;
    channel->volume.spheres[2].y = 1.6f * -radius;

    FieldVec4B centre(0.0f, 0.0f, 0.0f, 1.0f);

    for (s32 i = 0; i < 3; i++)
    {
        FieldVec4B* sphere = field_sphere_at(channel->volume.spheres, i);
        centre += *sphere;
        FieldShapeRecord20* record = &channel->unke0[i];
        FieldShapeRecordInfo* info = &channel->unke0[i].unk0c;
        record->unk10 = reinterpret_cast<const FieldVec4A&>(*sphere);
        FieldVec4A size;
        size.x = size.y = size.z = sphere->w;
        record->unk00 = size.x;
        record->unk04 = size.y;
        record->unk08 = size.z;
        info->unk00_0_3 = 1;
        info->unk00_4 = 0;
        info->unk00_5 = i == 2 ? 1 : 0;
        info->unk00_6 = 0;
        info->unk00_7_15 = 0;
        info->unk02 = i;
    }

    centre *= 1.0f / 3.0f;
    float extent = 0.0f;

    for (s32 i = 0; i < 3; i++)
    {
        FieldVec4B* sphere = field_sphere_at(channel->volume.spheres, i);
        FieldVec4B difference;
        difference = *sphere - centre;
        float reach = field_length(difference) + field_sphere_radius(sphere);

        if (extent < reach)
        {
            extent = reach;
        }
    }

    centre.w = extent;
    field_store_sphere(channel, centre);
}

/**
 * @brief Set a box's sphere: the scaled sum of its corners, with the length of the scaled half diagonal as w.
 * @param bounds Box whose corners are set.
 * @param scale Scale for the sum and difference of the corners.
 */
static inline void field_set_bounds_sphere(FieldBounds40* bounds, float scale)
{
    FieldVec4A scale_vector;
    scale_vector.x = scale;
    bounds->sphere.x = scale * (bounds->min.x + bounds->max.x);
    bounds->sphere.y = scale * (bounds->min.y + bounds->max.y);
    bounds->sphere.z = scale * (bounds->min.z + bounds->max.z);
    vu0_bounds_sphere(&bounds->sphere, &bounds->min, &bounds->max, &scale_vector);
}

/**
 * @brief Set a box's corners, then derive the sphere around it and its half size.
 * @param bounds Box to set.
 * @param min Minimum corner.
 * @param max Maximum corner.
 */
void func_0024CA20(FieldBounds40* bounds, const FieldVec4A* min, const FieldVec4A* max)
{
    reinterpret_cast<FieldVec4B&>(bounds->min) = *min;
    reinterpret_cast<FieldVec4B&>(bounds->max) = *max;
    field_set_bounds_sphere(bounds, 0.5f);
    bounds->half_size.x = 0.5f * (bounds->max.x - bounds->min.x);
    bounds->half_size.y = 0.5f * (bounds->max.y - bounds->min.y);
    bounds->half_size.z = 0.5f * (bounds->max.z - bounds->min.z);
    bounds->half_size.w = 1.0f;
}

/** @brief Set up the embedded single-shape data. */
FieldClass153570::FieldClass153570()
{
    unkC8 = 3;
    unkCB = 0;
    unkCC = 0;
    unkCE = -1;
    reinterpret_cast<FieldVec4B&>(unkD0) = FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f);
    unk80.unk00 = &unk90;
    unk90.prefix.unk00 = 2;
    unk90.prefix.flags = 0x80;
    unk90.prefix.shape_count = 1;
    unk90.prefix.unk04 = 3;
    unk90.prefix.unk0c = unke0;
    unkC0 = 0;
    unkC4 = 0;
    unkC9 = unkC8;
    unkCA = 0x20;
    unkCE = 0;
}

/** @brief Release or delete up to six queued objects. */
void FieldClass153590::update()
{
    func_0024CC40(this, 1);
}

/**
 * @brief Report the queue's list kind.
 * @return Always 8.
 */
s32 FieldClass153590::get_default_list_kind()
{
    return 8;
}

/**
 * @brief Release and delete the queued objects: at most six in all when limited, otherwise every one, draining the
 *        resident release queues after each.
 * @param rings Release queue.
 * @param limited Nonzero stops after six objects.
 */
void func_0024CC40(FieldClass153590* rings, s32 limited)
{
    s8 count = 0;

    if (rings_pending(rings))
    {
        FlushCache(0);
    }

    for (;;)
    {
        s32 next = ring_next(rings->release_read);

        if (next == rings->release_write)
        {
            break;
        }

        void** slot = &rings->releases[next];
        static_cast<FieldReleaseEntry*>(*slot)->func_00204E40(0);
        *slot = 0;
        rings->release_read = next;

        if (limited)
        {
            if (++count >= 6)
            {
                return;
            }
        }
        else
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    }

    for (;;)
    {
        s32 next = ring_next(rings->delete_read);

        if (next == rings->delete_write)
        {
            break;
        }

        FieldListObject** slot = &rings->deletes[next];
        delete *slot;

        *slot = 0;
        rings->delete_read = next;
        rings->delete_count--;

        if (limited)
        {
            if (++count >= 6)
            {
                return;
            }
        }
        else
        {
            resident_drain_release_queues(g_resident_release_queues);
        }
    }
}

/**
 * @brief Test whether the release ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool release_full(const FieldClass153590* rings)
{
    return rings->release_read == rings->release_write;
}

/**
 * @brief Test whether the delete ring is full.
 * @param rings Queue to test.
 * @return True when the write index has caught up with the read index.
 */
static inline bool delete_full(const FieldClass153590* rings)
{
    return rings->delete_read == rings->delete_write;
}

/**
 * @brief Queue an object to be released.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 func_0024CE10(void* queue, void* object)
{
    FieldClass153590* rings = static_cast<FieldClass153590*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (release_full(rings))
    {
        return 0;
    }

    rings->releases[rings->release_write++] = object;

    if (rings->release_write >= 0x80)
    {
        rings->release_write = 0;
    }

    return 1;
}

/**
 * @brief Queue an object to be deleted.
 * @param queue Release queue.
 * @param object Object to queue; null succeeds without queueing.
 * @return One when queued or null, zero when the ring is full.
 */
s32 func_0024CE80(void* queue, void* object)
{
    FieldClass153590* rings = static_cast<FieldClass153590*>(queue);

    if (object == 0)
    {
        return 1;
    }

    if (delete_full(rings))
    {
        return 0;
    }

    rings->deletes[rings->delete_write++] = static_cast<FieldListObject*>(object);

    if (rings->delete_write >= 0x80)
    {
        rings->delete_write = 0;
    }

    rings->delete_count++;
    return 1;
}

/** @brief Delete and release everything still queued, then destroy the queue. */
FieldClass153590::~FieldClass153590()
{
    func_0024CC40(this, 0);
}

/** @brief Start both rings empty. */
FieldClass153590::FieldClass153590()
{
    delete_write = 1;
    delete_read = 0;
    release_write = 1;
    release_read = 0;
    delete_count = 0;
}

/** @brief Do nothing. */
void FieldClass1535B0::func_00204210()
{
}

/**
 * @brief Hand the bound transform's parent on to the target while the current object has a model, then destroy the
 *        bound transform.
 * @param object Actor holding the bound transform at offset 0x80.
 */
static inline void field_release_bound(FieldClass1535B0* object)
{
    LibTransform* bound = static_cast<LibTransform*>(object->unk80);

    if (bound)
    {
        ResidentContext08* scene = g_field_context_ref->context->unk08;

        if (scene)
        {
            FieldClass150F90* current = scene->current_object;

            if (object->unk310 && current && current->unk7c)
            {
                object->unk310->parent_transform = bound->parent_transform;
            }
        }

        if (object->unk80)
        {
            static_cast<LibTransform*>(object->unk80)->destroy();
            object->unk80 = 0;
        }
    }
}

/** @brief Hand the bound object's word at 0x208 to the target, destroy the bound object, then run the base. */
void FieldClass1535B0::func_001DD7B0()
{
    field_release_bound(this);
    FieldClass152430::func_001DD7B0();
}

/**
 * @brief Apply flags to the bound target's scene entry.
 * @param flags Flags passed to the shared handler.
 */
void FieldClass1535B0::func_00226C10(u32 flags)
{
    if (!unk310 || !unk314)
    {
        return;
    }

    void* table = unk314;
    func_00226B90(this, flags, lib_find_entry_index(static_cast<const LibEntryManager*>(table), unk310), table);
}

/**
 * @brief Run the base handler, then hand on and destroy the bound object and clear the target.
 * @param value Release mode; the release ring passes zero.
 */
void FieldClass1535B0::func_00204E40(s32 value)
{
    void* bound = unk80;
    FieldClass152430::func_00204E40(value);
    unk80 = bound;
    field_release_bound(this);
    unk310 = 0;
    unk314 = 0;
    unk318 = 0;
}

/**
 * @brief Bind a named resident object and copy its transform.
 * @param name Object name.
 * @return One when found, zero otherwise.
 */
s32 FieldClass1535B0::func_0024D1C0(const char* name)
{
    strncpy_guess(unk320, name, 0x10);
    FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;
    unk314 = current->unk7c;
    unk318 = reinterpret_cast<FieldRoot26FF70*>(current)->unkD8->unk8c;
    LibTransform* target = static_cast<LibTransform*>(lib_find_named_entry(static_cast<const LibEntryManager*>(unk314), unk320));

    if (!target)
    {
        return 0;
    }

    func_0024D730(target);
    unk2f0 = *reinterpret_cast<const FieldVec4A*>(&unk310->translation);
    func_00205710(&unk2f0);
    unk30 = *reinterpret_cast<const FieldVec4A*>(unk310->get_offset_rotation());
    unk40 = *reinterpret_cast<const FieldVec4A*>(unk310->get_offset_scale());
    return 1;
}

/**
 * @brief Show or hide one node through its hidden draw flag.
 * @param node Node to update.
 * @param enable Nonzero clears the flag, zero sets it.
 */
static inline void field_show_node(LibTransformOwner* node, u8 enable)
{
    if (enable)
    {
        node->draw_flags &= ~1;
    }
    else
    {
        node->draw_flags |= 1;
    }
}

/**
 * @brief Show or hide a scene node and all its children, skipping nodes whose entry is flagged.
 * @param object Actor owning the scene.
 * @param node Node to update.
 * @param enable Nonzero clears the hidden draw flag, zero sets it.
 */
void func_0024D2A0(FieldClass1535B0* object, LibTransform* node, u8 enable)
{
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(object->unk314), node);

    if (!static_cast<LibEntryManager*>(object->unk314)->entries[index].unk00)
    {
        switch (node->type_id)
        {
            case 0x100:
                field_show_node(node, enable);
                break;

            case 0x500:
                field_show_node(static_cast<LibClass173990*>(node)->source, enable);
                break;
        }
    }

    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(object->unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024D2A0(object, static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(object->unk314), index, i)), enable);
    }
}

/**
 * @brief Save the hidden state if asked, then show or hide the bound target.
 * @param enable Nonzero shows the target.
 * @param update Nonzero stores the hidden state in bit 5 at offset 0x8C.
 */
void FieldClass1535B0::func_00204370(u8 enable, s32 update)
{
    if (update)
    {
        unk8c_5 = !enable;
    }

    if (unk310 && unk314)
    {
        func_0024D2A0(this, unk310, enable);
    }
}

/**
 * @brief Switch to state 3 with a new value, keeping the old state.
 * @param setting New value.
 * @param value Unused.
 */
void FieldClass1535B0::func_002039B0(u8 setting, float value)
{
    previous_state = state;
    state = 3;
    unk334_0 = 0;
    state_value = setting;
}

/** @brief Apply the motion step, then move the bound transform to the actor's position, rotation and scale. */
void FieldClass1535B0::func_001DE3B0()
{
    reinterpret_cast<FieldVec4B&>(unk20) += unk180;
    reinterpret_cast<FieldVec4B&>(unk20) += unk190;
    reinterpret_cast<FieldVec4B&>(unk180) =
        reinterpret_cast<const FieldVec4B&>(unk20) - reinterpret_cast<const FieldVec4B&>(unk170);

    if (unk80 && unk310)
    {
        FieldVec4B translation;
        translation = reinterpret_cast<const FieldVec4B&>(unk20) - reinterpret_cast<const FieldVec4B&>(unk2f0);
        static_cast<LibTransform*>(unk80)->set_translation_vector(reinterpret_cast<const LibVector4*>(&translation));

        LibTransform* transform = unk310;
        reinterpret_cast<FieldVec4A&>(transform->offset_rotation) = unk30;
        lib_rebuild_offset_transform(transform);
        transform->transform_dirty = 1;

        transform = unk310;
        reinterpret_cast<FieldVec4A&>(transform->offset_scale) = unk40;
        lib_rebuild_offset_transform(transform);
        transform->transform_dirty = 1;
    }
}

/**
 * @brief Bind the named object of the current object's scene again and re-apply the stored color and visibility.
 * @return One when bound, zero when the current object has no scene.
 */
s32 FieldClass1535B0::func_00205140()
{
    FieldClass150F90* current = g_field_context_ref->context->unk08->current_object;

    if (!current)
    {
        return 0;
    }

    void* scene = current->unk7c;

    if (!scene)
    {
        return 0;
    }

    unk314 = scene;
    FieldContext26FF70* shapes = reinterpret_cast<FieldRoot26FF70*>(current)->unkD8;

    if (!shapes)
    {
        return 0;
    }

    unk318 = shapes->unk8c;
    func_0024D730(static_cast<LibTransform*>(lib_find_named_entry(static_cast<const LibEntryManager*>(unk314), unk320)));
    func_0024DA50(this, unk310);
    func_00204EC0((void*)unk88);
    func_00204370(!unk8c_5, 0);
    unk8c_0 = 0;
    unk8c_1 = 0;
    return 1;
}

/**
 * @brief Bind a transform: follow it with a new transform of this actor's own, reset that one, and create the shape
 *        list if there is none.
 * @param target Transform to follow.
 */
void FieldClass1535B0::func_0024D730(LibTransform* target)
{
    if (unk80)
    {
        lib_object_detach_owner(static_cast<LibListObject*>(unk80));
        resident_enqueue_object(g_resident_release_queues, unk80);
    }

    unk310 = target;

    if (unk310)
    {
        unk80 = new (0) LibTransform;
        static_cast<LibTransform*>(unk80)->copy_offset_transform_state(unk310);
        unk310->parent_transform = static_cast<LibTransform*>(unk80);
        g_update_list->append_node(static_cast<LibTransform*>(unk80), -1);
        LibVector4 translation;
        set_vector(&translation, 0.0f, 0.0f, 0.0f, 0.0f);
        copy_vector(&static_cast<LibTransform*>(unk80)->translation, &translation);
        LibTransform* bound = static_cast<LibTransform*>(unk80);
        clear_vector(&bound->orientation);
        bound->orientation.w = 1.0f;
        LibVector4 scale;
        set_vector(&scale, 1.0f, 1.0f, 1.0f, 1.0f);
        copy_vector(&static_cast<LibTransform*>(unk80)->scale, &scale);

        if (!unk144)
        {
            unk144 = new FieldClass15B890;
        }
    }
}

/**
 * @brief Apply the actor's blend mode and color to one model.
 * @param object Actor holding the blend mode at 0x88 and the color at 0x50.
 * @param model Model to update.
 */
static inline void field_apply_color(FieldClass1535B0* object, LibColorModel* model)
{
    model->set_blend_mode(object->unk88);
    copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&object->unk50));
    model->update_combined_color_factor();
}

/**
 * @brief Apply the actor's blend mode and color to a scene node and all its children, skipping nodes whose entry is
 *        flagged.
 * @param object Actor owning the scene.
 * @param node Node to update.
 */
void func_0024D8B0(FieldClass1535B0* object, LibTransform* node)
{
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(object->unk314), node);

    if (!static_cast<LibEntryManager*>(object->unk314)->entries[index].unk00)
    {
        switch (node->type_id)
        {
            case 0x100:
                field_apply_color(object, static_cast<LibColorModel*>(static_cast<LibTransformOwner*>(node)));
                break;

            case 0x500:
            {
                LibObject1751A0* source = static_cast<LibClass173990*>(node)->source;

                if (source)
                {
                    field_apply_color(object, source);
                }

                break;
            }
        }
    }

    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(object->unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024D8B0(object, static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(object->unk314), index, i)));
    }
}

/**
 * @brief Store a new value at offset 0x88 unless it is -1, then refresh the bound target.
 * @param arg New value, or -1 to keep the current one.
 */
void FieldClass1535B0::func_00204EC0(void* arg)
{
    if (arg != (void*)-1)
    {
        unk88 = (u32)arg;
    }

    if (unk314 && unk310)
    {
        func_0024D8B0(this, unk310);
    }
}

// TODO: The game inlines this recursion twice into itself before it calls itself, which only auto-inlining to depth
// two reproduces.
#pragma push
#pragma auto_inline on
#pragma inline_depth(2)
/**
 * @brief Pose a scene node and all its children at the actor's animation frame.
 * @param object Actor holding the animation at 0x318 and the frame at 0x31C.
 * @param node Node to pose.
 */
void func_0024DA50(FieldClass1535B0* object, LibTransform* node)
{
    static_cast<LibAnimation*>(object->unk318)->set_target_skipped(node, 0);
    func_004B46E0(static_cast<LibAnimation*>(object->unk318), reinterpret_cast<LibAnimationTarget*>(node), object->unk31c, 0);
    static_cast<LibAnimation*>(object->unk318)->set_target_skipped(node, 1);
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(object->unk314), node);
    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(object->unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024DA50(object, static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(object->unk314), index, i)));
    }
}
#pragma pop

// TODO: The game inlines this recursion three times before it calls itself, which only auto-inlining to depth three
// reproduces. It also needs optimization level 4, and I only got the last mask with the odd "& 1".
#pragma push
#pragma auto_inline on
#pragma inline_depth(3)
#pragma optimization_level 4
/**
 * @brief Skip a scene node and all its children in the actor's animation, or stop skipping them.
 * @param object Actor holding the animation at 0x318.
 * @param node Node to change.
 * @param stop Nonzero to skip the nodes.
 */
void func_0024DC50(FieldClass1535B0* object, LibTransform* node, bool stop)
{
    bool enabled = !stop;
    s32 skipped = !enabled;
    static_cast<LibAnimation*>(object->unk318)->set_target_skipped(node, skipped & 1);
    s32 index = lib_find_entry_index(static_cast<const LibEntryManager*>(object->unk314), node);
    s32 count = lib_get_entry_child_count(static_cast<LibEntryManager*>(object->unk314), index);

    for (s32 i = 0; i < count; i++)
    {
        func_0024DC50(object, static_cast<LibTransform*>(lib_get_entry_child(static_cast<LibEntryManager*>(object->unk314), index, i)), stop);
    }
}
#pragma pop
}
