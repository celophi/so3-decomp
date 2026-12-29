#ifndef SO3_OVERLAYS_1067_00_FOUNTAIN_EFFECT_H
#define SO3_OVERLAYS_1067_00_FOUNTAIN_EFFECT_H

#include "types.h"
#include "overlays/1067-00/warp_effect.h"

struct FieldVec4A;

/** One drop of FieldFountainParticles. */
class FieldFountainParticle : public LibParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LIB_CELL_SPRITE
    };

    FieldFountainParticle()
    {
    }

    virtual ~FieldFountainParticle()
    {
    }

    float size;
    float growth;
    float delay;
    float alpha;
    float fade;
    u8 unk74[0xC];
    FieldVec4B velocity;
    FieldVec4B acceleration;
};

/** Drops of FieldFountainEffect. */
class FieldFountainParticles : public FieldSpriteEffectGrid<FieldFountainParticle>
{
public:
    virtual ~FieldFountainParticles();

    /** @brief Start over at the first cell. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
    }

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
};

/** Emission settings a script command copies into a FieldFountainEffect fountain; times are in ticks. */
struct FieldFountainSettings
{
    float emit_interval;
    float lifetime;
    float fade_delay;
    float fade_time;
    float speed;
    float acceleration;
    float size;
    float growth;
    float rise_speed;
    float rise_acceleration;
    s32 color;
    s32 image_kind;
};

/**
 * Fountain (key 14) with vtable D_15A570 in main data, placed by a script command: until its lifetime runs out it
 * throws a cell up and out in a random direction every interval, turned by the rotation matrix at 0x30.
 */
class FieldFountainEffect : public FieldParticleEffect
{
public:
    /** @brief Use key 14 and start the emission timer at zero. */
    FieldFountainEffect()
    {
        key = 14;
        emit_timer = 0;
    }

    virtual ~FieldFountainEffect();

    /** @brief Update the base; until the lifetime runs out, claim a cell per interval and send it off in a random direction. */
    virtual void update();

    /**
     * @brief Set up the image model: primitive, fog off, flags, and the FISP image the settings select.
     * @param target The image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create a grid big enough for every cell alive at once, capped at 500 cells. */
    virtual void create_grid();

    u8 unk28[8];
    FieldVec4A rotation_row0;
    FieldVec4A rotation_row1;
    FieldVec4A rotation_row2;
    FieldVec4A rotation_row3;
    FieldVec4A position;
    FieldVec4A rotation;
    FieldFountainSettings settings;
    float emit_timer;
    u8 unkc4[0xC];
};

#endif
