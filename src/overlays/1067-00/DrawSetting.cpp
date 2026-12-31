#include "gs.h"
#include "overlays/1067-00/DrawSetting.h"

/**
 * @brief Fill draw settings with the defaults for lit triangle strips.
 * @param settings Settings to fill.
 */
void reset_draw_settings(LibDrawSettings* settings)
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
