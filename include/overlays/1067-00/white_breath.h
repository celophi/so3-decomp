#ifndef SO3_OVERLAYS_1067_00_WHITE_BREATH_H
#define SO3_OVERLAYS_1067_00_WHITE_BREATH_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/effect_grids.h"
#include "overlays/1067-00/grid_effect.h"

/**
 * Breath in cold air (key 10) with vtable D_159DD0 in main data: its update slot is FieldEffect::breathe_out, which puffs
 * grey cells in front of the characters' faces.
 */
class FieldWhiteBreathEffect : public FieldParticleEffect
{
public:
    /** @brief Start with key 10. */
    FieldWhiteBreathEffect()
    {
        key = 10;
    }

    virtual ~FieldWhiteBreathEffect();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create a grid of 200 single-column cells. */
    virtual void create_grid();
};

/** One puff of FieldWhiteBreathParticles. */
class FieldWhiteBreathParticle : public LibParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LIB_CELL_SPRITE
    };

    FieldWhiteBreathParticle()
    {
    }

    virtual ~FieldWhiteBreathParticle()
    {
    }

    float size;
    float alpha;
    float alpha_limit;
    u8 unk6c[4];
    FieldVec4B velocity;
    u8 fading : 1;
    u8 unk80_1_7 : 7;
};

/** Puffs of breath, for FieldWhiteBreathEffect. */
class FieldWhiteBreathParticles : public FieldSpriteEffectGrid<FieldWhiteBreathParticle>
{
public:
    virtual ~FieldWhiteBreathParticles();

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

/** Controller a script command adds to create the white breath effect, with vtable D_159E10 in main data. */
class FieldWhiteBreathController : public FieldController
{
public:
    /** @brief Start with no effect created. */
    FieldWhiteBreathController()
    {
#ifndef SO3_FIELD_1070
        effect = 0;
#endif
    }

    virtual ~FieldWhiteBreathController();

    /**
     * @brief Update the controller: on the first update, create the white breath effect and add it to the field's
     *        effect list; if the allocation fails, try again next update.
     */
    virtual void update();

    /** @brief Clear the controller's state bit. */
    virtual void clear_state_bit();

    // The older Field build (1070-00) doesn't keep the effect it creates.
#ifndef SO3_FIELD_1070
    FieldEffect* effect;
#endif
};

#endif
