#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/lib/vector.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/model.h"
#include "overlays/lib/scene_objects.h"
#include "vu0.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/scene.h"
#include "sdk/main/libc_0013C6D0.h"
#include "ee.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/lib/quaternion.h"

/** List object whose halfword at 0x6A holds a hidden bit. */
struct FieldFlagTarget : public FieldListObject
{
    u8 unk14[0x56];
    u16 flags;
};

struct FieldItem10Flags {
    s8 unk0_1 : 2;
    u8 unk2 : 1;
    u8 unk3 : 1;
    u8 unk4_7 : 4;

    /**
     * @brief Read the signed two-bit mode.
     * @return The mode.
     */
    s32 mode() const
    {
        return unk0_1;
    }
};

struct FieldItem10 {
    FieldFlagTarget* target;
    void* handle;
    s32 index;
    FieldItem10Flags state;
    u8 pad0d[3];
};

struct FieldListAC { u8 pad[0xA4]; FieldItem10* items; s32 count; };

/** Model drawn only while its source is ready, with vtables D_150FE0 and D_151094 in main data. */
class FieldClass150FE0 : public LibClass1788B0
{
public:
    /** @brief Mark the model as a field copy with no source yet. */
    FieldClass150FE0()
    {
        unk870 = 0;
        unk880.set_identity();
        type_id = 0x4008;
    }

    /** @brief Destroy the model. */
    virtual ~FieldClass150FE0();

    /**
     * @brief Build the model's packet when the shared model has a resource and the source is ready.
     * @param matrix Camera the model is drawn with.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Virtual slot 0x100.
     * @param index Index.
     * @param matrix Matrix.
     * @param context Context.
     * @param scale Scale.
     */
    virtual void func_004C8860(s32 index, void* matrix, void* context, float scale);

    void* unk870;
    u8 unk874[0xC];
    LibMatrix44Value unk880;
};

// TODO: The original calls the LibClass1788B0 destructor here instead of inlining it like Lib does.
#pragma push
#pragma dont_inline on
/** @brief Destroy the model. */
FieldClass150FE0::~FieldClass150FE0()
{
}
#pragma pop

/**
 * @brief Report no box-culling centre.
 * @param output Unused.
 * @return Zero.
 */
s32 LibClass1788B0::get_box_cull_center(void* output)
{
    return 0;
}

/**
 * @brief Return the before packet's size.
 * @return Eleven.
 */
s32 LibClass1788B0::get_before_packet_size()
{
    return 11;
}

/**
 * @brief Return the after packet's size.
 * @return One.
 */
s32 LibClass1788B0::get_after_packet_size()
{
    return 1;
}

/**
 * @brief Apply the source blend mode and copy its inherited transform state.
 * @param source Blend transform to copy.
 */
void LibBlendTransform::copy_blend_state(const LibBlendTransform* source)
{
    set_blend_mode(source->blend_mode);
    LibTransform::copy_offset_transform_state(source);
}

extern LibShadowGround* g_floor_query;

/**
 * @brief Return the shadow ground's height under a point, less an offset.
 * @param point Point to test.
 * @param model Model asking.
 * @param offset Amount to subtract.
 * @return Height less the offset.
 */
static inline float ground_height(FieldVec4B* point, LibModel* model, float offset)
{
    return g_floor_query->get_height(point, model) - offset;
}

// TODO: The rate local and the helper order the fade product's operands and FPRs; check for a nicer shape.
/**
 * @brief Multiply a value by a scale.
 * @param scale Scale.
 * @param value Value.
 * @return Product.
 */
static inline float scaled(float scale, float value)
{
    return value * scale;
}

/**
 * @brief Project the model onto its shadow plane for one light and fade it by weight and distance.
 * @param index Light index.
 * @param matrix Matrix.
 * @param context Context.
 * @param scale Light weight scale.
 */
void FieldClass150FE0::func_004C8860(s32 index, void* matrix, void* context, float scale)
{
    LibModel* caster = unk838;
    LibShadowLightList* lights = &caster->shadow_lights;
    FieldVec4B plane;

    switch (unk823)
    {
    case 1:
    {
        FieldVec4B origin;
        origin.x = caster->base_transform.m[0][3];
        origin.y = caster->base_transform.m[1][3];
        origin.z = caster->base_transform.m[2][3];
        origin.w = 1.0f;
        plane.x = 0.0f;
        plane.y = 1.0f;
        plane.z = 0.0f;
        float height = unk860;
        plane.w = -origin.y + height;
        break;
    }
    case 2:
    {
        if (g_floor_query == 0)
        {
            break;
        }

        float spread = unk864;
        float drop = unk868;

        FieldVec4B origin;
        FieldVec4B lowered;
        FieldVec4B first;
        FieldVec4B second;
        FieldVec4B third;
        LibMatrix44Value shadow;
        FieldVec4B direction;
        origin.x = caster->base_transform.m[0][3];
        origin.y = caster->base_transform.m[1][3];
        origin.z = caster->base_transform.m[2][3];
        origin.w = 1.0f;
        lowered.x = origin.x;
        lowered.y = origin.y - drop;
        lowered.z = origin.z;
        lowered.w = origin.w;
        plane.x = 0.0f;
        plane.y = -1.0f;
        plane.z = 0.0f;
        plane.w = g_floor_query->get_height(&origin, this);
        LibLight* light = lights->lights[index];

        if (light->kind & 3)
        {
            const FieldVec4B* position = reinterpret_cast<const FieldVec4B*>(&light->position);
            lib_build_projective_shadow_matrix(&shadow, (const FieldVec4A*)position, (const FieldVec4A*)&plane);
            direction = origin - *position;
            lib_normalize_vector3(&direction.x);
        }
        else
        {
            const FieldVec4B* position = reinterpret_cast<const FieldVec4B*>(&light->direction);
            lib_build_directional_shadow_matrix(&shadow, (const FieldVec4A*)position, (const FieldVec4A*)&plane);
            direction = *position;
        }

        vu0_dot_matrix_rows(&shadow, &origin, &first);
        // TODO: The game divides by w here and never uses the result.
        float inverse = 1.0f / first.w;
        vu0_divide_by_w(&first, &first);
        vu0_dot_matrix_rows(&shadow, &lowered, &second);
        inverse = 1.0f / second.w;
        vu0_divide_by_w(&second, &second);
        float abs_x = ee_abs(direction.x);
        third.w = 1.0f;
        float abs_z = ee_abs(direction.z);

        if (abs_x < 0.000001f && abs_z < 0.000001f)
        {
            third.x = first.x + spread;
            third.y = 0.0f;
            third.z = first.z;
        }
        else
        {
            third.x = first.x + direction.z * spread;
            third.y = 0.0f;
            third.z = first.z - direction.x * spread;
        }

        first.y = ground_height(&first, this, unk860);
        second.y = ground_height(&second, this, unk860);
        third.y = ground_height(&third, this, unk860);
        func_004CC7A0(&plane.x, &first.x, &second.x, &third.x);

        if (plane.y < 0.0f)
        {
            plane *= -1.0f;
        }

        break;
    }
    }

    LibMatrix44Value projection;
    LibLight* light = lights->lights[index];

    if (light->kind & 3)
    {
        FieldVec4B position = *reinterpret_cast<const FieldVec4B*>(&light->position);
        position = func_004CF6C0(unk880, reinterpret_cast<const FieldVec4A&>(position));
        lib_build_projective_shadow_matrix(&projection, (const FieldVec4A*)&position, (const FieldVec4A*)&plane);
    }
    else
    {
        FieldVec4B direction = *reinterpret_cast<const FieldVec4B*>(&light->direction);
        direction = func_004CF6C0(unk880, reinterpret_cast<const FieldVec4A&>(direction));
        lib_build_directional_shadow_matrix(&projection, (const FieldVec4A*)&direction, (const FieldVec4A*)&plane);
    }

    func_004C94D0(this, reinterpret_cast<const unsigned __int128*>(&plane));

    if (unk821 || unk822)
    {
        LibVector4 color;
        *reinterpret_cast<unsigned __int128*>(&color) = *reinterpret_cast<const unsigned __int128*>(&base_color_factor);
        float alpha = 1.0f;

        if (unk821)
        {
            float weight = lights->weights[index] * scale;
            float strength = unk82c;
            alpha = 0.01f * (weight * strength);

            if (alpha <= 0.0f)
            {
                return;
            }
        }

        if (unk822)
        {
            FieldVec4B position;
            position.x = base_transform.m[0][3];
            position.y = base_transform.m[1][3];
            position.z = base_transform.m[2][3];
            position.w = 1.0f;
            float distance = plane.w + (plane.x * position.x + plane.y * position.y + plane.z * position.z);
            float length_squared = plane.x * plane.x + plane.y * plane.y + plane.z * plane.z;

            if (!(distance <= 0.0f) && unk823 != 1)
            {
                alpha = 0.0f;
            }
            else
            {
                float rate = ee_rsqrt_in_place(length_squared, 1.0f);
                distance = 0.001f * scaled(unk830, -distance * rate);

                if (!(distance <= 1.0f))
                {
                    alpha /= distance;
                }
            }
        }

        if (alpha <= 0.001f)
        {
            return;
        }

        alpha = ee_min(alpha, 1.0f);
        color.w = alpha;
        *reinterpret_cast<unsigned __int128*>(&base_color_factor) = *reinterpret_cast<const unsigned __int128*>(&color);
        update_combined_color_factor();
    }

    vu0_multiply_matrix_output_first(&transform, &projection, &transform);
    transform_dirty = 1;
    unk66 = 1;
    LibModel::build_packet(matrix, context);
}

/**
 * @brief Build the model's packet when the shared model has a resource and the source is ready.
 * @param matrix Camera the model is drawn with.
 * @param context Draw context.
 */
void FieldClass150FE0::build_packet(const void* matrix, void* context)
{
    if (unk838->resource && static_cast<FieldShadowObject*>(unk870)->follow_ground())
    {
        LibClass1788B0::build_packet(matrix, context);
    }
}

/**
 * @brief Set the blend mode, then apply it and the modulation color to every active item's model.
 * @param arg New blend mode, or -1 to keep the current one.
 */
void FieldShadowObject::apply_blend_mode(void* arg)
{
    if ((s32)arg != -1)
    {
        blend_mode = (u32)arg;
    }

    for (int i = 0; i < count; i++)
    {
        if (items[i].state.unk2)
        {
            LibColorModel* model = reinterpret_cast<LibColorModel*>(items[i].target);

            if (model->type_id == 0x4008)
            {
                static_cast<LibClass1788B0*>(model)->unk834 = color.w;
            }
            else
            {
                model->set_blend_mode(blend_mode);
                copy_vector(&model->color_modulation, reinterpret_cast<const LibVector4*>(&color));
                model->update_combined_color_factor();
            }
        }
    }
}

/**
 * @brief Show or hide the targets of the active items with a mode.
 * @param enable Nonzero clears the targets' hidden bit; zero sets it.
 */
void FieldShadowObject::set_models_visible(u8 enable)
{
    for (int i = 0; i < count; i++)
    {
        if (items[i].state.unk2 && items[i].state.mode())
        {
            FieldFlagTarget* target = items[i].target;

            if (enable)
            {
                target->flags &= ~1;
            }
            else
            {
                target->flags |= 1;
            }
        }
    }
}

void update_marked_target_flags(FieldListAC* object, bool value)
{
    for (int i = 0; i < object->count; i++)
    {
        FieldItem10* item = &object->items[i];

        if (item->state.unk2)
        {
            if (value)
            {
                item->target->flags &= ~1;
            }
            else
            {
                item->target->flags |= 1;
            }
        }
    }
}

/**
 * @brief Test whether a shape query found nothing.
 * @param query Query whose w the shape test sets.
 * @return Whether w is still zero.
 */
static inline bool query_missed(const FieldVec4B* query)
{
    return !query->w;
}

/**
 * @brief Once per frame, find the shape the source stands on or in and follow it: on a floor take the source's height
 *        from the floor and flip the scale, on a body copy the body's matrix to the bound transform and mirror the
 *        position in its plane; then copy the source's transforms to the item targets. Without a shape, hide the item
 *        targets again.
 * @return Whether the owner is showing its items.
 */
s32 FieldShadowObject::follow_ground()
{
    if (unkad_0)
    {
        return unkac != 0;
    }

    unkad_0 = 1;
    FieldMapObject* focus = static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object);

    if (focus && focus->shape_channel)
    {
        FieldUpdateList* list = &static_cast<FieldMapShapeChannel*>(focus->shape_channel)->unk100;
        FieldPlaneShapeNode* node = reinterpret_cast<FieldPlaneShapeNode*>(list);
        LibTransform* source = static_cast<LibTransform*>(static_cast<FieldObject*>(unka0)->transform);

        if (!source)
        {
            return 0;
        }

        FieldPlaneShapeNode* hit;
        FieldVec4B query;

        do
        {
            node = static_cast<FieldPlaneShapeNode*>(node->next);

            if (reinterpret_cast<FieldPlaneShapeNode*>(list) == node)
            {
                break;
            }

            hit = node;
            query.x = matrix_row_vector(source->base_transform, 0).w;
            query.y = matrix_row_vector(source->base_transform, 1).w;
            query.z = matrix_row_vector(source->base_transform, 2).w;
            query.w = 1.0f;
            node->is_point_in_cylinder(&query);
        } while (query_missed(&query));

        if (query.w)
        {
            switch (unkac)
            {
            case 0:
                unkac++;
                break;
            case 1:
                for (s32 i = 0; i < count; i++)
                {
                    if (items[i].state.unk2)
                    {
                        items[i].target->flags &= ~1;
                    }
                }

                unkac = 2;
                break;
            }

            FieldObject* owner = static_cast<FieldObject*>(unka0);

            if (owner)
            {
                rotation = owner->rotation;
                scale = static_cast<FieldObject*>(unka0)->scale;
                scale_changed = 1;

                switch ((s32)query.w)
                {
                case 1:
                    position.x = matrix_row_vector(source->base_transform, 0).w;
                    position.y = matrix_row_vector(source->base_transform, 1).w;
                    position.z = matrix_row_vector(source->base_transform, 2).w;
                    position.w = 1.0f;
                    position.y += query.y - position.y;
                    scale.y *= -1.0f;
                    break;
                case 2:
                    FieldClass15B270* bound = static_cast<FieldClass15B270*>(transform);

                    if (bound)
                    {
                        bound->unk210.set(hit->unk20);
                        bound->unk290_0 = 1;
                        rotation.y *= -1.0f;
                        reinterpret_cast<FieldVec4B&>(position) =
                            reinterpret_cast<const FieldPlaneOwner60*>(hit)->mirror_point(static_cast<FieldObject*>(unka0)->position);
                    }

                    break;
                }

                static_cast<LibTransformOwner*>(transform)->set_orientation(
                    reinterpret_cast<const LibVector4*>(&rotation));
                static_cast<LibTransformOwner*>(transform)->set_translation_vector(
                    reinterpret_cast<const LibVector4*>(&position));
                static_cast<LibTransformOwner*>(transform)->set_scale_vector(
                    reinterpret_cast<const LibVector4*>(&scale));
            }

            for (s32 i = 1; i < count; i++)
            {
                FieldItem10* item = &items[i];
                FieldItem10Flags* state = &item->state;

                if (state->unk2)
                {
                    s32 mode = state->mode();

                    switch (mode)
                    {
                    case 1:
                        const LibMatrix44Value& matrix = hit->unk20;
                        reinterpret_cast<FieldClass150FE0*>(item->target)->unk880.set(matrix);
                        break;
                    }
                }
                else
                {
                    FieldClass15B270* copy;
                    FieldClass15B270* target = reinterpret_cast<FieldClass15B270*>(item->target);

                    if (target)
                    {
                        copy = static_cast<FieldClass15B270*>(item->handle);

                        if (copy && !item->state.unk3)
                        {
                            target->unk20c = copy->unk20c;
                            func_004DA050(target, copy->unk200);
                            target->set_translation_vector(&copy->translation);
                            target->set_orientation(&copy->orientation);
                            target->set_scale_vector(&copy->scale);
                            target->unk250.set(copy->unk250);
                            target->unk290_1 = 1;
                            target->transform_dirty = 1;
                        }
                    }
                }
            }

            return unkac != 0;
        }
    }

    if (unkac)
    {
        for (s32 i = 0; i < count; i++)
        {
            if (items[i].state.unk2)
            {
                items[i].target->flags |= 1;
            }
        }

        unkac = 0;
    }

    return unkac != 0;
}

/** @brief Run the item helper and clear the pending bit when an item source is present. */
void FieldShadowObject::update()
{
    if (unka0)
    {
        follow_ground();
        unkad_0 = 0;
    }
}

/**
 * @brief Add a scene entry and its children to the item table, depth first, skipping unnamed entries and kinds
 * 0x17-0x1E.
 * @param manager Scene whose entries to walk.
 * @param handle Entry to add, or null.
 * @param count Items already in the table.
 * @return Items in the table afterwards.
 */
s32 FieldShadowObject::add_entry_tree(LibEntryManager* manager, void* handle, s32 count)
{
    if (!handle)
    {
        return count;
    }

    s32 index = lib_find_entry_index(manager, handle);

    if (index < 0)
    {
        return count;
    }

    char name[0x11];
    lib_copy_handle_entry_name(manager, handle, name);

    if (name[0] == 0)
    {
        return count;
    }

    u8 kind = manager->entries[index].metadata->kind;

    if (kind >= 0x17 && kind < 0x1F)
    {
        return count;
    }

    items[count].handle = handle;
    items[count].target = reinterpret_cast<FieldFlagTarget*>(new (0) FieldClass15B270);
    items[count].index = index;
    s32 children = lib_get_entry_child_count(manager, items[count].index);
    count++;

    for (s32 i = 0; i < children; i++)
    {
        count = add_entry_tree(manager, lib_get_entry_child(manager, index, i), count);
    }

    return count;
}

/** Model drawn only while its source is ready, with vtables D_1510F0 and D_1511A4 in main data. */
class FieldClass1510F0 : public LibModel
{
public:
    /** @brief Mark the model as a field copy with no source yet. */
    FieldClass1510F0()
    {
        unk820 = 0;
        type_id = 0x4007;
    }

    /** @brief Destroy the model. */
    virtual ~FieldClass1510F0();

    /**
     * @brief Build the model's packet when the source is ready.
     * @param matrix Camera the model is drawn with.
     * @param context Draw context.
     */
    virtual void build_packet(const void* matrix, void* context);

    void* unk820;
    u8 unk824[0xC];
};

extern const char D_31A830[];

// TODO: The game inlines this function into itself four levels deep, so I think auto-inlining was on for it.
#pragma push
#pragma auto_inline on
/**
 * @brief Count an entry's descendants.
 * @param object Unused; passed down the recursion.
 * @param manager Entry table.
 * @param entry Entry whose descendants are counted.
 * @return Number of entries below the entry.
 */
s32 func_002069D0(void* object, LibEntryManager* manager, s32 entry)
{
    s32 total = lib_get_entry_child_count(manager, entry);
    s32 count = total;

    for (s32 i = 0; i < count; i++)
    {
        total += func_002069D0(object, manager, lib_get_entry_child_index(manager, entry, i));
    }

    return total;
}
#pragma pop

// TODO: The game calls func_002069D0 here, and declaring it again inside the function is the only way I've found to
// keep it from being inlined.
/**
 * @brief Build the item table from a source object's scene: one item per named entry, then a drawable copy of each
 * renderable entry, linked to its parent's copy.
 * @param source Object whose scene (0x7C) and root entry (0x80) are copied.
 */
void FieldShadowObject::build_items(FieldObject* source)
{
    s32 func_002069D0(void* object, LibEntryManager* manager, s32 entry);

    unka0 = source;
    LibEntryManager* manager = static_cast<LibEntryManager*>(static_cast<FieldObject*>(unka0)->scene);
    count = func_002069D0(this, manager, 0) + 1;

    if (count == 0)
    {
        return;
    }

    void* heap = resident_exchange_allocation_heap(0);
    items = new (0) FieldItem10[count];
    resident_exchange_allocation_heap(heap);

    for (s32 i = 0; i < count; i++)
    {
        items[i].target = 0;
        items[i].handle = 0;
        items[i].state.unk2 = 0;
        items[i].state.unk0_1 = 0;
        items[i].state.unk3 = 0;
        items[i].index = -1;
    }

    add_entry_tree(manager, source->transform, 0);
    transform = items[0].target;

    for (LibModel* entry = static_cast<LibModel*>(lib_find_renderable_entry(manager, 0)); entry;
         entry = static_cast<LibModel*>(lib_find_next_renderable_entry(manager, entry)))
    {
        s32 index = lib_find_entry_index(manager, entry);

        for (s32 i = 0; i < count; i++)
        {
            if (items[i].handle && items[i].target && index == items[i].index)
            {
                if (items[i].target)
                {
                    items[i].target->release();
                    items[i].target = 0;
                }

                LibModel* model;

                switch (entry->type_id)
                {
                case 0x110:
                {
                    FieldClass150FE0* copy = new (0) FieldClass150FE0;

                    if (!copy)
                    {
                        return;
                    }

                    copy->func_004C8720(static_cast<LibUpdateList*>(g_renderer), static_cast<LibClass1788B0*>(entry));
                    copy->unk870 = this;
                    items[i].state.unk0_1 = 1;
                    model = copy;
                    break;
                }
                case 0x120:
                case 0x111:
                case 0x121:
                    continue;
                default:
                {
                    FieldClass1510F0* copy = new (0) FieldClass1510F0;
                    copy->build_from(static_cast<LibUpdateList*>(g_renderer), entry);
                    copy->unk820 = this;
                    model = copy;
                    break;
                }
                }

                model->unk797_0 = 1;
                model->unk59d_0 = 1;
                items[i].target = reinterpret_cast<FieldFlagTarget*>(model);
                items[i].state.unk2 = 1;
                break;
            }
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        if (items[i].handle && items[i].target)
        {
            char name[0x11];
            lib_copy_handle_entry_name(manager, items[i].handle, name);

            if (strcmp(name, D_31A830) == 0)
            {
                items[i].state.unk3 = 1;

                if (items[i].target)
                {
                    items[i].target->release();
                    items[i].target = 0;
                }
            }
        }
    }

    for (s32 i = 0; i < count; i++)
    {
        if (items[i].handle && items[i].target)
        {
            LibModel* model = reinterpret_cast<LibModel*>(items[i].target);
            model->transform_dirty = 1;
            model->matrix_ready = 0;
            model->unk51 = 0;

            if (i == 0)
            {
                reinterpret_cast<LibModel*>(items[0].target)->parent_transform = 0;
            }
            else
            {
                reinterpret_cast<LibModel*>(items[i].target)->parent_transform =
                    static_cast<LibTransform*>(transform);
                s32 j;
                LibTransform* parent = static_cast<LibModel*>(items[i].handle)->parent_transform;

                if (parent)
                {
                    for (j = 0; j < count; j++)
                    {
                        if (parent == items[j].handle)
                        {
                            reinterpret_cast<LibModel*>(items[i].target)->parent_transform =
                                reinterpret_cast<LibModel*>(items[j].target);
                            break;
                        }
                    }
                }
            }

            FieldItem10Flags* state = &items[i].state;

            if (state->unk2)
            {
                s32 mode = state->mode();

                switch (mode)
                {
                case 1:
                    for (s32 j = 0; j < count; j++)
                    {
                        if (items[j].handle && items[j].target &&
                            items[j].handle == static_cast<LibClass1788B0*>(items[i].handle)->unk838)
                        {
                            LibModel* linked = reinterpret_cast<LibModel*>(items[j].target);
                            reinterpret_cast<LibClass1788B0*>(items[i].target)->unk838 = linked;
                            linked->unk790++;
                            break;
                        }
                    }

                    break;
                case 2:
                    for (s32 j = 0; j < count; j++)
                    {
                        if (items[j].handle && items[j].target &&
                            items[j].handle == static_cast<LibClass173380*>(items[i].handle)->unk830)
                        {
                            LibModel* linked = reinterpret_cast<LibModel*>(items[j].target);
                            reinterpret_cast<LibClass173380*>(items[i].target)->unk830 = linked;
                            linked->unk790++;
                            break;
                        }
                    }

                    break;
                }
            }
            else
            {
                g_update_list->insert_node_after(g_update_list, items[i].target, -1);
            }
        }
    }
}

/** @brief Destroy the model. */
FieldClass1510F0::~FieldClass1510F0()
{
}

/**
 * @brief Build the model's packet when the source is ready.
 * @param matrix Camera the model is drawn with.
 * @param context Draw context.
 */
void FieldClass1510F0::build_packet(const void* matrix, void* context)
{
    if (static_cast<FieldShadowObject*>(unk820)->follow_ground())
    {
        LibModel::build_packet(matrix, context);
    }
}

/** @brief Destroy the model. */
FieldShadowObject::~FieldShadowObject()
{
}

/** @brief Release the base object, then release every item target and free the item array. */
void FieldShadowObject::release()
{
    FieldObject::release();

    for (int i = 0; i < count; i++)
    {
        if (items[i].target)
        {
            items[i].target->release();
            items[i].target = 0;
        }
    }

    if (items)
    {
        delete[] items;
        items = 0;
    }
}
