#include "include_asm.h"
#include "clamp.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/menu_resources.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/debug_lines.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_map_atr_manager_cpp_name[];
/** Name of the shape the last successful channel test touched. */
extern char D_344880[];

/** @brief Clear the optional owner's attachment and destroy the inherited node. */
FieldTransformAttachment::~FieldTransformAttachment()
{
    if (entry)
    {
        entry->attachment = 0;
    }
}

/** @brief Detach the node and enqueue it for deferred destruction. */
void FieldTransformAttachment::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Update both matrices from the attached transform. */
void FieldTransformAttachment::update()
{
    if (!shape_transform)
    {
        return;
    }

    LibTransform* transform = static_cast<LibTransform*>(animated_transform);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value parent = *lib_get_parent_matrix(transform);
    LibMatrix44Value local;
    vu0_start_microprogram_2d0_vf1_vf4(&previous_matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&local);
    motion_matrix.set(parent);
    motion_matrix = lib_multiply_matrices(motion_matrix, local);
    previous_matrix.set(parent);
}

/**
 * @brief Test a shape descriptor while its record range is inactive.
 * @param other Other descriptor passed to the shape test.
 * @return Low byte of the shape-test result.
 */
s32 FieldShapeNode::test_node(FieldShapeDescriptor* other)
{
    FieldShapeRecord* records = shape_data->records;
    FieldShapeRecord* record = &records[record_index];

    for (;;)
    {
        record->info.every_third_frame = 0;

        if (record->info.is_last)
        {
            break;
        }

        ++record;
    }

    s32 result = shapes_touch(descriptor, other) & 0xFF;
    record = &records[record_index];

    for (;;)
    {
        record->info.every_third_frame = 1;

        if (record->info.is_last)
        {
            break;
        }

        ++record;
    }

    return result;
}

// TODO: the file this function came from was built with other compiler settings than the rest of this unit.
#pragma push
#pragma inline_depth(5)
#pragma opt_rotateloops off
/**
 * @brief Bind shape data and find the water grid among the model's children (object kind 7).
 * @param shape Descriptor associated with the node.
 * @param data Shape data supplying the records.
 * @param index Starting record index.
 */
void FieldWaterShapeNode::bind_shape_data(FieldShapeDescriptor* shape, FieldShapeHeader* data, s32 index)
{
    shape_data = data;
    descriptor = shape;
    record_index = index;
    LibTransformOwner* transform = shape->transform;

    if (transform->type_id == LIB_MODEL_TYPE)
    {
        LibModel* model = static_cast<LibModel*>(transform);
        LibListSentinel* end = &model->children.sentinel;
        LibListSentinel* node = model->children.sentinel.next;

        while (end != node)
        {
            if (static_cast<LibListObject*>(node)->object_kind == 7)
            {
                water_grid = static_cast<LibWaterGrid*>(node);
                return;
            }

            node = node->next;
        }
    }
}
#pragma pop

/**
 * @brief Squared length of a vector's xyz part.
 * @param vector Vector to measure.
 * @return The squared length.
 */
static inline float field_length_squared_xyz(const FieldVec4A& vector)
{
    FieldVec4A length_squared;
    vu0_length_squared_xyz(&vector, &length_squared);
    return length_squared.x;
}

/**
 * @brief Dot product of two vectors' xyz parts.
 * @param left First vector.
 * @param right Second vector.
 * @return The dot product.
 */
static inline float field_dot_xyz(const FieldVec4A& left, const FieldVec4A& right)
{
    FieldVec4A dot;
    vu0_dot_xyz(&dot, &left, &right);
    return dot.x;
}

/**
 * @brief Mirror a point in the node's plane.
 * @param point Point to mirror.
 * @return The mirrored point, with w = 1.
 */
FieldVec4B FieldPlaneShapeNode::mirror_point(const FieldVec4A& point) const
{
    FieldVec4B result;
    float distance = plane.w + field_dot_xyz(point, plane);
    bool front;

    if (distance > 0.0f)
    {
        front = true;
    }
    else
    {
        front = false;
    }

    distance = ee_abs(distance);
    float scale = field_length_squared_xyz(plane);

    if (front)
    {
        result.x = point.x + 2.0f * (distance * -plane.x / scale);
        result.y = point.y + 2.0f * (distance * -plane.y / scale);
        result.z = point.z + 2.0f * (distance * -plane.z / scale);
    }
    else
    {
        result.x = point.x + 2.0f * (distance * plane.x / scale);
        result.y = point.y + 2.0f * (distance * plane.y / scale);
        result.z = point.z + 2.0f * (distance * plane.z / scale);
    }

    result.w = 1.0f;
    return result;
}

/** Kinds of map shape descriptor (FieldShapeDescriptor::unk0b). */
enum
{
    SHAPE_KIND_FIRST_CAMERA = 0x40,
    SHAPE_KIND_CAMERA_END = 0x7F,
    SHAPE_KIND_MIRROR_FLOOR = 0x80,
    SHAPE_KIND_MIRROR = 0x81
};

/**
 * @brief Test whether a point stands on or inside a shape node's cylinder.
 *
 * Nodes of kind SHAPE_KIND_MIRROR_FLOOR are floors: a point within the record's radius and between the bottom and ten units above the
 * top is snapped onto the top. Other nodes test the full height, and are skipped while their parent has
 * LIB_DRAW_CULLED set, unless the parent is the current object's.
 * @param query Point to test; w is set to 1 for a floor hit, 2 for a body hit, otherwise 0.
 * @return The node's transform for a floor hit, its parent for a body hit, otherwise null.
 */
LibTransformOwner* FieldShapeNode::is_point_in_cylinder(FieldVec4B* query)
{
    query->w = 0.0f;
    LibTransformOwner* transform = descriptor->transform;

    if (transform != 0 && descriptor->record_index != -1)
    {
        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        LibMatrix44Value matrix(*transform->get_transform_matrix());
        FieldShapeRecord* record = &shape_data->records[record_index];
        FieldVec4B center(record->centre);
        center.w = 1.0f;
        lib_transform_vector(&matrix, &center, &center);

        if (descriptor->kind == SHAPE_KIND_MIRROR_FLOOR)
        {
            float top = center.y + record->half_y;

            if (query->y <= 10.0f + top && !(query->y <= center.y - record->half_y))
            {
                center -= *query;

                if (ee_sqrt_in_place(center.x * center.x + center.z * center.z) < record->half_x)
                {
                    query->w = 1.0f;
                    query->y = top;
                    return transform;
                }
            }
        }
        else
        {
            void* active = g_field_context_ref->context->loader->current_object->transform;
            LibTransform* parent = static_cast<LibTransform*>(descriptor->transform)->parent_transform;

            if (parent != 0 && parent != active && (parent->draw_flags & LIB_DRAW_CULLED))
            {
                return 0;
            }

            // TODO: The game copies the centre and the record's extents here and never reads the copies; I think
            // whatever used them was compiled out.
            FieldVec4B point = center;
            FieldVec4B extents = *reinterpret_cast<FieldVec4B*>(record);

            if (query->y >= center.y - record->half_y && query->y <= center.y + record->half_y)
            {
                center -= *query;

                if (ee_sqrt_in_place(center.x * center.x + center.z * center.z) < record->half_x)
                {
                    query->w = 2.0f;
                    return parent;
                }
            }
        }
    }

    return 0;
}

/**
 * @brief Multiply a matrix by a column vector.
 * @param matrix Source matrix.
 * @param value Source vector.
 * @return Transformed vector.
 */
static inline FieldVec4A transform_vector(const LibMatrix44Value& matrix, const FieldVec4A& value)
{
    return lib_multiply_matrix_vector(matrix, value);
}

/**
 * @brief Bind the descriptor and compute its plane and mirror matrix.
 * @param shape Associated shape descriptor.
 * @param data Shape data supplying the record.
 * @param index Record index.
 */
void FieldPlaneShapeNode::bind_shape_data(FieldShapeDescriptor* shape, FieldShapeHeader* data, s32 index)
{
    shape_data = data;
    descriptor = shape;
    record_index = index;
    LibTransform* transform = static_cast<LibTransform*>(shape->transform);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value matrix(*transform->get_transform_matrix());
    matrix.m[2][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[0][3] = 0.0f;
    FieldVec4A normal = transform_vector(matrix, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f));
    plane = normal;
    FieldVec4A translation;
    translation.x = transform->base_transform.m[0][3];
    translation.y = transform->base_transform.m[1][3];
    translation.z = transform->base_transform.m[2][3];
    translation.w = 1.0f;
    plane.w = translation.x * -plane.x + translation.y * -plane.y + translation.z * -plane.z;
    FieldVec4B quaternion;
    lib_quaternion_from_direction_xz((float*)&quaternion, (const LibVector4*)&normal, 0.0f);
    matrix = lib_quaternion_to_matrix(quaternion);
    LibMatrix44Value reflection;
    memset(&reflection, 0, sizeof(reflection));
    reflection.m[0][0] = 1.0f;
    reflection.m[1][1] = 1.0f;
    reflection.m[2][2] = -1.0f;
    reflection.m[3][3] = 1.0f;
    LibMatrix44Value inverse;
    LibMatrix44Value* mirror = &reflection;
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&inverse);
    vu0_multiply_matrix_output_first(&inverse, mirror, &inverse);
    vu0_multiply_matrix_output_first(&mirror_matrix, &matrix, &inverse);
}

/**
 * @brief Copy the entry's name and bind its matching transform.
 * @param entry Shape entry to update.
 * @param name Source of the 17-byte name buffer.
 * @return Matching transform, or null.
 */
LibTransformOwner* bind_entry_transform(FieldShapeEntry* entry, const char* name)
{
    memcpy(entry->transform_name, name, sizeof(entry->transform_name));
    LibTransformOwner* transform =
        (LibTransformOwner*)lib_find_named_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), entry->transform_name);
    entry->shape.transform = transform;
    return transform;
}

/** @brief Detach the optional attachment and destroy the inherited list node. */
FieldShapeEntry::~FieldShapeEntry()
{
    if (attachment)
    {
        lib_object_detach_owner(attachment);
        attachment->release();
        attachment = 0;
    }
}

/**
 * @brief Test whether a shape channel has an added shape entry whose record has the given identifier.
 * @param channel Shape channel.
 * @param id Record identifier.
 * @return 1 when such an entry exists, otherwise 0.
 */
s32 has_shape_entry_with_id(FieldMapShapeChannel* channel, u16 id)
{
    FieldListLinks* node = channel->list_head();

    for (;;)
    {
        node = node->next;

        if (channel->list_head() == node)
        {
            break;
        }

        if (static_cast<FieldShapeEntry*>(node)->record.info.id == id)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Find the first water shape a shape tree touches, and the height of its surface.
 * @param object Map shape channel holding the water nodes.
 * @param other Shape tree to test.
 * @param data Shape data supplying the tree's records.
 * @param height Receives the top of the water shape's record in world space.
 * @return The touched water node, or null.
 */
FieldWaterShapeNode* find_water_surface(FieldMapShapeChannel* object,
    FieldShapeDescriptor* other, FieldShapeHeader* data, float* height)
{
    LibListNode* node = (LibListNode*)&object->water_nodes;
    g_shape_test_records = ((FieldShapeHeader*)object->FieldShapeResource::data)->records;
    g_second_shape_test_records = data->records;

    for (;;)
    {
        node = node->next;

        if (!node || (LibListNode*)&object->water_nodes == node)
        {
            break;
        }

        if (((FieldShapeNode*)node)->test_node(other))
        {
            FieldVec4A transformed;
            FieldVec4A* point = &g_last_shape_test.record->centre;
            const void* matrix = g_last_shape_test.transform->get_transform_matrix();
            lib_transform_vector(matrix, point, &transformed);
            *height = transformed.y - g_last_shape_test.record->half_y;
            return (FieldWaterShapeNode*)node;
        }
    }

    return 0;
}

extern const char g_camera_name_format[];

/**
 * @brief Find a named camera for a shape node passing the query test.
 * @param object Shape resource and list owner.
 * @param query Position supplied to the shape predicate.
 * @return Camera entry handle, or null when no matching name is found.
 */
void* find_camera_entry(FieldMapShapeChannel* object, FieldVec4A* query)
{
    FieldObject* root = g_field_context_ref->context->loader->current_object;

    if (!root)
    {
        return 0;
    }

    if (!root->scene)
    {
        return 0;
    }

    FieldShapeResource* first = object->get_shape();
    FieldShapeResource* second = object->get_shape();
    set_shape_test_records(first, second);
    LibListNode* node = (LibListNode*)&object->camera_zone_nodes;

    for (;;)
    {
        node = node->next;

        if (!node || (LibListNode*)&object->camera_zone_nodes == node)
        {
            break;
        }

        FieldShapeNode* shape = (FieldShapeNode*)node;
        FieldShapeRecord* records = shape->shape_data->records;
        s32 index = shape->descriptor->record_index;

        for (;;)
        {
            FieldShapeRecord& record = records[index];
            record.info.every_third_frame = 0;

            if (record.info.is_last)
            {
                break;
            }

            ++index;
        }

        u8 found = shape_hits_point(shape->descriptor, reinterpret_cast<const LibVector4*>(query));
        FieldShapeRecord* restore_records = shape->shape_data->records;
        s32 restore_index = shape->descriptor->record_index;

        for (;;)
        {
            FieldShapeRecord& record = restore_records[restore_index];
            record.info.every_third_frame = 1;

            if (record.info.is_last)
            {
                break;
            }

            ++restore_index;
        }

        void* result;

        if (!found)
        {
            result = 0;
        }
        else
        {
            char name[32];
            sprintf(name, g_camera_name_format, (u8)(shape->descriptor->kind - (SHAPE_KIND_FIRST_CAMERA - 1)));
            result = lib_find_camera_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), name);
        }

        if (result)
        {
            return result;
        }
    }

    return 0;
}

/**
 * @brief Return this shape resource.
 * @return The inherited resource receiver.
 */
FieldShapeResource* FieldMapShapeChannel::get_shape()
{
    return this;
}

/**
 * @brief Move a point along with the first animated map shape that touches another shape.
 * @param object Map shapes.
 * @param other Shape that may be touched, usually an actor's.
 * @param point Point to move by the map shape's motion since its last update.
 * @return One when a map shape touches it, otherwise zero.
 */
u8 carry_point_with_map_shape(FieldMapShapeChannel* object, FieldShapeResource* other,
    FieldVec4A* point)
{
    set_shape_test_records(object->get_shape(), other);
    FieldShapeAttributeResource resource;
    LibListNode* node = (LibListNode*)&object->attachments;
    FieldShapeResource storage;
    bool prepared = false;

    for (;;)
    {
        node = node->next;

        if (node == 0 || (LibListNode*)&object->attachments == node)
        {
            break;
        }

        FieldTransformAttachment* attachment = (FieldTransformAttachment*)node;
        FieldShapeEntry* entry = attachment->entry;

        if (entry)
        {
            if (!prepared)
            {
                resource.tag = LIB_SHAPE_ATTRIBUTE_MAGIC;
                bind_shape_resource(&storage, &resource);
                prepared = true;
            }

            resource.data.prefix.records = &entry->record;
            g_shape_test_records = ((FieldShapeHeader*)storage.data)->records;
        }
        else
        {
            g_shape_test_records = ((FieldShapeHeader*)object->get_shape()->data)->records;
        }

        u8 passed = shapes_touch(attachment->descriptor,
            (FieldShapeDescriptor*)((FieldShapeAttributes*)other->data + 1));

        if (!passed)
        {
            continue;
        }

        lib_transform_vector(&attachment->motion_matrix, point, point);
        return 1;
    }

    return 0;
}

/**
 * @brief Test the shape entries using a temporary borrowed attribute resource.
 * @param query Input passed to the Lib shape predicate.
 * @return One when a shape passes the predicate, otherwise zero.
 */
s32 FieldMapShapeChannel::test_with_borrowed_attributes(void* query)
{
    if (node_count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = LIB_SHAPE_ATTRIBUTE_MAGIC;
        FieldShapeResource storage;
        bind_shape_resource(&storage, &resource);
        FieldShapeEntry* node = reinterpret_cast<FieldShapeEntry*>(&this->FieldUpdateList::sentinel);

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (node == 0 || reinterpret_cast<FieldShapeEntry*>(&this->FieldUpdateList::sentinel) == node)
            {
                break;
            }

            resource.data.prefix.records = &node->record;
            g_shape_test_records = ((FieldShapeHeader*)storage.data)->records;
            u8 result = shape_hits_ray(&node->shape, static_cast<const LibVector4*>(query));

            if (!result)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Test the main shape and attached shapes against a vector pair.
 * @param query Two contiguous vectors passed to the Lib shape predicate.
 * @return One when a shape passes the predicate, otherwise zero.
 */
s32 FieldShapeChannel::test_vectors(FieldVec4B* query)
{
    if (data == 0)
    {
        return 0;
    }

    u8 initial_result = collision_hits_segment(get_shape(), query, &query[1]);

    if (initial_result)
    {
        return 1;
    }

    FieldMapShapeChannel* list = static_cast<FieldMapShapeChannel*>(this);

    if (list->node_count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = LIB_SHAPE_ATTRIBUTE_MAGIC;
        FieldShapeResource storage;
        bind_shape_resource(&storage, &resource);
        FieldShapeEntry* node = reinterpret_cast<FieldShapeEntry*>(&list->FieldUpdateList::sentinel);

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (node == 0 || reinterpret_cast<FieldShapeEntry*>(&list->FieldUpdateList::sentinel) == node)
            {
                break;
            }

            resource.data.prefix.records = &node->record;
            set_shape_test_records(&storage, &storage);
            u8 result = shape_hits_segment(&node->shape, reinterpret_cast<const LibVector4*>(query),
                                      reinterpret_cast<const LibVector4*>(&query[1]));

            if (!result)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Test the main shape and attached shapes against another resource.
 * @param other Resource storage supplying the other shape descriptors.
 * @return One when a shape passes the predicate, otherwise zero.
 */
s32 FieldShapeChannel::test_resource(FieldShapeResource* other)
{
    if (data == 0)
    {
        return 0;
    }

    u8 initial_result = collisions_touch(get_shape(), other);

    if (initial_result)
    {
        memcpy(D_344880, reinterpret_cast<FieldShapeHeader*>(data)->entries[g_last_shape_test.owner->entry_index].name.text,
               LIB_SHAPE_NAME_LENGTH);
        return 1;
    }

    FieldMapShapeChannel* list = static_cast<FieldMapShapeChannel*>(this);

    if (list->node_count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = LIB_SHAPE_ATTRIBUTE_MAGIC;
        FieldShapeResource storage;
        bind_shape_resource(&storage, &resource);
        FieldShapeEntry* node = reinterpret_cast<FieldShapeEntry*>(&list->FieldUpdateList::sentinel);

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (node == 0 || reinterpret_cast<FieldShapeEntry*>(&list->FieldUpdateList::sentinel) == node)
            {
                break;
            }

            resource.data.prefix.records = &node->record;
            set_shape_test_records(&storage, other);
            u8 result = shapes_touch(&node->shape, (FieldShapeDescriptor*)((FieldShapeAttributes*)other->data + 1));

            if (!result)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Allocate a transform attachment and append it to the receiver's list.
 * @param shape Shape descriptor supplying the transform receiver.
 */
void FieldMapShapeChannel::add_transform_attachment(FieldShapeDescriptor* shape)
{
    FieldTransformAttachment* node = new (314, g_map_atr_manager_cpp_name) FieldTransformAttachment;

    if (!node)
    {
        debug_report_error(317, g_map_atr_manager_cpp_name, 0xA0D4, 0, 0, 0, 0);
        return;
    }

    node->animated_transform = node->shape_transform = shape->transform;
    node->descriptor = shape;
    node->previous_matrix = *node->animated_transform->get_transform_matrix();
    attachments.append_node(node, -1);
}

/**
 * @brief Append attachments for descriptors whose transforms have animation channels.
 * @param object Receiver containing the attachment list.
 * @param manager Animation manager searched for bound transform channels.
 * @param shape First descriptor in the terminated descriptor array.
 * @return Last attachment created in this array, or null.
 */
FieldTransformAttachment* add_animated_attachments(FieldMapShapeChannel* object, LibAnimation* manager, FieldShapeDescriptor* shape)
{
    if (manager == 0)
    {
        return 0;
    }

    FieldTransformAttachment* node = 0;

    for (;; shape++)
    {
        LibTransformOwner* transform = shape->transform;

        if (shape->record_index != -1 && transform)
        {
            bool found;

            do
            {
                found = true;

                if (lib_animation_find_channel(manager, transform, 0, 0) ||
                    lib_animation_find_channel(manager, transform, 1, 0) ||
                    lib_animation_find_channel(manager, transform, 2, 0))
                {
                    break;
                }

                transform = static_cast<LibTransform*>(transform)->parent_transform;
                found = false;
            } while (transform);

            if (found)
            {
                node = new (291, g_map_atr_manager_cpp_name) FieldTransformAttachment;

                if (node == 0)
                {
                    debug_report_error(294, g_map_atr_manager_cpp_name, 0xA0D3, 0, 0, 0, 0);
                    return 0;
                }

                node->shape_transform = shape->transform;
                node->animated_transform = transform;
                node->descriptor = shape;
                node->previous_matrix = *node->animated_transform->get_transform_matrix();
                object->attachments.append_node(node, -1);
            }
        }

        if (shape->children)
        {
            add_animated_attachments(object, manager, shape->children);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }

    return node;
}

/**
 * @brief Create a water node for each kind 1 descriptor in a shape tree and mark its records for testing every
 *        third frame.
 * @param object Map shape channel receiving the nodes.
 * @param shape First descriptor in the terminated descriptor array.
 */
void create_water_nodes(FieldMapShapeChannel* object, FieldShapeDescriptor* shape)
{
    FieldShapeRecord* records = ((FieldShapeHeader*)object->FieldShapeResource::data)->records;

    for (;; shape++)
    {
        s32 index = shape->record_index;

        if (shape->kind == 1 && shape->transform && index != -1)
        {
            FieldWaterShapeNode* node = new (248, g_map_atr_manager_cpp_name) FieldWaterShapeNode;

            if (node == 0)
            {
                break;
            }

            node->bind_shape_data(shape, (FieldShapeHeader*)object->FieldShapeResource::data, index);
            object->water_nodes.append_node(node, -1);

            for (;; index++)
            {
                records[index].info.every_third_frame = 1;

                if (records[index].info.is_last)
                {
                    break;
                }
            }
        }

        if (shape->children)
        {
            create_water_nodes(object, shape->children);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }
}

/**
 * @brief Create camera zone nodes for descriptors of the camera kinds and mark their associated records.
 * @param shape First descriptor in the terminated descriptor array.
 */
void FieldMapShapeChannel::create_range_nodes(FieldShapeDescriptor* shape)
{
    FieldShapeRecord* records = ((FieldShapeHeader*)this->FieldShapeResource::data)->records;

    for (;; shape++)
    {
        s32 index = shape->record_index;

        if (shape->kind >= SHAPE_KIND_FIRST_CAMERA && shape->kind < SHAPE_KIND_CAMERA_END && shape->transform && index != -1)
        {
            FieldCameraZoneNode* node = new (215, g_map_atr_manager_cpp_name) FieldCameraZoneNode;

            if (node == 0)
            {
                debug_report_error(218, g_map_atr_manager_cpp_name, 0xA0D2, 0, 0, 0, 0);
                return;
            }

            node->bind_shape_data(shape, (FieldShapeHeader*)this->FieldShapeResource::data, index);
            camera_zone_nodes.append_node(node, -1);

            for (;; index++)
            {
                records[index].info.every_third_frame = 1;

                if (records[index].info.is_last)
                {
                    break;
                }
            }
        }

        if (shape->children)
        {
            create_range_nodes(shape->children);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }
}

/**
 * @brief Bind the descriptor, shape data and starting record index.
 * @param shape Descriptor associated with the node.
 * @param data Shape data supplying the records.
 * @param index Starting record index.
 */
void FieldShapeNode::bind_shape_data(FieldShapeDescriptor* shape, FieldShapeHeader* data, s32 index)
{
    shape_data = data;
    descriptor = shape;
    record_index = index;
}

/**
 * @brief Create a mirror node for every record of each mirror descriptor's range that no mirror node covers yet,
 * marking those records, then recurse into child descriptors.
 * @param shape First descriptor in the terminated descriptor array.
 */
void FieldMapShapeChannel::create_shape_nodes(FieldShapeDescriptor* shape)
{
    FieldShapeRecord* records = ((FieldShapeHeader*)this->FieldShapeResource::data)->records;

    for (;; shape++)
    {
        s32 index = shape->record_index;

        if ((shape->kind == SHAPE_KIND_MIRROR_FLOOR || shape->kind == SHAPE_KIND_MIRROR) && shape->transform && index != -1)
        {
            for (;; index++)
            {
                u8 missing = 1;
                FieldShapeNode* node = (FieldShapeNode*)&mirror_nodes;
                FieldShapeRecordInfo* info = &records[index].info;

                for (;;)
                {
                    node = (FieldShapeNode*)node->next;

                    if (!node || (FieldShapeNode*)&mirror_nodes == node)
                    {
                        break;
                    }

                    if (info->id == node->shape_data->records[node->record_index].info.id)
                    {
                        missing = 0;
                        break;
                    }
                }

                if (missing)
                {
                    FieldPlaneShapeNode* created = new (182, g_map_atr_manager_cpp_name) FieldPlaneShapeNode;

                    if (created == 0)
                    {
                        debug_report_error(185, g_map_atr_manager_cpp_name, 0xA0D1, 0, 0, 0, 0);
                        return;
                    }

                    created->bind_shape_data(shape, (FieldShapeHeader*)this->FieldShapeResource::data, index);
                    mirror_nodes.append_node(created, -1);
                    info->every_third_frame = 1;
                }

                if (info->is_last)
                {
                    break;
                }
            }
        }

        if (shape->children)
        {
            create_shape_nodes(shape->children);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }
}

/**
 * @brief Create the mirror, camera zone and kind-1 nodes, and the attachments for animated descriptors.
 * @param context Optional context supplying the animation manager.
 */
void FieldMapShapeChannel::create_shape_nodes_with_animation(FieldMapAnimationList* context)
{
    if (this->FieldShapeResource::data)
    {
        create_shape_nodes((FieldShapeDescriptor*)((FieldShapeAttributes*)this->FieldShapeResource::data + 1));
        create_range_nodes((FieldShapeDescriptor*)((FieldShapeAttributes*)this->FieldShapeResource::data + 1));
        create_water_nodes(this, (FieldShapeDescriptor*)((FieldShapeAttributes*)this->FieldShapeResource::data + 1));

        if (context)
        {
            add_animated_attachments(this, context->animation, (FieldShapeDescriptor*)((FieldShapeAttributes*)this->FieldShapeResource::data + 1));
        }
    }
}

/** @brief Update the transform attachments, then show or create the shape lines and update them. */
void FieldMapShapeChannel::update_channel()
{
    attachments.update_nodes();

    if (shape_lines)
    {
        shape_lines->visible = (shape_line_options() & 0x200) != 0;
        shape_lines->func_003F8F80(&g_field_context_ref->context->camera->focus.current_position, 30.0f);
    }
    else if (data)
    {
        create_shape_lines();

        if (shape_lines)
        {
            shape_lines->func_003F8F80(&g_field_context_ref->context->camera->focus.current_position, 30.0f);
        }
    }
}

/**
 * @brief Refresh the named transforms of the receiver's attached shape entries.
 */
void FieldMapShapeChannel::refresh_named_transforms()
{
    FieldShapeEntry* node = reinterpret_cast<FieldShapeEntry*>(&this->FieldUpdateList::sentinel);

    for (;;)
    {
        node = static_cast<FieldShapeEntry*>(node->next);

        if (reinterpret_cast<FieldShapeEntry*>(&this->FieldUpdateList::sentinel) == node)
        {
            break;
        }

        memcpy(node->transform_name, node->transform_name, 0x11);
        node->shape.transform =
            (LibTransformOwner*)lib_find_named_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), node->transform_name);
    }
}

/**
 * @brief Transfer every node from the source list into the shape resource's inherited list.
 * @param source List supplying the nodes.
 */
void FieldMapShapeChannel::move_source_nodes(LibUpdateList* source)
{
    FieldListLinks* current;
    FieldListLinks* node = ((FieldListLinks*)source)->next;

    for (;;)
    {
        current = node;

        if (!node || (FieldListLinks*)source == node)
        {
            break;
        }

        node = node->next;
        lib_object_detach_owner(current);
        append_node(current, -1);
    }
}

/**
 * @brief Transfer every node from the shape resource's inherited list into another list.
 * @param object Shape resource supplying the nodes.
 * @param destination List receiving the nodes.
 */
void move_shape_entries(FieldMapShapeChannel* object, LibUpdateList* destination)
{
    FieldListLinks* current;
    FieldListLinks* node = (reinterpret_cast<FieldListLinks*>(&object->FieldUpdateList::sentinel))->next;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldListLinks*>(&object->FieldUpdateList::sentinel) == node)
        {
            break;
        }

        node = node->next;
        lib_object_detach_owner(current);
        destination->append_node(current, -1);
    }
}

/** @brief Remove the lines of all shape entries in the inherited list, then delete the entries. */
void FieldMapShapeChannel::release_nodes()
{
    FieldListLinks* current;
    FieldListLinks* node = (reinterpret_cast<FieldListLinks*>(&this->FieldUpdateList::sentinel))->next;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldListLinks*>(&this->FieldUpdateList::sentinel) == node)
        {
            break;
        }

        node = node->next;

        if (shape_lines)
        {
            FieldShapeEntry* entry = static_cast<FieldShapeEntry*>(current);
            shape_lines->func_003F8F10(&entry->shape, &entry->record);
        }

        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/**
 * @brief Remove the lines of a shape entry, then detach and delete it.
 * @param node Shape entry to remove, or null.
 */
void FieldMapShapeChannel::delete_shape_node(FieldListObject* node)
{
    FieldShapeEntry* entry = static_cast<FieldShapeEntry*>(node);

    if (shape_lines)
    {
        shape_lines->func_003F8F10(&entry->shape, &entry->record);
    }

    if (entry)
    {
        lib_object_detach_owner(entry);
        entry->release();
    }
}

/**
 * @brief Append the shape entry, bind its optional animation attachment and add the shape's lines when there are lines.
 * @param object Shape resource receiving the entry.
 * @param entry Entry supplying the descriptor and attachment back-pointer.
 */
void add_shape_entry(FieldMapShapeChannel* object, FieldShapeEntry* entry)
{
    object->append_node(entry, -1);
    FieldTransformAttachment* attachment = add_animated_attachments(object,
        static_cast<FieldMapObject*>(g_field_context_ref->context->loader->current_object)->animations->animation, &entry->shape);

    if (attachment)
    {
        attachment->entry = entry;
        entry->attachment = attachment;
    }

    if (object->shape_lines)
    {
        void* heap = resident_exchange_allocation_heap(g_field_context_ref->context->resident_heap);
        object->shape_lines->func_003F9820(&entry->shape, &entry->record);
        resident_exchange_allocation_heap(heap);
    }
}

/** @brief Destroy the camera zone node and its inherited list state. */
FieldCameraZoneNode::~FieldCameraZoneNode()
{
}

/** @brief Destroy the specialized node and its inherited list state. */
FieldWaterShapeNode::~FieldWaterShapeNode()
{
}

/** @brief Destroy the mirror node and its inherited list state. */
FieldPlaneShapeNode::~FieldPlaneShapeNode()
{
}

/** @brief Destroy all shape lists and the inherited resource storage. */
FieldMapShapeChannel::~FieldMapShapeChannel()
{
    release_nodes();
    attachments.release_nodes();
    mirror_nodes.release_nodes();
    camera_zone_nodes.release_nodes();
    water_nodes.release_nodes();
}
