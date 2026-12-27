#include "overlays/3454-00/battle_tail_line_grid.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_model_inlines.h"
#include "overlays/3454-00/battle_effect_manager.h"

#define TAIL_LINE_POINT_COUNT 22

/** All points of a tail line. */
struct BattleTailLinePoints
{
    LibTrailElement points[TAIL_LINE_POINT_COUNT];
};

/**
 * @brief Create the model that draws the tail lines and the grid that holds them. There is room for 80 lines, or for fewer when there is not enough memory.
 * @param settings Not used.
 * @return One, or zero when something could not be made.
 */
s32 BattleTailLineEmitter::create_model(const void* settings)
{
    BattleTailLineModel* new_model = new (0) BattleTailLineModel;

    if (new_model != 0)
    {
        has_animated_grid = 1;
        BattleTailLineGrid* new_grid = new (0) BattleTailLineGrid;

        if (new_grid != 0)
        {
            grid = new_grid;
        }
        else
        {
            delete new_model;
            FlushCache(0);
            return 0;
        }
    }
    else
    {
        return 0;
    }

    BattleTailLineGrid* lines = get_lines();
    s32 line_count = 80;

    do
    {
        lines->resize(line_count, TAIL_LINE_POINT_COUNT);
        line_count -= 10;
    } while (line_count > 0 && lines->is_empty());

    bool has_failed = true;

    if (lines->has_cells())
    {
        s32 slot = g_battle->app->effects->add_without_leak_check(new_model, 0, 3);

        if (slot >= 0)
        {
            lib_image_model_hold(new_model, lines);
            new_model->pool = 3;
            new_model->slot = slot;
            new_model->set_up_drawing();
            model = new_model;
            has_failed = false;
        }
    }

    if (has_failed)
    {
        delete new_model;
        delete lines;
        grid = 0;
        FlushCache(0);
        return 0;
    }

    return 1;
}

/** @brief Destroy the emitter and release its model and its grid. */
BattleTailLineEmitter::~BattleTailLineEmitter()
{
    if (model != 0)
    {
        lib_image_model_release(model);
        get_model()->release();
    }

    delete grid;
    grid = 0;
    FlushCache(0);
}

/** @brief Create the emitter with its model. */
BattleTailLineEmitter::BattleTailLineEmitter()
{
    create_model(0);
}

/**
 * @brief Start to fade a tail line out. The grid deletes it at the end.
 * @param index Index of the line.
 */
void BattleTailLineGrid::fade_out_line(u32 index)
{
    cells[index].fade_out();
}

/**
 * @brief Write the points of the next lines and advance their fade. A line that has faded out is freed here.
 * @param capacity Largest number of vertices to write.
 * @param output Receives LibParticleVertex records.
 * @return Number of vertices written.
 */
s32 BattleTailLineGrid::fill_batch(s32 capacity, void* output)
{
    LibParticleVertex* vertices = (LibParticleVertex*)output;
    LibParticleVertex* vertex;
    s32 index;
    s32 line_count;
    s32 vertex_count;
    BattleTailLineCell* line;
    LibTrailElement* point;
    LibGridBitset* used_lines;
    s32 point_count;
    u8 pause_flags;
    BattleTailLineSource* source;
    index = cursor;
    point_count = columns;
    line_count = cell_count;
    used_lines = get_live_cells();
    pause_flags = g_battle->status->pause_flags;
    vertex_count = 0;
    line = &cells[index];
    vertex = vertices;

    while (vertex_count < capacity && index < line_count)
    {
        if (line->is_drawn != 0)
        {
            s32 first;
            LibTrailElement* points;
            points = trails;
            source = line->source;
            first = index * point_count;
            point = points + first;
            s32 is_fading = line->is_fading;
            float opacity = 1.0f;
            bool is_finished = false;
            float fade;

            if (is_fading != 0)
            {
                float fade_time = line->fade_time;
                fade = 1.0f - fade_time * line->point_step;

                if (!(fade <= 0.0f))
                {
                    u8 active_pauses = pause_flags;

                    if (active_pauses == 0)
                    {
                        line->fade_time = 1.0f + fade_time;
                    }
                    else
                    {
                        u8 ignored_pauses = source->pause_mask;
                        active_pauses |= ignored_pauses;
                        active_pauses ^= ignored_pauses;

                        if (active_pauses == 0)
                        {
                            line->fade_time = 1.0f + fade_time;
                        }
                    }
                }
                else
                {
                    fade = 0.0f;
                    used_lines->clear_bit(index);
                    is_finished = true;
                }

                opacity = source->opacity;
            }
            else if (source->has_opacity != 0)
            {
                opacity = source->get_opacity();
                source->opacity = opacity;
            }

            float width_scale = source->width_scale;

            for (s32 i = 0; i < point_count; i++)
            {
                FieldVec4B* position = &point->position;
                vu0_load_vf1(position);
                FieldVec4A* color = &point->color;
                vertex->position.set(*position);
                vertex->color = *color;

                if (is_fading != 0)
                {
                    vertex->color.w *= fade;
                }

                vertex->color.w *= opacity;
                LibParticleShape* shape = &point->shape;
                vertex->shape.packed = shape->packed;
                vertex->shape.size *= width_scale;
                point++;
                vertex++;
                vu0_extend_bounds_vf1();
            }

            if (is_finished)
            {
                delete line->source;
                line->source = 0;
                FlushCache(0);
            }

            vertex_count += point_count;
        }

        index++;
        line++;
    }

    cursor = index;
    return vertex_count;
}

/**
 * @brief Move each tail line on by one point and take a new front point from its source.
 *
 * A line can follow its source with a delay, and can get wider with the distance to the camera.
 *
 * @param drawn_model Model that draws the lines.
 */
void BattleTailLineGrid::begin_pass(LibTransform* drawn_model)
{
    BattleTailLineModel* model = (BattleTailLineModel*)drawn_model;
    s32 i = 0;
    u8 pause_flags;
    s32 line_count;
    cursor = i;
    line_count = cell_count;
    pause_flags = g_battle->status->pause_flags;
    s32 points_per_line = columns;
    BattleTailLineCell* line = &cells[i];

    while (i < line_count)
    {
        if (live_cells->test(i))
        {
            BattleTailLineSource* source = line->source;

            if (pause_flags != 0)
            {
                u8 ignored_pauses = source->pause_mask;
                u8 all_pauses = pause_flags | ignored_pauses;

                if ((u8)(all_pauses ^ ignored_pauses) != 0)
                {
                    i++;
                    line++;
                    continue;
                }
            }

            if (source->scales_with_distance != 0)
            {
                FieldVec4A camera_position = *(FieldVec4A*)&((LibTransform*)g_display_manager->current_display)->translation;
                FieldVec4A model_position = *(FieldVec4A*)&model->translation;
                source->width_scale = ee_max(0.00086956524f * vector_distance(&model_position, &camera_position), 0.6f);
            }

            line->is_drawn = 1;
            LibTrailElement* point = &trails[i * points_per_line];
            s32 delay = source->delay;
            FieldVec4A new_position;

            if (delay == 0)
            {
                if (line->is_fading == 0)
                {
                    new_position = *source->get_position();
                }
                else
                {
                    new_position = point->position;
                }
            }
            else if (line->is_fading == 0)
            {
                s32 delay_index = source->delay_index;
                source->delayed_positions[delay_index] = *source->get_position();
                source->delay_index++;

                if (source->delay_index > source->delay)
                {
                    source->delay_index = 0;
                }

                delay_index -= source->delay;

                if (delay_index < 0)
                {
                    delay_index += source->delay + 1;
                }

                new_position = source->delayed_positions[delay_index];
            }
            else
            {
                new_position = point->position;
            }

            s32 point_count = source->point_count;
            s32 j;

            for (j = 0; j < point_count; j++)
            {
                FieldVec4A old_position = point->position;
                point->position.set(new_position);
                point++;
                new_position = old_position;
            }

            for (; j < points_per_line; j++)
            {
                point->position.set(new_position);
                point++;
            }
        }
        else
        {
            line->is_drawn = 0;
        }

        i++;
        line++;
    }
}

/**
 * @brief Put all points of a line on its start and blend color and width from front to end.
 * @param index Index of the line.
 */
void BattleTailLineGrid::reset_points(s32 index)
{
    BattleTailLineCell* line = &cells[index];
    BattleTailLineSource* source = line->source;
    FieldVec4A position = line->position;
    vu0_load_bounds_vf1_vf2(&source->start_color, &source->end_color);
    FieldVec4A color;
    s32 point_count;
    s32 i;
    float start_weight;
    float end_weight;
    float step;
    float start_width;
    float end_width;
    start_weight = 1.0f;
    index *= sizeof(BattleTailLinePoints);
    i = 0;
    step = line->point_step;
    point_count = source->point_count;
    start_width = source->start_width;
    LibTrailElement* point = (LibTrailElement*)((u8*)trails + index);
    end_width = source->end_width;
    FieldVec4A* blended_color = &color;
    end_weight = 0.0f;

    for (; i < point_count; i++)
    {
        vu0_set_vf3_vf4(start_weight, end_weight);
        point->get_position().set(position);
        clear_vector((LibVector4*)&point->get_shape());
        point->get_shape().size = start_width * start_weight + end_width * end_weight;
        start_weight -= step;
        end_weight += step;
        vu0_mulax_xyzw_acc_vf1_vf3x_maddx_xyzw_vf3_vf2_vf4x();
        vu0_particle_store_spin_offset(blended_color);
        (point++)->color = color;
    }

    for (; i < TAIL_LINE_POINT_COUNT; i++)
    {
        point->position.set(position);
        clear_vector((LibVector4*)&point->color);
        clear_vector((LibVector4*)&point->shape);
        point++;
    }
}

/**
 * @brief Make room for another number of lines and points.
 * @param new_cell_count Number of lines.
 * @param new_columns Points per line.
 */
void BattleTailLineGrid::resize(s32 new_cell_count, s32 new_columns)
{
    cells = 0;
    trails = 0;
    delete[] cell_storage;
    cell_storage = new (0) BattleTailLineCell[new_cell_count + 2];

    if (cell_storage == 0)
    {
        is_allocated = 0;
        return;
    }

    delete live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        live_cells = new (0) LibGridBitset(new_cell_count);
        resident_exchange_allocation_heap(heap);
    }
    else
    {
        live_cells = new (0) LibGridBitset(new_cell_count);
    }

    if (live_cells == 0)
    {
        delete[] cell_storage;
        cell_storage = 0;
        is_allocated = 0;
        return;
    }

    if (live_cells->bits == 0)
    {
        delete[] cell_storage;
        cell_storage = 0;
        delete live_cells;
        live_cells = 0;
        is_allocated = 0;
        return;
    }

    delete[] trail_storage;
    trail_storage = new (0) LibTrailElement[new_cell_count * new_columns + 2];

    if (trail_storage == 0)
    {
        delete[] cell_storage;
        cell_storage = 0;
        delete live_cells;
        live_cells = 0;
        is_allocated = 0;
        return;
    }

    if (cell_storage != 0)
    {
        cells = cell_storage + 1;
    }

    if (trail_storage != 0)
    {
        trails = trail_storage + 1;
    }

    cell_count = new_cell_count;
    columns = new_columns;
    live_cells->clear();
    is_allocated = 1;
}

/** @brief Start a line without a source. */
BattleTailLineCell::BattleTailLineCell()
{
    source = 0;
}

/** @brief Free the source of the line. */
BattleTailLineCell::~BattleTailLineCell()
{
    delete source;
    source = 0;
}

/**
 * @brief Add a tail line. Its source is deleted when there is no room for the line.
 * @param source Source of the line. The line owns it from here on.
 * @return Index of the line.
 */
s32 BattleTailLineModel::add_line(BattleTailLineSource* source)
{
    BattleTailLineCell* line;
    LibSpriteMotion* sprite_motion;
    FieldVec4A position;
    line = 0;
    sprite_motion = 0;
    position = *source->get_position();
    s32 index = claim_cell((LibVector4*)&position, (LibParticleCell**)&line, &sprite_motion);

    if (line != 0)
    {
        line->reset();
        line->set_source(source);
        ((BattleTailLineGrid*)reference)->reset_points(index);
    }
    else
    {
        delete source;
        FlushCache(0);
    }

    return index;
}

/** @brief Set the blending, the primitive and the image of the lines. */
void BattleTailLineModel::set_up_drawing()
{
    type_id = 0x5106;
    set_primitive(4, 0, 1, 0.5f);
    pauses_when_culled = 0;
    culled_grace_time = 0.0f;
    blend_bucket = 1;
    bounds_padding = 50.0f;
    set_image((LibResourceChunkHeader*)(void*)g_battle->app->effect_textures->model->texture, 0x25);
}
