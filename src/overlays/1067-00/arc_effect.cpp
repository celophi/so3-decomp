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

enum
{
    FIELD_STREAM_BOOSTED = 1 << 0,
    FIELD_STREAM_FILLED = 1 << 1
};

struct FieldStreamLengthView
{
    u8 pad[0x2C];
    float length;
};

struct FieldEntry50
{
    u8 data[0x50];
};

struct FieldStreamArrayView
{
    u8 pad[0x14];
    FieldEntry50* cells;
};

/** @brief Destroy the object. */
FieldStreamParticles::~FieldStreamParticles()
{
}

int stream_feature_mask(void* object)
{
    return 3;
}

void FieldWord28::reset_stream_cursor()
{
    cursor = 0;
}

float stream_bounds_padding(const FieldStreamLengthView* self)
{
    return self->length;
}

int stream_cells_changed(void* object)
{
    return 1;
}

FieldCell40* FieldGrid40::get_stream_row_element(s32 row, s32 column)
{
    return &cells[row * (width - 1) + column];
}

FieldEntry50* get_cell(FieldStreamArrayView* self, s32 index)
{
    return &self->cells[index];
}

/** A stream cell's secondary element: the far end of its line and the cell's velocity. */
struct FieldStreamTrail
{
    u8 unk00[0x10];
    FieldVec4A position;
    u8 unk20[0x10];
    FieldVec4A velocity;
};

/** The fields FieldStreamParticles's pass reads from each 80-byte FieldStreamParticle cell. */
struct FieldStreamCell
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A colour;
    float brightness;
    float distance;
    float speed;
    float size;
    u8 lit : 1;
};

/**
 * @brief Find a particle's colour.
 * @param particle Particle to read.
 * @return Its colour.
 */
static inline FieldVec4A* drift_colour(FieldStreamCell* particle)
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
s32 FieldStreamParticles::func_slot18(s32 capacity, void* output)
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

        FieldStreamCell* particle = static_cast<FieldStreamCell*>(row_at(cursor));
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
static inline void set_drift_alpha(FieldStreamCell* particle, float alpha)
{
    set_drift_colour(&particle->colour, &FieldVec4A(0.0f, 0.0f, 0.0f, alpha));
}

/**
 * @brief Set a particle's brightness.
 * @param particle Particle to update.
 * @param brightness New brightness.
 */
static inline void set_drift_brightness(FieldStreamCell* particle, float brightness)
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
    FieldStreamCell* particle = 0;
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
                                                reinterpret_cast<LibClass174228**>(&particle), &index);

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
        FieldStreamCell* claimed = particle;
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
            FieldStreamCell* particle = 0;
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
                                             reinterpret_cast<LibClass174228**>(&particle), &index);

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
                FieldStreamCell* claimed = particle;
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

        ResidentContextScript* context = g_field_context_ref->context->script;
        FieldStreamParticles* grid = static_cast<FieldStreamParticles*>(particle_grid);

        if (!(flags & FIELD_STREAM_BOOSTED) && context->grid_effect_enabled)
        {
            flags |= FIELD_STREAM_BOOSTED;
            grid->boosted = 1;
        }

        if ((flags & FIELD_STREAM_BOOSTED) && !context->grid_effect_enabled)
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
void FieldStreamEffect::setup_model(LibObject1751A0* target)
{
    target->set_primitive(2, 0, 0, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;
}

/** @brief Destroy the object. */
FieldStreamEffect::~FieldStreamEffect()
{
}

void func_002C1370(void* object)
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

int stream_cell_value(void* object)
{
    return 0;
}

void stream_finish_pass(void* object)
{
}

float stream_batch_bounds_padding(void* object)
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

void func_002C15B0(void* object)
{
}

void stream_ignore_frames(void* object)
{
}

void func_002C15D0(void* object)
{
}

void func_002C15E0(void* object)
{
}

void func_002C15F0(void* object)
{
}

void func_002C1600(void* object)
{
}

int func_002C1610(void* object)
{
    return 0;
}

void func_002C1620(void* object)
{
}

void func_002C1630(void* object)
{
}

void func_002C1640(void* object)
{
}

int func_002C1650(void* object)
{
    return 0;
}

void func_002C1660(void* object)
{
}

void func_002C1670(void* object)
{
}

void func_002C1680(void* object)
{
}

void func_002C1690(void* object)
{
}

void func_002C16A0(void* object)
{
}

int func_002C16B0(void* object)
{
    return 0;
}

void func_002C16C0(void* object)
{
}

int func_002C16D0(void* object)
{
    return 0;
}

void func_002C16E0(void* object)
{
}

float func_002C16F0(void* object)
{
    return 0.0f;
}

void func_002C1700(void* object)
{
}

void func_002C1710(void* object)
{
}

int func_002C1720(void* object)
{
    return 0;
}

void func_002C1730(void* object)
{
}

int func_002C1740(void* object)
{
    return 0;
}

void func_002C1750(void* object)
{
}

float func_002C1760(void* object)
{
    return 0.0f;
}

void stream_on_image_cleared(void* object)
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

u32 FieldWord1C::get_stream_live_cells() const
{
    return value;
}

u32 FieldWord0C::get_stream_row_count() const
{
    return value;
}

u32 FieldWord10::get_stream_column_count() const
{
    return value;
}

int stream_array_feature_mask(void* object)
{
    return 1;
}

bool FieldWord14::has_stream_storage() const
{
    return value != 0;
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

float stream_array_bounds_padding(void* object)
{
    return 1.0f;
}
