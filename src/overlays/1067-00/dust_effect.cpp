#include "include_asm.h"
#include "vu0.h"
#include "overlays/1067-00/dust_effect.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/particle_effects.h"
#include "main/resident_data.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/heap_probe.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"

FieldFootstepDustParticles::~FieldFootstepDustParticles()
{
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 3.
 */
s32 FieldFootstepDustParticleBatch::feature_mask() const
{
    return 3;
}

/** @brief Restart the batch at the first row. */
void FieldFootstepDustParticleBatch::reset_cursor()
{
    cursor = 0;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 2500.
 */
float FieldFootstepDustParticleBatch::bounds_padding() const
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

/**
 * @brief Report whether the cells changed since the last pass.
 * @return Always one.
 */
u8 FieldFootstepDustParticleBatch::cells_changed() const
{
    return 1;
}

/**
 * @brief Copy the live cells into the output, grow the vf26/vf27 bounds, fade each cell in to its limit and then out
 *        again (retiring it once transparent), and move and grow it.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldFootstepDustParticles::fill_batch(s32 capacity, void* output)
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

        FieldFootstepDustParticle* cell = reinterpret_cast<FieldFootstepDustParticle*>(cells + cursor * sizeof(FieldFootstepDustParticle));
        record->position.set(cell->position);
        record->colour.set(cell->color);
        record->size.x = 0.0f;
        record->size.y = record->size.z = cell->size;
        record->size.w = 0.0f;
        // TODO: Nothing loads vf1 first, so the bounds grow by whatever vf1 last held; I think the game dropped the load.
        vu0_extend_bounds_vf1();
        float alpha;

        if (cell->fading)
        {
            alpha = cell->alpha - 50.0f * g_frame_seconds;

            if (alpha <= 0.0f)
            {
                alpha = 0.0f;
                live_cells->reset(cursor);
            }
        }
        else
        {
            float current = cell->alpha;
            float limit = cell->alpha_limit;
            alpha = 400.0f * g_frame_seconds + current;

            if (!(alpha < limit))
            {
                cell->fading = 1;
                alpha = limit;
            }
        }

        cell->alpha = alpha;
        record->colour.w = alpha;
        // TODO: The game adds through FieldVec4B's operator, so I think the cell's position really is a FieldVec4B.
        reinterpret_cast<FieldVec4B&>(cell->position) += cell->velocity * g_frame_seconds;
        float size = cell->size;
        size += 0.1f * g_frame_seconds;
        cell->size = size;
        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

/** @brief Do nothing in place of writing the batch's second stream. */
void FieldFootstepDustParticleBatch::skip_second_stream()
{
}

/** The fields spawn_grey_cells fills in on each claimed 0x90-byte FieldFootstepDustParticle cell. */
struct FieldGreyDriftCell
{
    u8 unk00[0x20];
    FieldVec4A colour;
    u8 unk30[0x30];
    float size;
    float alpha;
    float alpha_limit;
    u8 unk6c[4];
    FieldVec4A velocity;
    u8 fading : 1;
    u8 unk80_1_7 : 7;
};

/**
 * @brief Give a claimed cell its colour, a full size and a random peak alpha, and start it fading in from transparent.
 * @param cell Claimed cell.
 * @param colour Cell colour.
 */
static inline void fill_drift_cell(FieldGreyDriftCell* cell, const FieldVec4A& colour)
{
    cell->colour = colour;
    cell->size = 1.0f;
    cell->alpha_limit = resident_random_range(64, 128);
    cell->alpha = 0.0f;
    cell->fading = false;
}

// TODO: The cast only matches one inline level down (the cell pointer has to be numbered after the hoisted vector
// addresses), so I think the original went through two helpers here.
/**
 * @brief Start a cell that a grid claim handed back.
 * @param claimed Claimed cell.
 * @param colour Cell colour.
 */
static inline void start_drift_cell(LibCommonGridCell* claimed, const FieldVec4A& colour)
{
    fill_drift_cell(reinterpret_cast<FieldGreyDriftCell*>(claimed), colour);
}

/**
 * @brief Spawn drifting grey cells at a point.
 * @param position Spawn point.
 * @param direction Base drift direction; x and z are scaled randomly and y is replaced.
 * @param count Number of cells to try to claim.
 */
void FieldEffect::spawn_grey_cells(const FieldVec4A* position, const FieldVec4A* direction, s32 count)
{
    for (s32 i = 0; i < count; i++)
    {
        LibCommonGridCell* claimed;
        s32 index = 0;

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(position), &claimed, &index) == -1)
        {
            continue;
        }

        FieldVec4A velocity;
        float shade = resident_random_range(0xAC, 0xFF);
        FieldVec4A colour(shade, shade, shade, 0.0f);
        start_drift_cell(claimed, colour);
        velocity = *direction;
        velocity.x *= resident_random_range(3, 12);
        velocity.y = resident_random_range(0, 20) / 10.0f;
        velocity.z *= resident_random_range(3, 12);
        reinterpret_cast<FieldGreyDriftCell*>(claimed)->velocity = velocity;
        reinterpret_cast<FieldGreyDriftCell*>(claimed)->size = resident_random_range(10, 60) / 100.0f;
    }
}

/**
 * @brief Test whether a list walk has come back to its head.
 * @param head List head.
 * @param current Current entry.
 * @return True at the head.
 */
static inline bool field_list_at_head(const FieldListLinks* head, const FieldListLinks* current)
{
    if (head == current)
    {
        return true;
    }

    return false;
}

/**
 * @brief Measure a vector's xyz length.
 * @param v Vector to measure.
 * @return Its xyz length.
 */
static inline float field_vector_length(const FieldVec4A* v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, v);
    return out.x;
}

/**
 * @brief Test whether an actor is in a state that raises no dust.
 * @param actor Actor to test.
 * @return Nonzero when one of the blocking actor flags is set.
 */
static inline s32 field_actor_dust_blocked(const FieldCharacterActor* actor)
{
    if (actor->actor_flags & (ACTOR_FLAG_NO_DUST | ACTOR_FLAG_NO_FOOT_EFFECTS))
    {
        return 1;
    }

    return 0;
}

/**
 * @brief Run the effect update, then kick up dust behind the moving actors' feet: every 32 ticks of an actor's timer
 *        while it moves or is airborne, every 256 ticks while it stands.
 */
void FieldEffect::kick_up_dust()
{
    this->FieldEffect::update();

    if (!model_created)
    {
        return;
    }

    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (field_list_at_head(head, current))
        {
            break;
        }

        FieldCharacterActor* actor = static_cast<FieldCharacterActor*>(current);

        if (!(actor->type_flags & FIELD_TYPE_CHARACTER))
        {
            continue;
        }

        LibTransformOwner* attachment =
            reinterpret_cast<LibTransformOwner*>(get_look_at_head(actor));

        u8 blocked = field_actor_dust_blocked(actor);

        if (blocked || !attachment || !actor->is_active())
        {
            continue;
        }

        s32 timer = (s32)actor->idle_time;
        float speed = field_vector_length(&actor->displacement);

        if (!(speed <= 208.33334f * g_frame_seconds && actor->blink_timer <= 0.0f))
        {
            if (timer & 0x1F)
            {
                continue;
            }
        }
        else if (timer & 0xFF)
        {
            continue;
        }

        FieldVec4A direction(resident_random_range(-50, 50) / 100.0f, 0.0f, resident_random_range(50, 100) / 100.0f, 1.0f);

        if (!attachment->matrix_ready)
        {
            attachment->update_transform_matrix();
        }

        LibMatrix44Value matrix;
        matrix.set(*attachment->get_transform_matrix());
        matrix.m[0][3] = 0.0f;
        matrix.m[1][3] = 0.0f;
        matrix.m[2][3] = 0.0f;
        lib_transform_vector(&matrix, &direction, &direction);
        direction.w = 1.0f;
        lib_normalize4(&direction.x);
        FieldVec4B position;
        const FieldVec4B& offset = FieldVec4B(3.0f, 0.0f, 13.0f, 1.0f);
        position.set(offset);
        matrix.set(*attachment->get_transform_matrix());
        lib_transform_vector(&matrix, &position, &position);
        spawn_grey_cells(reinterpret_cast<const FieldVec4A*>(&position), &direction, 2);
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
 * @param target Linked image model.
 */
void FieldFootstepDustEffect::setup_model(LibImageModel* target)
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
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>((reinterpret_cast<u32>(data) + 0x7F) & ~0x7F), 1);
    }
}

/**
 * @brief Update the controller: on the first update, create the footstep dust effect and add it to the field's
 *        effect list; if the allocation fails, try again next update.
 */
void FieldFootstepDustController::update()
{
    if (started)
    {
        return;
    }

    if (effect == 0)
    {
        effect = new FieldFootstepDustEffect;

        if (effect == 0)
        {
            return;
        }

        g_field_context_ref->context->effects->append_node(effect, -1);
    }

    started = 1;
}

/** @brief Destroy the object. */
FieldFootstepDustEffect::~FieldFootstepDustEffect()
{
}

/** @brief Create a grid of 200 single-column cells. */
void FieldFootstepDustEffect::create_grid()
{
    FieldFootstepDustParticles* grid = new (0) FieldFootstepDustParticles;

    if (grid)
    {
        grid->resize(200, 1);
        particle_grid = grid;
    }
}

FieldFootstepDustController::~FieldFootstepDustController()
{
}

/** @brief Clear the controller's state bit. */
void FieldFootstepDustController::clear_state_bit()
{
    started = 0;
}

/**
 * @brief Advance the active cells' frame vectors and playback state into an output batch.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
void FieldAnimatedFootstepDustParticleBatch::advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector)
{
    advance_frame_batch<FieldFootstepDustParticle>(this, capacity, output, preserve_row_vector);
}

/**
 * @brief Bind the frame header and records, playing the frames unless the header holds a single frame.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void FieldAnimatedFootstepDustParticleBatch::bind_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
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
s32 FieldFootstepDustParticleBatch::cell_value()
{
    return 0;
}

/**
 * @brief Do nothing when an image model finishes a draw pass.
 */
void FieldFootstepDustParticleBatch::finish_pass()
{
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always 100.
 */
float FieldFootstepDustParticleBatch::batch_bounds_padding()
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

/**
 * @brief Ignore a particle size; the bounds padding is fixed.
 * @param value Particle size; unused.
 */
void FieldFootstepDustParticleBatch::set_particle_size(float value)
{
}

/**
 * @brief Take a frame header and records without keeping them.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void FieldFootstepDustParticleBatch::ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records)
{
}

/**
 * @brief Ignore a trail colour mode; these cells draw no trails.
 * @param value Trail colour mode; unused.
 */
void FieldFootstepDustParticleBatch::set_trail_color_mode(u8 value)
{
}

/**
 * @brief Ignore a trail alpha step; these cells draw no trails.
 * @param value Alpha step; unused.
 */
void FieldFootstepDustParticleBatch::set_trail_alpha_step(float value)
{
}

/**
 * @brief Ignore a trail spacing; these cells draw no trails.
 * @param value Trail spacing; unused.
 */
void FieldFootstepDustParticleBatch::set_trail_spacing(float value)
{
}

/**
 * @brief Ignore a primary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldFootstepDustParticleBatch::set_primary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no primary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldFootstepDustParticleBatch::get_primary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a primary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldFootstepDustParticleBatch::set_primary_emission_count(u8 value)
{
}

/**
 * @brief Ignore primary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldFootstepDustParticleBatch::set_primary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a secondary emitter; this grid emits nothing.
 * @param value Emitter; unused.
 */
void FieldFootstepDustParticleBatch::set_secondary_emitter(LibParticleEmitter* value)
{
}

/**
 * @brief Report that the grid keeps no secondary emitter.
 * @return Always null.
 */
LibParticleEmitter* FieldFootstepDustParticleBatch::get_secondary_emitter() const
{
    return 0;
}

/**
 * @brief Ignore a secondary emission count; this grid emits nothing.
 * @param value Entry count; unused.
 */
void FieldFootstepDustParticleBatch::set_secondary_emission_count(u8 value)
{
}

/**
 * @brief Ignore a secondary emission interval; this grid emits nothing.
 * @param value Interval in seconds; unused.
 */
void FieldFootstepDustParticleBatch::set_secondary_emission_interval(float value)
{
}

/**
 * @brief Ignore a secondary emission offset scale; this grid emits nothing.
 * @param value Offset scale; unused.
 */
void FieldFootstepDustParticleBatch::set_secondary_emission_scale(float value)
{
}

/**
 * @brief Ignore secondary emission flags; this grid emits nothing.
 * @param value FieldEmissionInputFlags bits; unused.
 */
void FieldFootstepDustParticleBatch::set_secondary_emission_flags(u8 value)
{
}

/**
 * @brief Ignore a light list; this grid keeps none.
 * @param value Light list; unused.
 */
void FieldFootstepDustParticleBatch::set_lights(FieldGridLightList* value)
{
}

/**
 * @brief Report that the grid keeps no light list.
 * @return Always null.
 */
FieldGridLightList* FieldFootstepDustParticleBatch::get_lights()
{
    return 0;
}

/**
 * @brief Ignore a collider list; this grid keeps none.
 * @param value Collider list; unused.
 */
void FieldFootstepDustParticleBatch::set_colliders(FieldGridColliderList* value)
{
}

/**
 * @brief Report that the grid keeps no collider list.
 * @return Always null.
 */
FieldGridColliderList* FieldFootstepDustParticleBatch::get_colliders()
{
    return 0;
}

/**
 * @brief Ignore an emission value; this grid emits nothing.
 * @param value Emission value; unused.
 */
void FieldFootstepDustParticleBatch::set_emission_value(float value)
{
}

/**
 * @brief Report the emission value of a grid that emits nothing.
 * @return Always zero.
 */
float FieldFootstepDustParticleBatch::get_emission_value()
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
void FieldFootstepDustParticleBatch::position_secondary_row(void* cell, FieldGridSubElement* row, s32 index,
                                                            const FieldVector4* position_step,
                                                            const FieldVector4* angle_pair,
                                                            const FieldVector4* axis_radii,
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
void FieldFootstepDustParticleBatch::fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source)
{
}

/**
 * @brief Report the trail colour mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldFootstepDustParticleBatch::get_trail_color_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail mode; these cells draw no trails.
 * @param value Trail mode; unused.
 */
void FieldFootstepDustParticleBatch::set_trail_mode(u8 value)
{
}

/**
 * @brief Report the trail mode of a grid without trails.
 * @return Always zero.
 */
u8 FieldFootstepDustParticleBatch::get_trail_mode()
{
    return 0;
}

/**
 * @brief Ignore a trail scale; these cells draw no trails.
 * @param value Trail scale; unused.
 */
void FieldFootstepDustParticleBatch::set_trail_scale(float value)
{
}

/**
 * @brief Report the trail scale of a grid without trails.
 * @return Always zero.
 */
float FieldFootstepDustParticleBatch::get_trail_scale()
{
    return 0.0f;
}

/**
 * @brief Do nothing when the image model clears its image.
 */
void FieldFootstepDustParticleBatch::on_image_cleared()
{
}

FieldFootstepDustParticleArray::FieldFootstepDustParticleArray()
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
void* FieldFootstepDustParticleArray::row_at(s32 index)
{
    return cells + index * sizeof(FieldFootstepDustParticle);
}

/**
 * @brief Address a cell's secondary element.
 * @param row Cell index.
 * @param column Element index, counted from the cell.
 * @return The element.
 */
void* FieldFootstepDustParticleArray::cell_at(s32 row, s32 column)
{
    return sub_elements + (row * (columns - 1) + column) * sizeof(FieldGridSubElement);
}

/**
 * @brief Get the live-cell bit set.
 * @return The bit set.
 */
FieldGridBitset* FieldFootstepDustParticleArray::get_live_cells()
{
    return live_cells;
}

/**
 * @brief Get the row count.
 * @return Rows allocated.
 */
s32 FieldFootstepDustParticleArray::get_cell_count()
{
    return cell_count;
}

/**
 * @brief Get the column count.
 * @return Secondary elements per cell plus one.
 */
s32 FieldFootstepDustParticleArray::get_columns()
{
    return columns;
}

/**
 * @brief Report the cell features the emitters may fill in.
 * @return The mask 0x20.
 */
u32 FieldFootstepDustParticleArray::feature_mask()
{
    return 0x20;
}

/**
 * @brief Report whether the cells are allocated.
 * @return Nonzero once the cells exist.
 */
s32 FieldFootstepDustParticleArray::has_storage()
{
    return cells != 0;
}

/**
 * @brief Copy another grid's size and reallocate this grid to match.
 * @param other Grid whose size is copied.
 */
void FieldFootstepDustParticleArray::copy_settings(const FieldFootstepDustParticleArray* other)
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
void FieldFootstepDustParticleArray::resize(s32 rows, s32 columns)
{
    resize_particle_grid<FieldFootstepDustParticle>(this, rows, columns);
}

FieldFootstepDustParticle::FieldFootstepDustParticle()
{
}

FieldFootstepDustParticle::~FieldFootstepDustParticle()
{
}

FieldFootstepDustParticleArray::~FieldFootstepDustParticleArray()
{
    delete[] cell_storage;
    delete live_cells;
    delete[] sub_element_storage;
}

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @return Always one.
 */
float FieldFootstepDustParticleArray::bounds_padding()
{
    return 1.0f;
}
