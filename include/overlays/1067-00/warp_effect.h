#ifndef SO3_OVERLAYS_1067_00_WARP_EFFECT_H
#define SO3_OVERLAYS_1067_00_WARP_EFFECT_H

#include "types.h"
#include "overlays/1067-00/white_breath.h"

class FieldWarpEffect;
struct FieldVec4A;

static const float WARP_STREAK_MIN_LENGTH = 6.0f;

/** One star of FieldWarpStars. */
class FieldWarpStar : public LibParticleCell
{
public:
    FieldWarpStar()
    {
    }

    virtual ~FieldWarpStar()
    {
    }

    /** @brief Get the full brightness. */
    float get_brightness() const
    {
        return brightness;
    }

    /**
     * @brief Set the full brightness.
     * @param value New brightness.
     */
    void set_brightness(float value)
    {
        brightness = value;
    }

    /**
     * @brief Set the speed.
     * @param value New speed.
     */
    void set_speed(float value)
    {
        speed = value;
    }

    /** @brief Get the length of the streak. */
    float get_streak_length() const
    {
        return streak_length;
    }

    /** @brief Start over as a short, black streak. */
    void reset()
    {
        travelled = 0.0f;
        streak_length = WARP_STREAK_MIN_LENGTH;
        faded_in = 0;
        color.set(&FieldVec4A(0.0f, 0.0f, 0.0f, 128.0f));
    }

    float brightness;
    float travelled;
    float speed;
    float streak_length;
    u8 faded_in : 1;
};

/** Stars that stream past the ship, each drawn as a streak. */
class FieldWarpStars : public FieldEffectGrid<FieldWarpStar>
{
public:
    /** @brief Start at normal speed. */
    FieldWarpStars()
    {
        at_warp = 0;
        speed_scale = 1.0f;
    }

    virtual ~FieldWarpStars();

    /** @brief Start over at the first star. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
    }

    /** @brief Tell that the stars have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Tell which features the stars have. */
    virtual u32 feature_mask()
    {
        return LIB_CELL_POSITION | LIB_CELL_MOTION;
    }

    /** @brief Get how far the stars reach past their positions. */
    virtual float get_particle_size()
    {
        return length;
    }

    /**
     * @brief Move the next live stars on and write their streaks.
     * @param capacity Most points to write.
     * @param vertices FieldParticleOutput records to fill, two per star.
     * @return Points written.
     */
    virtual s32 fill_batch(s32 capacity, void* vertices);

    /**
     * @brief Brighten a new star until it reaches its full colour.
     * @param star Star to change.
     */
    void fade_in(FieldWarpStar* star);

    /**
     * @brief Lengthen a star's streak at warp, or shorten it at normal speed.
     * @param star Star to change.
     */
    void stretch(FieldWarpStar* star);

    /**
     * @brief Darken a star that has left the tube.
     * @param star Star to change.
     * @return True once it is black.
     */
    bool fade_out(FieldWarpStar* star);

    float length;
    float direction_z;
    float direction_x;
    float speed_scale;
    FieldVec4A color_scale;
    u8 at_warp : 1;
};

/** Stars streaming through a tube around the ship, stretched into long streaks at warp. */
class FieldWarpEffect : public FieldParticleEffect
{
public:
    /** @brief Start with an empty tube at normal speed. */
    FieldWarpEffect()
    {
        key = 11;
        flags = 0;
        spawn_timer = 0;
    }

    virtual ~FieldWarpEffect();

    /** @brief Do nothing: the stars start from update. */
    virtual void emit_step();

    /** @brief Start new stars, and follow the script in and out of warp. */
    virtual void update();

    /**
     * @brief Draw the stars as solid ribbons without fog.
     * @param target The image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create the stars. */
    virtual void create_grid();

    /** @brief Start a batch of stars at the tube's entry. */
    void spawn_stars();

    /** @brief Switch warp on or off with the script's variable, and ease the speed towards it. */
    void update_warp();

    /**
     * @brief Put a point on the tube's wall, relative to its centre.
     * @param position Receives the point.
     * @param angle Angle around the tube in radians.
     * @param along Distance along the tube from its centre.
     */
    void place_on_ring(FieldVec4B& position, float angle, float along);

    /**
     * @brief Send a new star down the tube.
     * @param star Star to start.
     * @param end Far end of its streak, which also holds its velocity.
     * @param velocity Receives the velocity.
     * @param star_speed Speed of the star.
     */
    void launch_star(FieldWarpStar*& star, LibTrailElement* end, FieldVec4B& velocity, float star_speed);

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
    void setup(float length, float radius, u32 spawn_interval, float speed, const FieldVec4A* position, float angle, u32 color);

    FieldVec4A centre;
    u8 unk40[0x40];
    float length;
    float radius;
    float speed;
    float angle;
    float spawn_interval;
    float spawn_timer;
    float direction_z;
    float direction_x;
    u32 color;
    u8 flags;
};

#endif
