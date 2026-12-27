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
s32 FieldGlowParticles::fill_batch(s32 capacity, void* vertices)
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

        FieldGlowParticle* cell = &cells[cursor];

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
        FieldVec4A* color = &cell->color;
        record[0].color.set(*color);
        field_copy_vector(&record[0].size, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        FieldVec4B* tail = &cell->tail;
        record[1].position.set(*tail);
        field_copy_vector(&record[1].color, FieldVec4B(0.0f, 0.0f, 0.0f, 0.0f));
        field_copy_vector(&record[1].size, FieldVec4B(cell->size, 0.0f, 0.0f, 1.0f));
        FieldVec4A* colour = &cell->color;
        float duration = cell->duration;
        colour->w = 128.0f * cell->timer / duration;
        float timer = cell->timer;
        cell->timer = timer - 60.0f * g_frame_seconds;

        if (cell->timer <= 0.0f)
        {
            live_cells->clear_bit(cursor);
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
    LibSpriteMotion* motion = 0;
    FieldVec4A offset;
    float angle = 0.0f;
    offset.y = 0.0f;
    offset.w = 1.0f;

    for (s32 i = 0; i < 64; i++, angle += 0.09817477f)
    {
        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibParticleCell**>(&cell), &motion) != -1)
        {
            cell->tail.set(*position);
            float radius = resident_random_range(50, 100);
            offset.x = radius * lib_cosine_degree9(angle);
            offset.z = radius * lib_sine_degree9(angle);
            lib_transform_vector(&matrix, &offset, &cell->velocity);
            offset.x *= 0.75f;
            offset.z *= 0.75f;
            lib_transform_vector(&matrix, &offset, &cell->velocity);
            float shade = resident_random_range(0x80, 0xFF);
            cell->color = FieldVec4A(shade, shade, shade, 128.0f);
            cell->size = resident_random_range(1, 5);
        }
    }

    for (s32 i = 0; i < 32; i++)
    {
        if (image_model->claim_cell(reinterpret_cast<LibVector4*>(position), reinterpret_cast<LibParticleCell**>(&cell), &motion) != -1)
        {
            cell->timer = 20.0f;
            cell->duration = 20.0f;
            cell->tail.set(*position);
            offset.x = resident_random_range(-32, 32);
            offset.y = resident_random_range(-32, 32);
            offset.z = resident_random_range(-32, 32);
            cell->velocity.set(offset);
            cell->velocity.set(scale_offset(&offset, 0.75f));
            float green = resident_random_range(0x40, 0x80);
            cell->color = FieldVec4A(255.0f, 2.0f * green, green, 128.0f);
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

/** @brief Detach the object and add it to the resident release queue. */
void FieldDoor::release()
{
    lib_object_detach_owner(this);
    resident_enqueue_object(g_resident_release_queues, this);
}
