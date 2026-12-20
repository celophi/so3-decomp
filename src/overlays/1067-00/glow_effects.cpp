#include "include_asm.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/1067-00/script_object.h"
#include "vu0.h"
#include "overlays/lib/vector_inlines.h"
#include "main/resident_data.h"
#include "overlays/lib/image_model.h"
#include "main/main.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/field_sounds_inlines.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/1067-00/glow_effects.h"
#include "overlays/1067-00/door_state.h"

// TODO: The game inlines the whole FieldPlacedSound constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).

FieldGlowParticles::~FieldGlowParticles()
{
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
u32 FieldGlowParticleBatch::feature_mask()
{
    return 3;
}

/**
 * @brief Restart the batch at the first row.
 * @param model Image model starting the pass; unused.
 */
void FieldGlowParticleBatch::reset_cursor(FieldScaledImageModel* model)
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 2500.
 */
float FieldGlowParticleBatch::bounds_padding()
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
s32 FieldGlowParticleBatch::cells_changed()
{
    return 1;
}

/**
 * @brief Get a glow's per-frame velocity.
 * @param cell Glow to read.
 * @return The glow's velocity.
 */
static inline FieldVec4B* field_glow_velocity(FieldGlowParticle* cell)
{
    return &cell->velocity;
}

/**
 * @brief Move each live glow (and its tail) by its velocity, damping the velocity unless it floats; emit the glow and
 *        its tail, grow the vf26/vf27 bounds, fade it with its timer and retire it when the timer runs out.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records, two per glow.
 * @return Entries used.
 */
s32 FieldGlowParticles::fill_batch(s32 capacity, void* output)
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

        FieldGlowParticle* cell = reinterpret_cast<FieldGlowParticle*>(cells + cursor * sizeof(FieldGlowParticle));

        if (cell->trailing)
        {
            cell->tail += *field_glow_velocity(cell);

            if (!cell->floating)
            {
                *field_glow_velocity(cell) *= 0.85f;
            }
        }

        cell->position += *field_glow_velocity(cell);

        if (!cell->floating)
        {
            *field_glow_velocity(cell) *= 0.75f;
        }

        record[0].position.set(cell->position);
        vu0_load_vf1(&record[0].position);
        FieldVec4B* attributes = &cell->colour;
        record[0].colour.set(*attributes);
        field_copy_vector(&record[0].size, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        FieldVec4B* tail = &cell->tail;
        record[1].position.set(*tail);
        field_copy_vector(&record[1].colour, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        field_copy_vector(&record[1].size, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        FieldVec4B* colour = &cell->colour;
        float duration = cell->duration;
        colour->w = 128.0f * cell->timer / duration;
        float timer = cell->timer;
        cell->timer = timer - 60.0f * g_frame_seconds;

        if (cell->timer <= 0.0f)
        {
            live_cells->reset(cursor);
        }

        record += columns;
        cursor++;
        processed += columns;
    }

    return processed;
}

/**
 * @brief Scale a vector in place.
 * @param v Vector to scale.
 * @param scale Factor for all four components.
 * @return Copy of the scaled vector.
 */
static inline FieldVec4A scale_offset(FieldVec4A* v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    v->w *= scale;
    return *v;
}

/**
 * @brief Burst glows from a position: a ring of 64 white glows spread around the rotation given by the target angles,
 *        then 32 floating orange sparks with random velocities.
 * @param position Centre of the burst.
 * @param target Euler angles orienting the ring.
 */
void FieldEffect::burst_glows(FieldVec4A* position, FieldVec4A* target)
{
    FieldVec4A rotation;
    lib_quaternion_from_euler(reinterpret_cast<FieldVec4B*>(&rotation), &target->x);
    LibMatrix44Value matrix = lib_quaternion_to_matrix(reinterpret_cast<const FieldVec4B&>(rotation));
    FieldGlowParticle* cell = 0;
    s32 index = 0;
    FieldVec4A offset;
    float angle = 0.0f;
    offset.y = 0.0f;
    offset.w = 1.0f;

    for (s32 i = 0; i < 64; i++, angle += 0.09817477f)
    {
        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibCommonGridCell**>(&cell), &index) != -1)
        {
            reinterpret_cast<FieldVec4A&>(cell->tail) = *position;
            float radius = resident_random_range(50, 100);
            offset.x = radius * lib_cosine_degree9(angle);
            offset.z = radius * lib_sine_degree9(angle);
            lib_transform_vector(&matrix, &offset, &cell->velocity);
            offset.x *= 0.75f;
            offset.z *= 0.75f;
            lib_transform_vector(&matrix, &offset, &cell->velocity);
            float shade = resident_random_range(0x80, 0xFF);
            reinterpret_cast<FieldVec4A&>(cell->colour) = FieldVec4A(shade, shade, shade, 128.0f);
            cell->size = resident_random_range(1, 5);
        }
    }

    for (s32 i = 0; i < 32; i++)
    {
        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibCommonGridCell**>(&cell), &index) != -1)
        {
            cell->timer = 20.0f;
            cell->duration = 20.0f;
            reinterpret_cast<FieldVec4A&>(cell->tail) = *position;
            offset.x = resident_random_range(-32, 32);
            offset.y = resident_random_range(-32, 32);
            offset.z = resident_random_range(-32, 32);
            reinterpret_cast<FieldVec4A&>(cell->velocity) = offset;
            reinterpret_cast<FieldVec4A&>(cell->velocity) = scale_offset(&offset, 0.75f);
            float green = resident_random_range(0x40, 0x80);
            reinterpret_cast<FieldVec4A&>(cell->colour) = FieldVec4A(255.0f, 2.0f * green, green, 128.0f);
            cell->floating = 1;
            cell->size = 1.0f;
        }
    }
}

/** Effect whose 150-cell FieldGlowParticles grid holds the glows burst_glows throws (vtable D_156E20 in main data). */
class FieldGlowEffect : public FieldParticleEffect
{
public:
    /** @brief Start with key 7. */
    FieldGlowEffect()
    {
        key = 7;
    }

    /** @brief Destroy the object. */
    virtual ~FieldGlowEffect();

    /**
     * @brief Run one emission step; nothing to do here.
     */
    virtual void emit_step();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update. */
    virtual void update();
};

/** @brief Run the base update. */
void FieldGlowEffect::update()
{
    FieldEffect::update();

    if (model_created)
    {
        return;
    }
}

/**
 * @brief Set up the linked image model: primitive 2, fog off, flags.
 * @param target Linked image model.
 */
void FieldGlowEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(2, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;
}

// TODO: The game inlines the whole FieldPlacedSound constructor chain here, two levels more than the unit's
// default depth, so this function gets inline_depth(6).
#pragma push
#pragma inline_depth(6)
/**
 * @brief Release the object once the field is suspended; otherwise start the sound and fade, burst the glows once the
 *        child is live, and release the object when its glows are gone.
 */
void FieldGlowBurst::update()
{
    if (g_field_context_ref->context->is_suspended)
    {
        release();
        return;
    }

    switch (step)
    {
    case 0:
        step++;

        if (!silent)
        {
            FieldPlacedSound* sound = new (0) FieldPlacedSound;

            if (!sound)
            {
                return;
            }

            sound->place_sound(-1, &position, 0x168, 0x7F, -0x180, 0);
            g_field_context_ref->context->sounds->append_node(sound, -1);
        }

        start_screen_transition(g_field_context_ref->context->script, 0, 0x20FFFFFF, 0xFFFFFF, 0, 0, 0, 20.0f, 0.0f, 0.0f);
        break;
    case 1:
        if (glow_effect != 0 && static_cast<FieldEffect*>(glow_effect)->model_created)
        {
            static_cast<FieldEffect*>(glow_effect)->burst_glows(&position, &angles);
            step++;
        }

        break;
    case 2:
        if (release_when_done && !static_cast<FieldEffect*>(glow_effect)->has_set_bits())
        {
            release();
        }

        break;
    }
}
#pragma pop

void FieldGlowBurst::release()
{
    if (glow_effect != 0)
    {
        lib_object_detach_owner(glow_effect);
        glow_effect->release();
        glow_effect = 0;
    }

    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}

/** @brief Create the glow effect child and add it to the context's effect list. */
FieldGlowBurst::FieldGlowBurst()
{
    glow_effect = new FieldGlowEffect;

    if (glow_effect == 0)
    {
        return;
    }

    g_field_context_ref->context->effects->append_node(glow_effect, -1);
    step = 0;
    release_when_done = 1;
    silent = 0;
}

FieldGlowEffect::~FieldGlowEffect()
{
}

/**
 * @brief Run one emission step; nothing to do here.
 */
void FieldGlowEffect::emit_step()
{
}

/** @brief Create the grid for this object. */
void FieldGlowEffect::create_grid()
{
    FieldGlowParticles* grid = new (0) FieldGlowParticles;

    if (grid)
    {
        grid->resize(150, 2);
        particle_grid = grid;
    }
}

FieldGlowBurst::~FieldGlowBurst()
{
}

/**
 * @brief Report this burst's default list kind.
 * @return Always 4.
 */
s32 FieldGlowBurst::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Report the value handed back with a claimed cell.
 * @return Always zero.
 */
s32 FieldGlowParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldGlowParticleBatch::finish_pass()
{

}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldGlowParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldGlowParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldGlowParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{

}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldGlowParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldGlowParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldGlowParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldGlowParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldGlowParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldGlowParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldGlowParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldGlowParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldGlowParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldGlowParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldGlowParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldGlowParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldGlowParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldGlowParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldGlowParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldGlowParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldGlowParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldGlowParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldGlowParticleBatch::get_emission_value()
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
void FieldGlowParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                    const FieldVector4* position_step, const FieldVector4* angle_pair,
                                                    const FieldVector4* axis_radii, const FieldVector4* angle_step,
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
void FieldGlowParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldGlowParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldGlowParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldGlowParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldGlowParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldGlowParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldGlowParticleBatch::on_image_cleared()
{
}

FieldGlowParticleArray::FieldGlowParticleArray()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    live_cells = 0;
    sub_elements = 0;
    sub_element_storage = 0;
}

void* FieldGlowParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldGlowParticle);
}

void* FieldGlowParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldGlowParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldGlowParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldGlowParticleArray::get_columns()
{
    return columns;
}

u32 FieldGlowParticleArray::feature_mask()
{
    return 1;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldGlowParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldGlowParticleArray::copy_settings(const FieldGlowParticleArray* other)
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
void FieldGlowParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldGlowParticle>(this, rows, columns);
}

FieldGlowParticle::FieldGlowParticle()
{
    timer = 15.0f;
    duration = 15.0f;
    trailing = 0;
    floating = 0;
}

FieldGlowParticle::~FieldGlowParticle()
{
}

FieldGlowParticleArray::~FieldGlowParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

float FieldGlowParticleArray::bounds_padding()
{
    return 1.0f;
}

/** @brief Detach the object and add it to the resident release queue. */
void FieldDoor::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}
