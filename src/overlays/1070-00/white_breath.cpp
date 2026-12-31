// Name the debug build gives particleobject.h in this file.
extern const char g_particleobject_h_name_5[];
#define LIB_PARTICLE_OBJECT_FILE g_particleobject_h_name_5

#include "include_asm.h"
#include "vu0.h"
#include "overlays/1067-00/white_breath.h"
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
#include "align.h"
#include "overlays/1070-00/debug_build.h"

// White breath is the developers' own name for this: the debug build has a WhiteBreath.h. It's the breath you can see in the
// cold, most likely straight from the Japanese "shiroi iki" (white breath).

extern const char g_white_breath_h_name[];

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
 * @brief Test whether an actor has no visible breath.
 * @param actor Actor to test.
 * @return Nonzero for props and actors without foot effects.
 */
static inline s32 has_no_breath(const FieldCharacterActor* actor)
{
    if (actor->actor_flags & (ACTOR_FLAG_PROP | ACTOR_FLAG_NO_FOOT_EFFECTS))
    {
        return 1;
    }

    return 0;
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

FieldWhiteBreathParticles::~FieldWhiteBreathParticles()
{
}

/**
 * @brief Copy the live cells into the output, grow the vf26/vf27 bounds, fade each cell in to its limit and then out
 *        again (retiring it once transparent), and move and grow it.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldParticleOutput records.
 * @return Entries used.
 */
s32 FieldWhiteBreathParticles::fill_batch(s32 capacity, void* vertices)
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

        FieldWhiteBreathParticle* cell = &cells[cursor];
        record->position.set(cell->position);
        record->color.set(cell->color);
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
                live_cells->clear_bit(cursor);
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
        record->color.w = alpha;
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

/**
 * @brief Give a claimed cell its colour, a full size and a random peak alpha, and start it fading in from transparent.
 * @param cell Claimed cell.
 * @param colour Cell colour.
 */
static inline void fill_drift_cell(FieldWhiteBreathParticle* cell, const FieldVec4A& colour)
{
    cell->color = colour;
    cell->size = 1.0f;
    cell->alpha_limit = resident_random_range(64, 128);
    cell->alpha = 0.0f;
    cell->fading = false;
}

/**
 * @brief Start a cell that a grid claim handed back.
 * @param claimed Claimed cell.
 * @param colour Cell colour.
 */
static inline void start_drift_cell(LibParticleCell* claimed, const FieldVec4A& colour)
{
    fill_drift_cell(static_cast<FieldWhiteBreathParticle*>(claimed), colour);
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
        LibParticleCell* claimed;
        LibSpriteMotion* motion = 0;

        if (image_model->claim_cell(reinterpret_cast<const LibVector4*>(position), &claimed, &motion) == -1)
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
        static_cast<FieldWhiteBreathParticle*>(claimed)->velocity.set(velocity);
        static_cast<FieldWhiteBreathParticle*>(claimed)->size = resident_random_range(10, 60) / 100.0f;
    }
}

/**
 * @brief Run the effect update, then puff grey cells in front of the characters' faces: every 32 ticks of an actor's timer
 *        while it moves fast or talks, every 256 ticks otherwise.
 */
void FieldEffect::breathe_out()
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

        u8 blocked = has_no_breath(actor);

        if (blocked || !attachment || !actor->is_active())
        {
            continue;
        }

        s32 timer = (s32)actor->breath_timer;
        float speed = field_vector_length(&actor->displacement);

        if (!(speed <= 208.33334f * g_frame_seconds && actor->talk_timer <= 0.0f))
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
void FieldWhiteBreathEffect::setup_model(LibImageModel* target)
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
        target->set_image(reinterpret_cast<LibResourceChunkHeader*>(align_128(data)), 1);
    }
}

/**
 * @brief Update the controller: on the first update, create the white breath effect and add it to the field's
 *        effect list; if the allocation fails, try again next update.
 */
void FieldWhiteBreathController::update()
{
    if (started)
    {
        return;
    }

    FieldWhiteBreathEffect* effect = new FieldWhiteBreathEffect;

    if (effect == 0)
    {
        return;
    }

    g_field_context_ref->context->effects->append_node(effect, -1);
    started = 1;
}

/** @brief Destroy the object. */
FieldWhiteBreathEffect::~FieldWhiteBreathEffect()
{
}

/** @brief Create a grid of 200 single-column cells. */
void FieldWhiteBreathEffect::create_grid()
{
    FieldWhiteBreathParticles* grid = new (84, g_white_breath_h_name) FieldWhiteBreathParticles;

    if (grid)
    {
        grid->resize(200, 1);
        particle_grid = grid;
    }
}

FieldWhiteBreathController::~FieldWhiteBreathController()
{
}

/** @brief Clear the controller's state bit. */
void FieldWhiteBreathController::clear_state_bit()
{
    started = 0;
}
