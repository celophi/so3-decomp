// Name the debug build gives particleobject.h in this file.
extern const char g_particleobject_h_name_6[];
#define LIB_PARTICLE_OBJECT_FILE g_particleobject_h_name_6

#include "overlays/1067-00/WarpEffect.h"
#include "overlays/1067-00/field_class_154E20_inlines.h"
#include "overlays/1067-00/PhysicSimulationCharacter.h"
#include "overlays/1067-00/FldScenario.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/vector_inlines.h"
#include "main/resident_data.h"
#include "main/utility.h"
#include "vu0.h"
#include "overlays/1070-00/debug_build.h"

extern const char g_warp_effect_h_name[];

static const s32 WARP_STAR_COUNT = 3000;
static const s32 WARP_POINTS_PER_STAR = 2;
static const float WARP_STAR_WIDTH = 6.0f;
static const float WARP_STREAK_MAX_LENGTH = 3000.0f;
static const float WARP_STREAK_GROWTH = 3200.0f;
static const float WARP_STREAK_SHRINKAGE = 1600.0f;
static const float WARP_FADE_SPEED = 240.0f;
static const float WARP_MAX_SPEED_SCALE = 12.0f;

enum
{
    WARP_FLAG_AT_WARP = 1 << 0,
    WARP_FLAG_FILLED = 1 << 1
};

/** @brief Destroy the object. */
FieldWarpStars::~FieldWarpStars()
{
}

/**
 * @brief Get the velocity of a star, which is kept in the unused shape of its streak's far end.
 * @param end Far end of the streak.
 * @return The velocity.
 */
static inline FieldVec4B& star_velocity(LibTrailElement* end)
{
    return reinterpret_cast<FieldVec4B&>(end->shape);
}

/**
 * @brief Brighten a new star until it reaches its full colour.
 * @param star Star to change.
 */
inline void FieldWarpStars::fade_in(FieldWarpStar* star)
{
    if (star->faded_in)
    {
        return;
    }

    bool full = true;
    float limit = color_scale.x * star->get_brightness();
    float rise = WARP_FADE_SPEED * g_frame_seconds;
    star->get_color().x += rise;

    if (star->get_color().x >= limit)
    {
        star->get_color().x = limit;
    }
    else
    {
        full = false;
    }

    star->get_color().y += rise;
    limit = color_scale.y * star->get_brightness();

    if (star->get_color().y >= limit)
    {
        star->get_color().y = limit;
    }
    else
    {
        full = false;
    }

    star->get_color().z += rise;
    limit = color_scale.z * star->get_brightness();

    if (star->get_color().z >= limit)
    {
        star->get_color().z = limit;
    }
    else
    {
        full = false;
    }

    if (full)
    {
        star->faded_in = 1;
    }
}

/**
 * @brief Lengthen a star's streak at warp, or shorten it at normal speed.
 * @param star Star to change.
 */
inline void FieldWarpStars::stretch(FieldWarpStar* star)
{
    if (at_warp)
    {
        float streak_length = WARP_STREAK_GROWTH * g_frame_seconds + star->get_streak_length();

        if (streak_length <= WARP_STREAK_MAX_LENGTH)
        {
            star->streak_length = streak_length;
        }
    }

    if (star->streak_length > WARP_STREAK_MIN_LENGTH && !at_warp)
    {
        float streak_length = star->streak_length - WARP_STREAK_SHRINKAGE * g_frame_seconds;

        if (streak_length < WARP_STREAK_MIN_LENGTH)
        {
            streak_length = WARP_STREAK_MIN_LENGTH;
        }

        star->streak_length = streak_length;
    }
}

/**
 * @brief Darken a star that has left the tube.
 * @param star Star to change.
 * @return True once it is black.
 */
inline bool FieldWarpStars::fade_out(FieldWarpStar* star)
{
    star->faded_in = 1;
    bool dark = true;
    float fall = WARP_FADE_SPEED * g_frame_seconds;
    star->get_color().x -= fall;

    if (star->get_color().x <= 0.0f)
    {
        star->get_color().x = 0.0f;
    }
    else
    {
        dark = false;
    }

    star->get_color().y -= fall;

    if (star->get_color().y <= 0.0f)
    {
        star->get_color().y = 0.0f;
    }
    else
    {
        dark = false;
    }

    star->get_color().z -= fall;

    if (star->get_color().z <= 0.0f)
    {
        star->get_color().z = 0.0f;
    }
    else
    {
        dark = false;
    }

    return dark;
}

/**
 * @brief Move the next live stars on and write their streaks.
 * @param capacity Most points to write.
 * @param vertices FieldParticleOutput records to fill, two per star.
 * @return Points written.
 */
s32 FieldWarpStars::fill_batch(s32 capacity, void* vertices)
{
    FieldParticleOutput* record = static_cast<FieldParticleOutput*>(vertices);
    s32 written = 0;
    float step = g_frame_seconds * speed_scale;

    while (written < capacity && cursor < cell_count)
    {
        if (!live_cells->test(cursor))
        {
            cursor++;
            continue;
        }

        FieldWarpStar* star = static_cast<FieldWarpStar*>(get_cell(cursor));
        LibTrailElement* end = get_trail_element(cursor, 0);
        star->position += star_velocity(end) * step;
        FieldVec4B end_position = star->position;
        end_position.x += direction_x * star->get_streak_length();
        end_position.z += direction_z * star->get_streak_length();
        end->position.set(end_position);

        record->position.set(star->position);
        vu0_load_vf1(&record->position);
        record->color.set(star->get_color());
        field_copy_vector(&record->size, FieldVec4B(WARP_STAR_WIDTH, 0.0f, 0.0f, 1.0f));
        vu0_extend_bounds_vf1();
        field_copy_vector(&record[1].position, end->position);
        record[1].color.set(star->get_color());
        field_copy_vector(&record[1].size, FieldVec4B(WARP_STAR_WIDTH, 0.0f, 0.0f, 1.0f));

        fade_in(star);
        stretch(star);
        float travelled = star->travelled + step * star->speed;
        star->travelled = travelled;

        if (travelled >= length && fade_out(star))
        {
            live_cells->clear_bit(cursor);
        }

        record += columns;
        cursor++;
        written += columns;
    }

    return written;
}

/**
 * @brief Measure a vector's xyz length.
 * @param v Vector to measure.
 * @return Length of the xyz components.
 */
static inline float vector_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Put a point on the tube's wall, relative to its centre.
 * @param position Receives the point.
 * @param angle Angle around the tube in radians.
 * @param along Distance along the tube from its centre.
 */
inline void FieldWarpEffect::place_on_ring(FieldVec4B& position, float angle, float along)
{
    float side = radius * lib_cosine_degree9(angle);
    position.x = direction_x * along + direction_z * side;
    position.y = radius * lib_sine_degree9(angle);
    position.z = direction_z * along - direction_x * side;
}

/**
 * @brief Send a new star down the tube.
 * @param star Star to start.
 * @param end Far end of its streak, which also holds its velocity.
 * @param velocity Receives the velocity.
 * @param star_speed Speed of the star.
 */
inline void FieldWarpEffect::launch_star(FieldWarpStar*& star, LibTrailElement* end, FieldVec4B& velocity, float star_speed)
{
    velocity.x = direction_x * star_speed;
    velocity.y = 0.0f;
    velocity.z = direction_z * star_speed;
    star_velocity(end).set(velocity);
    star->set_speed(vector_length(velocity));
    star->set_brightness(resident_random_range(196, 255));
    star->reset();
}

/** @brief Start a batch of stars at the tube's entry. */
void FieldWarpEffect::spawn_stars()
{
    FieldWarpStar* star = 0;
    LibSpriteMotion* motion = 0;
    s32 count = static_cast<FieldWarpStars*>(particle_grid)->speed_scale;

    for (s32 i = 0; i < count; i++)
    {
        FieldVec4B vector;
        field_copy_vector(&vector, FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
        float angle = random_angle();
        float along = 0.5f * -length;
        place_on_ring(vector, angle, along);
        vector += centre;
        s32 slot = image_model->claim_cell(reinterpret_cast<const LibVector4*>(&vector), reinterpret_cast<LibParticleCell**>(&star),
                                           &motion);

        if (slot == -1)
        {
            return;
        }

        LibTrailElement* end = particle_grid->get_trail_element(slot, 0);
        end->position.set(vector);
        float scale = random_hundredths(80, 120);
        along = scale * speed;
        launch_star(star, end, vector, along);
    }
}

/** @brief Switch warp on or off with the script's variable, and ease the speed towards it. */
inline void FieldWarpEffect::update_warp()
{
    FieldDisplayScript* script = g_field_context_ref->context->script;
    FieldWarpStars* stars = static_cast<FieldWarpStars*>(particle_grid);

    if (!(flags & WARP_FLAG_AT_WARP) && script->variables[SCRIPT_VAR_WARP])
    {
        flags |= WARP_FLAG_AT_WARP;
        stars->at_warp = 1;
    }

    if ((flags & WARP_FLAG_AT_WARP) && !script->variables[SCRIPT_VAR_WARP])
    {
        flags &= ~WARP_FLAG_AT_WARP;
        stars->at_warp = 0;
    }

    float scale = stars->speed_scale;

    if (flags & WARP_FLAG_AT_WARP)
    {
        if (scale < WARP_MAX_SPEED_SCALE)
        {
            scale += 0.25f;
        }
    }
    else if (scale > 1.0f)
    {
        scale -= 0.1f;

        if (scale < 1.0f)
        {
            scale = 1.0f;
        }
    }

    stars->speed_scale = scale;
}

/** @brief Start new stars, and follow the script in and out of warp. */
void FieldWarpEffect::update()
{
    FieldEffect::update();

    if (!model_created)
    {
        return;
    }

    if (!(flags & WARP_FLAG_FILLED))
    {
        flags |= WARP_FLAG_FILLED;
        FieldVec4B vector;
        vector.w = 1.0f;
        FieldWarpStar* star = 0;
        LibSpriteMotion* motion = 0;
        float step = spawn_interval * (speed * g_frame_seconds);

        for (float offset = 0.0f; offset < length; offset += step)
        {
            field_copy_vector(&vector, FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f));
            float angle = random_angle();
            float along = 0.5f * -length + offset;
            place_on_ring(vector, angle, along);
            vector += centre;
            s32 slot = image_model->claim_cell(reinterpret_cast<const LibVector4*>(&vector), reinterpret_cast<LibParticleCell**>(&star),
                                               &motion);

            if (slot == -1)
            {
                break;
            }

            LibTrailElement* end = particle_grid->get_trail_element(slot, 0);
            end->position.set(vector);
            float scale = random_hundredths(80, 120);
            along = scale * speed;
            launch_star(star, end, vector, along);
        }
    }

    float ticks = g_frame_ticks;
    spawn_timer -= ticks;

    if (spawn_timer <= 0.0f)
    {
        spawn_timer = spawn_interval;
        spawn_stars();
    }

    update_warp();
}

/**
 * @brief Set up the tube, the timing and the colour.
 * @param length Length of the tube.
 * @param radius Radius of the tube.
 * @param spawn_interval Ticks between batches of new stars.
 * @param speed Speed of the stars.
 * @param position Centre of the tube.
 * @param angle Heading of the tube in radians.
 * @param color Packed colour, one byte per channel.
 */
void FieldWarpEffect::setup(float length, float radius, u32 spawn_interval, float speed, const FieldVec4A* position, float angle,
                            u32 color)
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
 * @brief Draw the stars as solid ribbons without fog.
 * @param target The image model.
 */
void FieldWarpEffect::setup_model(LibImageModel* target)
{
    target->set_primitive(LIB_PRIMITIVE_RIBBONS, 0, 0, 0.5f);
    target->set_fog_enabled(0);
    target->pauses_when_culled = 0;
    target->culled_grace_time = 0.0f;
    target->blend_bucket = 1;
    target->bounds_padding = 1.0f;
}

/** @brief Destroy the object. */
FieldWarpEffect::~FieldWarpEffect()
{
}

/** @brief Do nothing: the stars start from update. */
void FieldWarpEffect::emit_step()
{
}

/**
 * @brief Set the path the stars travel.
 * @param stars Stars to set up.
 * @param length Distance a star travels before it fades out.
 * @param direction_z Z component of the direction.
 * @param direction_x X component of the direction.
 */
static inline void set_path(FieldWarpStars* stars, float length, float direction_z, float direction_x)
{
    stars->length = length;
    stars->direction_z = direction_z;
    stars->direction_x = direction_x;
}

/** @brief Create the stars. */
void FieldWarpEffect::create_grid()
{
    FieldWarpStars* stars = new (120, g_warp_effect_h_name) FieldWarpStars;

    if (stars)
    {
        void* heap = resident_exchange_allocation_heap(0);
        stars->resize(WARP_STAR_COUNT, WARP_POINTS_PER_STAR);
        resident_exchange_allocation_heap(heap);

        u32 color = this->color;
        set_path(stars, length, direction_z, direction_x);
        stars->color_scale.x = (color & 0xFF) / 256.0f;
        stars->color_scale.y = ((color >> 8) & 0xFF) / 256.0f;
        stars->color_scale.z = ((color >> 16) & 0xFF) / 256.0f;
        particle_grid = stars;
    }
}
