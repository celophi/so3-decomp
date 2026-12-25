#ifndef SO3_OVERLAYS_3454_00_BATTLE_DRAW_H
#define SO3_OVERLAYS_3454_00_BATTLE_DRAW_H

#include "overlays/lib/model_entries.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/vector.h"

/**
 * @brief Set up the draw settings for textured triangle strips.
 * @param settings Settings to fill in.
 */
static inline void init_quad_settings(LibDrawSettings* settings)
{
    settings->prim = 0xC;
    settings->texture_index = 0;
    settings->blend_mode = 0;
    settings->unk04 = 0;
    settings->unk05 = 0;
    settings->unk06 = 1;
    settings->unk07 = 1;
    settings->unk08 = 1.0f;
    settings->unk0C = 1.0f;
    settings->unk10 = 0.5f;
    settings->unk18 = 0;
    settings->unk19 = 0;
    settings->unk1A = 0;
    settings->unk1B = 0;
    settings->unk1C = 0;
    settings->unk14 = 0.0f;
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
