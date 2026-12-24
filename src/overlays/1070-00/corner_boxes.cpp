#include "include_asm.h"
#include "overlays/1070-00/text_00254730.h"
#include "overlays/1067-00/corner_boxes.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/height_map_object.h"
#include "overlays/1067-00/field_map.h"
#include "overlays/1067-00/animation_entries.h"
#include "vu0.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/quaternion_inlines.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/1067-00/model_actor.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/lib/image_header.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_packet.h"
#include "overlays/lib/transitions.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/message_window.h"
#include "overlays/lib/display_manager.h"
#include "overlays/lib/light_list.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/scene.h"
#include "overlays/lib/animation.h"
#include "main/entry_table.h"
#include "overlays/1067-00/field_frame.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/lib/character.h"
#include "overlays/lib/save_data.h"
#include "main/system.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/field_message_windows.h"
#include "overlays/lib/model.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "angle.h"
#include "overlays/lib/color_fade.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/resource_widget_inlines.h"
#include "overlays/lib/display_manager_inlines.h"
#include "overlays/1067-00/keyed_animation.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/door_state.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/lib/shape.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/light.h"
#include "overlays/1067-00/map_object_inlines.h"
#include "main/decode.h"
#include "overlays/1067-00/retained_field.h"
#include "overlays/1067-00/animation_channels.h"
#include "overlays/1067-00/curve_tracks.h"
#include "overlays/lib/tracks.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "overlays/1067-00/sprite_grid_effect.h"
#include "main/utility.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "overlays/1067-00/field_random.h"
#include "main/object_list.h"
#include "overlays/lib/transform.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shutdown_sequence.h"
#include "main/sound.h"
#include "main/sound_set.h"
#include "main/heap.h"
#include "main/resource_queue.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/depth_of_field.h"
#include "overlays/lib/link_system.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_loader_storage.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/event_shapes.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/field_archive.h"
#include "overlays/lib/render_channels.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_guess_0013CD50.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/1067-00/follow_camera.h"

/** Partial receiver with a flag byte and six separately observed word slots. */
typedef struct FieldWordReset20
{
    u8 unk00[0x20];
    u8 unk20_0 : 1;
    u8 unk20_1_7 : 7;
    u8 unk21[0x11B];
    u32 unk13c;
    u8 unk140[0xC];
    u32 unk14c;
    u8 unk150[0xC];
    u32 unk15c;
    u8 unk160[0xC];
    u32 unk16c;
    u8 unk170[0xC];
    u32 unk17c;
    u8 unk180[0xC];
    u32 unk18c;
} FieldWordReset20;

FieldBoundingSphere::~FieldBoundingSphere()
{
}

void FieldBoundingShape::set_source_record(FieldShapeRecord* source)
{
    source_record = source;
}

void FieldBoundingShape::clear_transformed_flag()
{
    transformed = 0;
}

void FieldBoundingSphere::apply_transform(const LibMatrix44Value* matrix)
{
    if (transformed)
    {
        return;
    }

    lib_transform_vector(matrix, &center, &world_center);
    transformed = 1;
}

/**
 * @brief Move a centre by an offset.
 * @param center Centre to move.
 * @param offset Offset to add.
 */
static inline void add_center(FieldVec4B& center, const FieldVec4A& offset)
{
    center += offset;
}

/**
 * @brief Reset one ring point of the sphere to (0, 0, 0, 1).
 * @param object Sphere whose point is reset.
 * @param n Receives the point's index.
 * @param ring Ring index.
 * @param i Point index in the ring.
 * @return A copy of the point.
 */
static inline FieldVec4B reset_ring_point(FieldBoundingSphere* object, s32& n, s32 ring, s32 i)
{
    FieldVec4A origin(0.0f, 0.0f, 0.0f, 1.0f);
    n = ring * 8 + i + 1;
    return object->dome_points[n] = origin;
}

/**
 * @brief Store the scaled radius and, with a matrix, build the dome points and put the centre at the matrix
 * translation plus the record's centre; without one, use the record's centre.
 * @param source Shape record; its first extent is the radius.
 * @param matrix Optional placement matrix.
 * @param scale Radius scale.
 */
void FieldBoundingSphere::build_from_record(FieldShapeRecord* source, const LibMatrix44Value* matrix, float scale)
{
    source_record = source;
    radius = scale * source->half_x;

    if (matrix)
    {
        float radius = source->half_x;
        float pitch = 0.3926991f;
        dome_points[0].set(FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f));
        dome_points[0].y += radius;

        for (s32 ring = 0; ring < 3; ring++, pitch += 0.3926991f)
        {
            float yaw = 0.0f;
            float height = radius * lib_cosine(pitch);
            float width = radius * lib_sine_degree9(pitch);

            for (s32 i = 0; i < 8; i++)
            {
                s32 n;

                reset_ring_point(this, n, ring, i);
                dome_points[n].y += height;
                dome_points[n].x += width * lib_cosine(yaw);
                dome_points[n].z += width * lib_sine_degree9(yaw);
                yaw += 0.7853982f;
            }
        }

        center.x = matrix->m[0][3];
        center.y = matrix->m[1][3];
        center.z = matrix->m[2][3];
        center.w = 1.0f;
        const FieldVec4A* offset = &source->centre;
        add_center(center, *offset);
    }
    else
    {
        center.set(source->centre);
        center.w = 1.0f;
    }
}

/**
 * @brief Return the plane of one face, building it from three world corners when it is stale.
 * @param face Face index, 0 to 5.
 * @return The face's plane.
 */
FieldVec4A* FieldBoundingBox::face_plane(s32 face)
{
    if (face_planes[face].w == 0.0f)
    {
        FieldVec4A points[3];

        switch (face)
        {
        case 0:
            points[0] = world_corners[0];
            points[1] = world_corners[4];
            points[2] = world_corners[5];
            break;
        case 1:
            points[0] = world_corners[0];
            points[1] = world_corners[1];
            points[2] = world_corners[3];
            break;
        case 2:
            points[0] = world_corners[5];
            points[1] = world_corners[4];
            points[2] = world_corners[6];
            break;
        case 3:
            points[0] = world_corners[0];
            points[1] = world_corners[2];
            points[2] = world_corners[6];
            break;
        case 4:
            points[0] = world_corners[1];
            points[1] = world_corners[5];
            points[2] = world_corners[7];
            break;
        case 5:
            points[0] = world_corners[2];
            points[1] = world_corners[3];
            points[2] = world_corners[7];
            break;
        }

        triangle_plane(points, &face_planes[face]);
    }

    return &face_planes[face];
}

void FieldBoundingBox::apply_transform(const LibMatrix44Value* matrix)
{
    s32 i;

    if (transformed)
    {
        return;
    }

    vu0_load_matrix(matrix);

    for (i = 0; i < 8; i++)
    {
        lib_transform_vector_loaded(&corners[i], &world_corners[i]);
    }

    lib_transform_vector_loaded(&center, &world_center);
    transformed = 1;
}

void FieldBoundingBox::build_from_record(FieldShapeRecord* source, const LibMatrix44Value* matrix, float scale)
{
    const FieldVec4A* record_center = &source->centre;
    source_record = source;

    for (s32 i = 0; i < 8; i++)
    {
        corners[i] = *record_center;
        corners[i].w = 1.0f;
    }

    corners[0].x += source->half_x;
    corners[0].y -= source->half_y;
    corners[0].z += source->half_z;
    corners[1].x += source->half_x;
    corners[1].y -= source->half_y;
    corners[1].z -= source->half_z;
    corners[2].x += source->half_x;
    corners[2].y += source->half_y;
    corners[2].z += source->half_z;
    corners[3].x += source->half_x;
    corners[3].y += source->half_y;
    corners[3].z -= source->half_z;
    corners[4].x -= source->half_x;
    corners[4].y -= source->half_y;
    corners[4].z += source->half_z;
    corners[5].x -= source->half_x;
    corners[5].y -= source->half_y;
    corners[5].z -= source->half_z;
    corners[6].x -= source->half_x;
    corners[6].y += source->half_y;
    corners[6].z += source->half_z;
    corners[7].x -= source->half_x;
    corners[7].y += source->half_y;
    corners[7].z -= source->half_z;
    center = *record_center;

    if (matrix)
    {
        vu0_load_matrix(matrix);

        for (s32 i = 0; i < 8; i++)
        {
            lib_transform_vector_loaded(&corners[i], &corners[i]);
        }
    }
}

void FieldBoundingShape::apply_transform(const LibMatrix44Value* matrix)
{
    transformed = 1;
}

FieldBoundingBox::~FieldBoundingBox()
{
}

void func_00259220(void* object)
{
    FieldWordReset20* state = (FieldWordReset20*)object;

    state->unk20_0 = 0;
    state->unk13c = 0;
    state->unk14c = 0;
    state->unk15c = 0;
    state->unk16c = 0;
    state->unk17c = 0;
    state->unk18c = 0;
}

/**
 * @brief Build the map's line colour with the fade as its alpha.
 * @param map Map with the fade and the colour mode.
 * @param highlighted Nonzero for the highlighted colour.
 * @return Packed colour; undefined for the hidden layout.
 */
static inline u32 map_colour(const FieldMapWindow* map, s32 highlighted)
{
    u32 colour;

    switch (map->drawn_layout)
    {
    case FIELD_MAP_LAYOUT_CORNER:
        if (highlighted)
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(64.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    case FIELD_MAP_LAYOUT_FULL:
        if (highlighted)
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0xFFFF60;
        }
        else
        {
            colour = (s32)(40.0f * map->fade / 128.0f) << 24 | 0x808030;
        }

        break;
    }

    return colour;
}
