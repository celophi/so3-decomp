#include "include_asm.h"
#include "overlays/lib/animation.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/map_shapes.h"

/** Format used for camera table-entry names. */
static const char D_31A840[] = "Camera%02d";

/** @brief Clear the optional owner's attachment and destroy the inherited node. */
FieldTransformAttachment::~FieldTransformAttachment()
{
    if (unk20)
    {
        unk20->unk80 = 0;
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
    if (!unk14)
    {
        return;
    }

    LibTransform* transform = static_cast<LibTransform*>(unk18);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value parent = *lib_get_parent_matrix(transform);
    LibMatrix44Value local;
    vu0_start_microprogram_2d0_vf1_vf4(&unk30);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&local);
    unk70.set(parent);
    unk70 = func_004CF7C0(unk70, local);
    unk30.set(parent);
}

/**
 * @brief Test a shape descriptor while its record range is inactive.
 * @param other Other descriptor passed to the shape test.
 * @return Low byte of the shape-test result.
 */
s32 FieldShapeNode::test_node(FieldShapeOwner18* other)
{
    FieldShapeRecord20* records = unk14->unk0c;
    FieldShapeRecord20* record = &records[unk1c];

    for (;;)
    {
        record->unk0c.unk00_4 = 0;

        if (record->unk0c.unk00_5)
        {
            break;
        }

        ++record;
    }

    s32 result = func_0045EBD0(unk18, other) & 0xFF;
    record = &records[unk1c];

    for (;;)
    {
        record->unk0c.unk00_4 = 1;

        if (record->unk0c.unk00_5)
        {
            break;
        }

        ++record;
    }

    return result;
}

// TODO: The target's child walk isn't rotated (it jumps to the test first); this only matches with loop
// rotation off.
#pragma push
#pragma opt_rotateloops off

/**
 * @brief Bind shape data and find the model child of object kind 7.
 * @param shape Descriptor associated with the node.
 * @param data Shape data supplying the records.
 * @param index Starting record index.
 */
void FieldSpecializedShapeNode::bind_shape_data(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index)
{
    unk14 = data;
    unk18 = shape;
    unk1c = index;
    LibTransformOwner* transform = shape->unk04;

    if (transform->type_id == 0x100)
    {
        LibModel* model = static_cast<LibModel*>(transform);
        LibListSentinel* end = &model->children.sentinel;
        LibListSentinel* node = model->children.sentinel.next;

        while (end != node)
        {
            if (static_cast<LibListObject*>(node)->object_kind == 7)
            {
                unk20 = static_cast<LibListObject*>(node);
                return;
            }

            node = node->next;
        }
    }
}
#pragma pop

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
 * @brief Mirror a point in the owner's plane.
 * @param point Point to mirror.
 * @return The mirrored point, with w = 1.
 */
FieldVec4B FieldPlaneOwner60::mirror_point(const FieldVec4A& point) const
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

/**
 * @brief Test whether a point stands on or inside a shape node's cylinder.
 *
 * Nodes of kind 0x80 are floors: a point within the record's radius and between the bottom and ten units above the
 * top is snapped onto the top. Other nodes test the full height, and are skipped while their parent has
 * LIB_DRAW_FLAG_0010 set, unless the parent is the current object's.
 * @param query Point to test; w is set to 1 for a floor hit, 2 for a body hit, otherwise 0.
 * @return The node's transform for a floor hit, its parent for a body hit, otherwise null.
 */
LibTransformOwner* FieldShapeNode::is_point_in_cylinder(FieldVec4B* query)
{
    query->w = 0.0f;
    LibTransformOwner* transform = unk18->unk04;

    if (transform != 0 && unk18->unk0e != -1)
    {
        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        LibMatrix44Value matrix(*transform->get_transform_matrix());
        FieldShapeRecord20* record = &unk14->unk0c[unk1c];
        FieldVec4B center(record->unk10);
        center.w = 1.0f;
        func_00433730(&matrix, &center, &center);

        if (unk18->unk0b == 0x80)
        {
            float top = center.y + record->unk04;

            if (query->y <= 10.0f + top && !(query->y <= center.y - record->unk04))
            {
                center -= *query;

                if (ee_sqrt_in_place(center.x * center.x + center.z * center.z) < record->unk00)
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
            LibTransform* parent = static_cast<LibTransform*>(unk18->unk04)->parent_transform;

            if (parent != 0 && parent != active && (parent->draw_flags & LIB_DRAW_FLAG_0010))
            {
                return 0;
            }

            // TODO: The game copies the centre and the record's extents here and never reads the copies; I think
            // whatever used them was compiled out.
            FieldVec4B point = center;
            FieldVec4B extents = *reinterpret_cast<FieldVec4B*>(record);

            if (query->y >= center.y - record->unk04 && query->y <= center.y + record->unk04)
            {
                center -= *query;

                if (ee_sqrt_in_place(center.x * center.x + center.z * center.z) < record->unk00)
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
    return func_004CF6C0(matrix, value);
}

/**
 * @brief Bind the descriptor and compute its plane and mirror matrix.
 * @param shape Associated shape descriptor.
 * @param data Shape data supplying the record.
 * @param index Record index.
 */
void FieldPlaneShapeNode::bind_shape_data(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index)
{
    unk14 = data;
    unk18 = shape;
    unk1c = index;
    LibTransform* transform = static_cast<LibTransform*>(shape->unk04);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value matrix(*transform->get_transform_matrix());
    matrix.m[2][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[0][3] = 0.0f;
    FieldVec4A normal = transform_vector(matrix, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f));
    unk60 = normal;
    FieldVec4A translation;
    translation.x = transform->base_transform.m[0][3];
    translation.y = transform->base_transform.m[1][3];
    translation.z = transform->base_transform.m[2][3];
    translation.w = 1.0f;
    unk60.w = translation.x * -unk60.x + translation.y * -unk60.y + translation.z * -unk60.z;
    FieldVec4B quaternion;
    lib_quaternion_from_direction_xz((float*)&quaternion, (const LibVector4*)&normal, 0.0f);
    matrix = func_004CE930(quaternion);
    LibMatrix44Value reflection;
    memset_guess(&reflection, 0, sizeof(reflection));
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
    vu0_multiply_matrix_output_first(&unk20, &matrix, &inverse);
}

/**
 * @brief Copy the entry's name and bind its matching transform.
 * @param entry Shape entry to update.
 * @param name Source of the 17-byte name buffer.
 * @return Matching transform, or null.
 */
LibTransformOwner* func_0020CA10(FieldShapeEntry* entry, const char* name)
{
    memcpy_guess(entry->unk84, name, sizeof(entry->unk84));
    LibTransformOwner* transform =
        (LibTransformOwner*)lib_find_named_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), entry->unk84);
    entry->shape.unk04 = transform;
    return transform;
}

/** @brief Detach the optional attachment and destroy the inherited list node. */
FieldShapeEntry::~FieldShapeEntry()
{
    if (unk80)
    {
        lib_object_detach_owner(unk80);
        unk80->release();
        unk80 = 0;
    }
}

s32 func_0020CB20(FieldCbOwner* object, u16 kind)
{
    FieldCbLink* node = &object->sentinel;

    for (;;)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        if (((FieldCbEntry*)node)->kind == kind)
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Find the first specialized shape node passing the descriptor test.
 * @param object Shape list and resource owner.
 * @param other Descriptor tested against each node.
 * @param data Resource supplying the other descriptor's record array.
 * @param height Receives the matching transformed vertical offset.
 * @return Matching node, or null when the list has no match.
 */
FieldShapeNode* find_node_with_offset(FieldMapShapeChannel* object,
    FieldShapeOwner18* other, FieldShapeData10* data, float* height)
{
    LibListNode* node = (LibListNode*)&object->unk1f0;
    D_001B656C = ((FieldShapeData10*)object->FieldClass1515D0::unk00)->unk0c;
    D_001B6570 = data->unk0c;

    for (;;)
    {
        node = node->next;

        if (!node || (LibListNode*)&object->unk1f0 == node)
        {
            break;
        }

        if (((FieldShapeNode*)node)->test_node(other))
        {
            FieldVec4A transformed;
            FieldVec4A* point = &((FieldShapeRecord20*)D_0050CB30.unk0c)->unk10;
            const void* matrix = D_0050CB30.unk14->get_transform_matrix();
            func_00433730(matrix, point, &transformed);
            *height = transformed.y - ((FieldShapeRecord20*)D_0050CB30.unk0c)->unk04;
            return (FieldShapeNode*)node;
        }
    }

    return 0;
}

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

    FieldClass1515D0* first = object->get_shape();
    FieldClass1515D0* second = object->get_shape();
    func_0045F580(first, second);
    LibListNode* node = (LibListNode*)&object->unk178;

    for (;;)
    {
        node = node->next;

        if (!node || (LibListNode*)&object->unk178 == node)
        {
            break;
        }

        FieldShapeNode* shape = (FieldShapeNode*)node;
        FieldShapeRecord20* records = shape->unk14->unk0c;
        s32 index = shape->unk18->unk0e;

        for (;;)
        {
            FieldShapeRecord20& record = records[index];
            record.unk0c.unk00_4 = 0;

            if (record.unk0c.unk00_5)
            {
                break;
            }

            ++index;
        }

        u8 found = func_0045BFB0(shape->unk18, reinterpret_cast<const LibVector4*>(query));
        FieldShapeRecord20* restore_records = shape->unk14->unk0c;
        s32 restore_index = shape->unk18->unk0e;

        for (;;)
        {
            FieldShapeRecord20& record = restore_records[restore_index];
            record.unk0c.unk00_4 = 1;

            if (record.unk0c.unk00_5)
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
            sprintf_guess(name, D_31A840, (u8)(shape->unk18->unk0b - 0x3f));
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
FieldClass1515D0* FieldMapShapeChannel::get_shape()
{
    return this;
}

/**
 * @brief Test transform attachments against another shape resource.
 * @param object Attachment list and resource owner.
 * @param other Resource supplying the other shape descriptor.
 * @param point Point transformed in place when an attachment passes the test.
 * @return One when a test passes, otherwise zero.
 */
u8 test_transform_attachments(FieldMapShapeChannel* object, FieldClass1515D0* other,
    FieldVec4A* point)
{
    func_0045F580(object->get_shape(), other);
    FieldShapeAttributeResource resource;
    LibListNode* node = (LibListNode*)&object->unk88;
    FieldClass1515D0 storage;
    bool prepared = false;

    for (;;)
    {
        node = node->next;

        if (node == 0 || (LibListNode*)&object->unk88 == node)
        {
            break;
        }

        FieldTransformAttachment* attachment = (FieldTransformAttachment*)node;
        FieldShapeEntry* entry = attachment->unk20;

        if (entry)
        {
            if (!prepared)
            {
                resource.tag = 0x415452;
                func_0045B210(&storage, &resource);
                prepared = true;
            }

            resource.data.prefix.unk0c = &entry->record;
            D_001B656C = ((FieldShapeData10*)storage.unk00)->unk0c;
        }
        else
        {
            D_001B656C = ((FieldShapeData10*)object->get_shape()->unk00)->unk0c;
        }

        u8 passed = func_0045EBD0(attachment->unk1c,
            (FieldShapeOwner18*)((FieldShapeData30*)other->unk00 + 1));

        if (!passed)
        {
            continue;
        }

        func_00433730(&attachment->unk70, point, point);
        return 1;
    }

    return 0;
}

/**
 * @brief Test the shape entries using a temporary borrowed attribute resource.
 * @param query Input passed to the Lib shape predicate.
 * @return One when a shape passes the predicate, otherwise zero.
 */
s32 FieldShapeListOwner20::test_with_borrowed_attributes(void* query)
{
    if (count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = 0x415452;
        FieldClass1515D0 storage;
        func_0045B210(&storage, &resource);
        FieldShapeEntry* node = (FieldShapeEntry*)&unk10;

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (node == 0 || (FieldShapeEntry*)&unk10 == node)
            {
                break;
            }

            resource.data.prefix.unk0c = &node->record;
            D_001B656C = ((FieldShapeData10*)storage.unk00)->unk0c;
            u8 result = func_0045CBE0(&node->shape, static_cast<const LibVector4*>(query));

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
    if (unk00 == 0)
    {
        return 0;
    }

    u8 initial_result = func_0045BD20(get_shape(), query, &query[1]);

    if (initial_result)
    {
        return 1;
    }

    FieldShapeListOwner20* list = (FieldShapeListOwner20*)this;

    if (list->count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = 0x415452;
        FieldClass1515D0 storage;
        func_0045B210(&storage, &resource);
        FieldShapeEntry* node = (FieldShapeEntry*)&list->unk10;

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (node == 0 || (FieldShapeEntry*)&list->unk10 == node)
            {
                break;
            }

            resource.data.prefix.unk0c = &node->record;
            func_0045F580(&storage, &storage);
            u8 result = func_0045B920(&node->shape, reinterpret_cast<const LibVector4*>(query),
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
s32 FieldShapeChannel::test_resource(FieldClass1515D0* other)
{
    if (unk00 == 0)
    {
        return 0;
    }

    u8 initial_result = func_0045F5A0(get_shape(), other);

    if (initial_result)
    {
        return 1;
    }

    FieldShapeListOwner20* list = (FieldShapeListOwner20*)this;

    if (list->count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = 0x415452;
        FieldClass1515D0 storage;
        func_0045B210(&storage, &resource);
        FieldShapeEntry* node = (FieldShapeEntry*)&list->unk10;

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (node == 0 || (FieldShapeEntry*)&list->unk10 == node)
            {
                break;
            }

            resource.data.prefix.unk0c = &node->record;
            func_0045F580(&storage, other);
            u8 result = func_0045EBD0(&node->shape, (FieldShapeOwner18*)((FieldShapeData30*)other->unk00 + 1));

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
void FieldMapShapeChannel::add_transform_attachment(FieldShapeOwner18* shape)
{
    FieldTransformAttachment* node = new (0) FieldTransformAttachment;
    node->unk18 = node->unk14 = shape->unk04;
    node->unk1c = shape;
    node->unk30 = *node->unk18->get_transform_matrix();
    unk88.append_node(node, -1);
}

/**
 * @brief Append attachments for descriptors whose transforms have animation channels.
 * @param object Receiver containing the attachment list.
 * @param manager Animation manager searched for bound transform channels.
 * @param shape First descriptor in the terminated descriptor array.
 * @return Last attachment created in this array, or null.
 */
FieldTransformAttachment* func_0020D5E0(FieldMapShapeChannel* object, LibAnimation* manager, FieldShapeOwner18* shape)
{
    if (manager == 0)
    {
        return 0;
    }

    FieldTransformAttachment* node = 0;

    for (;; shape++)
    {
        LibTransformOwner* transform = shape->unk04;

        if (shape->unk0e != -1 && transform)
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

                transform = ((FieldTransformParentLink20C*)transform)->unk208;
                found = false;
            } while (transform);

            if (found)
            {
                node = new (0) FieldTransformAttachment;
                node->unk14 = shape->unk04;
                node->unk18 = transform;
                node->unk1c = shape;
                node->unk30 = *node->unk18->get_transform_matrix();
                object->unk88.append_node(node, -1);
            }
        }

        if (shape->unk00)
        {
            func_0020D5E0(object, manager, shape->unk00);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }

    return node;
}

/**
 * @brief Create specialized nodes for descriptors and mark their associated records.
 * @param object Receiver supplying shape data and the destination list.
 * @param shape First descriptor in the terminated descriptor array.
 */
void create_descriptor_nodes(FieldMapShapeChannel* object, FieldShapeOwner18* shape)
{
    FieldShapeRecord20* records = ((FieldShapeData10*)object->FieldClass1515D0::unk00)->unk0c;

    for (;; shape++)
    {
        s32 index = shape->unk0e;

        if (shape->unk0b == 1 && shape->unk04 && index != -1)
        {
            FieldSpecializedShapeNode* node = new (0) FieldSpecializedShapeNode;

            if (node == 0)
            {
                break;
            }

            node->bind_shape_data(shape, (FieldShapeData10*)object->FieldClass1515D0::unk00, index);
            object->unk1f0.append_node(node, -1);

            for (;; index++)
            {
                records[index].unk0c.unk00_4 = 1;

                if (records[index].unk0c.unk00_5)
                {
                    break;
                }
            }
        }

        if (shape->unk00)
        {
            create_descriptor_nodes(object, shape->unk00);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }
}

/**
 * @brief Create range-kind nodes for descriptors and mark their associated records.
 * @param shape First descriptor in the terminated descriptor array.
 */
void FieldMapShapeChannel::create_range_nodes(FieldShapeOwner18* shape)
{
    FieldShapeRecord20* records = ((FieldShapeData10*)this->FieldClass1515D0::unk00)->unk0c;

    for (;; shape++)
    {
        s32 index = shape->unk0e;

        if (shape->unk0b >= 0x40 && shape->unk0b < 0x7F && shape->unk04 && index != -1)
        {
            FieldRangeShapeNode* node = new (0) FieldRangeShapeNode;
            node->bind_shape_data(shape, (FieldShapeData10*)this->FieldClass1515D0::unk00, index);
            unk178.append_node(node, -1);

            for (;; index++)
            {
                records[index].unk0c.unk00_4 = 1;

                if (records[index].unk0c.unk00_5)
                {
                    break;
                }
            }
        }

        if (shape->unk00)
        {
            create_range_nodes(shape->unk00);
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
void FieldShapeNode::bind_shape_data(FieldShapeOwner18* shape, FieldShapeData10* data, s32 index)
{
    unk14 = data;
    unk18 = shape;
    unk1c = index;
}

/**
 * @brief Create a node for every record of each kind 0x80/0x81 descriptor's range that no node in the second list
 * covers yet, marking those records, then recurse into child descriptors.
 * @param shape First descriptor in the terminated descriptor array.
 */
void FieldMapShapeChannel::create_shape_nodes(FieldShapeOwner18* shape)
{
    FieldShapeRecord20* records = ((FieldShapeData10*)this->FieldClass1515D0::unk00)->unk0c;

    for (;; shape++)
    {
        s32 index = shape->unk0e;

        if ((shape->unk0b == 0x80 || shape->unk0b == 0x81) && shape->unk04 && index != -1)
        {
            for (;; index++)
            {
                u8 missing = 1;
                FieldShapeNode* node = (FieldShapeNode*)&unk100;
                FieldShapeRecordInfo* info = &records[index].unk0c;

                for (;;)
                {
                    node = (FieldShapeNode*)node->next;

                    if (!node || (FieldShapeNode*)&unk100 == node)
                    {
                        break;
                    }

                    if (info->unk02 == node->unk14->unk0c[node->unk1c].unk0c.unk02)
                    {
                        missing = 0;
                        break;
                    }
                }

                if (missing)
                {
                    FieldPlaneShapeNode* created = new (0) FieldPlaneShapeNode;
                    created->bind_shape_data(shape, (FieldShapeData10*)this->FieldClass1515D0::unk00, index);
                    unk100.append_node(created, -1);
                    info->unk00_4 = 1;
                }

                if (info->unk00_5)
                {
                    break;
                }
            }
        }

        if (shape->unk00)
        {
            create_shape_nodes(shape->unk00);
        }

        if (field_owner_is_last(shape))
        {
            break;
        }
    }
}

/**
 * @brief Create each kind of shape node and optional animation attachments.
 * @param context Optional context supplying the animation manager.
 */
void FieldMapShapeChannel::create_shape_nodes_with_animation(FieldContext26FF70* context)
{
    if (this->FieldClass1515D0::unk00)
    {
        create_shape_nodes((FieldShapeOwner18*)((FieldShapeData30*)this->FieldClass1515D0::unk00 + 1));
        create_range_nodes((FieldShapeOwner18*)((FieldShapeData30*)this->FieldClass1515D0::unk00 + 1));
        create_descriptor_nodes(this, (FieldShapeOwner18*)((FieldShapeData30*)this->FieldClass1515D0::unk00 + 1));

        if (context)
        {
            func_0020D5E0(this, context->unk8c, (FieldShapeOwner18*)((FieldShapeData30*)this->FieldClass1515D0::unk00 + 1));
        }
    }
}

/** @brief Update the attached shape-node list. */
void FieldMapShapeChannel::update_channel()
{
    unk88.update_nodes();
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

        memcpy_guess(node->unk84, node->unk84, 0x11);
        node->shape.unk04 =
            (LibTransformOwner*)lib_find_named_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), node->unk84);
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
void func_0020DF80(FieldMapShapeChannel* object, LibUpdateList* destination)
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

/** @brief Detach and delete the nodes in the inherited shape list. */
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
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/**
 * @brief Detach and delete the optional shape node.
 * @param node Node to remove, or null.
 */
void FieldMapShapeChannel::delete_shape_node(FieldListObject* node)
{
    if (node)
    {
        lib_object_detach_owner(node);
        node->release();
    }
}

/**
 * @brief Append the shape entry and bind its optional animation attachment.
 * @param object Shape resource receiving the entry.
 * @param entry Entry supplying the descriptor and attachment back-pointer.
 * @return Created attachment, or null.
 */
FieldTransformAttachment* func_0020E0D0(FieldMapShapeChannel* object, FieldShapeEntry* entry)
{
    object->append_node(entry, -1);
    FieldTransformAttachment* attachment = func_0020D5E0(object,
        ((FieldRoot26FF70*)g_field_context_ref->context->loader->current_object)->unkD8->unk8c, &entry->shape);

    if (attachment)
    {
        attachment->unk20 = entry;
        entry->unk80 = attachment;
    }

    return attachment;
}

/** @brief Destroy the range-kind shape node and its inherited list state. */
FieldRangeShapeNode::~FieldRangeShapeNode()
{
}

/** @brief Destroy the specialized node and its inherited list state. */
FieldSpecializedShapeNode::~FieldSpecializedShapeNode()
{
}

/** @brief Destroy the matrix and plane shape node and its inherited list state. */
FieldPlaneShapeNode::~FieldPlaneShapeNode()
{
}

/** @brief Destroy all shape lists and the inherited resource storage. */
FieldMapShapeChannel::~FieldMapShapeChannel()
{
    release_nodes();
    unk88.release_nodes();
    unk100.release_nodes();
    unk178.release_nodes();
    unk1f0.release_nodes();
}
