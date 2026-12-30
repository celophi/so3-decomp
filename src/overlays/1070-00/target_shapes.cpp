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
#include "overlays/1067-00/script_party_commands.h"
#include "main/release_queue.h"
#include "main/object.h"
#include "types.h"
#include "overlays/lib/counted_list.h"
#include "overlays/1067-00/script_actor_commands.h"

extern const char g_select_block_cpp_name[];

/** @brief Detach the object and queue it on the resident object queue. */
void FieldWireframeShape::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Create the action prompt and add it to the update list, unless one already exists.
 *
 * With the flag set, the prompt is only created while the field context's action_prompt_active is set.
 * @param flag Nonzero to require action_prompt_active; stored as the new prompt's sound_played.
 * @return 1 when a prompt was created, otherwise 0.
 */
s32 create_action_prompt(s32 flag)
{
    if (!flag || g_field_context_ref->context->action_prompt_active)
    {
        if (!g_action_prompt)
        {
            FieldActionPrompt* object = new (1084, g_select_block_cpp_name) FieldActionPrompt;

            if (object)
            {
                object->sound_played = flag;
                g_update_list->append_node(object, -1);
                return 1;
            }
        }
    }
    else
    {
        g_field_context_ref->context->action_prompt_active = 0;
    }

    return 0;
}

/**
 * @brief Append one line segment between two vertices to a packet.
 *
 * Both vertices go through VU0 microprogram 0. Nothing is drawn when both
 * land off the same side of the viewport.
 * @param packet Packet to append to.
 * @param from First vertex.
 * @param to Second vertex.
 * @param color Packed colour, alpha in the top byte.
 */
void FieldWireframeShape::append_segment(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to, u32 color)
{
    LibVector4 start;
    LibVector4 end;
    s32 bounds[4];
    vu0_start_microprogram_vf5(from);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

    if (!cursor)
    {
        return;
    }

    vu0_wait_microprogram();
    vu0_read_vf6(&start);
    vu0_start_microprogram_vf5(to);
    LibDisplay* display = g_display;
    bounds[0] = GS_COORDINATE_CENTRE - display->display_area.width / 2;
    bounds[1] = GS_COORDINATE_CENTRE - display->display_area.height / 2;
    bounds[2] = GS_COORDINATE_CENTRE + display->display_area.width / 2;
    bounds[3] = GS_COORDINATE_CENTRE + display->display_area.height / 2;
    vu0_wait_microprogram();
    vu0_read_vf6(&end);

    if (start.x < bounds[0] && end.x < bounds[0])
    {
        return;
    }

    if (start.x > bounds[2] && end.x > bounds[2])
    {
        return;
    }

    if (start.y < bounds[1] && end.y < bounds[1])
    {
        return;
    }

    if (start.y > bounds[3] && end.y > bounds[3])
    {
        return;
    }

    if (start.x < 0.0f)
    {
        start.x = 0.0f;
    }

    if (end.x > 4098.0f)
    {
        end.x = 4098.0f;
    }

    if (start.y < 0.0f)
    {
        start.y = 0.0f;
    }

    if (end.y > 4098.0f)
    {
        end.y = 4098.0f;
    }

    *cursor++ = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_RGBAQ;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_NOP;
    cursor++;
    *reinterpret_cast<u32*>(cursor) = color;
    cursor++;
    *cursor++ = (s64)(s32)(16.0f * start.x) | ((s64)(s32)(16.0f * start.y) << 16) | ((s64)(s32)start.z << 32);
    *cursor++ = (s64)(s32)(16.0f * end.x) | ((s64)(s32)(16.0f * end.y) << 16) | ((s64)(s32)end.z << 32);
    cursor++;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
}

void FieldWireframeShape::transform_vertices()
{
    if (!vertices || !world_vertices || !transform)
    {
        return;
    }

    if (!group && !shape_owner)
    {
        return;
    }

    vertices_ready = 1;

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    const void* matrix = transform->get_transform_matrix();

    for (s32 index = 0; index < vertex_count; index++)
    {
        lib_transform_vector(matrix, &vertices[index], &world_vertices[index]);
    }
}

/**
 * @brief Allocate and build the eight vertices and twelve edges of the box between two corners.
 * @param low Lower corner.
 * @param high Upper corner.
 */
void FieldWireframeShape::build_box(const FieldVec4B* low, const FieldVec4B* high)
{
    vertex_count = 8;
    edge_count = 12;
    vertices = new (948, g_select_block_cpp_name) FieldVec4B[vertex_count];
    world_vertices = new (949, g_select_block_cpp_name) FieldVec4B[vertex_count];
    edges = new (950, g_select_block_cpp_name) FieldIndexPair[edge_count];

    if (vertices == 0 || world_vertices == 0 || edges == 0)
    {
        debug_report_error(953, g_select_block_cpp_name, 0xA106, 0, 0, 0, 0);
        return;
    }

    vertices[0] = FieldVec4A(high->x, low->y, high->z, 1.0f);
    vertices[1] = FieldVec4A(low->x, low->y, high->z, 1.0f);
    vertices[2] = FieldVec4A(low->x, low->y, low->z, 1.0f);
    vertices[3] = FieldVec4A(high->x, low->y, low->z, 1.0f);
    vertices[4] = FieldVec4A(high->x, high->y, high->z, 1.0f);
    vertices[5] = FieldVec4A(low->x, high->y, high->z, 1.0f);
    vertices[6] = FieldVec4A(low->x, high->y, low->z, 1.0f);
    vertices[7] = FieldVec4A(high->x, high->y, low->z, 1.0f);
    edges[0] = FieldIndexPair(0, 1);
    edges[1] = FieldIndexPair(1, 2);
    edges[2] = FieldIndexPair(2, 3);
    edges[3] = FieldIndexPair(3, 0);
    edges[4] = FieldIndexPair(4, 5);
    edges[5] = FieldIndexPair(5, 6);
    edges[6] = FieldIndexPair(6, 7);
    edges[7] = FieldIndexPair(7, 4);
    edges[8] = FieldIndexPair(0, 4);
    edges[9] = FieldIndexPair(1, 5);
    edges[10] = FieldIndexPair(2, 6);
    edges[11] = FieldIndexPair(3, 7);
}

FieldIndexPair::FieldIndexPair()
{
}

/**
 * @brief Build the vertices and segments of a round shape.
 * @param radius Shape radius.
 */
void FieldWireframeShape::build_round_shape(float radius)
{
    s32 vertex = 0;
    s32 edge = 0;
    s32 ring_start;
    vertex_count = 14;
    edge_count = 30;
    vertices = new (889, g_select_block_cpp_name) FieldVec4B[vertex_count];
    world_vertices = new (890, g_select_block_cpp_name) FieldVec4B[vertex_count];
    edges = new (891, g_select_block_cpp_name) FieldIndexPair[edge_count];

    if (vertices == 0 || world_vertices == 0 || edges == 0)
    {
        debug_report_error(894, g_select_block_cpp_name, 0xA105, 0, 0, 0, 0);
        return;
    }

    for (s32 band = 0; band < 4; band++)
    {
        if (band == 0)
        {
            vertices[vertex].set(FieldVec4A(0.0f, radius, 0.0f, 1.0f));
            vertex++;
        }
        else if (band == 3)
        {
            vertices[vertex].set(FieldVec4A(0.0f, -radius, 0.0f, 1.0f));

            for (s32 i = 0; i < 6; i++)
            {
                edges[edge + i] = FieldIndexPair(ring_start + i, vertex);
            }

            return;
        }
        else
        {
            ring_start = vertex;
            float pitch = 1.5707964f - 1.0471976f * band;
            float ring = radius * lib_cosine(pitch);
            float height = radius * lib_sine_degree9(pitch);

            for (s32 i = 0; i < 6; i++)
            {
                float yaw = 1.0471976f * i;
                vertices[vertex].set(FieldVec4A(ring * lib_cosine(yaw), height, ring * lib_sine_degree9(yaw), 1.0f));
                vertex++;
            }

            switch (band)
            {
            case 1:
                for (s32 i = 0; i < 6; i++)
                {
                    edges[edge++] = FieldIndexPair(0, i + ring_start);
                    edges[edge++] = FieldIndexPair(i + ring_start, ring_start + (i == 5 ? 0 : i + 1));
                }

                break;
            default:
                for (s32 i = 0; i < 6; i++)
                {
                    edges[edge++] = FieldIndexPair(i + ring_start - 6, i + ring_start);
                    edges[edge++] = FieldIndexPair(i + ring_start, ring_start + (i == 5 ? 0 : i + 1));
                }

                break;
            }
        }
    }
}

void FieldWireframeShape::setup_shape(FieldShapeDescriptor* owner, FieldShapeRecord* record, u32 color, s32 flag)
{
    enlarged = flag;
    shape_owner = owner;
    this->record = record;
    this->color = color;
    transform = shape_owner->transform;
    FieldVec4B size = *(const FieldVec4B*)record;

    if (enlarged)
    {
        size *= 1.05f;
    }

    switch (record->info.shape_type)
    {
    case 0:
    {
        FieldVec4B low(size);
        FieldVec4B high(size);
        low *= -1.0f;
        build_box(&low, &high);
        break;
    }
    case 1:
        if (enlarged)
        {
            FieldVec4B low(FieldVec4A(size.x, size.x, size.x, 1.0f));
            FieldVec4B high(low);
            low *= -1.0f;
            build_box(&low, &high);
        }
        else
        {
            build_round_shape(size.x);
        }

        break;
    }

    for (s32 i = 0; i < vertex_count; i++)
    {
        vertices[i] += this->record->centre;
    }
}

/** @brief Delete the vertex and edge arrays. */
FieldWireframeShape::~FieldWireframeShape()
{
    if (world_vertices)
    {
        delete[] world_vertices;
        world_vertices = 0;
    }

    if (edges)
    {
        delete[] edges;
        edges = 0;
    }

    if (vertices)
    {
        delete[] vertices;
        vertices = 0;
    }
}

/** @brief Start with no owner, record or vertices, and the shape visible. */
FieldWireframeShape::FieldWireframeShape()
{
    vertices_ready = 0;
    visible = 1;
    enlarged = 0;
    vertices = 0;
    world_vertices = 0;
    edges = 0;
    vertex_count = 0;
    edge_count = 0;
    shape_owner = 0;
    record = 0;
    transform = 0;
    group = 0;
    opacity = 0;
}

/**
 * @brief Test whether a distance is within a supplied radius.
 * @param distance Measured distance.
 * @param radius Maximum distance.
 * @return Whether the distance is at most the radius.
 */
static inline bool field_within_radius(float distance, float radius)
{
    if (distance <= radius)
    {
        return true;
    }

    return false;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Displacement vector.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Subtract the center's xyz components from the point, preserving the point's w.
 * @param point Point to measure from.
 * @param center Center to subtract.
 * @return Displacement vector.
 */
static inline FieldVec4B field_difference(const FieldVec4A& point, const FieldVec4A& center)
{
    FieldVec4B result(point);
    result.x -= center.x;
    result.y -= center.y;
    result.z -= center.z;
    return result;
}

/**
 * @brief Test whether a circular-list walk has reached its head.
 * @param head List head.
 * @param node Current node.
 * @return Whether the node is the head.
 */
static inline bool field_is_list_head(const void* head, const void* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

/** @brief Cull the shown shapes against the cull sphere and transform the visible ones. */
void FieldWireframeSet::transform_shapes()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&shapes.sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || field_is_list_head(&shapes.sentinel, node))
        {
            break;
        }

        FieldWireframeShape* item = static_cast<FieldWireframeShape*>(node);

        switch (item->group)
        {
        case 0:
        {
            if (!show_group0)
            {
                continue;
            }

            if (item->record->info.every_third_frame && frame_count % 3 != 0)
            {
                continue;
            }

            if (cull_enabled)
            {
                FieldShapeDescriptor* owner = item->shape_owner;
                const void* matrix = owner->transform->get_transform_matrix();
                FieldVec4A point(owner->bounding_sphere);
                float radius = point.w;
                point.w = 1.0f;
                lib_transform_vector(matrix, &point, &point);

                if (!field_within_radius(field_length(field_difference(point, cull_sphere)), cull_sphere.w + radius))
                {
                    item->visible = 0;
                    continue;
                }

                item->visible = 1;
            }

            break;
        }
        case 1:
            if (!show_group1)
            {
                continue;
            }

            break;
        case 2:
            if (!show_group2)
            {
                continue;
            }

            break;
        }

        if (item->visible)
        {
            item->transform_vertices();
        }
    }
}

/** @brief Count a frame, then transform the shapes while bound to an owner and visible. */
void FieldWireframeSet::update()
{
    frame_count++;

    if (root_shape == 0 || !visible)
    {
        return;
    }

    transform_shapes();
}

/**
 * @brief Fade in each visible, transformed shape of a shown group and append its line segments.
 * @param packet Packet to append to.
 */
void FieldWireframeSet::draw_shapes(ResidentPacket* packet)
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&shapes.sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || reinterpret_cast<FieldListLinks*>(&shapes.sentinel) == node)
        {
            break;
        }

        FieldWireframeShape* item = static_cast<FieldWireframeShape*>(node);

        if (!item->visible)
        {
            continue;
        }

        switch (item->group)
        {
        case 0:
            if (!show_group0)
            {
                continue;
            }

            if (item->record->info.every_third_frame && frame_count % 3 != 0)
            {
                continue;
            }

            break;
        case 1:
            if (!show_group1)
            {
                continue;
            }

            break;
        case 2:
            if (!show_group2)
            {
                continue;
            }

            break;
        }

        if (!item->vertices_ready || g_field_context_ref->context->state_flags.menu_active)
        {
            continue;
        }

        if (item->opacity < 1.0f)
        {
            item->opacity += g_frame_ticks / 15.0f;
        }

        u32 color = (item->color & 0xFFFFFF) | ((u32)(128.0f * item->opacity) << 24);

        for (s32 i = 0; i < item->edge_count; i++)
        {
            item->append_segment(packet, &item->world_vertices[item->edges[i].from], &item->world_vertices[item->edges[i].to], color);
        }
    }
}

/**
 * @brief While bound and visible, append the shapes' line segments wrapped in alpha and primitive register
 *        writes.
 * @param packet Packet to append to.
 */
void FieldWireframeSet::add_gs_registers(ResidentPacket* packet)
{
    if (root_shape == 0 || !visible)
    {
        return;
    }

    packet->unk15 = 1;
    resident_packet_set_alpha_2(packet, g_normal_blend_alpha[0]);
    resident_packet_add_register(packet, 0x48, 0x3000D);
    resident_packet_set_prim(packet, 0x2C1);
    draw_shapes(packet);
    resident_packet_add_register(packet, 0x48, 0x5000D);
}

inline FieldGsRegisterTransform::~FieldGsRegisterTransform()
{
}

/** @brief Detach and release every shape. */
FieldWireframeSet::~FieldWireframeSet()
{
    FieldListLinks* current;
    FieldListLinks* node = (reinterpret_cast<FieldListLinks*>(&shapes.sentinel))->next;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldListLinks*>(&shapes.sentinel) == node)
        {
            break;
        }

        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/**
 * @brief Create and attach shapes from successive records until the record's terminal flag is set, or until there is no
 *        room for another shape.
 * @param set Shape list to append to.
 * @param owner Shape owner.
 * @param record First shape record.
 */
static inline void append_record_shapes(FieldWireframeSet* set, FieldShapeDescriptor* owner, FieldShapeRecord* record)
{
    for (s32 i = 0;; i++)
    {
        FieldWireframeShape* shape = new (618, g_select_block_cpp_name) FieldWireframeShape;

        if (shape == 0)
        {
            debug_report_error(621, g_select_block_cpp_name, 0xA102, 0, 0, 0, 0);
            return;
        }

        set->shapes.append_node(shape, LibUpdateList::DEFAULT_NODE_KIND);
        shape->name = &set->shape_data->entries[owner->entry_index].name;
        shape->setup_shape(owner, &record[i], 0x8040FF40, set->enlarge_shapes);

        if (record[i].info.is_last)
        {
            break;
        }
    }
}

/**
 * @brief Create and attach shapes from successive records until the record's terminal flag is set.
 * @param owner Shape owner.
 * @param record First shape record.
 */
void FieldWireframeSet::create_shapes_until_terminal(FieldShapeDescriptor* owner, FieldShapeRecord* record)
{
    append_record_shapes(this, owner, record);
}

/**
 * @brief Create and attach shapes from the owner's indexed record run.
 * @param owner Shape owner.
 * @param data Shape state and record arrays.
 */
void FieldWireframeSet::create_indexed_shapes(FieldShapeDescriptor* owner, FieldShapeHeader* data)
{
    FieldShapeRecord* records = data->records;
    s16 start = owner->record_index;

    if (start == -1)
    {
        return;
    }

    append_record_shapes(this, owner, records + start);
}

/**
 * @brief Create the indexed owner's successive shape records.
 * @param manager Shape manager to append to.
 * @param owner Owner containing a shape-record index.
 * @param data Shape-record arrays.
 */
static inline void field_append_indexed_shapes(FieldWireframeSet* manager, FieldShapeDescriptor* owner, FieldShapeHeader* data)
{
    FieldShapeRecord* records = data->records;

    if (owner->record_index == -1)
    {
        return;
    }

    for (FieldShapeRecord* record = &records[owner->record_index];; record++)
    {
        FieldWireframeShape* shape = new (618, g_select_block_cpp_name) FieldWireframeShape;

        if (shape == 0)
        {
            debug_report_error(621, g_select_block_cpp_name, 0xA102, 0, 0, 0, 0);
            return;
        }

        manager->shapes.append_node(shape, LibUpdateList::DEFAULT_NODE_KIND);
        shape->name = &manager->shape_data->entries[owner->entry_index].name;
        shape->setup_shape(owner, record, 0x8040FF40, manager->enlarge_shapes);

        if (record->info.is_last)
        {
            break;
        }
    }
}

/**
 * @brief Create shapes for an owner array and its nested owner arrays.
 * @param owner First owner record.
 * @param data Shape state and record arrays.
 */
void FieldWireframeSet::create_nested_shapes(FieldShapeDescriptor* owner, FieldShapeHeader* data)
{
    for (;;)
    {
        if (owner->record_index != -1)
        {
            field_append_indexed_shapes(this, owner, data);
        }

        FieldShapeDescriptor* child = owner->children;

        if (child)
        {
            for (;;)
            {
                if (child->record_index != -1)
                {
                    FieldShapeRecord* records = data->records;
                    s16 index = shape_owner_record_index(child);

                    if (index != -1)
                    {
                        create_shapes_until_terminal(child, &records[index]);
                    }
                }

                if (child->children)
                {
                    FieldShapeDescriptor* nested = shape_owner_children(child);

                    for (;;)
                    {
                        if (shape_owner_record_index(nested) != -1)
                        {
                            create_indexed_shapes(nested, data);
                        }

                        if (shape_owner_children(nested))
                        {
                            create_nested_shapes(shape_owner_children(nested), data);
                        }

                        if (shape_owner_is_last(nested))
                        {
                            break;
                        }

                        nested = shape_owner_next(nested);
                    }
                }

                if (child->is_last())
                {
                    break;
                }

                child++;
            }
        }

        if (owner->is_last())
        {
            break;
        }

        owner++;
    }
}

/**
 * @brief Step to a shape's next sibling.
 * @param owner Current shape.
 * @return The next shape in the array.
 */
FieldShapeDescriptor* shape_owner_next(FieldShapeDescriptor* owner)
{
    return owner + 1;
}

/**
 * @brief Test whether a shape is the last of its sibling run.
 * @param record Shape to test.
 * @return 1 for the last sibling, otherwise 0.
 */
s32 shape_owner_is_last(const FieldShapeDescriptor* record)
{
    return record->is_last();
}

/**
 * @brief Read a shape's first child.
 * @param record Shape to read.
 * @return The first child, or null.
 */
FieldShapeDescriptor* shape_owner_children(const FieldShapeDescriptor* record)
{
    return record->children;
}

/**
 * @brief Read the index of a shape's first record.
 * @param record Shape to read.
 * @return The record index, or -1 when the shape has no records.
 */
s16 shape_owner_record_index(const FieldShapeDescriptor* record)
{
    return record->record_index;
}

/**
 * @brief Bind shape data, create the owner's indexed shapes, and process its children.
 * @param owner Owner descriptor.
 * @param data Shape data and state entries.
 */
void FieldWireframeSet::bind_shape_data(FieldShapeDescriptor* owner, FieldShapeHeader* data)
{
    root_shape = owner;
    shape_data = data;
    cull_enabled = 0;
    show_group0 = 1;

    if (owner->record_index != -1)
    {
        field_append_indexed_shapes(this, owner, shape_data);
    }

    if (owner->children)
    {
        create_nested_shapes(owner->children, shape_data);
    }
}

/**
 * @brief Reset the target's color and marks unless there is none, and forget it.
 * @param action Action holding the target.
 */
static inline void drop_target(FieldActionPrompt* action)
{
    if (action->target)
    {
        FieldVec4A scale(1.0f, 1.0f, 1.0f, 1.0f);
        action->target->set_models_color_factor(&scale);
        action->target->fading = 0;
        action->target->blinking = 0;
        action->target = 0;
    }
}

/**
 * @brief Drop the target, release the action and block the player's action button once.
 * @param action Action to finish.
 */
static inline void finish_action(FieldActionPrompt* action)
{
    drop_target(action);
    lib_object_detach_owner(action);
    action->release();
    g_field_context_ref->context->player->skip_next_action = 1;
}

/** @brief Drop the target, release the prompt and make the player skip its next action. */
void FieldActionPrompt::reset_target()
{
    finish_action(this);
}

/** @brief Detach the object and queue it on the resident object queue. */
void FieldWireframeSet::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Show a count in the first item count widget, when there is one.
 * @param count Count to show.
 */
void FieldActionPrompt::show_counter(s32 count)
{
    LibNumberWidget* target = item_counts[0];

    if (target)
    {
        target->numeric_value = count;
        target->needs_redraw = 1;
    }
}

/**
 * @brief Test whether the actor has started to disappear.
 * @param actor Actor to test.
 * @return Nonzero once either state bit is set.
 */
static inline u8 is_disappearing(const FieldNamedActor* actor)
{
    return actor->breaking | actor->broken;
}

/**
 * @brief Stop marking an actor, resetting its color unless it has started to disappear.
 * @param actor Marked actor.
 */
static inline void unmark_actor(FieldNamedActor* actor)
{
    if (!is_disappearing(actor))
    {
        actor->set_models_color_factor(&FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f));
        actor->fading = 0;
    }

    actor->blinking = 0;
}

/**
 * @brief Stop marking the target unless there is none, and forget it.
 * @param action Action holding the target.
 */
static inline void clear_target(FieldActionPrompt* action)
{
    FieldNamedActor* target = action->target;

    if (target)
    {
        unmark_actor(target);
        action->target = 0;
    }
}

/**
 * @brief Show or hide a container.
 * @param container Container to change.
 * @param visible Nonzero to show it.
 */
static inline void set_visible(LibContainer* container, u8 visible)
{
    container->visible = visible;
}

/**
 * @brief Set an actor's scale.
 * @param actor Actor to change.
 * @param scale New scale.
 */
static inline void set_scale(FieldNamedActor* actor, const FieldVec4A& scale)
{
    reinterpret_cast<FieldVec4B&>(actor->color) = scale;
}

/**
 * @brief Get the actor's shape owners.
 * @param actor Actor to read.
 * @return First shape owner.
 */
static inline FieldShapeDescriptor* actor_shapes(const FieldNamedActor* actor)
{
    return actor->shape_root;
}

/**
 * @brief Test whether the actor can be picked at all.
 * @param actor Actor to test.
 * @return Whether flag 8 is clear.
 */
static inline bool can_pick(const FieldNamedActor* actor)
{
    if (actor->settings & 8)
    {
        return false;
    }

    return true;
}

/** How far the player can reach an object the action prompt marks. */
static const float PROMPT_REACH = 150.0f;

/**
 * @brief Test whether the Disintegration Hammer works on the actor.
 * @param actor Actor to test.
 * @return Whether NAMED_ACTOR_TAKES_HAMMER is set.
 */
static inline bool takes_hammer(const FieldNamedActor* actor)
{
    if (actor->settings & NAMED_ACTOR_TAKES_HAMMER)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test whether the Disintegration Bomb works on the actor.
 * @param actor Actor to test.
 * @return Whether NAMED_ACTOR_TAKES_BOMB is set.
 */
static inline bool takes_bomb(const FieldNamedActor* actor)
{
    if (actor->settings & NAMED_ACTOR_TAKES_BOMB)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test some of the actor's flags.
 * @param actor Actor to test.
 * @param mask Bits to test.
 * @return One when any of the bits is set, otherwise zero.
 */
static inline u8 has_actor_flags(const FieldActor* actor, u32 mask)
{
    return (actor->actor_flags & mask) ? 1 : 0;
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

// TODO: The command and transition constructors are all inlined here, deeper than the default inline depth goes.
#pragma push
#pragma inline_depth(6)
/** @brief Pick the object the player can act on, mark it, and run the action the player starts on it. */
void FieldActionPrompt::update()
{
    if (g_field_context_ref->context->is_disc_notice_shown())
    {
        return;
    }

    if (!sound_played)
    {
        resident_sound_play(g_sound, 5, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
        sound_played = 1;
    }

    if (g_field_context_ref->context->map_reloading || debug_options_locked(g_field_context_ref->context->debug_state) ||
        !g_field_context_ref->context->player->can_act(1) || g_field_context_ref->context->action_prompt_disabled)
    {
        g_field_context_ref->context->action_prompt_active = 0;
        finish_action(this);
        return;
    }

    if (g_field_context_ref->context->state_flags.menu_open && widgets_shown)
    {
        widgets_shown = 0;
        lib_callback_transform_detach(&static_cast<LibCallbackTransform&>(*container));
        clear_target(this);

        if (target_outline)
        {
            target_outline->release();
            target_outline = 0;
        }

        if (title_text)
        {
            title_text->destroy();
            title_text = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            if (item_labels[i])
            {
                item_labels[i]->destroy();
                item_labels[i] = 0;
            }

            if (item_counts[i])
            {
                item_counts[i]->destroy();
                item_counts[i] = 0;
            }
        }
    }

    if (!g_field_context_ref->context->state_flags.menu_open && !widgets_shown)
    {
        widgets_shown = 1;
        lib_queue_display_object(g_field_runtime, container);
        void* data = g_field_context_ref->context->archives->find_entry_data('SYS', 0, 0);

        if (data)
        {
            text_slot = lib_load_resource_slot(g_field_runtime, (void*)RESIDENT_ALIGN_RESOURCE(data));
            title_text = new (94, g_select_block_cpp_name) LibTextWidget;

            if (title_text && title_text->init_resource_rectangle(16.0f, 56.0f, 352.0f, 48.0f, text_slot, 1, 0))
            {
                lib_container_attach_widget(container, title_text);
                create_widgets();
            }
        }
    }

    if (g_field_context_ref->context->state_flags.menu_open)
    {
        return;
    }

    if ((pressed_buttons(g_field_context_ref->settings_record->extra_buttons)) && !g_field_context_ref->context->script->event_active)
    {
        resident_sound_play(g_sound, 2, 0, 0, RESIDENT_SOUND_VOLUME_FULL, RESIDENT_SOUND_PAN_CENTRE, 0);
        g_field_context_ref->context->action_prompt_active = 0;
        finish_action(this);
        return;
    }

    if (g_field_context_ref->context->state_flags.battle_starting || g_field_context_ref->context->transition_active ||
        g_field_context_ref->context->is_suspended)
    {
        finish_action(this);
        return;
    }

    FieldPlayerActor* player = g_field_context_ref->context->player;

    if (step)
    {
        switch (step)
        {
        case 1:
            if ((step_timer -= field_frame_ticks()) <= 0.0f)
            {
                if (target_outline)
                {
                    target_outline->release();
                    target_outline = 0;
                }

                this->target->start_breaking();
                const FieldVec4A* white = &FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
                set_scale(this->target, *white);
                this->target->apply_blend_mode(0);
                this->target = 0;
                step = 2;
                step_timer = 40.0f;

                if (!skip_effect)
                {
                    FieldPlayerTrailEffect* effect = new (293, g_select_block_cpp_name) FieldPlayerTrailEffect;
                    g_field_context_ref->context->effects->append_node(effect, -1);
                }
            }

            break;

        case 2:
            if (skip_effect)
            {
                step_timer = 0.0f;
            }
            else
            {
                step_timer -= field_frame_ticks();
            }

            if (step_timer <= 0.0f)
            {
                FieldStartAnimationCommand* command = new FieldStartAnimationCommand(player->motion_set | 0x310000, 1, 3.0f, 0.0f, -1.0f, 0.0f, 0);
                player->idle_commands->append_node(command, -1);
                start_queued_commands(player->idle_commands, 0);
                step = 3;
                step_timer = 15.0f;
            }

            break;

        case 3:
            if ((step_timer -= field_frame_ticks()) <= 0.0f)
            {
                if (!skip_effect)
                {
                    g_field_context_ref->context->script->event_active = 0;
                }

                step = 0;
                skip_effect = 0;
            }

            break;
        }

        return;
    }

    if (g_field_context_ref->context->script->event_active)
    {
        if (!hidden_for_event)
        {
            set_visible(container, 0);

            drop_target(this);

            if (target_outline)
            {
                target_outline->release();
                target_outline = 0;
            }

            hidden_for_event = 1;
        }

        return;
    }

    if (hidden_for_event)
    {
        set_visible(container, 1);
        skip_effect = 0;
        hidden_for_event = 0;
    }

    if (start_delay > 0.0f)
    {
        start_delay -= g_frame_ticks;
        return;
    }

    if (g_field_context_ref->context->input->pressed[0] & 1)
    {
        unk4d_0 = 1;
        g_field_context_ref->context->action_prompt_active = 0;
        finish_action(this);
        FieldReturnTransition* transition = new (350, g_select_block_cpp_name) FieldReturnTransition;

        if (start_timed_transition(transition, 0, 0, 0, 50.0f))
        {
            g_update_list->append_node(transition, -1);
        }

        return;
    }

    if (has_actor_flags(player, ACTOR_FLAG_ON_EDGE))
    {
        return;
    }

    ItemCreationCategoryRecord* hammer = &static_cast<LibGameState*>(g_game_state)->item_types[FIELD_ITEM_DISINTEGRATION_HAMMER - 1];
    ItemCreationCategoryRecord* bomb = &static_cast<LibGameState*>(g_game_state)->item_types[FIELD_ITEM_DISINTEGRATION_BOMB - 1];
    FieldObjectManager* objects = g_field_context_ref->context->object_manager;
    FieldDisplayScript* script = g_field_context_ref->context->script;
    FieldVec4A position = player->position;
    float height = player->height;
    FieldNamedActor* actor = reinterpret_cast<FieldNamedActor*>(objects);
    FieldNamedActor* best;
    LibTransform* transform = player->transform;

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value matrix;
    vu0_start_microprogram_2d0_vf1_vf4(transform->get_transform_matrix());
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&matrix);
    FieldVec4A center = position;
    center.y -= 0.25f * height;
    float best_distance = 3.4028235e38f;

    for (;;)
    {
        actor = reinterpret_cast<FieldNamedActor*>(actor->next);

        if (field_is_list_head(objects, actor))
        {
            break;
        }

        u32 flags = actor->type_flags;

        if (!(flags & FIELD_TYPE_NAMED_ACTOR))
        {
            continue;
        }

        if (flags & 0x200)
        {
            continue;
        }

        if (!actor->is_active())
        {
            continue;
        }

        if (is_disappearing(actor))
        {
            continue;
        }

        if (!can_pick(actor))
        {
            continue;
        }

        if (!counter_mode)
        {
            bool usable = false;

            if (test_script_flag(script, FIELD_FLAG_PROMPT_HAMMER) && hammer->inventory_count > 0 && takes_hammer(actor))
            {
                usable = true;
            }

            if (test_script_flag(script, FIELD_FLAG_PROMPT_BOMB) && bomb->inventory_count > 0 && takes_bomb(actor))
            {
                usable = true;
            }

            if (!usable)
            {
                continue;
            }
        }

        FieldVec4B low;
        FieldVec4B high;
        actor->compute_bounds(reinterpret_cast<FieldVec4A*>(&low), reinterpret_cast<FieldVec4A*>(&high));

        if (position.y < low.y)
        {
            continue;
        }

        if (!(position.y - height <= high.y))
        {
            continue;
        }

        low -= FieldVec4B(PROMPT_REACH, PROMPT_REACH, PROMPT_REACH, PROMPT_REACH);
        high += FieldVec4B(PROMPT_REACH, PROMPT_REACH, PROMPT_REACH, PROMPT_REACH);

        if (position.x < low.x)
        {
            continue;
        }

        if (!(position.x < high.x))
        {
            continue;
        }

        if (position.z < low.z)
        {
            continue;
        }

        if (!(position.z < high.z))
        {
            continue;
        }

        FieldVec4B sphere = actor->world_bounding_sphere();
        FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(center) - sphere;
        float distance = field_length(offset) - sphere.w;

        if (!(distance <= PROMPT_REACH))
        {
            continue;
        }

        sphere.set(*actor->get_position());
        sphere.w = 1.0f;
        lib_transform_vector(&matrix, &sphere, &sphere);
        float angle = atan2f(sphere.x, sphere.z);

        if (!(angle <= 0.7853982f))
        {
            continue;
        }

        if (angle < -0.7853982f)
        {
            continue;
        }

        if (best_distance <= distance)
        {
            continue;
        }

        best_distance = distance;
        best = actor;
    }

    if (best_distance == 3.4028235e38f)
    {
        clear_target(this);

        if (target_outline)
        {
            target_outline->release();
            target_outline = 0;
        }
    }
    else
    {
        FieldNamedActor* target = this->target;

        if (target != best)
        {
            if (target)
            {
                unmark_actor(target);
            }

            best->fading = 0;

            u8 flags = best->breaking | best->broken;

            if (!flags)
            {
                best->blinking = 1;
            }

            if (target_outline)
            {
                target_outline->release();
                target_outline = 0;
            }

            target_outline = new (437, g_select_block_cpp_name) FieldWireframeSet;

            if (target_outline == 0)
            {
                debug_report_error(440, g_select_block_cpp_name, 0xA101, 0, 0, 0, 0);
                return;
            }

            target_outline->enlarge_shapes = 1;
            target_outline->visible = 1;
            target_outline->bind_shape_data(actor_shapes(best), *reinterpret_cast<FieldShapeHeader**>(
                                                         static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object)->shape_channel));
            static_cast<LibUpdateList&>(*static_cast<FieldTransformList*>(g_field_context_ref->context->transform_list)).append_node(target_outline, -1);
        }

        this->target = best;
    }

    bool usable = false;

    if (counter_mode || (!counter_mode && test_script_flag(script, FIELD_FLAG_PROMPT_BOMB) && bomb->inventory_count > 0) || (test_script_flag(script, FIELD_FLAG_PROMPT_HAMMER) && hammer->inventory_count > 0))
    {
        usable = true;
    }

    if ((pressed_buttons(g_field_context_ref->settings_record->confirm_buttons)) && this->target && usable)
    {
        step = 1;
        step_timer = 20.0f;
        g_field_context_ref->context->script->event_active = 1;
        FieldPlayerActor* user = g_field_context_ref->context->player;
        FieldStartAnimationCommand* command = new FieldStartAnimationCommand(user->motion_set | 0x2F0000, 1, 2.0f, 0.0f, -1.0f, 10.0f, 0);
        user->idle_commands->append_node(command, -1);
        command = new FieldStartAnimationCommand(user->motion_set | 0x300000, 0x100, 1.5f, 0.0f, -1.0f, 0.0f, 0);
        user->idle_commands->append_node(command, -1);
        start_queued_commands(user->idle_commands, 0);
        FieldDisplayScript* inventory = g_field_context_ref->context->script;

        if (!test_script_flag(inventory, FIELD_FLAG_PROMPT_COUNTER))
        {
            if (hammer->inventory_count > 0 && takes_hammer(this->target))
            {
                show_number(item_counts[0], inventory->game_flag_command(FIELD_ITEM_DISINTEGRATION_HAMMER, -1));
            }

            if (bomb->inventory_count > 0 && takes_bomb(this->target))
            {
                show_number(item_counts[1], inventory->game_flag_command(FIELD_ITEM_DISINTEGRATION_BOMB, -1));
            }
        }
    }
}
#pragma pop

/**
 * @brief Detach and queue the object once, request detachment of its container, and clear the current instance.
 */
void FieldActionPrompt::release()
{
    if (!released)
    {
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);

        if (container)
        {
            static_cast<LibCallbackTransform&>(*container).destroy();
            container = 0;
        }

        released = 1;
        g_action_prompt = 0;
    }
}

/** @brief Release the text resource slot and the target outline, and unmark the target. */
FieldActionPrompt::~FieldActionPrompt()
{
    if (text_slot != -1)
    {
        lib_release_resource_slot(g_field_runtime, text_slot);
    }

    if (target_outline)
    {
        target_outline->release();
        target_outline = 0;
    }

    FieldNamedActor* target = this->target;

    if (target)
    {
        unmark_actor(target);
    }

    g_field_context_ref->context->item_panel->action_prompt = 0;
}

/**
 * @brief Configure the active HUD widgets from the resident flags and resources.
 */
void FieldActionPrompt::create_widgets()
{
    counter_mode = 0;
    hammer_enabled = 0;
    bomb_enabled = 0;
    FieldDisplayScript* script = g_field_context_ref->context->script;
    FieldRuntimeValues* section = (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_RUNTIME_VALUES);

    if (test_script_flag(script, FIELD_FLAG_PROMPT_COUNTER))
    {
        counter_mode = 1;
    }
    else
    {
        if (test_script_flag(script, FIELD_FLAG_PROMPT_HAMMER))
        {
            hammer_enabled = 1;
        }

        if (test_script_flag(script, FIELD_FLAG_PROMPT_BOMB))
        {
            bomb_enabled = 1;
        }
    }

    for (s32 index = 0; index < 2; index++)
    {
        if (item_panels[index])
        {
            item_panels[index]->enabled = 0;
        }

        if (item_labels[index])
        {
            item_labels[index]->enabled = 0;
        }

        if (item_counts[index])
        {
            item_counts[index]->enabled = 0;
        }
    }

    LibWidget* first_panel = item_panels[0];
    first_panel->rect.x = 0.0f;
    first_panel->needs_redraw = 1;
    item_panels[0]->enabled = 1;

    if (!item_labels[0])
    {
        item_labels[0] = new (128, g_select_block_cpp_name) LibTextWidget;
    }

    if (!item_counts[0])
    {
        item_counts[0] = new (129, g_select_block_cpp_name) LibNumberWidget;
    }

    if (!test_script_flag(script, FIELD_FLAG_PROMPT_COUNTER))
    {
        ItemCreationCategoryRecord* hammer = &((LibGameState*)g_game_state)->item_types[FIELD_ITEM_DISINTEGRATION_HAMMER - 1];
        float bomb_panel_x = 0.0f;

        if (test_script_flag(script, FIELD_FLAG_PROMPT_HAMMER))
        {
            LibUiRect* position = &item_panels[0]->rect;

            if (item_labels[0])
            {
                if (lib_text_init_resource_rectangle(item_labels[0], 12.0f + position->x, 8.0f + position->y, 352.0f, 48.0f, text_slot, 0x20, 0))
                {
                    LibDrawWidget* widget = item_labels[0];
                    widget->draw_scale = 0.6f;
                    widget->needs_redraw = 1;
                    item_labels[0]->enabled = 1;
                }

                lib_container_attach_widget(container, item_labels[0]);
            }

            if (item_counts[0])
            {
                lib_numeric_widget_init_rectangle(item_counts[0], hammer->inventory_count, 0, 0, 76.0f + position->x, 8.0f + position->y, 0.0f, 0.0f);
                LibDrawWidget* widget = item_counts[0];
                widget->horizontal_align = 0;
                widget->needs_redraw = 1;
                item_counts[0]->enabled = 1;
                lib_container_attach_widget(container, item_counts[0]);
            }

            bomb_panel_x += 112.0f;
        }
        else
        {
            item_panels[0]->enabled = 0;
        }

        ItemCreationCategoryRecord* bomb = &((LibGameState*)g_game_state)->item_types[FIELD_ITEM_DISINTEGRATION_BOMB - 1];

        if (test_script_flag(script, FIELD_FLAG_PROMPT_BOMB))
        {
            LibWidget* second_panel = item_panels[1];
            second_panel->rect.x = bomb_panel_x;
            second_panel->needs_redraw = 1;
            item_panels[1]->enabled = 1;
            LibUiRect* position = &item_panels[1]->rect;

            if (!item_labels[1])
            {
                item_labels[1] = new (158, g_select_block_cpp_name) LibTextWidget;
            }

            if (item_labels[1])
            {
                if (lib_text_init_resource_rectangle(item_labels[1], 12.0f + position->x, 8.0f + position->y, 352.0f, 48.0f, text_slot, 0x21, 0))
                {
                    LibDrawWidget* widget = item_labels[1];
                    widget->draw_scale = 0.9f;
                    widget->needs_redraw = 1;
                    item_labels[1]->enabled = 1;
                }

                lib_container_attach_widget(container, item_labels[1]);
            }

            if (!item_counts[1])
            {
                item_counts[1] = new (166, g_select_block_cpp_name) LibNumberWidget;
            }

            if (item_counts[1])
            {
                lib_numeric_widget_init_rectangle(item_counts[1], bomb->inventory_count, 0, 0, 60.0f + position->x, 8.0f + position->y, 0.0f, 0.0f);
                LibDrawWidget* widget = item_counts[1];
                widget->horizontal_align = 0;
                widget->needs_redraw = 1;
                item_counts[1]->enabled = 1;
                lib_container_attach_widget(container, item_counts[1]);
            }
        }
        else
        {
            item_panels[1]->enabled = 0;
        }
    }
    else
    {
        LibWidget* special_panel = item_panels[0];
        special_panel->rect.width = 184.0f;
        special_panel->needs_redraw = 1;
        LibUiRect* position = &item_panels[0]->rect;

        if (item_labels[0])
        {
            if (lib_text_init_resource_rectangle(item_labels[0], 20.0f + position->x, 8.0f + position->y, 352.0f, 48.0f, text_slot, 0x22, 0))
            {
                LibDrawWidget* widget = item_labels[0];
                widget->draw_scale = 0.55f;
                widget->needs_redraw = 1;
                item_labels[0]->enabled = 1;
            }

            lib_container_attach_widget(container, item_labels[0]);
        }

        if (item_counts[0])
        {
            lib_numeric_widget_init_rectangle(item_counts[0], section->fixed.item_drops_left, 0, 0, 128.0f + position->x, 8.0f + position->y, 0.0f, 0.0f);
            LibDrawWidget* widget = item_counts[0];
            widget->horizontal_align = 0;
            widget->needs_redraw = 1;
            item_counts[0]->enabled = 1;
            lib_container_attach_widget(container, item_counts[0]);
        }
    }
}

/** @brief Initialize the field interface and attach its container and widgets. */
FieldActionPrompt::FieldActionPrompt()
{
    target = 0;
    target_outline = 0;
    step = 0;
    text_slot = -1;
    widgets_shown = 1;
    released = 0;
    sound_played = 0;
    skip_effect = 0;
    hammer_enabled = 0;
    bomb_enabled = 0;
    counter_mode = 0;
    hidden_for_event = 0;
    start_delay = 1.0f;

    for (s32 i = 0; i < 2; i++)
    {
        item_panels[i] = 0;
        item_labels[i] = 0;
        item_counts[i] = 0;
    }

    g_field_context_ref->context->item_panel->action_prompt = this;
    g_field_context_ref->context->action_prompt_active = 1;
    container = new (60, g_select_block_cpp_name) LibContainer(24.0f, 368.0f, 0.0f);

    if (!container)
    {
        return;
    }

    lib_queue_display_object(g_field_runtime, container);
    background_panel = new (64, g_select_block_cpp_name) LibPanel;

    if (!background_panel)
    {
        return;
    }

    if (!lib_panel_init_rectangle(background_panel, 0, 0.0f, 52.0f, 528.0f, 48.0f, 88.0f))
    {
        return;
    }

    background_panel->enabled = 1;
    lib_container_attach_widget(container, background_panel);

    for (s32 i = 0; i < 2; i++)
    {
        item_panels[i] = new (71, g_select_block_cpp_name) LibPanel;

        if (item_panels[i])
        {
            if (lib_panel_init_rectangle(item_panels[i], 0, 0.0f, 20.0f, i == 0 ? 112.0f : 96.0f, 40.0f, 88.0f))
            {
                item_panels[i]->enabled = 0;
            }

            lib_container_attach_widget(container, item_panels[i]);
        }
    }

    void* data = g_field_context_ref->context->archives->find_entry_data('SYS', 0, 0);

    if (data)
    {
        text_slot = lib_load_resource_slot(g_field_runtime, (void*)RESIDENT_ALIGN_RESOURCE(data));
        title_text = new (94, g_select_block_cpp_name) LibTextWidget;

        if (title_text && lib_text_init_resource_rectangle(title_text, 16.0f, 56.0f, 352.0f, 48.0f, text_slot, 1, 0))
        {
            lib_container_attach_widget(container, title_text);
            create_widgets();
        }
    }

    if (g_action_prompt)
    {
        g_action_prompt->release();
    }

    g_action_prompt = this;
}
