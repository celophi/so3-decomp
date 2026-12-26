#ifndef SO3_OVERLAYS_1067_00_ARC_EFFECT_H
#define SO3_OVERLAYS_1067_00_ARC_EFFECT_H

#include "types.h"
#include "overlays/1067-00/dust_effect.h"

class FieldStreamEffect;
struct FieldVec4A;

/** 0x50-byte stream particle (vtable D_15A220 in main data): position, colour, brightness, travelled distance, speed, size and a lit flag. */
class FieldStreamParticle : public FieldGridElement
{
public:
    FieldStreamParticle();

    virtual ~FieldStreamParticle();

    u8 unk04[0xC];
    FieldVec4A position;
    FieldVec4A colour;
    float brightness;
    float distance;
    float speed;
    float size;
    u8 lit : 1;
    u8 unk40_1_7 : 7;
    u8 unk41[0xF];
};

/** Grid of FieldStreamParticle stream cells with vtable D_15A230 in main data. */
class FieldStreamParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldStreamParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldStreamParticleArray();

    /**
     * @brief Address a cell.
     * @param index Cell index.
     * @return The cell.
     */
    void* row_at(s32 index);

    /**
     * @brief Address a cell's secondary element.
     * @param row Cell index.
     * @param column Element index, counted from the cell.
     * @return The element.
     */
    void* cell_at(s32 row, s32 column);

    /**
     * @brief Get the live-cell bit set.
     * @return The bit set.
     */
    FieldGridBitset* get_live_cells();

    /**
     * @brief Get the row count.
     * @return Rows allocated.
     */
    s32 get_cell_count();

    /**
     * @brief Get the column count.
     * @return Secondary elements per cell plus one.
     */
    s32 get_columns();

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 1.
     */
    u32 feature_mask();

    /**
     * @brief Report whether the cells are allocated.
     * @return Nonzero once the cells exist.
     */
    s32 has_storage();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldStreamParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    u8* cells;
    FieldStreamParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();
};

/**
 * FieldStreamParticleArray with vtable D_15A110 in main data, adding the batch cursor and the stream's travel length, flow
 * direction, speed scale, colour scale and boost flag.
 */
class FieldStreamParticleBatch : public FieldStreamParticleArray
{
public:
    /** @brief Start the batch cursor at the first row. */
    FieldStreamParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldStreamParticleBatch()
    {
    }

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    u32 feature_mask();

    /** @brief Start the next batch at the first row. */
    void reset_cursor();

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return The stream's travel length.
     */
    float bounds_padding() const;

    /**
     * @brief Report whether the cells changed since the last pass.
     * @return Always one.
     */
    s32 cells_changed();

    /**
     * @brief Report the value handed back with a claimed cell.
     * @return Always zero.
     */
    s32 cell_value();

    /**
     * @brief Do nothing when an image model finishes a draw pass.
     */
    void finish_pass();

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 100.
     */
    float batch_bounds_padding();

    /**
     * @brief Take a frame header and records without keeping them.
     * @param header Frame header supplied by the caller.
     * @param records Frame records supplied by the caller.
     */
    void ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    /**
     * @brief Do nothing when the image model clears its image.
     */
    void on_image_cleared();

    /**
     * @brief Ignore a request to step a secondary row out from its cell.
     * @param cell Cell; unused.
     * @param row First secondary element; unused.
     * @param index Size flag; unused.
     * @param position_step Position step; unused.
     * @param angle_pair Starting angles; unused.
     * @param axis_radii Axis radii; unused.
     * @param angle_step Angle step; unused.
     * @param radius_step Radius step; unused.
     */
    void position_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* position_step,
                                const FieldVector4* angle_pair, const FieldVector4* axis_radii,
                                const FieldVector4* angle_step, const FieldVector4* radius_step);

    /**
     * @brief Ignore a request to fill a secondary row from its cell.
     * @param cell Cell; unused.
     * @param row First secondary element; unused.
     * @param index Unused.
     * @param source Vector to copy; unused.
     */
    void fill_secondary_row(void* cell, FieldGridSubElement* row, s32 index, const FieldVector4* source);

    /**
     * @brief Ignore a particle size; the bounds padding is fixed.
     * @param value Particle size; unused.
     */
    void set_particle_size(float value);

    /**
     * @brief Ignore a trail colour mode; these cells draw no trails.
     * @param value Trail colour mode; unused.
     */
    void set_trail_color_mode(u8 value);

    /**
     * @brief Report the trail colour mode of a grid without trails.
     * @return Always zero.
     */
    u8 get_trail_color_mode();

    /**
     * @brief Ignore a trail alpha step; these cells draw no trails.
     * @param value Alpha step; unused.
     */
    void set_trail_alpha_step(float value);

    /**
     * @brief Ignore a trail mode; these cells draw no trails.
     * @param value Trail mode; unused.
     */
    void set_trail_mode(u8 value);

    /**
     * @brief Report the trail mode of a grid without trails.
     * @return Always zero.
     */
    u8 get_trail_mode();

    /**
     * @brief Ignore a trail scale; these cells draw no trails.
     * @param value Trail scale; unused.
     */
    void set_trail_scale(float value);

    /**
     * @brief Report the trail scale of a grid without trails.
     * @return Always zero.
     */
    float get_trail_scale();

    /**
     * @brief Ignore a trail spacing; these cells draw no trails.
     * @param value Trail spacing; unused.
     */
    void set_trail_spacing(float value);

    /**
     * @brief Ignore a primary emitter; this grid emits nothing.
     * @param value Emitter; unused.
     */
    void set_primary_emitter(LibParticleEmitter* value);

    /**
     * @brief Report that the grid keeps no primary emitter.
     * @return Always null.
     */
    LibParticleEmitter* get_primary_emitter() const;

    /**
     * @brief Ignore a primary emission count; this grid emits nothing.
     * @param value Entry count; unused.
     */
    void set_primary_emission_count(u8 value);

    /**
     * @brief Ignore primary emission flags; this grid emits nothing.
     * @param value FieldEmissionInputFlags bits; unused.
     */
    void set_primary_emission_flags(u8 value);

    /**
     * @brief Ignore a secondary emitter; this grid emits nothing.
     * @param value Emitter; unused.
     */
    void set_secondary_emitter(LibParticleEmitter* value);

    /**
     * @brief Report that the grid keeps no secondary emitter.
     * @return Always null.
     */
    LibParticleEmitter* get_secondary_emitter() const;

    /**
     * @brief Ignore a secondary emission count; this grid emits nothing.
     * @param value Entry count; unused.
     */
    void set_secondary_emission_count(u8 value);

    /**
     * @brief Ignore a secondary emission interval; this grid emits nothing.
     * @param value Interval in seconds; unused.
     */
    void set_secondary_emission_interval(float value);

    /**
     * @brief Ignore a secondary emission offset scale; this grid emits nothing.
     * @param value Offset scale; unused.
     */
    void set_secondary_emission_scale(float value);

    /**
     * @brief Ignore secondary emission flags; this grid emits nothing.
     * @param value FieldEmissionInputFlags bits; unused.
     */
    void set_secondary_emission_flags(u8 value);

    /**
     * @brief Ignore a light list; this grid keeps none.
     * @param value Light list; unused.
     */
    void set_lights(FieldGridLightList* value);

    /**
     * @brief Report that the grid keeps no light list.
     * @return Always null.
     */
    FieldGridLightList* get_lights();

    /**
     * @brief Ignore a collider list; this grid keeps none.
     * @param value Collider list; unused.
     */
    void set_colliders(FieldGridColliderList* value);

    /**
     * @brief Report that the grid keeps no collider list.
     * @return Always null.
     */
    FieldGridColliderList* get_colliders();

    /**
     * @brief Ignore an emission value; this grid emits nothing.
     * @param value Emission value; unused.
     */
    void set_emission_value(float value);

    /**
     * @brief Report the emission value of a grid that emits nothing.
     * @return Always zero.
     */
    float get_emission_value();

    s32 cursor;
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

/** Partial FieldStreamParticleBatch with vtable D_15A040 in main data. */
class FieldStreamParticles : public FieldStreamParticleBatch
{
public:
    /** @brief Clear bit 0 at 0x50 and start the scale at one. */
    FieldStreamParticles()
    {
        boosted = 0;
        speed_scale = 1.0f;
    }

    virtual ~FieldStreamParticles();

    /**
     * @brief Move the live particles along their trails, copy each particle and its trail end into the output, grow the
     *        vf26/vf27 bounds, brighten them up to their limit, and once they have travelled far enough fade them out and
     *        retire the dark ones.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldParticleOutput records.
     * @return Entries used.
     */
    virtual s32 fill_batch(s32 capacity, void* output);

    // TODO: Nothing in this class is named for these slots: its vtable points at bodies shared with other classes or
    // under other names, so they are declared without definitions.
    virtual void update(void* model);

    virtual s32 func_slot20(s32 index);

    virtual void after_rebuild();

    virtual bool rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);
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
