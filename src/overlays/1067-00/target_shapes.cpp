#include "include_asm.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/resident_data.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "vu0.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/label_widgets.h"

extern void* g_game_state;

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
 * @brief Create the indexed owner's successive shape records.
 * @param manager Shape manager to append to.
 * @param owner Owner containing a shape-record index.
 * @param data Shape-record arrays.
 */
static inline void field_append_indexed_shapes(FieldClass1504C0* manager, FieldShapeOwner18* owner, FieldShapeData10* data)
{
    FieldShapeRecord20* records = data->unk0c;

    if (owner->unk0e == -1)
    {
        return;
    }

    FieldShapeRecord20* record = &records[owner->unk0e];

    for (;;)
    {
        manager->append_shape(owner, record);

        if (record->unk0c.unk00_5)
        {
            break;
        }

        record++;
    }
}

void FieldWireframeShape::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

s32 create_action_prompt(s32 flag)
{
    if (!flag || g_field_context_ref->context->action_prompt_active)
    {
        if (!D_001B6428)
        {
            FieldActionPrompt* object = new(0) FieldActionPrompt;

            if (object)
            {
                object->unk4d_2 = flag;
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
    LibCameraContext* display = g_display;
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
    if (!unk24 || !unk28 || !unk20)
    {
        return;
    }

    if (!unk3c_3_5 && !unk18)
    {
        return;
    }

    unk3c_0 = 1;

    if (!unk20->matrix_ready)
    {
        unk20->update_transform_matrix();
    }

    const void* matrix = unk20->get_transform_matrix();

    for (s32 index = 0; index < unk38; index++)
    {
        func_00433730(matrix, &unk24[index], &unk28[index]);
    }
}

/**
 * @brief Read the receiver's embedded transformation matrix.
 * @return Pointer to the stored matrix; no update is performed.
 */
const FieldMatrix44* FieldModelMatrix90::field_get_transform_matrix() const
{
    return &transform;
}

void FieldWireframeShape::build_box(const FieldVec4B* low, const FieldVec4B* high)
{
    unk38 = 8;
    unk3a = 12;
    unk24 = new(0) FieldVec4B[unk38];
    unk28 = new(0) FieldVec4B[unk38];
    unk2c = new(0) FieldIndexPair[unk3a];
    unk24[0] = FieldVec4A(high->x, low->y, high->z, 1.0f);
    unk24[1] = FieldVec4A(low->x, low->y, high->z, 1.0f);
    unk24[2] = FieldVec4A(low->x, low->y, low->z, 1.0f);
    unk24[3] = FieldVec4A(high->x, low->y, low->z, 1.0f);
    unk24[4] = FieldVec4A(high->x, high->y, high->z, 1.0f);
    unk24[5] = FieldVec4A(low->x, high->y, high->z, 1.0f);
    unk24[6] = FieldVec4A(low->x, high->y, low->z, 1.0f);
    unk24[7] = FieldVec4A(high->x, high->y, low->z, 1.0f);
    unk2c[0] = FieldIndexPair(0, 1);
    unk2c[1] = FieldIndexPair(1, 2);
    unk2c[2] = FieldIndexPair(2, 3);
    unk2c[3] = FieldIndexPair(3, 0);
    unk2c[4] = FieldIndexPair(4, 5);
    unk2c[5] = FieldIndexPair(5, 6);
    unk2c[6] = FieldIndexPair(6, 7);
    unk2c[7] = FieldIndexPair(7, 4);
    unk2c[8] = FieldIndexPair(0, 4);
    unk2c[9] = FieldIndexPair(1, 5);
    unk2c[10] = FieldIndexPair(2, 6);
    unk2c[11] = FieldIndexPair(3, 7);
}

FieldIndexPair::FieldIndexPair()
{
}

void FieldWireframeShape::build_round_shape(float radius)
{
    s32 vertex = 0;
    s32 edge = 0;
    s32 ring_start;
    unk38 = 14;
    unk3a = 30;
    unk24 = new(0) FieldVec4B[unk38];
    unk28 = new(0) FieldVec4B[unk38];
    unk2c = new(0) FieldIndexPair[unk3a];

    for (s32 band = 0; band < 4; band++)
    {
        if (band == 0)
        {
            unk24[vertex].set(FieldVec4A(0.0f, radius, 0.0f, 1.0f));
            vertex++;
        }
        else if (band == 3)
        {
            unk24[vertex].set(FieldVec4A(0.0f, -radius, 0.0f, 1.0f));

            for (s32 i = 0; i < 6; i++)
            {
                unk2c[edge + i] = FieldIndexPair(ring_start + i, vertex);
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
                unk24[vertex].set(FieldVec4A(ring * lib_cosine(yaw), height, ring * lib_sine_degree9(yaw), 1.0f));
                vertex++;
            }

            switch (band)
            {
            case 1:
                for (s32 i = 0; i < 6; i++)
                {
                    unk2c[edge++] = FieldIndexPair(0, i + ring_start);
                    unk2c[edge++] = FieldIndexPair(i + ring_start, ring_start + (i == 5 ? 0 : i + 1));
                }

                break;
            default:
                for (s32 i = 0; i < 6; i++)
                {
                    unk2c[edge++] = FieldIndexPair(i + ring_start - 6, i + ring_start);
                    unk2c[edge++] = FieldIndexPair(i + ring_start, ring_start + (i == 5 ? 0 : i + 1));
                }

                break;
            }
        }
    }
}

void FieldWireframeShape::setup_shape(FieldShapeOwner18* owner, FieldShapeRecord20* record, u32 color, s32 flag)
{
    unk3c_2 = flag;
    unk18 = owner;
    unk1c = record;
    unk14 = color;
    unk20 = unk18->unk04;
    FieldVec4B size = *(const FieldVec4B*)record;

    if (unk3c_2)
    {
        size *= 1.05f;
    }

    switch (record->unk0c.unk00_0_3)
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
        if (unk3c_2)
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

    for (s32 i = 0; i < unk38; i++)
    {
        unk24[i] += unk1c->unk10;
    }
}

FieldWireframeShape::~FieldWireframeShape()
{
    if (unk28)
    {
        delete[] unk28;
        unk28 = 0;
    }

    if (unk2c)
    {
        delete[] unk2c;
        unk2c = 0;
    }

    if (unk24)
    {
        delete[] unk24;
        unk24 = 0;
    }
}

FieldWireframeShape::FieldWireframeShape()
{
    unk3c_0 = 0;
    unk3c_1 = 1;
    unk3c_2 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2c = 0;
    unk38 = 0;
    unk3a = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk3c_3_5 = 0;
    unk30 = 0;
}

void FieldClass1504C0::func_001EA730()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&unk38.sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || field_is_list_head(&unk38.sentinel, node))
        {
            break;
        }

        FieldWireframeShape* item = static_cast<FieldWireframeShape*>(node);

        switch (item->unk3c_3_5)
        {
        case 0:
        {
            if (!unkc4_2)
            {
                continue;
            }

            if (item->unk1c->unk0c.unk00_4 && unkc0 % 3 != 0)
            {
                continue;
            }

            if (unkc4_0)
            {
                FieldShapeOwner18* owner = item->unk18;
                const void* matrix = owner->unk04->get_transform_matrix();
                FieldVec4A point(owner->unk10);
                float radius = point.w;
                point.w = 1.0f;
                func_00433730(matrix, &point, &point);

                if (!field_within_radius(field_length(field_difference(point, unkb0)), unkb0.w + radius))
                {
                    item->unk3c_1 = 0;
                    continue;
                }

                item->unk3c_1 = 1;
            }

            break;
        }
        case 1:
            if (!unkc4_3)
            {
                continue;
            }

            break;
        case 2:
            if (!unkc4_4)
            {
                continue;
            }

            break;
        }

        if (item->unk3c_1)
        {
            item->transform_vertices();
        }
    }
}

/** @brief Advance the counter at offset 0xC0, then call func_001EA730 when the pointer at offset 0x30 and flag bit 1 at offset 0xC4 are set. */
void FieldClass1504C0::update()
{
    unkc0++;

    if (unk30 == 0 || !unkc4_1)
    {
        return;
    }

    func_001EA730();
}

void FieldClass1504C0::func_001EAA10(ResidentPacket* packet)
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&unk38.sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || reinterpret_cast<FieldListLinks*>(&unk38.sentinel) == node)
        {
            break;
        }

        FieldWireframeShape* item = static_cast<FieldWireframeShape*>(node);

        if (!item->unk3c_1)
        {
            continue;
        }

        switch (item->unk3c_3_5)
        {
        case 0:
            if (!unkc4_2)
            {
                continue;
            }

            if (item->unk1c->unk0c.unk00_4 && unkc0 % 3 != 0)
            {
                continue;
            }

            break;
        case 1:
            if (!unkc4_3)
            {
                continue;
            }

            break;
        case 2:
            if (!unkc4_4)
            {
                continue;
            }

            break;
        }

        if (!item->unk3c_0 || g_field_context_ref->context->state_flags.menu_active)
        {
            continue;
        }

        if (item->unk30 < 1.0f)
        {
            item->unk30 += g_frame_ticks / 15.0f;
        }

        u32 color = (item->unk14 & 0xFFFFFF) | ((u32)(128.0f * item->unk30) << 24);

        for (s32 i = 0; i < item->unk3a; i++)
        {
            item->append_segment(packet, &item->unk28[item->unk2c[i].unk00], &item->unk28[item->unk2c[i].unk02], color);
        }
    }
}

inline FieldClass150490::~FieldClass150490()
{
}

void FieldClass1504C0::add_gs_registers(ResidentPacket* packet)
{
    if (unk30 == 0 || !unkc4_1)
    {
        return;
    }

    packet->unk15 = 1;
    resident_packet_set_alpha_2(packet, D_4ED330[0]);
    resident_packet_add_register(packet, 0x48, 0x3000D);
    resident_packet_set_prim(packet, 0x2C1);
    func_001EAA10(packet);
    resident_packet_add_register(packet, 0x48, 0x5000D);
}

FieldClass1504C0::~FieldClass1504C0()
{
    FieldListLinks* current;
    FieldListLinks* node = (reinterpret_cast<FieldListLinks*>(&unk38.sentinel))->next;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldListLinks*>(&unk38.sentinel) == node)
        {
            break;
        }

        node = node->next;
        lib_object_detach_owner(current);
        static_cast<FieldListObject*>(current)->release();
    }
}

/**
 * @brief Create and attach shapes from successive records until the record's terminal flag is set.
 * @param owner Shape owner.
 * @param record First shape record.
 */
void FieldClass1504C0::create_shapes_until_terminal(FieldShapeOwner18* owner, FieldShapeRecord20* record)
{
    for (s32 i = 0;; i++)
    {
        append_shape(owner, &record[i]);

        if (record[i].unk0c.unk00_5)
        {
            break;
        }
    }
}

/**
 * @brief Create and attach shapes from the owner's indexed record run.
 * @param owner Shape owner.
 * @param data Shape state and record arrays.
 */
void FieldClass1504C0::create_indexed_shapes(FieldShapeOwner18* owner, FieldShapeData10* data)
{
    FieldShapeRecord20* records = data->unk0c;
    s16 start = owner->unk0e;

    if (start == -1)
    {
        return;
    }

    for (s32 i = 0;; i++)
    {
        append_shape(owner, &(records + start)[i]);

        if ((records + start)[i].unk0c.unk00_5)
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
void FieldClass1504C0::create_nested_shapes(FieldShapeOwner18* owner, FieldShapeData10* data)
{
    for (;;)
    {
        if (owner->unk0e != -1)
        {
            field_append_indexed_shapes(this, owner, data);
        }

        FieldShapeOwner18* child = owner->unk00;

        if (child)
        {
            for (;;)
            {
                if (child->unk0e != -1)
                {
                    FieldShapeRecord20* records = data->unk0c;
                    s16 index = func_001EB2E0(child);

                    if (index != -1)
                    {
                        create_shapes_until_terminal(child, &records[index]);
                    }
                }

                if (child->unk00)
                {
                    FieldShapeOwner18* nested = func_001EB2D0(child);

                    for (;;)
                    {
                        if (func_001EB2E0(nested) != -1)
                        {
                            create_indexed_shapes(nested, data);
                        }

                        if (func_001EB2D0(nested))
                        {
                            create_nested_shapes(func_001EB2D0(nested), data);
                        }

                        if (func_001EB2C0(nested))
                        {
                            break;
                        }

                        nested = func_001EB2B0(nested);
                    }
                }

                if (field_owner_is_last(child))
                {
                    break;
                }

                child++;
            }
        }

        if (field_owner_is_last(owner))
        {
            break;
        }

        owner++;
    }
}

FieldShapeOwner18* func_001EB2B0(FieldShapeOwner18* owner)
{
    return owner + 1;
}

s32 func_001EB2C0(const FieldShapeOwner18* record)
{
    return (record->unk0a & 0x20) != 0;
}

FieldShapeOwner18* func_001EB2D0(const FieldShapeOwner18* record)
{
    return record->unk00;
}

s16 func_001EB2E0(const FieldShapeOwner18* record)
{
    return record->unk0e;
}

/**
 * @brief Bind shape data, create the owner's indexed shapes, and process its children.
 * @param owner Owner descriptor.
 * @param data Shape data and state entries.
 */
void FieldClass1504C0::bind_shape_data(FieldShapeOwner18* owner, FieldShapeData10* data)
{
    unk30 = owner;
    unk34 = data;
    unkc4_0 = 0;
    unkc4_2 = 1;

    if (owner->unk0e != -1)
    {
        field_append_indexed_shapes(this, owner, unk34);
    }

    if (owner->unk00)
    {
        create_nested_shapes(owner->unk00, unk34);
    }
}

void FieldActionPrompt::reset_target()
{
    if (unk14)
    {
        FieldVec4A scale(1.0f, 1.0f, 1.0f, 1.0f);
        reinterpret_cast<FieldObject24B6B0*>(unk14)->func_00249880(&scale);
        unk14->unk590_2 = 0;
        unk14->unk590_3 = 0;
        unk14 = 0;
    }

    lib_object_detach_owner(this);
    release();
    FieldObject220150* state = (FieldObject220150*)g_field_context_ref->context->player;
    state->unk6D3_1 = 1;
}

void FieldClass1504C0::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

void FieldCountOwner34::func_001EB690(s32 count)
{
    FieldCountTarget* target = unk34;

    if (target)
    {
        target->unkfc = count;
        target->unk3c = 1;
    }
}

/**
 * @brief Test whether the actor has started to disappear.
 * @param actor Actor to test.
 * @return Nonzero once either state bit is set.
 */
static inline u8 is_disappearing(const FieldNamedActor* actor)
{
    return actor->unk590_0 | actor->unk590_1;
}

/**
 * @brief Stop marking an actor, resetting its color unless it has started to disappear.
 * @param actor Marked actor.
 */
static inline void unmark_actor(FieldNamedActor* actor)
{
    u8 flags = actor->unk590_0 | actor->unk590_1;

    if (!flags)
    {
        reinterpret_cast<FieldObject24B6B0*>(actor)->func_00249880(&FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f));
        actor->unk590_2 = 0;
    }

    actor->unk590_3 = 0;
}

/**
 * @brief Stop marking the target unless there is none, and forget it.
 * @param action Action holding the target.
 */
static inline void clear_target(FieldActionPrompt* action)
{
    FieldNamedActor* target = action->unk14;

    if (target)
    {
        unmark_actor(target);
        action->unk14 = 0;
    }
}

/**
 * @brief Reset the target's color and marks unless there is none, and forget it.
 * @param action Action holding the target.
 */
static inline void drop_target(FieldActionPrompt* action)
{
    if (action->unk14)
    {
        FieldVec4A scale(1.0f, 1.0f, 1.0f, 1.0f);
        reinterpret_cast<FieldObject24B6B0*>(action->unk14)->func_00249880(&scale);
        action->unk14->unk590_2 = 0;
        action->unk14->unk590_3 = 0;
        action->unk14 = 0;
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
    static_cast<FieldPlayerActor*>(g_field_context_ref->context->player)->skip_next_action = 1;
}

/**
 * @brief Show or hide a container.
 * @param container Container to change.
 * @param visible Nonzero to show it.
 */
static inline void set_visible(LibContainer* container, u8 visible)
{
    container->unkab = visible;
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
static inline FieldShapeOwner18* actor_shapes(const FieldNamedActor* actor)
{
    return static_cast<FieldShapeOwner18*>(actor->unk448);
}

/**
 * @brief Test whether the actor can be picked at all.
 * @param actor Actor to test.
 * @return Whether flag 8 is clear.
 */
static inline bool can_pick(const FieldNamedActor* actor)
{
    if (actor->unk4c0 & 8)
    {
        return false;
    }

    return true;
}

/**
 * @brief Test whether item 499 works on the actor.
 * @param actor Actor to test.
 * @return Whether flag 0x800 is set.
 */
static inline bool takes_item_499(const FieldNamedActor* actor)
{
    if (actor->unk4c0 & 0x800)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test whether item 498 works on the actor.
 * @param actor Actor to test.
 * @return Whether flag 0x20 is set.
 */
static inline bool takes_item_498(const FieldNamedActor* actor)
{
    if (actor->unk4c0 & 0x20)
    {
        return true;
    }

    return false;
}

/**
 * @brief Test bits of the actor's word at offset 0x204.
 * @param actor Actor to test.
 * @param mask Bits to test.
 * @return One when any of the bits is set, otherwise zero.
 */
static inline u8 has_unk204_bits(const FieldActor* actor, u32 mask)
{
    return (actor->actor_flags & mask) ? 1 : 0;
}

// TODO: The command and transition constructors are all inlined here, deeper than the default inline depth goes.
#pragma push
#pragma inline_depth(6)
/** @brief Pick the object the player can act on, mark it, and run the action the player starts on it. */
void FieldActionPrompt::update()
{
    if (reinterpret_cast<FieldStateTargetOwner*>(g_field_context_ref->context)->field_is_state_target_active())
    {
        return;
    }

    if (!unk4d_2)
    {
        resident_sound_play(g_sound, 5, 0, 0, 127, 64, 0);
        unk4d_2 = 1;
    }

    if (!static_cast<FieldPlayerActor*>(g_field_context_ref->context->player)->can_act(1) || g_field_context_ref->context->action_prompt_disabled)
    {
        g_field_context_ref->context->action_prompt_active = 0;
        finish_action(this);
        return;
    }

    if (g_field_context_ref->context->state_flags.menu_open && unk4d_0)
    {
        unk4d_0 = 0;
        lib_callback_transform_detach(&static_cast<LibCallbackTransform&>(*unk18));
        clear_target(this);

        if (unk40)
        {
            unk40->release();
            unk40 = 0;
        }

        if (unk20)
        {
            unk20->destroy();
            unk20 = 0;
        }

        for (s32 i = 0; i < 2; i++)
        {
            if (unk2c[i])
            {
                unk2c[i]->destroy();
                unk2c[i] = 0;
            }

            if (unk34[i])
            {
                unk34[i]->destroy();
                unk34[i] = 0;
            }
        }
    }

    if (!g_field_context_ref->context->state_flags.menu_open && !unk4d_0)
    {
        unk4d_0 = 1;
        lib_queue_display_object(g_field_runtime, unk18);
        void* data = g_field_context_ref->context->archives->find_entry_data(0x535953, 0, 0);

        if (data)
        {
            unk3c = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 127) & ~127));
            unk20 = new (0) LibTextWidget;

            if (unk20 && unk20->init_resource_rectangle(16.0f, 56.0f, 352.0f, 48.0f, unk3c, 1, 0))
            {
                lib_container_attach_widget(unk18, unk20);
                create_widgets();
            }
        }
    }

    if (g_field_context_ref->context->state_flags.menu_open)
    {
        return;
    }

    if ((pressed_buttons(g_field_context_ref->settings_record->cancel_button)) && !g_field_context_ref->context->script->event_active)
    {
        resident_sound_play(g_sound, 2, 0, 0, 127, 64, 0);
        g_field_context_ref->context->action_prompt_active = 0;
        finish_action(this);
        return;
    }

    if (g_field_context_ref->context->state_flags.battle_starting || g_field_context_ref->context->transition_active ||
        (g_field_context_ref->context->is_suspended && !g_field_context_ref->context->state_flags.restore_active))
    {
        finish_action(this);
        return;
    }

    FieldPlayerActor* player = static_cast<FieldPlayerActor*>(g_field_context_ref->context->player);

    if (unk4c)
    {
        switch (unk4c)
        {
        case 1:
            if ((unk44 -= field_frame_ticks()) <= 0.0f)
            {
                if (unk40)
                {
                    unk40->release();
                    unk40 = 0;
                }

                unk14->start_motion_mode4();
                const FieldVec4A* white = &FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f);
                set_scale(unk14, *white);
                unk14->apply_blend_mode(0);
                unk14 = 0;
                unk4c = 2;
                unk44 = 40.0f;

                if (!unk4d_3)
                {
                    FieldClass155D20* effect = new (0) FieldClass155D20;
                    static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(effect, -1);
                }
            }

            break;

        case 2:
            if (unk4d_3)
            {
                unk44 = 0.0f;
            }
            else
            {
                unk44 -= field_frame_ticks();
            }

            if (unk44 <= 0.0f)
            {
                FieldStartAnimationCommand* command = new FieldStartAnimationCommand(player->motion_set | 0x310000, 1, 3.0f, 0.0f, -1.0f, 0.0f, 0);
                player->idle_commands->append_node(command, -1);
                start_queued_commands(static_cast<FieldIdleCommandList*>(player->idle_commands), 0);
                unk4c = 3;
                unk44 = 15.0f;
            }

            break;

        case 3:
            if ((unk44 -= field_frame_ticks()) <= 0.0f)
            {
                if (!unk4d_3)
                {
                    g_field_context_ref->context->script->event_active = 0;
                }

                unk4c = 0;
                unk4d_3 = 0;
            }

            break;
        }

        return;
    }

    if (g_field_context_ref->context->script->event_active)
    {
        if (!unk4d_7)
        {
            unk18->unkab = 0;

            drop_target(this);

            if (unk40)
            {
                unk40->release();
                unk40 = 0;
            }

            unk4d_7 = 1;
        }

        return;
    }

    if (unk4d_7)
    {
        set_visible(unk18, 1);
        unk4d_3 = 0;
        unk4d_7 = 0;
    }

    if (unk48 > 0.0f)
    {
        unk48 -= g_frame_ticks;
        return;
    }

    if (reinterpret_cast<FieldInputState*>(g_field_context_ref->context->input)->button_masks[4] & 1)
    {
        FieldDelayedObject* transition = new (0) FieldDelayedObject;

        if (start_timed_transition(transition, 0, 0, 0, 50.0f))
        {
            g_update_list->append_node(transition, -1);
        }

        return;
    }

    if (has_unk204_bits(player, 0x200))
    {
        return;
    }

    ItemCreationCategoryRecord* item_499 = &static_cast<ResidentObject1B64F8*>(g_game_state)->item_types[499];
    ItemCreationCategoryRecord* item_498 = &static_cast<ResidentObject1B64F8*>(g_game_state)->item_types[498];
    FieldObjectManager* head = static_cast<FieldObjectManager*>(g_field_context_ref->context->object_manager);
    ResidentContextScript* state = g_field_context_ref->context->script;
    FieldVec4A position = player->position;
    float height = player->height;
    FieldNamedActor* actor = reinterpret_cast<FieldNamedActor*>(head);
    FieldNamedActor* best;
    LibTransform* transform = static_cast<LibTransform*>(player->transform);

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

        if (field_is_list_head(head, actor))
        {
            break;
        }

        u32 flags = actor->type_flags;

        if (!(flags & 0x800))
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

        if (!unk4d_6)
        {
            bool usable = false;

            if (func_00217600(state, 0x810) && item_499->inventory_count > 0 && takes_item_499(actor))
            {
                usable = true;
            }

            if (func_00217600(state, 0x80F) && item_498->inventory_count > 0 && takes_item_498(actor))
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

        low -= FieldVec4B(150.0f, 150.0f, 150.0f, 150.0f);
        high += FieldVec4B(150.0f, 150.0f, 150.0f, 150.0f);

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

        FieldVec4B sphere = actor->func_0024BFE0();
        FieldVec4B offset = reinterpret_cast<const FieldVec4B&>(center) - sphere;
        float distance = field_length(offset) - sphere.w;

        if (!(distance <= 150.0f))
        {
            continue;
        }

        sphere.set(*actor->get_position());
        sphere.w = 1.0f;
        func_00433730(&matrix, &sphere, &sphere);
        float angle = func_00142148(sphere.x, sphere.z);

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

        if (unk40)
        {
            unk40->release();
            unk40 = 0;
        }
    }
    else
    {
        FieldNamedActor* target = unk14;

        if (target != best)
        {
            if (target)
            {
                unmark_actor(target);
            }

            best->unk590_2 = 0;

            u8 flags = best->unk590_0 | best->unk590_1;

            if (!flags)
            {
                best->unk590_3 = 1;
            }

            if (unk40)
            {
                unk40->release();
                unk40 = 0;
            }

            unk40 = new (0) FieldClass1504C0;
            unk40->unkc4_5 = 1;
            unk40->unkc4_1 = 1;
            unk40->bind_shape_data(actor_shapes(best), *reinterpret_cast<FieldShapeData10**>(
                                                         static_cast<FieldShapedObject*>(g_field_context_ref->context->loader->current_object)->shape_channel));
            static_cast<LibUpdateList&>(*static_cast<FieldTransformList*>(g_field_context_ref->context->transform_list)).append_node(unk40, -1);
        }

        unk14 = best;
    }

    bool usable = false;

    if (unk4d_6 || (!unk4d_6 && func_00217600(state, 0x80F) && item_498->inventory_count > 0) || (func_00217600(state, 0x810) && item_499->inventory_count > 0))
    {
        usable = true;
    }

    if ((pressed_buttons(g_field_context_ref->settings_record->action_button)) && unk14 && usable)
    {
        unk4c = 1;
        unk44 = 20.0f;
        g_field_context_ref->context->script->event_active = 1;
        FieldPlayerActor* user = static_cast<FieldPlayerActor*>(g_field_context_ref->context->player);
        FieldStartAnimationCommand* command = new FieldStartAnimationCommand(user->motion_set | 0x2F0000, 1, 2.0f, 0.0f, -1.0f, 10.0f, 0);
        user->idle_commands->append_node(command, -1);
        command = new FieldStartAnimationCommand(user->motion_set | 0x300000, 0x100, 1.5f, 0.0f, -1.0f, 0.0f, 0);
        user->idle_commands->append_node(command, -1);
        start_queued_commands(static_cast<FieldIdleCommandList*>(user->idle_commands), 0);
        ResidentContextScript* items = g_field_context_ref->context->script;

        if (!func_00217600(items, 0x4E9))
        {
            if (item_499->inventory_count > 0 && takes_item_499(unk14))
            {
                show_number(unk34[0], reinterpret_cast<FieldScriptCommandState*>(items)->game_flag_command(500, -1));
            }

            if (item_498->inventory_count > 0 && takes_item_498(unk14))
            {
                show_number(unk34[1], reinterpret_cast<FieldScriptCommandState*>(items)->game_flag_command(499, -1));
            }
        }
    }
}
#pragma pop

s32 FieldGatedObject448::func_001ECF10() const
{
    if (!unk80 || !unk448 || unk8c_5)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief Detach and queue the object once, request detachment of its container, and clear the current instance.
 */
void FieldActionPrompt::release()
{
    if (!unk4d_1)
    {
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);

        if (unk18)
        {
            static_cast<LibCallbackTransform&>(*unk18).destroy();
            unk18 = 0;
        }

        unk4d_1 = 1;
        D_001B6428 = 0;
    }
}

FieldActionPrompt::~FieldActionPrompt()
{
    if (unk3c != -1)
    {
        lib_release_resource_slot(g_field_runtime, unk3c);
    }

    if (unk40)
    {
        unk40->release();
        unk40 = 0;
    }

    FieldNamedActor* target = unk14;

    if (target)
    {
        u8 flags = target->unk590_0 | target->unk590_1;

        if (!flags)
        {
            FieldVec4A scale(1.0f, 1.0f, 1.0f, 1.0f);
            reinterpret_cast<FieldObject24B6B0*>(target)->func_00249880(&scale);
            target->unk590_2 = 0;
        }

        target->unk590_3 = 0;
    }

    g_field_context_ref->context->item_panel->action_prompt = 0;
}

/**
 * @brief Configure the active HUD widgets from the resident flags and resources.
 */
void FieldActionPrompt::create_widgets()
{
    unk4d_6 = 0;
    unk4d_4 = 0;
    unk4d_5 = 0;
    ResidentContextScript* state = g_field_context_ref->context->script;
    ResidentHudSection1B4* section = (ResidentHudSection1B4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);

    if (func_00217600(state, 0x4E9))
    {
        unk4d_6 = 1;
    }
    else
    {
        if (func_00217600(state, 0x810))
        {
            unk4d_4 = 1;
        }

        if (func_00217600(state, 0x80F))
        {
            unk4d_5 = 1;
        }
    }

    for (s32 index = 0; index < 2; index++)
    {
        if (unk24[index])
        {
            unk24[index]->unk3d = 0;
        }

        if (unk2c[index])
        {
            unk2c[index]->unk3d = 0;
        }

        if (unk34[index])
        {
            unk34[index]->unk3d = 0;
        }
    }

    LibWidget* first_panel = unk24[0];
    first_panel->unk18.unk00 = 0.0f;
    first_panel->needs_redraw = 1;
    unk24[0]->unk3d = 1;

    if (!unk2c[0])
    {
        unk2c[0] = new(0) LibTextWidget;
    }

    if (!unk34[0])
    {
        unk34[0] = new(0) LibObject174F20;
    }

    if (!func_00217600(state, 0x4E9))
    {
        ItemCreationCategoryRecord* resource = &((ResidentObject1B64F8*)g_game_state)->item_types[499];
        float offset = 0.0f;

        if (func_00217600(state, 0x810))
        {
            LibUiRect16* position = &unk24[0]->unk18;

            if (unk2c[0])
            {
                if (lib_text_init_resource_rectangle(unk2c[0], unk3c, 0x20, 0, 16.0f + position->unk00, 8.0f + position->unk04, 352.0f, 48.0f))
                {
                    LibDrawWidget* widget = unk2c[0];
                    widget->draw_scale = 0.8f;
                    widget->needs_redraw = 1;
                    unk2c[0]->unk3d = 1;
                }

                lib_container_attach_widget(unk18, unk2c[0]);
            }

            if (unk34[0])
            {
                lib_numeric_widget_init_rectangle(unk34[0], resource->inventory_count, 0, 0, 92.0f + position->unk00, 8.0f + position->unk04, 0.0f, 0.0f);
                LibDrawWidget* widget = unk34[0];
                widget->horizontal_align = 0;
                widget->needs_redraw = 1;
                unk34[0]->unk3d = 1;
                lib_container_attach_widget(unk18, unk34[0]);
            }

            offset += 124.0f;
        }
        else
        {
            unk24[0]->unk3d = 0;
        }

        ItemCreationCategoryRecord* second_resource = &((ResidentObject1B64F8*)g_game_state)->item_types[498];

        if (func_00217600(state, 0x80F))
        {
            LibWidget* second_panel = unk24[1];
            second_panel->unk18.unk00 = offset;
            second_panel->needs_redraw = 1;
            unk24[1]->unk3d = 1;
            LibUiRect16* position = &unk24[1]->unk18;

            if (!unk2c[1])
            {
                unk2c[1] = new(0) LibTextWidget;
            }

            if (unk2c[1])
            {
                if (lib_text_init_resource_rectangle(unk2c[1], unk3c, 0x21, 0, 16.0f + position->unk00, 8.0f + position->unk04, 352.0f, 48.0f))
                {
                    LibDrawWidget* widget = unk2c[1];
                    widget->draw_scale = 0.9f;
                    widget->needs_redraw = 1;
                    unk2c[1]->unk3d = 1;
                }

                lib_container_attach_widget(unk18, unk2c[1]);
            }

            if (!unk34[1])
            {
                unk34[1] = new(0) LibObject174F20;
            }

            if (unk34[1])
            {
                lib_numeric_widget_init_rectangle(unk34[1], second_resource->inventory_count, 0, 0, 80.0f + position->unk00, 8.0f + position->unk04, 0.0f, 0.0f);
                LibDrawWidget* widget = unk34[1];
                widget->horizontal_align = 0;
                widget->needs_redraw = 1;
                unk34[1]->unk3d = 1;
                lib_container_attach_widget(unk18, unk34[1]);
            }
        }
        else
        {
            unk24[1]->unk3d = 0;
        }
    }
    else
    {
        LibWidget* special_panel = unk24[0];
        special_panel->unk18.unk08 = 264.0f;
        special_panel->needs_redraw = 1;
        LibUiRect16* position = &unk24[0]->unk18;

        if (unk2c[0])
        {
            if (lib_text_init_resource_rectangle(unk2c[0], unk3c, 0x22, 0, 16.0f + position->unk00, 8.0f + position->unk04, 352.0f, 48.0f))
            {
                LibDrawWidget* widget = unk2c[0];
                widget->draw_scale = 0.8f;
                widget->needs_redraw = 1;
                unk2c[0]->unk3d = 1;
            }

            lib_container_attach_widget(unk18, unk2c[0]);
        }

        if (unk34[0])
        {
            lib_numeric_widget_init_rectangle(unk34[0], section->unk1b0, 0, 0, 208.0f + position->unk00, 8.0f + position->unk04, 0.0f, 0.0f);
            LibDrawWidget* widget = unk34[0];
            widget->horizontal_align = 0;
            widget->needs_redraw = 1;
            unk34[0]->unk3d = 1;
            lib_container_attach_widget(unk18, unk34[0]);
        }
    }
}

extern u8 g_default_bounding_sphere[];

// FieldActionPrompt constructor; needs recovered classes and global state.
/** @brief Initialize the field interface and attach its container and widgets. */
FieldActionPrompt::FieldActionPrompt()
{
    unk14 = 0;
    unk40 = 0;
    unk4c = 0;
    unk3c = -1;
    unk4d_0 = 1;
    unk4d_1 = 0;
    unk4d_2 = 0;
    unk4d_3 = 0;
    unk4d_4 = 0;
    unk4d_5 = 0;
    unk4d_6 = 0;
    unk4d_7 = 0;
    unk48 = 1.0f;

    for (s32 i = 0; i < 2; i++)
    {
        unk24[i] = 0;
        unk2c[i] = 0;
        unk34[i] = 0;
    }

    g_field_context_ref->context->item_panel->action_prompt = this;
    g_field_context_ref->context->action_prompt_active = 1;
    unk18 = new (0) LibContainer(24.0f, 368.0f, 0.0f);

    if (!unk18)
    {
        return;
    }

    lib_queue_display_object(g_field_runtime, unk18);
    unk1c = new(0) LibPanel;

    if (!unk1c)
    {
        return;
    }

    if (!lib_panel_init_rectangle(unk1c, 0, 0.0f, 52.0f, 528.0f, 48.0f, 88.0f))
    {
        return;
    }

    unk1c->unk3d = 1;
    lib_container_attach_widget(unk18, unk1c);

    for (s32 i = 0; i < 2; i++)
    {
        unk24[i] = new(0) LibPanel;

        if (unk24[i])
        {
            if (lib_panel_init_rectangle(unk24[i], 0, 0.0f, 20.0f, i == 0 ? 132.0f : 120.0f, 40.0f, 88.0f))
            {
                unk24[i]->unk3d = 0;
            }

            lib_container_attach_widget(unk18, unk24[i]);
        }
    }

    void* data = g_field_context_ref->context->archives->find_entry_data(0x535953, 0, 0);

    if (data)
    {
        unk3c = lib_load_resource_slot(g_field_runtime, (void*)(((u32)data + 127) & ~127));
        unk20 = new(0) LibTextWidget;

        if (unk20 && lib_text_init_resource_rectangle(unk20, unk3c, 1, 0, 16.0f, 56.0f, 352.0f, 48.0f))
        {
            lib_container_attach_widget(unk18, unk20);
            create_widgets();
        }
    }

    if (D_001B6428)
    {
        D_001B6428->release();
    }

    D_001B6428 = this;
}

// TODO: This copy inlines its whole base chain down to LibLink, one level more than the unit's inline level.
#pragma push
#pragma inline_depth(7)
/** @brief Destroy the transform and callback interface. */
LibCallbackTransform::~LibCallbackTransform()
{
}
#pragma pop

/** @brief Destroy the list receiver. */
LibListReceiver::~LibListReceiver()
{
}

void FieldVectorState50::copy_translation(const FieldQword* input)
{
    transform_dirty = 1;
    unk20.packed = *input;
}

void FieldVectorState50::set_translation(float x, float y, float z)
{
    transform_dirty = 1;
    unk20.floats[0] = x;
    unk20.floats[1] = y;
    unk20.floats[2] = z;
    unk20.floats[3] = 1.0f;
}

void FieldVectorState50::set_orientation_components(float x, float y, float z, float w)
{
    transform_dirty = 1;
    unk30.floats[0] = x;
    unk30.floats[1] = y;
    unk30.floats[2] = z;
    unk30.floats[3] = w;
}

void FieldVectorState50::copy_orientation(const FieldQword* input)
{
    transform_dirty = 1;
    unk30.packed = *input;
}

void FieldVectorState50::convert_rotation(const float* input)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(unk30.floats), input);
}

void FieldVectorState50::set_rotation_vector(const float* input)
{
    transform_dirty = 1;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(unk30.floats), input);
}

void FieldVectorState50::set_rotation(float x, float y, float z)
{
    float value[4];
    transform_dirty = 1;
    value[0] = x;
    value[1] = y;
    value[2] = z;
    value[3] = 1.0f;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(unk30.floats), value);
}

void FieldVectorState50::copy_scale(const FieldQword* input)
{
    transform_dirty = 1;
    unk40.packed = *input;
}

void FieldVectorState50::set_scale(float x, float y, float z)
{
    transform_dirty = 1;
    unk40.floats[0] = x;
    unk40.floats[1] = y;
    unk40.floats[2] = z;
}

/** @brief Clear the inherited transform mask and detach the object. */
FieldClass1503A0::~FieldClass1503A0()
{
}

void FieldByteState60::set_default_draw_bucket()
{
    unk60 = 0;
}

void func_001EE160(void* object)
{
}

s32 func_001EE170(void* object)
{
    return 0;
}

bool func_001EE180(void* object, float value)
{
    return value < 0.0f;
}

void* func_001EE1A0()
{
    return g_default_bounding_sphere;
}

void func_001EE1B0(void* object)
{
}

s32 func_001EE1C0(void* object)
{
    return 0;
}

void func_001EE1D0(void* object)
{
}

void FieldVectorState50::func_001EE210(const FieldQword* input)
{
    unk20.packed = *input;
}

void FieldVectorState50::func_001EE220(const FieldQword* input)
{
    unk20.packed = *input;
}

void FieldFloat4At20::func_001EE230(float x, float y, float z)
{
    unk20[0] = x;
    unk20[1] = y;
    unk20[2] = z;
    unk20[3] = 1.0f;
}

void FieldClass150490::add_gs_registers(ResidentPacket* packet)
{
}
