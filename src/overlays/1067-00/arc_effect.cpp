#include "include_asm.h"
#include "overlays/1067-00/arc_effect.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/target_shapes.h"
#include "main/resident_data.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/camera_context.h"
#include "main/utility.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/script_object.h"

enum
{
    FIELD_STREAM_BOOSTED = 1 << 0,
    FIELD_STREAM_FILLED = 1 << 1
};

/** @brief Destroy the object. */
FieldStreamParticles::~FieldStreamParticles()
{
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldStreamParticleBatch::feature_mask()
{
    return 3;
}

/** @brief Start the next batch at the first row. */
void FieldStreamParticleBatch::reset_cursor()
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return The stream's travel length.
 */
float FieldStreamParticleBatch::bounds_padding() const
{
    return length;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldStreamParticleBatch::cells_changed()
{
    return 1;
}

/**
 * @brief Address a cell's secondary element.
 * @param row Cell index.
 * @param column Element index, counted from the cell.
 * @return The element.
 */
void* FieldStreamParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Address a cell.
 * @param index Cell index.
 * @return The cell.
 */
void* FieldStreamParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldStreamParticle);
}

/** A stream cell's secondary element: the far end of its line and the cell's velocity. */
struct FieldStreamTrail
{
    u8 unk00[0x10];
    FieldVec4A position;
    u8 unk20[0x10];
    FieldVec4A velocity;
};

/**
 * @brief Find a particle's colour.
 * @param particle Particle to read.
 * @return Its colour.
 */
static inline FieldVec4A* drift_colour(FieldStreamParticle* particle)
{
    return &particle->colour;
}

// TODO: The no-op float casts and the separate colour pointer per channel are the only shapes I found that give the
// target's load order and registers; I think the original went through small helpers here.
/**
 * @brief Move the live particles along their trails, copy each particle and its trail end into the output, grow the
 *        vf26/vf27 bounds, brighten them up to their limit, and once they have travelled far enough fade them out and
 *        retire the dark ones.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldStreamParticles::fill_batch(s32 capacity, void* output)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(output);
    s32 processed = 0;
    float step = g_frame_seconds * speed_scale;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldStreamParticle* particle = static_cast<FieldStreamParticle*>(row_at(cursor));
        FieldStreamTrail* cell = static_cast<FieldStreamTrail*>(cell_at(cursor, 0));
        reinterpret_cast<FieldVec4B&>(particle->position) += reinterpret_cast<const FieldVec4B&>(cell->velocity) * step;
        FieldVec4A trail = particle->position;
        trail.x += direction_x * static_cast<float>(particle->size);
        trail.z += direction_z * static_cast<float>(particle->size);
        cell->position = trail;
        record->position.set(particle->position);
        vu0_load_vf1(&record->position);
        record->colour.set(*drift_colour(particle));
        field_copy_vector(&record->size, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        field_copy_vector(&record[1].position, reinterpret_cast<const FieldVec4B&>(cell->position));
        record[1].colour.set(*drift_colour(particle));
        field_copy_vector(&record[1].size, FieldVec4B(6.0f, 0.0f, 0.0f, 1.0f));

        if (!particle->lit)
        {
            bool full = true;
            FieldVec4A* red = &particle->colour;
            float limit = red_scale * static_cast<float>(particle->brightness);
            float rise = 240.0f * g_frame_seconds;
            red->x += rise;

            if (!(red->x < limit))
            {
                red->x = limit;
            }
            else
            {
                full = false;
            }

            particle->colour.y += rise;
            limit = green_scale * static_cast<float>(particle->brightness);

            FieldVec4A* green = &particle->colour;

            if (!(green->y < limit))
            {
                green->y = limit;
            }
            else
            {
                full = false;
            }

            particle->colour.z += rise;
            limit = blue_scale * static_cast<float>(particle->brightness);

            FieldVec4A* blue = &particle->colour;

            if (!(blue->z < limit))
            {
                blue->z = limit;
            }
            else
            {
                full = false;
            }

            if (full)
            {
                particle->lit = 1;
            }
        }

        if (boosted)
        {
            float size = 3200.0f * g_frame_seconds + static_cast<float>(particle->size);

            if (size <= 3000.0f)
            {
                particle->size = size;
            }
        }

        if (!(particle->size <= 6.0f) && !boosted)
        {
            float size = particle->size - 1600.0f * g_frame_seconds;

            if (size < 6.0f)
            {
                size = 6.0f;
            }

            particle->size = size;
        }

        float travelled = particle->distance + step * particle->speed;
        particle->distance = travelled;

        if (!(travelled < length))
        {
            particle->lit = 1;
            bool dark = true;
            float fall = 240.0f * g_frame_seconds;
            FieldVec4A* red = &particle->colour;
            particle->colour.x -= fall;

            if (particle->colour.x <= 0.0f)
            {
                red->x = 0.0f;
            }
            else
            {
                dark = false;
            }

            FieldVec4A* green = &particle->colour;
            particle->colour.y -= fall;

            if (particle->colour.y <= 0.0f)
            {
                green->y = 0.0f;
            }
            else
            {
                dark = false;
            }

            FieldVec4A* blue = &particle->colour;
            particle->colour.z -= fall;

            if (particle->colour.z <= 0.0f)
            {
                blue->z = 0.0f;
            }
            else
            {
                dark = false;
            }

            if (dark)
            {
                live_cells->reset(cursor);
            }
        }

        record += columns;
        cursor++;
        processed += columns;
    }

    return processed;
}

/**
 * @brief Copy a colour through a pointer to it.
 * @param destination Colour receiving the copy.
 * @param source Colour to copy.
 */
static inline void set_drift_colour(FieldVec4A* destination, const FieldVec4A* source)
{
    *destination = *source;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float drift_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Measure a vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float drift_distance(const FieldVec4B& v)
{
    return drift_length(v);
}

/**
 * @brief Set a particle's colour to black with the given alpha.
 * @param particle Particle to update.
 * @param alpha Alpha component.
 */
static inline void set_drift_alpha(FieldStreamParticle* particle, float alpha)
{
    set_drift_colour(&particle->colour, &FieldVec4A(0.0f, 0.0f, 0.0f, alpha));
}

/**
 * @brief Set a particle's brightness.
 * @param particle Particle to update.
 * @param brightness New brightness.
 */
static inline void set_drift_brightness(FieldStreamParticle* particle, float brightness)
{
    particle->brightness = brightness;
}

/**
 * @brief Start a batch of cells on random points of the ring at the tube's entry, one per unit of the grid's speed
 *        scale.
 *
 * Stops early when the grid has no free cell.
 */
void FieldStreamEffect::spawn_particles_on_arc()
{
    FieldStreamParticle* particle = 0;
    s32 index = 0;
    s32 count = static_cast<FieldStreamParticles*>(particle_grid)->speed_scale;

    for (s32 i = 0; i < count;)
    {
        FieldVec4B position;
        copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
        float along;
        float angle = random_angle();
        along = 0.5f * -length;
        float radius = this->radius * lib_cosine_degree9(angle);
        position.x = direction_x * along + direction_z * radius;
        position.y = this->radius * lib_sine_degree9(angle);
        position.z = direction_z * along - direction_x * radius;
        position += centre;
        s32 slot = image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                                reinterpret_cast<LibCommonGridCell**>(&particle), &index);

        if (slot == -1)
        {
            return;
        }

        FieldStreamTrail* cell = static_cast<FieldStreamTrail*>(particle_grid->cell_at(slot, 0));
        cell->position = reinterpret_cast<const FieldVec4A&>(position);
        float scale = random_hundredths(80, 120);
        along = scale * speed;
        position.x = direction_x * along;
        position.y = 0.0f;
        position.z = direction_z * along;
        cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
        particle->speed = drift_distance(position);
        set_drift_brightness(particle, resident_random_range(196, 255));
        FieldStreamParticle* claimed = particle;
        claimed->distance = 0.0f;
        claimed->size = 6.0f;
        claimed->lit = 0;
        set_drift_alpha(claimed, 128.0f);
        i++;
    }
}

/**
 * @brief Update the base; fill the whole tube with cells once, then start new cells at its entry on a timer, and
 *        boost or calm the grid as the script's grid effect flag changes.
 */
void FieldStreamEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        if (!(flags & FIELD_STREAM_FILLED))
        {
            flags |= FIELD_STREAM_FILLED;
            FieldVec4B position;
            position.w = 1.0f;
            FieldStreamParticle* particle = 0;
            s32 index = 0;
            float step = spawn_interval * (this->speed * g_frame_seconds);

            for (float offset = 0.0f; offset < length; offset += step)
            {
                copy_vector(reinterpret_cast<LibVector4*>(&position), reinterpret_cast<const LibVector4*>(&FieldVec4A(0.0f, 0.0f, 0.0f, 1.0f)));
                float angle = random_angle();
                float along = 0.5f * -length + offset;
                float radius = this->radius * lib_cosine_degree9(angle);
                position.x = direction_x * along + direction_z * radius;
                position.y = this->radius * lib_sine_degree9(angle);
                position.z = direction_z * along - direction_x * radius;
                position += centre;
                s32 slot = image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position),
                                             reinterpret_cast<LibCommonGridCell**>(&particle), &index);

                if (slot == -1)
                {
                    break;
                }

                FieldStreamTrail* cell = static_cast<FieldStreamTrail*>(particle_grid->cell_at(slot, 0));
                cell->position = reinterpret_cast<const FieldVec4A&>(position);
                float scale = random_hundredths(80, 120);
                along = scale * speed;
                position.x = direction_x * along;
                position.y = 0.0f;
                position.z = direction_z * along;
                cell->velocity = reinterpret_cast<const FieldVec4A&>(position);
                particle->speed = drift_distance(position);
                set_drift_brightness(particle, resident_random_range(196, 255));
                FieldStreamParticle* claimed = particle;
                claimed->distance = 0.0f;
                claimed->size = 6.0f;
                claimed->lit = 0;
                set_drift_alpha(claimed, 128.0f);
            }
        }

        float ticks = g_frame_ticks;
        spawn_timer -= ticks;

        if (spawn_timer <= 0.0f)
        {
            spawn_timer = spawn_interval;
            spawn_particles_on_arc();
        }

        FieldDisplayScript* context = g_field_context_ref->context->script;
        FieldStreamParticles* grid = static_cast<FieldStreamParticles*>(particle_grid);

        if (!(flags & FIELD_STREAM_BOOSTED) && context->variables[SCRIPT_VAR_GRID_EFFECT])
        {
            flags |= FIELD_STREAM_BOOSTED;
            grid->boosted = 1;
        }

        if ((flags & FIELD_STREAM_BOOSTED) && !context->variables[SCRIPT_VAR_GRID_EFFECT])
        {
            flags &= ~FIELD_STREAM_BOOSTED;
            grid->boosted = 0;
        }

        float scale = grid->speed_scale;

        if (flags & FIELD_STREAM_BOOSTED)
        {
            if (scale < 12.0f)
            {
                scale += 0.25f;
            }
        }
        else if (!(scale <= 1.0f))
        {
            scale -= 0.1f;

            if (scale < 1.0f)
            {
                scale = 1.0f;
            }
        }

        grid->speed_scale = scale;
    }
}

/**
 * @brief Set up the stream's tube, timing and colour.
 * @param length Length of the tube.
 * @param radius Radius of the tube.
 * @param spawn_interval Ticks between batches of new cells.
 * @param speed Flow speed.
 * @param position Centre of the tube.
 * @param angle Heading of the tube in radians.
 * @param color Packed colour, one byte per channel.
 */
void FieldStreamEffect::setup_placement(float length, float radius, u32 spawn_interval, float speed, const FieldVec4A* position,
                                       float angle, u32 color)
{
    this->length = length;
    this->radius = radius;
    this->spawn_interval = spawn_interval;
    this->speed = speed;
    centre = *position;
    this->angle = angle;
    this->color = color;
    direction_z = -lib_cosine_degree9(angle);
    direction_x = lib_sine_degree9(angle);
}

/**
 * @brief Set the image model to primitive kind 2 without blending, and turn its fog off.
 * @param target The image model.
 */
void FieldStreamEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(2, 0, 0, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;
}

/** @brief Destroy the object. */
FieldStreamEffect::~FieldStreamEffect()
{
}

/**
 * @brief Run one emission step; the stream emits from its own update.
 */
void FieldStreamEffect::emit_step()
{
}

/**
 * @brief Store how far a grid's cells travel and the direction they flow in.
 * @param grid Grid to set up.
 * @param length Distance a cell travels before it fades.
 * @param direction_z Flow direction's z component.
 * @param direction_x Flow direction's x component.
 */
static inline void set_grid_placement(FieldStreamParticles* grid, float length, float direction_z, float direction_x)
{
    grid->length = length;
    grid->direction_z = direction_z;
    grid->direction_x = direction_x;
}

/** @brief Create a 3000-cell, two-column grid in the resident heap with the stream's length, direction and colour. */
void FieldStreamEffect::create_grid()
{
    FieldStreamParticles* grid = new (0) FieldStreamParticles;

    if (grid)
    {
        void* heap = resident_exchange_allocation_heap(0);
        grid->resize(3000, 2);
        resident_exchange_allocation_heap(heap);

        u32 color = this->color;

        set_grid_placement(grid, length, direction_z, direction_x);
        grid->red_scale = (float)(color & 0xFF) / 256.0f;
        grid->green_scale = (float)((color >> 8) & 0xFF) / 256.0f;
        grid->blue_scale = (float)((color >> 16) & 0xFF) / 256.0f;
        particle_grid = grid;
    }
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldStreamParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldStreamParticleBatch::finish_pass()
{
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldStreamParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldStreamParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldStreamParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldStreamParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldStreamParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldStreamParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldStreamParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldStreamParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldStreamParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldStreamParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldStreamParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldStreamParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldStreamParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldStreamParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldStreamParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldStreamParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldStreamParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldStreamParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldStreamParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldStreamParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldStreamParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldStreamParticleBatch::get_emission_value()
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
void FieldStreamParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                      const FieldVector4* position_step,
                                                      const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                                      const FieldVector4* angle_step, const FieldVector4* radius_step)
{
}

/**
 * @brief Ignore a request to fill a secondary row from its cell.
 * @param cell Cell; unused.
 * @param row First secondary element; unused.
 * @param index Unused.
 * @param source Vector to copy; unused.
 */
void FieldStreamParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldStreamParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldStreamParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldStreamParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldStreamParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldStreamParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldStreamParticleBatch::on_image_cleared()
{
}

/** @brief Clear the links, owner and buffers. */
FieldStreamParticleArray::FieldStreamParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldStreamParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldStreamParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldStreamParticleArray::get_columns()
{
    return columns;
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 1.
 */
u32 FieldStreamParticleArray::feature_mask()
{
    return 1;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldStreamParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldStreamParticleArray::copy_settings(const FieldStreamParticleArray* other)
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
void FieldStreamParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldStreamParticle>(this, rows, columns);
}

/** @brief Construct the empty base. */
FieldStreamParticle::FieldStreamParticle()
{
}

/** @brief Destroy the object. */
FieldStreamParticle::~FieldStreamParticle()
{
}

/** @brief Free the buffers, then destroy the object. */
FieldStreamParticleArray::~FieldStreamParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always one.
 */
float FieldStreamParticleArray::bounds_padding()
{
    return 1.0f;
}
