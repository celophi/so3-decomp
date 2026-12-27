#ifndef SO3_OVERLAYS_1067_00_ARC_EFFECT_H
#define SO3_OVERLAYS_1067_00_ARC_EFFECT_H

#include "types.h"
#include "overlays/1067-00/dust_effect.h"

class FieldStreamEffect;
struct FieldVec4A;

/** One light of FieldStreamParticles. */
class FieldStreamParticle : public LibParticleCell
{
public:
    FieldStreamParticle()
    {
    }

    virtual ~FieldStreamParticle()
    {
    }

    float brightness;
    float distance;
    float speed;
    float size;
    u8 lit : 1;
    u8 unk40_1_7 : 7;
    u8 unk41[0xF];
};

/** Lights that run along a stream, for FieldStreamEffect. */
class FieldStreamParticles : public FieldEffectGrid<FieldStreamParticle>
{
public:
    /** @brief Clear bit 0 at 0x50 and start the scale at one. */
    FieldStreamParticles()
    {
        boosted = 0;
        speed_scale = 1.0f;
    }

    virtual ~FieldStreamParticles();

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
        return length;
    }

    /** @brief Move the next live particles on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);

    float length;
    float direction_z;
    float direction_x;
    float speed_scale;
    u8 unk3c[4];
    float red_scale;
    float green_scale;
    float blue_scale;
    u8 unk4c[4];
    u8 boosted : 1;
    u8 unk51[0xF];
};

/**
 * Stream (key 11) with vtable D_15A1E0 in main data, placed by a script command: cells start on a ring at one end of
 * a horizontal tube and flow along it, each drawn as a line stretching along the flow, then fade out once they have
 * travelled its length. While the script's grid effect flag is set the lines lengthen and speed up.
 */
class FieldStreamEffect : public FieldParticleEffect
{
public:
    /** @brief Use key 11 with the flags and the spawn timer clear. */
    FieldStreamEffect()
    {
        key = 11;
        flags = 0;
        spawn_timer = 0;
    }

    virtual ~FieldStreamEffect();

    /**
     * @brief Run one emission step; the stream emits from its own update.
     */
    virtual void emit_step();

    /**
     * @brief Update the base; fill the whole tube with cells once, then start new cells at its entry on a timer, and
     *        boost or calm the grid as the script's grid effect flag changes.
     */
    virtual void update();

    /**
     * @brief Set the image model to primitive kind 2 without blending, and turn its fog off.
     * @param target The image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create a 3000-cell, two-column grid in the resident heap with the stream's length, direction and colour. */
    virtual void create_grid();

    /**
     * @brief Start a batch of cells on random points of the ring at the tube's entry, one per unit of the grid's speed
     *        scale.
     *
     * Stops early when the grid has no free cell.
     */
    void spawn_particles_on_arc();

    /**
     * @brief Set up the stream's tube, timing and colour.
     * @param length Length of the tube.
     * @param radius Radius of the tube.
     * @param spawn_interval Ticks between batches of new cells.
     * @param speed Flow speed.
     * @param position Centre of the tube.
     * @param angle Heading of the tube in radians.
     * @param color Packed colour, one byte per channel.
     */
    void setup_placement(float length, float radius, u32 spawn_interval, float speed, const FieldVec4A* position, float angle,
                         u32 color);

    u8 unk28[8];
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
