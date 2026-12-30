#include "include_asm.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/grid_emitter.h"
#include "main/resident_data.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/menu_resources.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "vu0.h"
#include "overlays/1067-00/script_windows.h"
#include "overlays/1067-00/field_settings.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/moving_widget_inlines.h"
#include "overlays/lib/widget_aggregate_inlines.h"
#include "overlays/lib/message_window_inlines.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/marker_widget_inlines.h"
#include "overlays/lib/selection_box_inlines.h"
#include "overlays/lib/movement_widget_inlines.h"
#include "overlays/lib/string_label_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/lib/save_data.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/screen_transitions.h"
#include "ee.h"
#include "overlays/lib/image_capture.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/color_fade.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/script_party_commands.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/status_damage.h"
#include "main/utility.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_shapes.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/model.h"
#include "main/sound.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/named_actor_inlines.h"
#include "overlays/lib/depth_of_field.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/script_inventor_commands.h"
#include "overlays/1067-00/named_actor.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/movie_player.h"
#include "overlays/1067-00/transform_list.h"
#include "overlays/1070-00/debug_build.h"
#include "overlays/1070-00/debug_lines.h"
#include "types.h"

extern const char g_sce_event_cpp_name[];

/** Sine and cosine of one of the directions a ring is drawn through. */
struct FieldRingDirection
{
    float sine;
    float cosine;
};

extern const FieldRingDirection D_00327680[9];

/** @brief Subtract position components while preserving the left vector's fourth component. */
static inline FieldVec4A field_difference(const FieldVec4B& left, const FieldVec4B& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    value.x -= right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/** @brief Subtract the position components of vectors with different value representations. */
static inline FieldVec4A field_difference(const FieldVec4B& left, const FieldVec4A& right)
{
    FieldVec4A value;
    *(unsigned __int128*)&value = *(const unsigned __int128*)&left;
    float x = value.x;
    value.x = x - right.x;
    value.y -= right.y;
    value.z -= right.z;
    return value;
}

/** @brief Test vertical overlap and the expanded bounds of a transformed rectangle. */
static inline bool field_inside_geometry(FieldRectShapeBase* object, const FieldVec4B* input, float tolerance)
{
    float center_y = object->centre.y;
    float y = input->y;

    if (center_y < y - tolerance || center_y - object->height > y)
    {
        return false;
    }

    FieldVec4B transformed;
    transformed = field_difference(*input, object->centre);
    transformed.w = 1.0f;
    lib_transform_vector(&object->frame_matrix, &transformed, &transformed);
    float diameter = 2.0f * input->w;
    float bound_x = (object->width + diameter) / 2.0f;
    float bound_z = (object->depth + diameter) / 2.0f;
    float z;

    if (transformed.x < -bound_x || !(transformed.x < bound_x) ||
        (z = transformed.z) < -bound_z || !(z < bound_z))
    {
        return false;
    }
    else
    {
        return true;
    }
}

inline FieldGsRegisterTransform::~FieldGsRegisterTransform()
{
}

/** @brief Detach the outline and add it to the resident release queue. */
void FieldRectOutline::release()
{
    detach_owner();
    resident_enqueue_object(g_resident_release_queues, this);
}

/**
 * @brief Append a line between two points, unless either one is off the screen.
 * @param packet Packet to append to.
 * @param from First point.
 * @param to Second point.
 */
void FieldRectOutline::draw_line(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to)
{
    LibVector4 start;
    LibVector4 end;
    vu0_start_microprogram_vf5(from);
    vu0_wait_microprogram();
    vu0_read_vf6(&start);
    vu0_start_microprogram_vf5(to);

    if (start.x < 1728.0f || start.x > 2368.0f || start.y < 1728.0f || start.y > 2368.0f || start.z < 0.0f)
    {
        return;
    }

    vu0_wait_microprogram();
    vu0_read_vf6(&end);

    if (end.x < 1728.0f || end.x > 2368.0f || end.y < 1728.0f || end.y > 2368.0f || end.z < 0.0f)
    {
        return;
    }

    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

    if (!cursor)
    {
        debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_PACKET_MEMORY, 3, reinterpret_cast<u32>(this));
        return;
    }

    *cursor++ = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    *cursor = 0;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_RGBAQ;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register1 = GIF_REGISTER_XYZ2;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register2 = GIF_REGISTER_XYZ2;
    reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register3 = GIF_REGISTER_NOP;
    cursor++;
    *reinterpret_cast<u32*>(cursor) = color;
    cursor++;
    *cursor++ = (s64)(s32)(16.0f * start.x) | ((s64)(s32)(16.0f * start.y) << 16) | ((s64)(s32)start.z << 32);
    *cursor++ = (s64)(s32)(16.0f * end.x) | ((s64)(s32)(16.0f * end.y) << 16) | ((s64)(s32)end.z << 32);
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
}

/**
 * @brief Draw the box's edges while the debug option for it is on.
 * @param packet Packet to append to.
 */
void FieldRectOutline::add_gs_registers(ResidentPacket* packet)
{
    if (!(shape_line_options() & 0x800))
    {
        return;
    }

    resident_packet_set_prim(packet, 0x201);
    s32 i;
    const FieldVec4B* centre = &shape->centre;

    for (i = 0; i < 4; i++)
    {
        FieldVec4B from;
        FieldVec4B to;
        from = FieldVec4A(corners[i].x, centre->y, corners[i].z, 1.0f);
        to = FieldVec4A(corners[i + 1].x, centre->y, corners[i + 1].z, 1.0f);
        draw_line(packet, &from, &to);
        from = FieldVec4A(corners[i].x, centre->y - shape->height, corners[i].z, 1.0f);
        to = FieldVec4A(corners[i + 1].x, centre->y - shape->height, corners[i + 1].z, 1.0f);
        draw_line(packet, &from, &to);
        from = FieldVec4A(corners[i].x, centre->y, corners[i].z, 1.0f);
        to = FieldVec4A(corners[i].x, centre->y - shape->height, corners[i].z, 1.0f);
        draw_line(packet, &from, &to);
    }
}

/** @brief Work out the corners from the box's size and rotation, and pick the colour. */
void FieldRectOutline::update_corners()
{
    float cosine = lib_cosine(0.5f * shape->angle);
    FieldVec4B quaternion(0.0f, lib_sine(0.5f * shape->angle), 0.0f, cosine);
    lib_normalize_quaternion(&quaternion);
    LibMatrix44Value rotation = lib_quaternion_to_matrix(quaternion);
    float half_width = shape->width / 2.0f;
    float half_depth = shape->depth / 2.0f;
    FieldVec4B points[4];
    points[0] = FieldVec4A(-half_width, 0.0f, -half_depth, 1.0f);
    points[1] = FieldVec4A(half_width, 0.0f, -half_depth, 1.0f);
    points[2] = FieldVec4A(half_width, 0.0f, half_depth, 1.0f);
    points[3] = FieldVec4A(-half_width, 0.0f, half_depth, 1.0f);
    const FieldVec4B* centre = &shape->centre;

    for (s32 i = 0; i < 4; i++)
    {
        points[i] = lib_multiply_matrix_vector(rotation, reinterpret_cast<const FieldVec4A&>(points[i]));
        corners[i].x = centre->x + points[i].x;
        corners[i].z = centre->z + points[i].z;
    }

    corners[4].x = corners[0].x;
    corners[4].z = corners[0].z;
    color = (shape->shape_kind & EVENT_SHAPE_CONDITIONAL) ? 0xFF008000 : 0xFF0040E0;
}

/**
 * @brief Append the top and bottom rings and dashed lines between them.
 * @param packet Packet to append to.
 * @param centre Centre of the bottom ring.
 * @param radius Radius of the rings.
 * @param height Height of the cylinder.
 */
void FieldCylinderOutline::draw_cylinder(ResidentPacket* packet, const FieldVec4B* centre, float radius, float height)
{
    resident_packet_set_prim(packet, 0x201);
    FieldVec4B from(0.0f, 0.0f, 0.0f, 1.0f);
    FieldVec4B to(centre->x + radius, 0.0f, centre->z, 1.0f);

    for (s32 i = 0; i < 8; i++)
    {
        FieldVec4B bottom(0.0f, 0.0f, 0.0f, 1.0f);
        FieldVec4B top(0.0f, 0.0f, 0.0f, 1.0f);
        from = to;
        from.y = centre->y;
        bottom = from;
        to.x = centre->x + radius * D_00327680[i + 1].cosine;
        to.y = centre->y;
        to.z = centre->z + radius * D_00327680[i + 1].sine;

        for (s32 ring = 0; ring < 2; ring++)
        {
            if (ring == 1)
            {
                from.y -= height;
                to.y -= height;
                top = from;
            }

            LibVector4 start;
            LibVector4 end;
            vu0_start_microprogram_vf5(&from);
            vu0_wait_microprogram();
            vu0_read_vf6(&start);
            vu0_start_microprogram_vf5(&to);

            if (start.x < 1728.0f || start.x > 2368.0f || start.y < 1728.0f || start.y > 2368.0f || start.z < 0.0f)
            {
                continue;
            }

            vu0_wait_microprogram();
            vu0_read_vf6(&end);

            if (end.x < 1728.0f || end.x > 2368.0f || end.y < 1728.0f || end.y > 2368.0f || end.z < 0.0f)
            {
                continue;
            }

            u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

            if (!cursor)
            {
                debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_PACKET_MEMORY, 3, reinterpret_cast<u32>(this));
                return;
            }

            *cursor++ = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_RGBAQ;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register1 = GIF_REGISTER_XYZ2;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register2 = GIF_REGISTER_XYZ2;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register3 = GIF_REGISTER_NOP;
            cursor++;
            *reinterpret_cast<u32*>(cursor) = color;
            cursor++;
            *cursor++ = (s64)(s32)(16.0f * start.x) | ((s64)(s32)(16.0f * start.y) << 16) | ((s64)(s32)start.z << 32);
            *cursor++ = (s64)(s32)(16.0f * end.x) | ((s64)(s32)(16.0f * end.y) << 16) | ((s64)(s32)end.z << 32);
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        }

        for (s32 step = 0; step < 8; step++)
        {
            LibVector4 start;
            LibVector4 end;
            FieldVec4B point(0.0f, 0.0f, 0.0f, 1.0f);
            float ratio = step / 8.0f;
            point.x = bottom.x + ratio * (top.x - bottom.x);
            point.y = bottom.y + ratio * (top.y - bottom.y);
            point.z = bottom.z + ratio * (top.z - bottom.z);
            vu0_start_microprogram_vf5(&point);
            ratio = (1.0f + step) / 8.0f;
            point.x = bottom.x + ratio * (top.x - bottom.x);
            point.y = bottom.y + ratio * (top.y - bottom.y);
            point.z = bottom.z + ratio * (top.z - bottom.z);
            vu0_wait_microprogram();
            vu0_read_vf6(&start);
            vu0_start_microprogram_vf5(&point);

            if (start.x < 1728.0f || start.x > 2368.0f || start.y < 1728.0f || start.y > 2368.0f || start.z < 0.0f)
            {
                continue;
            }

            vu0_wait_microprogram();
            vu0_read_vf6(&end);

            if (end.x < 1728.0f || end.x > 2368.0f || end.y < 1728.0f || end.y > 2368.0f || end.z < 0.0f)
            {
                continue;
            }

            u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

            if (!cursor)
            {
                debug_warn(g_field_context_ref->context->debug_state, FIELD_WARNING_NO_PACKET_MEMORY, 3, reinterpret_cast<u32>(this));
                return;
            }

            *cursor++ = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
            *cursor = 0;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register0 = GIF_REGISTER_RGBAQ;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register1 = GIF_REGISTER_XYZ2;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register2 = GIF_REGISTER_XYZ2;
            reinterpret_cast<GsGifTag*>(cursor - 1)->fields.register3 = GIF_REGISTER_NOP;
            cursor++;
            *reinterpret_cast<u32*>(cursor) = color;
            cursor++;
            *cursor++ = (s64)(s32)(16.0f * start.x) | ((s64)(s32)(16.0f * start.y) << 16) | ((s64)(s32)start.z << 32);
            *cursor++ = (s64)(s32)(16.0f * end.x) | ((s64)(s32)(16.0f * end.y) << 16) | ((s64)(s32)end.z << 32);
            resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
        }
    }
}

/**
 * @brief Draw the cylinder's edges while the debug option for it is on.
 * @param packet Packet to append to.
 */
void FieldCylinderOutline::add_gs_registers(ResidentPacket* packet)
{
    if (shape_line_options() & 0x800)
    {
        draw_cylinder(packet, &shape->centre, shape->radius, shape->height);
    }
}

/**
 * @brief Test the shape condition and its expanded rectangular bounds.
 * @param object Conditional rectangular shape.
 * @param input Position and radius to test.
 * @param mask Buttons pressed.
 * @param direction Direction used by the angle condition.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the condition and geometry tests succeed.
 */
bool test_rect_bounds(FieldMaskedRectShape* object, const FieldVec4B* input, u32 mask, float direction, float tolerance)
{
    if (test_angular_interval(&object->condition, mask, input, &object->centre, direction))
    {
        return field_inside_geometry(object, input, tolerance);
    }

    return false;
}

/**
 * @brief Initialize the fields shared by the shape families.
 * @param object Shape to initialize.
 * @param owner Associated owner.
 * @param position Shape position.
 * @param height Vertical extent.
 * @param arg Argument packed into the event the shape sends.
 * @param offset Script offset of the event.
 * @param kind Shape family mask.
 */
static inline void field_initialize_shape(FieldEventShape* object, void* owner, FieldVec4A position, float height, u32 arg, u32 offset, u8 kind)
{
    object->owner_key = owner;
    object->centre = position;
    object->height = height;
    object->shape_kind = kind;
    object->event_arg = arg;
    object->script_offset = offset;
}

FieldMaskedRectShape::FieldMaskedRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, FieldVec4A angles, u32 arg, u32 offset, u32 mask,
                                           u8 flags)
{
    field_initialize_shape(this, owner, position, dimensions.z, arg, offset, EVENT_SHAPE_RECT | EVENT_SHAPE_CONDITIONAL);
    width = dimensions.x;
    depth = dimensions.y;
    angle = dimensions.w;
    condition.facing = angles.x;
    condition.facing_range = angles.y;
    condition.buttons = mask;
    condition.flags = flags;
    float cosine = lib_cosine(0.5f * angle);
    FieldVec4B quaternion(0.0f, -lib_sine(0.5f * angle), 0.0f, cosine);
    lib_normalize_quaternion(&quaternion);
    frame_matrix = lib_quaternion_to_matrix(quaternion);
    update_outline();
}

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Rectangular shape supplying the flags.
 * @param kind Actor kind (0 player, 1 character, 2 enemy); other kinds are always accepted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldScriptRectShape* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->triggers & EVENT_TRIGGER_PLAYER))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->triggers & EVENT_TRIGGER_CHARACTER))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->triggers & EVENT_TRIGGER_ENEMY))
        {
            return false;
        }

        break;
    }

    return true;
}

/**
 * @brief Test the selected shape flag and its expanded rectangular bounds.
 * @param input Position and radius to test.
 * @param kind Actor kind (0 player, 1 character, 2 enemy).
 * @param tolerance Vertical overlap allowance.
 * @return Whether the flag and geometry tests succeed.
 */
bool FieldScriptRectShape::test_rect_shape(const FieldVec4B* input, u8 kind, float tolerance)
{
    if (field_shape_accepts_kind(this, kind))
    {
        return field_inside_geometry(this, input, tolerance);
    }

    return false;
}

/** @brief Initialize the rectangular shape and its optional script condition. */
FieldScriptRectShape::FieldScriptRectShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 arg, u32 offset)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.z, arg, offset, EVENT_SHAPE_RECT);
    skip_preload = 0;
    script_flags = 0;

    if (mode & EVENT_TRIGGER_SCRIPT_POSITION)
    {
        mode = (mode & ~(EVENT_TRIGGER_CHARACTER | EVENT_TRIGGER_ENEMY)) | EVENT_TRIGGER_ONCE | EVENT_TRIGGER_PLAYER;
        u32 packed;

        if (!find_script_coordinates(g_field_context_ref->context->script, offset, &script_position.x, &destination_map, &packed))
        {
            debug_report_error(500, g_sce_event_cpp_name, 0xA034, 0, 0, 0, 0);
        }

        script_flags = packed;
        skip_preload = (packed & 0xFF000000) != 0;
    }

    triggers = mode;
    width = dimensions.x;
    depth = dimensions.y;
    angle = dimensions.w;
    float cosine = lib_cosine(0.5f * angle);
    FieldVec4B quaternion(0.0f, -lib_sine(0.5f * angle), 0.0f, cosine);
    lib_normalize_quaternion(&quaternion);
    frame_matrix = lib_quaternion_to_matrix(quaternion);
    update_outline();
}

/** @brief Initialize the cylindrical shape and its angular condition. */
FieldMaskedCylinderShape::FieldMaskedCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u32 arg, u32 offset, u32 mask, u8 flags)
{
    field_initialize_shape(this, owner, position, dimensions.y, arg, offset, EVENT_SHAPE_CONDITIONAL);
    radius = dimensions.x;
    condition.buttons = mask;
    condition.flags = flags;
    condition.facing = dimensions.z;
    condition.facing_range = dimensions.w;
    update_outline();
}

/**
 * @brief Test the flag selected by a shape evaluation kind.
 * @param object Cylindrical shape supplying the flags.
 * @param kind Actor kind (0 player, 1 character, 2 enemy); other kinds are always accepted.
 * @return Whether the selected flag allows the evaluation.
 */
static inline bool field_shape_accepts_kind(FieldScriptCylinderShape* object, u8 kind)
{
    switch (kind)
    {
    case 0:
        if (!(object->triggers & EVENT_TRIGGER_PLAYER))
        {
            return false;
        }

        break;
    case 1:
        if (!(object->triggers & EVENT_TRIGGER_CHARACTER))
        {
            return false;
        }

        break;
    case 2:
        if (!(object->triggers & EVENT_TRIGGER_ENEMY))
        {
            return false;
        }

        break;
    }

    return true;
}

/** @brief Test vertical overlap and the radius bound against full xyz distance. */
static inline bool field_inside_cylinder(FieldCylinderShapeBase* object, const FieldVec4B* input, float tolerance)
{
    float center_y = object->centre.y;
    float y = input->y;

    if (center_y < y - tolerance || center_y - object->height > y)
    {
        return false;
    }

    FieldVec4B difference;
    difference = field_difference(object->centre, *input);

    if (field_length_xyz(difference) < object->radius + input->w)
    {
        return true;
    }
    else
    {
        return false;
    }
}

/**
 * @brief Test the selected shape flag, vertical overlap and xyz radius bound.
 * @param input Position and radius to test.
 * @param kind Actor kind (0 player, 1 character, 2 enemy); other kinds are always accepted.
 * @param tolerance Vertical overlap allowance.
 * @return Whether the flag and geometry tests succeed.
 */
bool FieldScriptCylinderShape::test_cylinder_shape(const FieldVec4B* input, u8 kind, float tolerance)
{
    if (field_shape_accepts_kind(this, kind))
    {
        return field_inside_cylinder(this, input, tolerance);
    }

    return false;
}

/** @brief Initialize the cylinder and its optional script condition. */
FieldScriptCylinderShape::FieldScriptCylinderShape(void* owner, FieldVec4A position, FieldVec4A dimensions, u8 flags, u32 arg, u32 offset)
{
    u8 mode = flags;
    field_initialize_shape(this, owner, position, dimensions.y, arg, offset, 0);
    skip_preload = 0;
    script_flags = 0;

    if (mode & EVENT_TRIGGER_SCRIPT_POSITION)
    {
        mode = (mode & ~(EVENT_TRIGGER_CHARACTER | EVENT_TRIGGER_ENEMY)) | EVENT_TRIGGER_ONCE | EVENT_TRIGGER_PLAYER;
        u32 packed;

        if (!find_script_coordinates(g_field_context_ref->context->script, offset, &script_position.x, &destination_map, &packed))
        {
            debug_report_error(500, g_sce_event_cpp_name, 0xA034, 0, 0, 0, 0);
        }

        script_flags = packed;
        skip_preload = (packed & 0xFF000000) != 0;
    }

    triggers = mode;
    radius = dimensions.x;
    update_outline();
}

/**
 * @brief Test a shape condition's buttons and facing range.
 *
 * The condition's low halfword holds button bits; a nonzero high halfword instead selects the configured action (1),
 * walk (2), menu (3) or cancel (4) button.
 * @param condition Buttons and facing range.
 * @param mask Buttons pressed.
 * @param position Position used by relative angle conditions.
 * @param center Center used by relative angle conditions.
 * @param direction Direction in radians.
 * @return One when the condition succeeds, otherwise zero.
 */
s32 test_angular_interval(FieldButtonCondition* condition, u32 mask, const FieldVec4B* position, const FieldVec4B* center,
                             float direction)
{
    u32 bits;

    if ((condition->buttons & 0xFFFF0000) == 0)
    {
        bits = condition->buttons & 0xFFFF;
    }
    else
    {
        switch (condition->buttons >> 16)
        {
        case 1:
            bits = g_field_context_ref->settings_record->confirm_buttons;
            break;
        case 2:
            bits = g_field_context_ref->settings_record->cancel_buttons;
            break;
        case 3:
            bits = g_field_context_ref->settings_record->alternate_buttons;
            break;
        case 4:
            bits = g_field_context_ref->settings_record->extra_buttons;
            break;
        }
    }

    if (!(mask & bits))
    {
        return 0;
    }

    if (condition->flags & CONDITION_FACING_CENTRE)
    {
        float start = direction - condition->facing_range / 2.0f;
        float angle = atan2f(center->z - position->z, center->x - position->x) - HALF_PI;

        for (;;)
        {
            float delta = direction - angle;

            if (ee_abs(delta) <= PI)
            {
                break;
            }

            if (!(delta <= 0.0f))
            {
                angle += TWO_PI;
            }
            else
            {
                angle -= TWO_PI;
            }
        }

        if (start <= angle && !(start + condition->facing_range <= angle))
        {
            return 1;
        }
    }
    else
    {
        float delta = direction - condition->facing;

        if (ee_abs(delta) > PI)
        {
            if (delta < 0.0f)
            {
                direction += TWO_PI;
            }
            else
            {
                direction -= TWO_PI;
            }
        }

        float half = condition->facing_range / 2.0f;
        float center = condition->facing;

        if (center - half <= direction && !(center + half <= direction))
        {
            return 1;
        }
    }

    return 0;
}

/** @brief Fit the outline to the box. */
void FieldRectShapeBase::update_outline()
{
    if (outline)
    {
        outline->update_corners();
    }
}

/** @brief Release the outline. */
void FieldRectShapeBase::release_outline()
{
    if (outline)
    {
        outline->release();
        outline = 0;
    }
}

/** @brief Create the outline and add it to the debug display. */
void FieldRectShapeBase::create_outline()
{
    if (!outline)
    {
        outline = new (418, g_sce_event_cpp_name) FieldRectOutline(this);

        if (outline)
        {
            g_field_context_ref->context->debug_state->display->append_node(outline, -1);
        }
    }
}

/** @brief Pick the outline's colour. */
void FieldCylinderShapeBase::update_outline()
{
    if (outline)
    {
        outline->update_color();
    }
}

/** @brief Release the outline. */
void FieldCylinderShapeBase::release_outline()
{
    if (outline)
    {
        outline->release();
        outline = 0;
    }
}

/** @brief Detach the outline and add it to the resident release queue. */
void FieldCylinderOutline::release()
{
    detach_owner();
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Create the outline and add it to the debug display. */
void FieldCylinderShapeBase::create_outline()
{
    if (!outline)
    {
        outline = new (358, g_sce_event_cpp_name) FieldCylinderOutline;

        if (outline)
        {
            outline->shape = this;
            g_field_context_ref->context->debug_state->display->append_node(outline, -1);
        }
    }
}

/** @brief Create and fit the outline of every listed shape. */
void FieldEventShapeList::create_outlines()
{
    LibListNode* node = (LibListNode*)this;

    for (;;)
    {
        node = node->next;

        if ((LibListNode*)this == node)
        {
            break;
        }

        ((FieldEventShape*)node)->create_outline();
        ((FieldEventShape*)node)->update_outline();
    }
}

/** @brief Create the outline the debug options show; a plain shape has none. */
void FieldEventShape::create_outline()
{
}

/** @brief Fit the outline to the shape; a plain shape has none. */
void FieldEventShape::update_outline()
{
}

/** @brief Release the outline of every listed shape. */
void FieldEventShapeList::release_outlines()
{
    LibListNode* node = (LibListNode*)this;

    for (;;)
    {
        node = node->next;

        if ((LibListNode*)this == node)
        {
            break;
        }

        ((FieldEventShape*)node)->release_outline();
    }
}

/** @brief Release the outline; a plain shape has none. */
void FieldEventShape::release_outline()
{
}

/**
 * @brief Stop the actor.
 * @param actor Actor to stop.
 */
static inline void field_clear_actor_vector(FieldActor* actor)
{
    const FieldVec4A& zero = FieldVec4A(0, 0, 0, 0);
    actor->velocity = zero;
}

/** @brief Test a cylinder condition and its expanded radius bound. */
static inline bool field_inside_conditional_cylinder(FieldMaskedCylinderShape* object, const FieldVec4B* input, u32 mask, float heading, float tolerance)
{
    if (test_angular_interval(&object->condition, mask, input, &object->centre, heading))
    {
        return field_inside_cylinder(object, input, tolerance);
    }

    return false;
}

/** @brief Test whether the condition pushes the actor toward the shape's centre. */
static inline bool field_condition_moves(const FieldButtonCondition* condition)
{
    if (condition->flags & CONDITION_PUSH_BACK)
    {
        return true;
    }

    return false;
}

/** @brief Test whether traversal has reached the circular list sentinel. */
static inline bool field_at_sentinel(FieldListLinks* head, FieldListLinks* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

/**
 * @brief Send the event of the first button-press shape the actor is in, facing and pressing the right button for,
 *        and push the actor toward its centre when the shape asks for it.
 * @param actor Actor supplying position, radius, height and direction.
 * @param mask Buttons pressed.
 * @return One when a shape the actor wasn't already in fired, otherwise zero.
 */
s32 FieldEventShapeList::test_conditional_shapes(FieldActor* actor, u32 mask)
{
    FieldListLinks* current = list_head();

    for (;;)
    {
        current = current->next;

        if (field_at_sentinel(list_head(), current))
        {
            break;
        }

        FieldEventShape* shape = static_cast<FieldEventShape*>(current);

        if (!(shape->shape_kind & EVENT_SHAPE_CONDITIONAL))
        {
            continue;
        }

        FieldVec4B input(actor->position);
        input.w = actor->radius;
        float tolerance = actor->height;
        float heading = actor->get_heading();
        bool hit;
        bool moves;
        FieldVec4B* position;
        void* receiver = shape;

        if (shape->shape_kind & EVENT_SHAPE_RECT)
        {
            FieldMaskedRectShape* rectangle = static_cast<FieldMaskedRectShape*>(receiver);
            hit = test_rect_bounds(rectangle, &input, mask, heading, tolerance);
            moves = field_condition_moves(&rectangle->condition);
            position = &rectangle->centre;
        }
        else
        {
            FieldMaskedCylinderShape* cylinder = static_cast<FieldMaskedCylinderShape*>(receiver);
            hit = field_inside_conditional_cylinder(cylinder, &input, mask, heading, tolerance);
            moves = field_condition_moves(&cylinder->condition);
            position = &cylinder->centre;
        }

        if (!hit)
        {
            continue;
        }

        if (!static_cast<FieldCharacterActor*>(actor)->record_overlapping_shape(shape))
        {
            continue;
        }

        u32 packet;

        if ((shape->event_arg & 0xFF) == 2)
        {
            packet = (actor->object_id << 16) | 0x202;
        }
        else
        {
            packet = (shape->event_arg << 8) | 2;
        }

        FieldScript* context = g_field_context_ref->context->script;
        context->select_packet(shape->script_offset, packet);

        if (moves)
        {
            input = field_difference(*position, actor->position);
            input.y = 0;
            input.w = 0;
            actor->face_direction(&input, 0.25f);
            field_clear_actor_vector(actor);
        }

        return 1;
    }

    return 0;
}

/**
 * @brief Test the listed script shapes and dispatch commands for newly overlapping entries.
 * @param list Circular shape list.
 * @param actor Actor whose position, radius and height supply the query.
 * @param kind Actor kind of the actor testing the shapes (0 player, 1 character, 2 enemy).
 * @return Whether a new overlapping entry dispatched a command.
 */
bool test_script_shapes(LibUpdateList* list, FieldActor* actor, u8 kind)
{
    FieldEventShape* current = reinterpret_cast<FieldEventShape*>(list);
    bool result = false;

    while (true)
    {
        current = static_cast<FieldEventShape*>(current->next);

        if (reinterpret_cast<FieldEventShape*>(list) == current)
        {
            break;
        }

        if (current->shape_kind & EVENT_SHAPE_CONDITIONAL)
        {
            continue;
        }

        FieldVec4B input(actor->position);
        input.w = actor->radius;
        float tolerance = actor->height;
        void* receiver = current;
        bool inside;

        if (current->shape_kind & EVENT_SHAPE_RECT)
        {
            FieldScriptRectShape* rectangle = static_cast<FieldScriptRectShape*>(receiver);

            if ((rectangle->triggers & EVENT_TRIGGER_ACTORS) == EVENT_TRIGGER_PLAYER && g_field_context_ref->context->script->event_active)
            {
                continue;
            }

            inside = rectangle->test_rect_shape(&input, kind, tolerance);
        }
        else
        {
            FieldScriptCylinderShape* cylinder = static_cast<FieldScriptCylinderShape*>(receiver);

            if ((cylinder->triggers & EVENT_TRIGGER_ACTORS) == EVENT_TRIGGER_PLAYER && g_field_context_ref->context->script->event_active)
            {
                continue;
            }

            inside = cylinder->test_cylinder_shape(&input, kind, tolerance);
        }

        if (inside && static_cast<FieldCharacterActor*>(actor)->record_overlapping_shape(current))
        {
            g_field_context_ref->context->script->select_packet(
                current->script_offset,
                (current->event_arg & 0xFF) == SCRIPT_PACKET_OBJECT ? OBJECT_SCRIPT_PACKET(actor->object_id, SCRIPT_PACKET_PLAIN) : (current->event_arg << 8) | SCRIPT_PACKET_PLAIN);
            result = true;
        }
    }

    return result;
}

/** @brief Release the shapes' outlines, delete the shapes and destroy the inherited list. */
FieldEventShapeList::~FieldEventShapeList()
{
    LibListNode* node = (LibListNode*)this;

    for (;;)
    {
        node = node->next;

        if ((LibListNode*)this == node)
        {
            break;
        }

        ((FieldEventShape*)node)->release_outline();
    }

    release_nodes();
}

/**
 * @brief Script command: remove and release the event shapes added with the owner key in the next script word.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::remove_owner_shapes(u32 count)
{
    LibUpdateList* list;
    void* owner = (void*)*current;
    list = g_field_context_ref->context->event_shapes;
    LibListNode* node;
    LibListNode* next = ((LibListNode*)list)->next;

    for (;;)
    {
        node = next;

        if (!next || (LibListNode*)list == next)
        {
            break;
        }

        next = next->next;

        if (owner == ((FieldEventShape*)node)->owner_key)
        {
            list->remove_node(node);
            resident_enqueue_object(g_resident_release_queues, node);
        }
    }

    return 1;
}

/**
 * @brief Create a conditional rectangular shape and append it to the script shape list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_conditional_rect_shape(u32 count)
{
    void* owner = (void*)*current++;
    u32 offset;
    u32 mask;
    u32 arg;
    u8 flags;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*current++;
    dimensions.y = (float)(s32)*current++;
    dimensions.z = (float)(s32)*current++;
    dimensions.w = (6.2831855f * (float)*current++) / 360.0f;
    FieldVec4A angles;
    angles.x = (6.2831855f * (float)*current++) / 360.0f;
    angles.y = (6.2831855f * (float)*current++) / 360.0f;
    mask = *current & 0xFFFFFF;
    flags = *current++ >> 24;
    arg = *current++;
    offset = *current;
    FieldMaskedRectShape* shape = new FieldMaskedRectShape(owner, position, dimensions, angles, arg, offset, mask, flags);

    if (!shape)
    {
        debug_report_error(151, g_sce_event_cpp_name, 0xA066, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    g_field_context_ref->context->event_shapes->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a rectangular script shape and append it to the shape list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_rect_script_shape(u32 count)
{
    void* owner = (void*)*current++;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)*current++;
    dimensions.y = (float)*current++;
    dimensions.z = (float)*current++;
    dimensions.w = (3.1415927f * (2.0f * (float)*current++)) / 360.0f;
    u32 offset;
    u32 arg;
    u8 flags = *(u8*)current++;
    arg = *current++;
    offset = *current;
    FieldScriptRectShape* shape = new FieldScriptRectShape(owner, position, dimensions, flags, arg, offset);

    if (!shape)
    {
        debug_report_error(110, g_sce_event_cpp_name, 0xA065, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    g_field_context_ref->context->event_shapes->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a conditional cylindrical shape and append it to the script shape list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_conditional_cylinder_shape(u32 count)
{
    void* owner = (void*)*current++;
    u32 offset;
    u32 mask;
    u32 arg;
    u8 flags;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*current++;
    dimensions.y = (float)(s32)*current++;
    dimensions.z = (6.2831855f * (float)*current++) / 360.0f;
    dimensions.w = (6.2831855f * (float)*current++) / 360.0f;
    mask = *current & 0xFFFFFF;
    flags = *current++ >> 24;
    arg = *current++;
    offset = *current;
    FieldMaskedCylinderShape* shape = new FieldMaskedCylinderShape(owner, position, dimensions, arg, offset, mask, flags);

    if (!shape)
    {
        debug_report_error(78, g_sce_event_cpp_name, 0xA064, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    g_field_context_ref->context->event_shapes->append_node(shape, -1);
    return 1;
}

/**
 * @brief Create a cylindrical script shape and append it to the shape list.
 * @param count Argument count (unused).
 * @return Always one.
 */
s32 FieldDisplayScript::create_cylinder_script_shape(u32 count)
{
    void* owner = (void*)*current++;
    FieldVec4A position;
    position.x = (float)(s32)*current++;
    position.y = (float)(s32)*current++;
    position.z = (float)(s32)*current++;
    position.w = 1.0f;
    FieldVec4A dimensions;
    dimensions.x = (float)(s32)*current++;
    dimensions.y = (float)(s32)*current++;
    u32 offset;
    u32 arg;
    u8 flags = *(u8*)current++;
    arg = *current++;
    offset = *current;
    FieldScriptCylinderShape* shape = new FieldScriptCylinderShape(owner, position, dimensions, flags, arg, offset);

    if (!shape)
    {
        debug_report_error(39, g_sce_event_cpp_name, 0xA063, 0, 0, 0, 0);
        delay = 1.0f;
        return 1;
    }

    g_field_context_ref->context->event_shapes->append_node(shape, -1);
    return 1;
}

/** @brief Destroy the cylinder and detach its inherited node. */
FieldScriptCylinderShape::~FieldScriptCylinderShape()
{
}

/** @brief Detach the shape and queue it for release. */
void FieldEventShape::release()
{
    detach_owner();
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Destroy the cylinder and its inherited state. */
FieldMaskedCylinderShape::~FieldMaskedCylinderShape()
{
}

/** @brief Destroy the script-conditioned shape and detach it from its owner. */
FieldScriptRectShape::~FieldScriptRectShape()
{
}

/** @brief Destroy the conditional shape and its inherited state. */
FieldMaskedRectShape::~FieldMaskedRectShape()
{
}
