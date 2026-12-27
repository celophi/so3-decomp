#include "overlays/3253-00/effects/thunder_object.h"
#include "overlays/3253-00/characters/stack_guard.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_thunder_grid.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/lib/scene.h"

void turn_direction_toward(const void* self, const void* object, FieldVec4A* object2, float amount, s32 value);

/**
 * @brief Fill in the default settings of a thunder emitter.
 * @param settings BattleThunderSettings to fill.
 */
void BattleThunderEmitter::set_default_settings(void* settings)
{
    BattleThunderSettings* thunder = (BattleThunderSettings*)settings;
    clear_vector((LibVector4*)&thunder->position);
    thunder->emission_flags = 0;
    thunder->emission_rate = 1.0f;
    thunder->blend_mode = 2;
    thunder->start_radius = 0;
    thunder->image_file = 0;
    thunder->image_index = 0;
    thunder->aims_at_end = 0;
    clear_vector((LibVector4*)&thunder->direction);
    thunder->length = 0;
    clear_vector((LibVector4*)&thunder->end_position);
    thunder->growth_speed = 0;
    thunder->growth_speed_spread = 0;
    thunder->alpha_speed = 0;
    thunder->alpha_acceleration = 0;
    thunder->color.x = 128.0f;
    thunder->color.y = 128.0f;
    thunder->color.z = 128.0f;
    thunder->color.w = 128.0f;
    thunder->color_spread = 0;
    thunder->tip_alpha = 0;
    thunder->start_alpha = 128.0f;
    thunder->strand_count = 1;
    thunder->width = 10.0f;
    thunder->width_spread = 0;
    thunder->smallest_offset = 0;
    thunder->largest_offset = 0;
    thunder->jitter_interval = 1.0f;
    thunder->jitter_interval_spread = 0;
    thunder->segment_count = 1;
    clear_vector((LibVector4*)&thunder->end_offset);
    thunder->cell_count = 100;
}

/**
 * @brief Create the thunder model and its particle grid from the settings and add the model to the effect manager.
 *
 * Without a length the strands reach from the direction, which is a place then, to the end position.
 *
 * @param settings BattleThunderSettings of the thunder.
 * @return One, or zero when something could not be made.
 */
s32 BattleThunderEmitter::create_model(const void* settings)
{
    const BattleThunderSettings* thunder = (const BattleThunderSettings*)settings;
    BattleThunderModel* new_model = new (928, g_thunderobject_cpp_name) BattleThunderModel;

    if (new_model != 0)
    {
        has_animated_grid = 1;
        BattleThunderGrid* new_grid = new (931, g_thunderobject_cpp_name) BattleThunderGrid;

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

    BattleThunderGrid* strands = (BattleThunderGrid*)grid;
    strands->set_alpha_motion(thunder->alpha_speed, thunder->alpha_acceleration);
    strands->resize(thunder->cell_count, 2);
    s32 slot = -1;

    if (strands->has_cells())
    {
        new_model->set_translation_vector((const LibVector4*)&thunder->position);
        new_model->emission_flags = thunder->emission_flags;
        new_model->set_emission_rate(thunder->emission_rate, 0.0f);
        new_model->blend_mode = thunder->blend_mode;
        new_model->start_radius = thunder->start_radius;
        new_model->set_image_source(thunder->image_file, thunder->image_index);
        new_model->aims_at_end = thunder->aims_at_end;

        float length = thunder->length;

        if (length > 0.0f)
        {
            new_model->direction = thunder->direction;
            new_model->length = length;
        }
        else
        {
            new_model->set_direction_between(&thunder->direction, &thunder->end_position);
        }

        new_model->growth_speed = (1.0f / 60.0f) * thunder->growth_speed;
        new_model->growth_speed_spread = thunder->growth_speed_spread;
        new_model->set_color(thunder->color, thunder->tip_alpha, thunder->start_alpha);
        new_model->color_spread = thunder->color_spread;
        new_model->strand_count = thunder->strand_count;
        new_model->width = thunder->width;
        new_model->width_spread = thunder->width_spread;
        new_model->set_offset_range(thunder->smallest_offset, thunder->largest_offset);
        new_model->set_jitter_interval(thunder->jitter_interval, thunder->jitter_interval_spread);
        new_model->segment_count = thunder->segment_count;
        new_model->end_offset = thunder->end_offset;
        slot = g_battle->app->effects->add(new_model, 0, 3);
    }

    if (slot >= 0)
    {
        lib_image_model_hold(new_model, (LibGrid*)strands);
        new_model->pool = 3;
        new_model->slot = slot;
        new_model->set_up_drawing();
        model = new_model;
    }
    else
    {
        delete new_model;
        delete strands;
        grid = 0;
        FlushCache(0);
        return 0;
    }

    return 1;
}

/** @brief Destroy a thunder emitter and release its model and its grid. */
BattleThunderEmitter::~BattleThunderEmitter()
{
    BattleThunderModel* thunder_model = (BattleThunderModel*)model;

    if (thunder_model != 0)
    {
        lib_image_model_release(thunder_model);
        ((BattleThunderModel*)model)->release();
    }

    delete grid;
    grid = 0;
    FlushCache(0);
}

/** @brief Create the thunder part of an effect without a model. */
BattleThunderEmitter::BattleThunderEmitter()
{
}

/** @brief Mark all segments of a thunder strand as finished once its first segment has become transparent. */
void BattleThunderGrid::after_rebuild()
{
    for (s32 index = 0; index < cell_count; index++)
    {
        if (live_cells->test(index))
        {
            BattleThunderCell* segment = &cells[index];

            if (segment->number == 1)
            {
                float age = segment->age;
                float seconds = 0.016666668f * age;
                age = seconds;
                float alpha_change = age;
                alpha_change = alpha_speed * alpha_change + half_alpha_acceleration * (alpha_change * alpha_change);

                if (alpha_change + segment->start_alpha <= 0.0f && segment != 0)
                {
                    do
                    {
                        segment->is_finished = 1;
                        segment = segment->next;
                    } while (segment != 0);
                }
            }
        }
    }
}

/**
 * @brief Fill in the per-vertex values of a batch of thunder segments, among them the width.
 * @param capacity Largest number of vertices to fill.
 * @param output LibParticleVertex records to fill.
 * @param keep_trail_shape Whether to leave the shape of the newest trail element alone.
 */
void BattleThunderGrid::advance_sprites(s32 capacity, void* output, bool keep_trail_shape)
{
    LibParticleVertex* vertex = (LibParticleVertex*)output;
    BattleAnimatedParticleGrid<BattleThunderCell>::advance_sprites(capacity, output, keep_trail_shape);
    s32 vertices_per_cell = columns;
    s32 index = cursor;
    s32 end_index = cell_count;
    s32 vertex_count = 0;

    while (vertex_count < capacity && index < end_index)
    {
        if (!live_cells->test(index))
        {
            index++;
        }
        else
        {
            BattleThunderCell* segment = &cells[index];

            for (s32 i = 0; i < vertices_per_cell; i++)
            {
                vertex->shape.sprite.rotation = segment->width;
                vertex->shape.sprite.width = 0;
                vertex->shape.sprite.height = 0;
                vertex++;
            }

            index++;
            vertex_count += vertices_per_cell;
        }
    }
}

/**
 * @brief Write the two end points of every live thunder segment with their colors, and advance the age of the segments. A segment starts where the previous one
 * of its strand ends.
 * @param capacity Largest number of vertices to write.
 * @param output Receives LibParticleVertex records.
 * @return Number of vertices written.
 */
s32 BattleThunderGrid::fill_batch(s32 capacity, void* output)
{
    LibParticleVertex* vertex = (LibParticleVertex*)output;
    s32 index = cursor;
    bool is_running = !has_missing_bits(g_battle->status->pause_flags, effect_pause_mask);
    s32 count = 0;

    while (count < capacity && index < cell_count)
    {
        if (!live_cells->test(index))
        {
            index++;
        }
        else
        {
            BattleThunderCell* cell = &cells[index];
            BattleThunderCell* previous = cell->previous;
            float age = cell->age;
            FieldVec4A color;

            if (previous != 0)
            {
                vertex->position.set(previous->end_position);
                vu0_load_vf1(vertex);
                const FieldVec4A* from1 = &previous->color;
                color = *from1;
                color.w = previous->end_alpha;
            }
            else
            {
                const FieldVec4B* from2 = &cell->position;
                vertex->position.set(*from2);
                vu0_load_vf1(vertex);
                float seconds = 0.016666668f * age;
                const FieldVec4A* from3 = &cell->color;
                color = *from3;
                float seconds_squared = seconds * seconds;
                float alpha = alpha_speed * seconds + half_alpha_acceleration * seconds_squared;
                alpha += cell->get_start_alpha();
                color.w = ee_min(ee_max(alpha, 0.0f), 255.0f);
            }

            vertex->color = color;
            vu0_extend_bounds_vf1();
            vertex++;
            const FieldVec4A* from4 = &cell->end_position;
            vertex->position.set(*from4);
            vu0_load_vf1(vertex);
            const FieldVec4A* from5 = &cell->color;
            color = *from5;
            color.w = cell->end_alpha;
            vertex->color = color;
            vu0_extend_bounds_vf1();
            vertex++;

            if (is_running)
            {
                cell->age = 1.0f + age;
                cell->jitter_timer += 1.0f;
            }

            index++;
            count += columns;
        }
    }

    cursor = index;
    return count;
}

/**
 * @brief Advance all thunder strands. A strand grows along its direction, every segment moves toward a new random offset, and the alpha falls off toward the
 * tip.
 * @param model Thunder model that owns the grid.
 */
void BattleThunderGrid::begin_pass(LibTransform* model)
{
    s32 index = 0;
    cursor = index;
    s32 segment_count = ((BattleThunderModel*)model)->segment_count;
    float segment_share = 1.0f / segment_count;
    float farthest = 0.0f;

    while (index < cell_count)
    {
        if (live_cells->test(index))
        {
            BattleThunderCell* cell = &cells[index];

            if (cell->is_finished != 0)
            {
                live_cells->clear_bit(index);
                continue;
            }

            float age = cell->age;
            float length = cell->length;
            float reach = age * cell->growth_speed;
            reach = ee_min(reach, length);
            farthest = ee_max(farthest, reach);
            float segment_length = length * segment_share;
            s32 reached_segment = (s32)(reach / segment_length);
            s32 segment = cell->number;
            float segment_position = segment;
            vu0_load_bounds_vf1_vf2(&cell->position, &cell->direction);

            if (segment <= reached_segment)
            {
                vu0_set_vf3_vf4(segment_length, segment_position);
                vu0_mul_x_vf5_vf3_vf4_mulaw_xyz_acc_vf1_one();
                vu0_maddx_xyz_vf1_vf2_vf5x();
            }
            else
            {
                vu0_set_vf6(reach);
                vu0_mulaw_xyz_acc_vf1_one_maddx_xyz_vf1_vf2_vf6x();
            }

            if (segment < segment_count)
            {
                float jitter_interval = cell->jitter_interval;

                if (!(cell->jitter_timer < jitter_interval))
                {
                    cell->choose_offset();
                    cell->jitter_timer = 0.0f;
                }

                vu0_set_vf7_vf8(cell->jitter_timer, jitter_interval);
                vu0_div_q_vf7x_vf8x();
                vu0_load_vf9_and_vf10(&cell->offset, &cell->offset_change);
                vu0_link_wait_q();
                vu0_battle_step47();
            }

            vu0_store_grid_frame_vector(&cell->end_position);
            float seconds = 0.016666668f * age;
            float seconds_squared = seconds * seconds;
            float alpha = alpha_speed * seconds + half_alpha_acceleration * seconds_squared + cell->get_start_alpha();
            float fade = 0.0078125f * cell->get_tip_alpha();

            alpha *= 1.0f + fade - segment_length * segment_position / reach;
            alpha = ee_max(alpha, 0.0f);
            alpha = ee_min(alpha, 255.0f);
            cell->end_alpha = alpha;
        }

        index++;
    }

    longest_reach = farthest;
}

/**
 * @brief Make room for another number of segments.
 * @param new_cell_count Segment count.
 * @param new_columns Points per segment.
 */
void BattleThunderGrid::resize(s32 new_cell_count, s32 new_columns)
{
    resize_without_trails(new_cell_count, new_columns, g_thunderobject_cpp_name, 567, 575, 578);
}

BattleThunderCell::BattleThunderCell()
{
}

#pragma push
#pragma inline_depth(7)
BattleThunderCell::~BattleThunderCell()
{
}
#pragma pop

/**
 * @brief Choose the next random offset of the end of the segment and store the way to it.
 */
void BattleThunderCell::choose_offset()
{
    FieldVec4A random_values;
    FieldVec4A current_offset;
    float smallest;
    float offset_range = largest_offset;

    if (offset_range != 0.0f)
    {
        smallest = smallest_offset;
        random_values.x = battle_random_fraction();
        offset_range -= smallest;
        random_values.y = battle_random_fraction();
        random_values.z = battle_random_fraction();
        vu0_load_grid_color_limit(&random_values);
        vu0_set_vf30_vf31(smallest, offset_range);

        if ((battle_random() & 0x7F) <= 0x3F)
        {
            vu0_addw_x_vf28_vf0_one();
        }
        else
        {
            vu0_subw_x_vf28_vf0_one();
        }

        if ((battle_random() & 0x7F) <= 0x3F)
        {
            vu0_addw_y_vf28_vf0_one();
        }
        else
        {
            vu0_subw_y_vf28_vf0_one();
        }

        if ((battle_random() & 0x7F) <= 0x3F)
        {
            vu0_addw_z_vf28_vf0_one();
        }
        else
        {
            vu0_subw_z_vf28_vf0_one();
        }

        vu0_addax_xyz_acc_vf0_vf30x_maddx_xyz_vf30_vf29_vf31x();
        current_offset = offset;
        vu0_load_vf31(&current_offset);
        vu0_mul_xyz_vf30_vf30_vf28();
        offset = offset_change;
        FieldVec4A* change = &offset_change;
        vu0_sub_xyz_vf30_vf30_vf31();
        vu0_store_vf30(change);
    }
}

/**
 * @brief Point the strands from one place to another. The distance becomes their length.
 * @param start Place where the strands start.
 * @param end Place that the strands reach.
 */
void BattleThunderModel::set_direction_between(const void* start, const void* end)
{
    FieldVec4A distance;
    FieldVec4A difference;
    vu0_difference_and_distance_xyz(&difference, &distance, start, end);
    length = distance.x;
    lib_normalize_vector3((float*)&difference);
    direction = difference;
}

struct Battle3993A0Object4
{
    s32 unk00;
    u8 unk04[0x8];
    s32 unk0c;
    u8 unk10[1];
};

struct Battle3993A0Object
{
    u8 unk00[4];
    s32 unk04[1];
};

/**
 * @brief Block that follows another in a file.
 * @param block Block.
 * @return Next one, or zero after the last.
 */
static inline Battle3993A0Object4* next_block(Battle3993A0Object4* block)
{
    if (block->unk0c == 0)
    {
        return 0;
    }

    return (Battle3993A0Object4*)((u8*)block + block->unk0c);
}

/**
 * @brief Random part of a range around zero.
 * @param range Size of the range.
 * @return Value from minus half of it to half of it.
 */
static inline float random_spread(float range)
{
    return range * (0.5f - battle_random_unit());
}

/**
 * @brief Pick a random direction.
 * @param out Direction, not of unit length.
 */
static inline void random_direction(FieldVec4A* out)
{
    out->z = 0.5f - battle_random_fraction();
    out->y = 0.5f - battle_random_fraction();
    out->x = 0.5f - battle_random_fraction();
}

/**
 * @brief Number of frames of a picture.
 * @param data Picture table.
 * @param index Picture.
 * @return Its number of frames.
 */
static inline u8 get_frame_count(Battle3993A0Object* data, s32 index)
{
    s32* offsets = data->unk04;

    u8* bytes = (u8*)data;

    return bytes[offsets[index]];
}

/**
 * @brief Pick a random frame.
 * @param count Number of frames.
 * @return Frame below the count.
 */
static inline s32 random_frame(u8 count)
{
    return count * battle_random_fraction();
}

/**
 * @brief Emit the thunder strands that are due in this frame. Every strand is a chain of segments with random direction, width, speed and picture.
 */
void BattleThunderModel::emit_strands()
{
    float emitted = emission_rate;

    if (!(emission_flags & 1))
    {
        emitted *= g_frame_ticks;
    }

    bool spreads_outward = true;
    float old_emission_count = emission_count;
    float next_emission_count = old_emission_count + emitted;
    emission_count = next_emission_count;
    BattleThunderCell* cell = 0;
    LibSpriteMotion* sprite_motion = 0;
    float radius = start_radius;
    s32 burst_count = (s32)next_emission_count - (s32)old_emission_count;

    if (radius < 0.0f)
    {
        spreads_outward = false;
        radius = -radius;
    }

    float inverse_radius = 1.0f / radius;
    float interval_range = jitter_interval_spread;
    bool has_interval_spread = false;

    if (interval_range > 0.0f)
    {
        has_interval_spread = true;
    }

    Battle3993A0Object4* block = (Battle3993A0Object4*)image_file;

    while (true)
    {
        if (block->unk00 == 0x50534946)
        {
            break;
        }

        block = next_block(block);

        if (block == 0)
        {
            return;
        }
    }

    Battle3993A0Object* images = (Battle3993A0Object*)block->unk10;
    u8 frame_count = get_frame_count(images, image_index);
    s32 segments_per_strand = segment_count;
    s32 strands_per_burst = strand_count;
    float brightness_spread = color_spread;
    bool has_color_spread = brightness_spread > 0.0f;
    float width_range = width_spread;
    bool has_width_spread = width_range > 0.0f;
    float speed_range = growth_speed_spread;
    bool has_speed_spread = speed_range > 0.0f;
    FieldVec4A strand_direction = direction;
    bool any_direction = (strand_direction.x == 0.0f && strand_direction.y == 0.0f) && strand_direction.z == 0.0f;
    float angle_spread;
    bool has_angle_spread;

    if (!any_direction)
    {
        angle_spread = strand_direction.w;
        has_angle_spread = angle_spread != 0.0f;
    }

    FieldVec4A end = end_offset;
    bool has_end_offset = (end.x != 0.0f || end.y != 0.0f) || end.z != 0.0f;
    vu0_load_position_vf5(&end);

    for (s32 burst = 0; burst < burst_count; burst++)
    {
        if (any_direction)
        {
            random_direction(&strand_direction);
            lib_normalize_vector3((float*)&strand_direction);
        }
        else
        {
            strand_direction = direction;

            if (has_angle_spread)
            {
                FieldVec4A origin;
                FieldVec4A axis;

                clear_vector((LibVector4*)&origin);
                random_direction(&axis);
                origin.w = 1.0f;
                turn_direction_toward(&origin, &axis, (FieldVec4A*)&strand_direction, angle_spread, 0);
            }
        }

        strand_direction.w = 1.0f;
        vu0_load_vf1(&strand_direction);
        vu0_set_vf3(radius);
        float length_now = length;

        if (spreads_outward)
        {
            vu0_mulx_xyz_vf2_vf1_vf3x();
        }
        else
        {
            FieldVec4A velocity;

            random_direction(&velocity);
            lib_normalize_vector3((float*)&velocity);
            vu0_particle_load_force(&velocity);
            vu0_mulx_xyz_vf2_vf10_vf3x();
        }

        if (aims_at_end != 0)
        {
            vu0_subw_x_vf3_vf0_one_mulx_xyz_vf1_vf1_vf3x();
        }

        if (has_end_offset)
        {
            if (aims_at_end == 0)
            {
                vu0_set_vf6(length_now);
                vu0_add_xyz_vf3_vf2_vf5_mulaw_xyz_acc_vf2_one();
                vu0_maddx_xyz_vf4_vf1_vf6x();
            }
            else
            {
                vu0_mulw_xyz_vf3_vf2_one_mulw_xyz_vf4_vf5_one();
            }

            float old_length = length_now;
            FieldVec4A start;
            FieldVec4A tip;

            vu0_particle_load_color_velocity(&direction);
            vu0_store_vf3_vf4(&start, &tip);
            set_direction_between(&start, &tip);
            length_now = length;
            length = old_length;

            if (aims_at_end != 0)
            {
                length_now = old_length * (length_now * inverse_radius);
            }

            vu0_load_vf1(&direction);
            vu0_particle_store_color_velocity(&direction);
        }

        FieldVec4A strand_color = color;

        if (has_color_spread)
        {
            FieldVec4A offset;

            random_direction(&offset);
            offset.w = 1.0f;
            vu0_add_spread_xyz(&strand_color, &offset, brightness_spread);
        }

        float strand_width = width;

        if (has_width_spread)
        {
            strand_width += random_spread(width_range);
        }

        float speed = growth_speed;

        if (has_speed_spread)
        {
            speed += speed_range * random_spread(speed);
        }

        FieldVec4A velocity;

        vu0_store_decoded_quaternion_second(&velocity);

        for (s32 strand = 0; strand < strands_per_burst; strand++)
        {
            BattleThunderCell* previous = 0;

            for (s32 i = 0; i < segments_per_strand; i++)
            {
                cell = 0;
                claim_cell((LibVector4*)&velocity, (LibParticleCell**)&cell, &sprite_motion);

                if (cell != 0)
                {
                    clear_vector((LibVector4*)&cell->playback);
                    cell->is_finished = 0;
                    cell->previous = previous;
                    cell->next = 0;
                    cell->age = 0.0f;
                    cell->growth_speed = speed;
                    cell->color = strand_color;
                    vu0_store_grid_frame_vector(&cell->direction);
                    cell->length = length_now;
                    cell->set_alpha_range(tip_alpha, start_alpha);
                    cell->set_offset_range(smallest_offset, largest_offset);

                    float interval = jitter_interval;

                    if (has_interval_spread)
                    {
                        interval += random_spread(interval_range);
                    }

                    cell->jitter_interval = interval;
                    cell->set_number(i + 1);
                    cell->width = strand_width;
                    cell->clear_offset();
                    cell->jitter_timer = 0;
                    cell->choose_offset();
                    BattleThunderCell* new_cell;
                    s32 frame = random_frame(frame_count);

                    new_cell = cell;
                    new_cell->playback.frame_index = frame;

                    if (previous != 0)
                    {
                        previous->next = cell;
                    }

                    previous = cell;
                }
            }
        }
    }
}

/** @brief Emit the strands with the stack on the scratchpad. */
void BattleThunderModel::emit_strands_on_scratchpad()
{
    u32 stack;
    u64* guard = (u64*)SCRATCHPAD_STACK_GUARD_ADDRESS;
    u64 mark = SCRATCHPAD_STACK_GUARD;
    set_scratchpad_guard(guard, mark);
    stack = ee_use_scratchpad_stack();
    emit_strands();
    ee_restore_stack(stack);
    check_scratchpad_guard(guard, mark, 93, g_thunderobject_cpp_name, 1103);
}

/** @brief Emit the strands if the grid is ready. The scratchpad holds the stack when it is free. */
void BattleThunderModel::update_emission()
{
    LibGrid* grid = reference;

    if (grid != 0 && grid->has_cells())
    {
        if (g_battle->unk2c_bits.is_scratchpad_in_use == 0)
        {
            g_battle->unk2c_bits.is_scratchpad_in_use = 1;
            emit_strands_on_scratchpad();
            g_battle->unk2c_bits.is_scratchpad_in_use = 0;
            return;
        }

        emit_strands();
    }
}

/** @brief Set the primitive, blend mode and image of the model. */
void BattleThunderModel::set_up_drawing()
{
    type_id = 0x5103;
    set_primitive(4, 0, blend_mode, 0.5f);
    set_image((LibResourceChunkHeader*)get_image_file(), image_index);
    pauses_when_culled = 0;
    culled_grace_time = 0;
    blend_bucket = 1;
    bounds_padding = 1.0f;
}
