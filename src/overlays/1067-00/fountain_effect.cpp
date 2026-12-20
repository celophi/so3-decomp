#include "include_asm.h"
#include "overlays/1067-00/fountain_effect.h"
#include "overlays/1067-00/particle_effects.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/heap_probe.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/1067-00/segment_clamp_vu0.h"
#include "ee.h"
#include "overlays/1067-00/field_random.h"

/** @brief Destroy the object. */
FieldFountainParticles::~FieldFountainParticles()
{
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldFountainParticleBatch::feature_mask()
{
    return 3;
}

/** @brief Start the next batch at the first row. */
void FieldFountainParticleBatch::reset_cursor()
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return The padding.
 */
float FieldFountainParticleBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldFountainParticleBatch::cells_changed()
{
    return 1;
}

/** The fields FieldFountainParticles's pass reads from each 160-byte FieldFountainParticle cell. */
struct FieldFountainCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    float size;
    float growth;
    float delay;
    float alpha;
    float fade;
    u8 unk74[0xC];
    FieldVec4B velocity;
    FieldVec4B acceleration;
};

/**
 * @brief Count a cell's delay down, then fade it out.
 * @param cell Cell to advance.
 * @return True once the cell is fully transparent.
 */
static inline bool fade_cell(FieldFountainCell* cell)
{
    bool retire = false;

    if (cell->delay > 0.0f)
    {
        float ticks = g_frame_ticks;
        cell->delay -= ticks;
    }
    else
    {
        float ticks = g_frame_ticks;
        cell->alpha -= cell->fade * ticks;

        if (cell->alpha <= 0.0f)
        {
            cell->alpha = 0.0f;
            retire = true;
        }

        cell->colour.w = cell->alpha;
    }

    return retire;
}

/**
 * @brief Move and grow the live cells, copy them into the output, grow the vf26/vf27 bounds, and once their delay runs
 *        out fade them and retire the transparent ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldFountainParticles::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldFountainCell* cell = reinterpret_cast<FieldFountainCell*>(cells + cursor * sizeof(FieldFountainCell));
        vu0_add_scaled_xyz(&cell->velocity, &cell->acceleration, &cell->velocity, g_frame_seconds);
        FieldVec4B* origin = &cell->position;
        vu0_add_scaled_xyz(&cell->position, &cell->velocity, origin, g_frame_seconds);
        float ticks = g_frame_ticks;
        cell->size += cell->growth * ticks;
        bool retire = fade_cell(cell);
        FieldVec4B* position = &cell->position;
        record->position.set(*position);
        vu0_load_vf1(&record->position);
        FieldVec4A* colour = &cell->colour;
        record->colour.set(*colour);
        record->size.x = 0.0f;
        record->size.y = record->size.z = cell->size;
        record->size.w = 0.0f;
        vu0_extend_bounds_vf1();

        if (retire)
        {
            live_cells->reset(cursor);
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

/**
 * @brief Do nothing in place of writing the batch's second stream.
 */
void FieldFountainParticleBatch::skip_second_stream()
{
}

/**
 * @brief Start a claimed cell moving and fading.
 * @param cell Claimed cell.
 * @param velocity Starting velocity.
 * @param acceleration Acceleration.
 * @param size Starting size.
 * @param growth Size added per tick.
 * @param delay Ticks before the fade starts.
 * @param alpha Starting alpha.
 * @param fade Alpha removed per tick.
 */
static inline void start_fading_cell(FieldFountainCell* cell, const FieldVec4A& velocity, const FieldVec4A& acceleration,
                                     float size, float growth, float delay, float alpha, float fade)
{
    reinterpret_cast<FieldVec4A&>(cell->velocity) = velocity;
    reinterpret_cast<FieldVec4A&>(cell->acceleration) = acceleration;
    cell->size = size;
    cell->growth = growth;
    cell->delay = delay;
    cell->alpha = alpha;
    cell->fade = fade;
    cell->colour.w = cell->alpha;
}

/** @brief Update the base; until the lifetime runs out, claim a cell per interval and send it off in a random direction. */
void FieldFountainEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        if (settings.lifetime <= 0.0f)
        {
            if (!has_set_bits())
            {
                release();
            }

            return;
        }

        settings.lifetime -= g_frame_ticks;
        emit_timer += g_frame_ticks;

        if (emit_timer < settings.emit_interval)
        {
            return;
        }

        u32 color = settings.color;
        FieldVec4A colour(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, 128.0f);

        while (emit_timer > 0.0f)
        {
            LibCommonGridCell* claimed;
            s32 index = 0;

            if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), &claimed, &index) != -1)
            {
                reinterpret_cast<FieldFountainCell*>(claimed)->colour = colour;
                float alpha = ((u32)settings.color >> 24) * random_hundredths(90, 110);
                float fade = alpha / settings.fade_time;
                FieldVec4A direction(0.0f, 0.0f, 0.0f, 1.0f);
                float angle = random_angle();
                direction.x = lib_cosine_degree9(angle);
                direction.y = 0.01f * (field_random_spread(20) + 90);
                direction.z = lib_sine_degree9(angle);
                lib_transform_vector(&rotation_row0, &direction, &direction);
                lib_normalize4(&direction.x);
                FieldVec4A velocity;
                velocity.x = direction.x * settings.speed;
                velocity.y = direction.y * settings.rise_speed;
                velocity.z = direction.z * settings.speed;
                FieldVec4A acceleration;
                acceleration.x = direction.x * settings.acceleration;
                acceleration.y = direction.y * settings.rise_acceleration;
                acceleration.z = direction.z * settings.acceleration;
                start_fading_cell(reinterpret_cast<FieldFountainCell*>(claimed), velocity, acceleration, settings.size,
                                  settings.growth, settings.fade_delay, alpha, fade);
            }

            emit_timer -= settings.emit_interval;
        }
    }
}

/**
 * @brief Set up the image model: primitive, fog off, flags, and the FISP image the settings select.
 * @param target The image model.
 */
void FieldFountainEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;

    void* data = g_field_context_ref->context->archives->find_entry_data(LIB_IMAGE_SET_CHUNK_MAGIC, 0, 0);

    if (data)
    {
        u32 image;

        switch ((u8)settings.image_kind)
        {
        case 0:
            image = 1;
            break;
        case 1:
            image = 5;
            break;
        default:
            image = 4;
            break;
        }

        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), image);
    }
}

/** @brief Destroy the object. */
FieldFountainEffect::~FieldFountainEffect()
{
}

/** @brief Create a grid big enough for every cell alive at once, capped at 500 cells. */
void FieldFountainEffect::create_grid()
{
    FieldFountainParticles* grid = new (0) FieldFountainParticles;

    if (grid)
    {
        s32 count = (settings.fade_delay + settings.fade_time) / settings.emit_interval;

        if (count > 500)
        {
            count = 500;
        }

        grid->resize(count, 1);
        particle_grid = grid;
    }
}

/**
 * @brief Bind the frame header and records, playing the frames unless the header holds a single frame.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedFountainParticleBatch::bind_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
    frame_header = header;
    frame_records = records;

    if (frame_header->frame_count == 1)
    {
        skip_frame_playback = 1;
    }
    else
    {
        skip_frame_playback = 0;
    }
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldFountainParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldFountainParticleBatch::finish_pass()
{
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldFountainParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldFountainParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldFountainParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldFountainParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldFountainParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldFountainParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldFountainParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldFountainParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldFountainParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldFountainParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldFountainParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldFountainParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldFountainParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldFountainParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldFountainParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldFountainParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldFountainParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldFountainParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldFountainParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldFountainParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldFountainParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldFountainParticleBatch::get_emission_value()
{
    return 0.0f;
}

/**
 * @brief Ignore a request to step a secondary row out from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Size flag; unused.
 * @param position_step Position step; unused.
 * @param angle_pair Starting angles; unused.
 * @param axis_radii Axis radii; unused.
 * @param angle_step Angle step; unused.
 * @param radius_step Radius step; unused.
 */
void FieldFountainParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                        const FieldVector4* position_step,
                                                        const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                                        const FieldVector4* angle_step,
                                                        const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldFountainParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldFountainParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldFountainParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldFountainParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldFountainParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldFountainParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldFountainParticleBatch::on_image_cleared()
{
}

/** @brief Clear the links, owner and buffers. */
FieldFountainParticleArray::FieldFountainParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

/**
 * @brief Address a cell.
 * @param index Cell index.
 * @return The cell.
 */
void* FieldFountainParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldFountainParticle);
}

/**
 * @brief Address a cell's secondary element.
 * @param row Cell index.
 * @param column Element index, counted from the cell.
 * @return The element.
 */
void* FieldFountainParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldFountainParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldFountainParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldFountainParticleArray::get_columns()
{
    return columns;
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 32.
 */
u32 FieldFountainParticleArray::feature_mask()
{
    return 32;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldFountainParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldFountainParticleArray::copy_settings(const FieldFountainParticleArray* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
}

/**
 * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
void FieldFountainParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldFountainParticle>(this, rows, columns);
}

/** @brief Construct the empty base. */
FieldFountainParticle::FieldFountainParticle()
{
}

/** @brief Destroy the object. */
FieldFountainParticle::~FieldFountainParticle()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldFountainParticleArray::~FieldFountainParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedFountainParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldFountainParticle>(this, capacity, output, preserve_row_vector);
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always one.
 */
float FieldFountainParticleArray::bounds_padding()
{
    return 1.0f;
}
