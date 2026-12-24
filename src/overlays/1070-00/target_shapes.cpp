#include "include_asm.h"
#include "clamp.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00213F40.h"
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
#include "overlays/1067-00/buffer_slots.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"
#include "overlays/1070-00/debug_build.h"

extern const char D_334B10[];
extern void* D_001B6620;

void func_121E80(void* owner, void* object);

/**
 * @brief Detach the receiver, then process it with the shared owner.
 * @param object Receiver passed to both helpers.
 */
void func_0021CDB0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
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
            FieldActionPrompt* object = new (1084, D_334B10) FieldActionPrompt;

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_0021D3A0);

void* func_0021D710(void* object)
{
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_0021D720);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_0021E750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_0021E880);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_0021E9C0);

FieldTraversalRecord* func_0021EC30(FieldTraversalRecord* record)
{
    return record + 1;
}

s32 func_0021EC40(const FieldTraversalRecord* record)
{
    return (record->unk0a & 0x20) != 0;
}

FieldTraversalRecord* func_0021EC50(const FieldTraversalRecord* record)
{
    return record->children;
}

s16 func_0021EC60(const FieldTraversalRecord* record)
{
    return record->unk0e;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_0021EC70);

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

/**
 * @brief Detach the receiver, then process it through the shared owner.
 * @param object Receiver to detach and process.
 */
void func_0021EEE0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_0021EF10(FieldValueOwner34* object, s32 value)
{
    FieldValueState100* target = object->unk34;

    if (target != 0)
    {
        target->unk100 = value;
        target->unk40 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_0021EF30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_002207D0);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_00220A70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/target_shapes", func_00221110);
