#ifndef SO3_OVERLAYS_1067_00_DUST_EFFECT_H
#define SO3_OVERLAYS_1067_00_DUST_EFFECT_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/effect_grids.h"
#include "overlays/1067-00/grid_effect.h"

/**
 * Footstep dust (key 10) with vtable D_159DD0 in main data: its update slot is FieldEffect::kick_up_dust, which puffs
 * grey cells in front of the characters' faces.
 */
class FieldFootstepDustEffect : public FieldParticleEffect
{
public:
    /** @brief Start with key 10. */
    FieldFootstepDustEffect()
    {
        key = 10;
    }

    virtual ~FieldFootstepDustEffect();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create a grid of 200 single-column cells. */
    virtual void create_grid();
};

/** One puff of FieldFootstepDustParticles. */
class FieldFootstepDustParticle : public LibParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LIB_CELL_SPRITE
    };

    FieldFootstepDustParticle()
    {
    }

    virtual ~FieldFootstepDustParticle()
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

/** Dust of a footstep, for FieldFootstepDustEffect. */
class FieldFootstepDustParticles : public FieldSpriteEffectGrid<FieldFootstepDustParticle>
{
public:
    virtual ~FieldFootstepDustParticles();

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

/** Controller a script command adds to create the footstep dust effect, with vtable D_159E10 in main data. */
class FieldFootstepDustController : public FieldController
{
public:
    /** @brief Start with no effect created. */
    FieldFootstepDustController()
    {
#ifndef SO3_FIELD_1070
        effect = 0;
#endif
    }

    virtual ~FieldFootstepDustController();

    /**
     * @brief Update the controller: on the first update, create the footstep dust effect and add it to the field's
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
