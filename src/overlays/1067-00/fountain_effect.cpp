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

struct FieldAnimatedFountainBatchView
{
    u8 pad[0x2C];
    u8* frame_header;
    u32 frame_records;
    u8 skip_frame_playback;
};

struct FieldFountainArrayView
{
    u8 pad00[0xC];
    s32 cell_count;
    s32 columns;
    char* cells;
    u8 pad18[4];
    s32 live_cells;
    char* sub_elements;
};

/** @brief Destroy the object. */
FieldFountainParticles::~FieldFountainParticles()
{
}

int fountain_feature_mask(void* object)
{
    return 3;
}

void FieldWord28::reset_fountain_cursor()
{
    cursor = 0;
}

float fountain_bounds_padding(void* object)
{
    return FIELD_PARTICLE_BOUNDS_PADDING;
}

int fountain_cells_changed(void* object)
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
s32 FieldFountainParticles::func_slot18(s32 capacity, void* output)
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

void fountain_skip_second_stream(void* object)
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
            LibClass174228* claimed;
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
                func_00433730(&rotation_row0, &direction, &direction);
                func_004CF640(&direction.x);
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
void FieldFountainEffect::setup_model(LibObject1751A0* target)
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

void bind_fountain_frames(FieldAnimatedFountainBatchView* batch, u8* header, u32 records)
{
    batch->frame_header = header;
    batch->frame_records = records;

    if (batch->frame_header[0] == 1)
    {
        batch->skip_frame_playback = 1;
    }
    else
    {
        batch->skip_frame_playback = 0;
    }
}

int fountain_cell_value(void* object)
{
    return 0;
}

void fountain_finish_pass(void* object)
{
}

float fountain_batch_bounds_padding(void* object)
{
    return FIELD_PARTICLE_BATCH_BOUNDS_PADDING;
}

void func_002C2A40(void* object)
{
}

void fountain_ignore_frames(void* object)
{
}

void func_002C2A60(void* object)
{
}

void func_002C2A70(void* object)
{
}

void func_002C2A80(void* object)
{
}

void func_002C2A90(void* object)
{
}

int func_002C2AA0(void* object)
{
    return 0;
}

void func_002C2AB0(void* object)
{
}

void func_002C2AC0(void* object)
{
}

void func_002C2AD0(void* object)
{
}

int func_002C2AE0(void* object)
{
    return 0;
}

void func_002C2AF0(void* object)
{
}

void func_002C2B00(void* object)
{
}

void func_002C2B10(void* object)
{
}

void func_002C2B20(void* object)
{
}

void func_002C2B30(void* object)
{
}

int func_002C2B40(void* object)
{
    return 0;
}

void func_002C2B50(void* object)
{
}

int func_002C2B60(void* object)
{
    return 0;
}

void func_002C2B70(void* object)
{
}

float func_002C2B80(void* object)
{
    return 0.0f;
}

void func_002C2B90(void* object)
{
}

void func_002C2BA0(void* object)
{
}

int func_002C2BB0(void* object)
{
    return 0;
}

void func_002C2BC0(void* object)
{
}

int func_002C2BD0(void* object)
{
    return 0;
}

void func_002C2BE0(void* object)
{
}

float func_002C2BF0(void* object)
{
    return 0.0f;
}

void fountain_on_image_cleared(void* object)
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

char* get_cell(FieldFountainArrayView* object, s32 index)
{
    return object->cells + index * sizeof(FieldFountainCell);
}

char* get_row_element(FieldFountainArrayView* object, s32 row, s32 column)
{
    return object->sub_elements + (column + row * (object->columns - 1)) * sizeof(FieldGridSubElement);
}

s32 get_live_cells(FieldFountainArrayView* object)
{
    return object->live_cells;
}

s32 get_cell_count(FieldFountainArrayView* object)
{
    return object->cell_count;
}

s32 get_columns(FieldFountainArrayView* object)
{
    return object->columns;
}

int fountain_array_feature_mask(void* object)
{
    return 32;
}

bool has_storage(FieldFountainArrayView* object)
{
    return object->cells != 0;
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

float fountain_array_bounds_padding(void* object)
{
    return 1.0f;
}
