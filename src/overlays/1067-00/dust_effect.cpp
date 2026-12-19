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

s32 FieldFootstepDustParticlesView::feature_mask() const
{
    return 3;
}

void FieldFootstepDustParticlesView::reset_cursor()
{
    cursor = 0;
}

float FieldFootstepDustParticlesView::bounds_padding() const
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

u8 FieldFootstepDustParticlesView::cells_changed() const
{
    return 1;
}

/** The fields FieldFootstepDustParticles's pass reads from each 0x90-byte FieldFootstepDustParticle cell. */
struct FieldFootstepDustCell
{
    u8 unk00[0x10];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    float size;
    float alpha;
    float alpha_limit;
    u8 unk6c[4];
    FieldVec4B velocity;
    u8 fading : 1;
    u8 unk80_1_7 : 7;
};

/**
 * @brief Copy the live cells into the output, grow the vf26/vf27 bounds, fade each cell in to its limit and then out
 *        again (retiring it once transparent), and move and grow it.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldFootstepDustParticles::func_slot18(s32 capacity, void* output)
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

        FieldFootstepDustCell* cell = reinterpret_cast<FieldFootstepDustCell*>(cells + cursor * sizeof(FieldFootstepDustCell));
        record->position.set(cell->position);
        record->colour.set(cell->colour);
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
        cell->position += cell->velocity * g_frame_seconds;
        float size = cell->size;
        size += 0.1f * g_frame_seconds;
        cell->size = size;
        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
}

void FieldFootstepDustParticlesView::skip_second_stream()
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
static inline void start_drift_cell(LibClass174228* claimed, const FieldVec4A& colour)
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
        LibClass174228* claimed;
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

    FieldListLinks* head = static_cast<FieldListLinks*>(g_field_context_ref->context->object_manager);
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
            reinterpret_cast<LibTransformOwner*>(get_look_at_head(reinterpret_cast<FieldCharacterLookAtView*>(actor)));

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
        func_00433730(&matrix, &direction, &direction);
        direction.w = 1.0f;
        func_004CF640(&direction.x);
        FieldVec4B position;
        const FieldVec4B& offset = FieldVec4B(3.0f, 0.0f, 13.0f, 1.0f);
        position.set(offset);
        matrix.set(*attachment->get_transform_matrix());
        func_00433730(&matrix, &position, &position);
        spawn_grey_cells(reinterpret_cast<const FieldVec4A*>(&position), &direction, 2);
    }
}

/**
 * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
 * @param target Linked image model.
 */
void FieldFootstepDustEffect::setup_model(LibObject1751A0* target)
{
    target->set_primitive(3, 1, 1, 0.5f);
    target->set_fog_enabled(0);
    target->unkadf = 0;
    target->unkabc = 0.0f;
    target->unkae0 = 1;
    target->unkaa4 = 1.0f;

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
    if (unk1C_0)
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

        static_cast<FieldEffectList*>(g_field_context_ref->context->effects)->append_node(effect, -1);
    }

    unk1C_0 = 1;
}

struct FieldAnimatedFootstepDustBatchView
{
    u8 pad[0x2C];
    const u8* frame_header;
    s32 frame_records;
    u8 skip_frame_playback;
};

struct FieldEntry90
{
    u8 data[0x90];
};

struct FieldFootstepDustArrayView
{
    u8 pad[0x14];
    FieldEntry90* cells;
};

struct FieldSignedWord1C
{
    u8 pad[0x1C];
    s32 value;
};

struct FieldSignedWord0C
{
    u8 pad[0xC];
    s32 value;
};

struct FieldSignedWord10
{
    u8 pad[0x10];
    s32 value;
};

struct FieldPointer14
{
    u8 pad[0x14];
    void* value;
};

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
    unk1C_0 = 0;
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

void bind_footstep_dust_frames(FieldAnimatedFootstepDustBatchView* batch, const u8* header, s32 records)
{
    batch->frame_header = header;
    batch->frame_records = records;

    if (*batch->frame_header == 1)
    {
        batch->skip_frame_playback = 1;
    }
    else
    {
        batch->skip_frame_playback = 0;
    }
}

int footstep_dust_cell_value(void* object)
{
    return 0;
}

void footstep_dust_finish_pass(void* object)
{
}

float footstep_dust_batch_bounds_padding(void* object)
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

void func_002BF460(void* object)
{
}

void footstep_dust_ignore_frames(void* object)
{
}

void func_002BF480(void* object)
{
}

void func_002BF490(void* object)
{
}

void func_002BF4A0(void* object)
{
}

void func_002BF4B0(void* object)
{
}

int func_002BF4C0(void* object)
{
    return 0;
}

void func_002BF4D0(void* object)
{
}

void func_002BF4E0(void* object)
{
}

void func_002BF4F0(void* object)
{
}

int func_002BF500(void* object)
{
    return 0;
}

void func_002BF510(void* object)
{
}

void func_002BF520(void* object)
{
}

void func_002BF530(void* object)
{
}

void func_002BF540(void* object)
{
}

void func_002BF550(void* object)
{
}

int func_002BF560(void* object)
{
    return 0;
}

void func_002BF570(void* object)
{
}

int func_002BF580(void* object)
{
    return 0;
}

void func_002BF590(void* object)
{
}

float func_002BF5A0(void* object)
{
    return 0.0f;
}

void func_002BF5B0(void* object)
{
}

void func_002BF5C0(void* object)
{
}

int func_002BF5D0(void* object)
{
    return 0;
}

void func_002BF5E0(void* object)
{
}

int func_002BF5F0(void* object)
{
    return 0;
}

void func_002BF600(void* object)
{
}

float func_002BF610(void* object)
{
    return 0.0f;
}

void footstep_dust_on_image_cleared(void* object)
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

FieldEntry90* get_cell(FieldFootstepDustArrayView* self, s32 index)
{
    return &self->cells[index];
}

FieldCell40* FieldGrid40::get_footstep_dust_row_element(s32 row, s32 column)
{
    return &cells[row * (width - 1) + column];
}

s32 get_live_cells(const FieldSignedWord1C* self)
{
    return self->value;
}

s32 get_cell_count(const FieldSignedWord0C* self)
{
    return self->value;
}

s32 get_columns(const FieldSignedWord10* self)
{
    return self->value;
}

s32 footstep_dust_array_feature_mask(void* self)
{
    return 0x20;
}

bool has_storage(const FieldPointer14* self)
{
    return self->value != 0;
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

float footstep_dust_array_bounds_padding(void* object)
{
    return 1.0f;
}
