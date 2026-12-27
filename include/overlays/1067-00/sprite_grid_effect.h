#ifndef SO3_OVERLAYS_1067_00_SPRITE_GRID_EFFECT_H
#define SO3_OVERLAYS_1067_00_SPRITE_GRID_EFFECT_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

class FieldPrecipitationGrid;
class FieldPrecipitationCell;
struct FieldVec4A;
struct FieldVec4B;

/** One falling sprite of FieldPrecipitationGrid. */
class FieldPrecipitationCell : public LibParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LIB_CELL_SPRITE
    };

    /** @brief Start with a zero vector and a zero scalar. */
    FieldPrecipitationCell()
    {
        floor = 0.0f;
        velocity = FieldVec4A(0.0f, 0.0f, 0.0f, 0.0f);
    }

    virtual ~FieldPrecipitationCell()
    {
    }

    /** @brief Get the sprite of the cell. */
    LibSpriteMotion& get_sprite()
    {
        return *this;
    }

    FieldVec4A velocity;
    float floor;
    float size;
    float life;
    u8 variant;
};

/** Image model made by FieldPrecipitationEffect, with a scale after the Lib model. */
class FieldScaledImageModel : public LibImageModel
{
public:
    /** @brief Construct the model with a unit scale. */
    FieldScaledImageModel()
    {
        sprite_scale = 1.0f;
    }

    virtual ~FieldScaledImageModel();

    float sprite_scale;
};

enum
{
    GRID_EFFECT_EXTRA_MODEL_COUNT = 2
};

/**
 * Partial FieldParticleEffect with vtable D_1552A0 in main data: sprites spawned around the camera focus, or a fixed
 * centre, falling with wind drift and fading once below a floor height; drawn by a main and two extra image models.
 */
class FieldPrecipitationEffect : public FieldParticleEffect
{
public:
    /** @brief Start with one step, an unset position and no extra image models. */
    FieldPrecipitationEffect()
    {
#ifdef SO3_FIELD_1070
        spawn_count = 5;
#else
        spawn_count = 1;
#endif
        primitive_scale = 1.0f;
        ramp_and_wind.x = 0.0f;
        ramp_and_wind.y = 0.0f;
        floor_height = 0.0f;
        ramp_and_wind.z = 5.0f;
#ifndef SO3_FIELD_1070
        start_delay = 0.0f;
#endif
        use_fixed_centre = false;
        land_on_ground = false;
        extra_models[0] = 0;
        extra_models[1] = 0;
        key = 0;
    }

    /** @brief Release both extra image models, then destroy the object. */
    virtual ~FieldPrecipitationEffect();

    /** @brief Create the linked objects once the field has a current object, then run the queued steps after the delay. */
    virtual void update();

    /** @brief Step the effect: move its cells about with random spread and claim grid cells for them. */
    virtual void emit_step();

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /**
     * @brief Create and attach the linked image model and the two extra ones.
     * @return The linked image model.
     */
    virtual LibImageModel* create_model();

    /**
     * @brief Set up the linked image model: primitive scaled by primitive_scale (its sign picks the mode), fog on, flags,
     *        and FISP image 0.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /**
     * @brief Report the fixed value.
     * @return Always 240.
     */
    virtual s32 prewarm_step_count();

    /** @brief Release both extra image models, the linked image model and any unborrowed grid. */
    virtual void release_model_and_grid();

    /**
     * @brief Set or clear bit 0 of the draw flags of every linked image model.
     * @param enabled Nonzero to set the flag.
     */
    virtual void set_hidden(s32 enabled);

    s32 spawn_count;
    float primitive_scale;
    FieldVec4A ramp_and_wind;
    float wind_heading;
    float floor_height;
    float start_delay;
    u8 unk4c[4];
    FieldVec4A fixed_centre;
    LibImageModel* extra_models[GRID_EFFECT_EXTRA_MODEL_COUNT];
    u8 use_fixed_centre : 1;
    u8 land_on_ground : 1;
    u8 unk68_2_7 : 6;
};

/** Falling sprites, such as snow or leaves, and the areas they land on, for FieldPrecipitationEffect. */
class FieldPrecipitationGrid : public FieldSpriteEffectGrid<FieldPrecipitationCell>
{
public:
    /** @brief Start enabled with a 128.0 extent. */
    FieldPrecipitationGrid()
    {
        track_bounds = 1;
        default_height = 0.0f;
        area_count = 0;
        sprite_scale = 128.0f;
    }

    virtual ~FieldPrecipitationGrid();

    /** @brief Start over at the first cell and take the size of the sprites from the model. */
    virtual void begin_pass(LibTransform* model);

    /** @brief Do nothing: these particles have no trails. */
    virtual void advance_trails(s32 capacity, void* vertices, bool write_size)
    {
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Tell which features the cells have. */
    virtual u32 feature_mask()
    {
        return LIB_CELL_POSITION | LIB_CELL_MOTION;
    }

    /** @brief Get how far the particles reach past their positions. */
    virtual float get_particle_size()
    {
        return FIELD_PARTICLE_BOUNDS_PADDING;
    }

    /** @brief Move the next live particles on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Find the height of the first area holding a point.
     * @param point Point to look up, or null for the default height.
     * @return The area's height, or the default height.
     */
    float height_at(const FieldVec4A* point)
    {
        if (point != 0)
        {
            for (s32 i = 0; i < area_count; i++)
            {
                if (this->area_bounds[i].x <= point->x && this->area_bounds[i].y <= point->z && this->area_bounds[i].z > point->x && area_bounds[i].w > point->z)
                {
                    return area_heights[i];
                }
            }
        }

        return default_height;
    }

    float default_height;
    u8 unk3C[4];
    FieldVec4A area_bounds[8];
    float area_heights[8];
    u8 area_count;
    float sprite_scale;
};

#endif
