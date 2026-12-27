#ifndef SO3_OVERLAYS_1067_00_GLOW_EFFECTS_H
#define SO3_OVERLAYS_1067_00_GLOW_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

class FieldGlowBurst;
struct FieldVec4A;

/** One glowing point of FieldGlowParticles. */
class FieldGlowParticle : public LibParticleCell
{
public:
    /** @brief Start with a 15-tick timer and duration, neither trailing nor floating. */
    FieldGlowParticle()
    {
        timer = 15.0f;
        duration = 15.0f;
        trailing = 0;
        floating = 0;
    }

    virtual ~FieldGlowParticle()
    {
    }

    FieldVec4B tail;
    FieldVec4B velocity;
    u8 unk50[0x10];
    float timer;
    float duration;
    float size;
    u8 trailing : 1;
    u8 floating : 1;
    u8 unk6c_2_7 : 6;
    u8 unk6d[3];
};

/** Glowing points that pull a tail behind them, for FieldGlowBurst. */
class FieldGlowParticles : public FieldEffectGrid<FieldGlowParticle>
{
public:
    virtual ~FieldGlowParticles();

    /** @brief Start over at the first cell. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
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

/**
 * Glow burst at a position: a sound and a white screen fade, then a ring of glows thrown from its FieldGlowEffect
 * child (vtable D_156E60 in main data).
 */
class FieldGlowBurst : public FieldListObject
{
public:
    /** @brief Create the glow effect child and add it to the context's effect list. */
    FieldGlowBurst();

    virtual ~FieldGlowBurst();

    /**
     * @brief Report this burst's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach and delete the child, then detach this object and queue it for release. */
    virtual void release();

    /**
     * @brief Release the object once the field is suspended; otherwise start the sound and fade, burst the glows once
     *        the child is live, and release the object when its glows are gone.
     */
    virtual void update();

    u8 unk14[0xC];
    FieldVec4A position;
    FieldVec4A angles;
    FieldListObject* glow_effect;
    u8 step;
    u8 release_when_done : 1;
    u8 silent : 1;
    u8 unk45_2_7 : 6;
    u8 unk46[2];
};

#endif
