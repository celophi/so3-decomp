// Name the debug build gives particleobject.h in this file.
extern const char g_particleobject_h_name_7[];
#define LIB_PARTICLE_OBJECT_FILE g_particleobject_h_name_7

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
#include "overlays/lib/vector_inlines.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_circle_smoke_h_name[];

/** @brief Destroy the object. */
FieldFountainParticles::~FieldFountainParticles()
{
}

/**
 * @brief Count a cell's delay down, then fade it out.
 * @param cell Cell to advance.
 * @return True once the cell is fully transparent.
 */
static inline bool fade_cell(FieldFountainParticle* cell)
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

        cell->color.w = cell->alpha;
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
s32 FieldFountainParticles::fill_batch(s32 capacity, void* vertices)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(vertices);
    s32 processed = 0;

    while (processed < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldFountainParticle* cell = &cells[cursor];
        vu0_add_scaled_xyz(&cell->velocity, &cell->acceleration, &cell->velocity, g_frame_seconds);
        FieldVec4B* origin = &cell->position;
        vu0_add_scaled_xyz(&cell->position, &cell->velocity, origin, g_frame_seconds);
        float ticks = g_frame_ticks;
        cell->size += cell->growth * ticks;
        bool retire = fade_cell(cell);
        FieldVec4B* position = &cell->position;
        record->position.set(*position);
        vu0_load_vf1(&record->position);
        FieldVec4A* color = &cell->color;
        record->color.set(*color);
        record->size.x = 0.0f;
        record->size.y = record->size.z = cell->size;
        record->size.w = 0.0f;
        vu0_extend_bounds_vf1();

        if (retire)
        {
            live_cells->clear_bit(cursor);
        }

        processed += columns;
        record += columns;
        cursor++;
    }

    return processed;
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
static inline void start_fading_cell(FieldFountainParticle* cell, const FieldVec4A& velocity, const FieldVec4A& acceleration,
                                     float size, float growth, float delay, float alpha, float fade)
{
    cell->velocity.set(velocity);
    cell->acceleration.set(acceleration);
    cell->size = size;
    cell->growth = growth;
    cell->delay = delay;
    cell->alpha = alpha;
    cell->fade = fade;
    cell->color.w = cell->alpha;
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
            LibParticleCell* claimed;
            LibSpriteMotion* motion = 0;

            if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(&position), &claimed, &motion) != -1)
            {
                claimed->color = colour;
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
                start_fading_cell(static_cast<FieldFountainParticle*>(claimed), velocity, acceleration, settings.size,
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
    FieldFountainParticles* grid = new (85, g_circle_smoke_h_name) FieldFountainParticles;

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
