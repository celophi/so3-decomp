#ifndef SO3_OVERLAYS_3454_00_BATTLE_DRAW_H
#define SO3_OVERLAYS_3454_00_BATTLE_DRAW_H

#include "overlays/lib/model_entries.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/vector.h"

/**
 * @brief Fill draw settings with the defaults for lit triangle strips.
 * @param settings Settings to fill.
 */
static inline void init_quad_settings(LibDrawSettings* settings)
{
    settings->prim = GS_PRIM_TRIANGLE_STRIP | GS_PRIM_IIP;
    settings->texture_index = 0;
    settings->blend_mode = LIB_BLEND_NONE;
    settings->palette = 0;
    settings->double_sided = 0;
    settings->lighting = LIB_LIGHTING_DIFFUSE;
    settings->light_power_log2 = 1;
    settings->ambient_scale = 1.0f;
    settings->diffuse_scale = 1.0f;
    settings->half_vector_scale = 0.5f;
    settings->emitter_source = 0;
    settings->vertex_steps[0] = 0;
    settings->vertex_steps[1] = 0;
    settings->vertex_steps[2] = 0;
    settings->vertex_steps[3] = 0;
    settings->bump_depth = 0.0f;
}

/**
 * @brief Append a colored vertex to a draw buffer.
 * @param buffer Buffer.
 * @param position Position.
 * @param normal Normal.
 * @param texcoord Packed texture coordinates.
 * @param color Packed color.
 */
static inline void add_vertex(LibDrawBuffer* buffer, const FieldVec4A& position, const FieldVec4A& normal, u32 texcoord, u32 color)
{
    *buffer->positions = position;
    buffer->positions++;
    *buffer->normals = normal;
    buffer->normals++;
    *buffer->texcoords++ = texcoord;
    *buffer->colors++ = color;
    buffer->vertex_count++;
}

#endif
