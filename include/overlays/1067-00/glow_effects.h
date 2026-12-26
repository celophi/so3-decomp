#ifndef SO3_OVERLAYS_1067_00_GLOW_EFFECTS_H
#define SO3_OVERLAYS_1067_00_GLOW_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

class FieldGlowBurst;
class FieldGlowParticleArray;
struct FieldVec4A;

/** 0x70-byte glow particle (vtable D_156E80 in main data): position, colour, tail point, per-frame velocity, fade timer, size and flags. */
class FieldGlowParticle : public FieldGridElement
{
public:
    /** @brief Start with a 15-tick timer and duration, neither trailing nor floating. */
    FieldGlowParticle();

    virtual ~FieldGlowParticle();

    u8 unk04[0xC];
    FieldVec4B position;
    FieldVec4B colour;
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

/** Partial grid of FieldGlowParticle cells with vtable D_156E90 in main data. */
class FieldGlowParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldGlowParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldGlowParticleArray();

    void* row_at(s32 index);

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
    void copy_settings(const FieldGlowParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();

    u8* cells;
    FieldGlowParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial FieldGlowParticleArray with vtable D_156D50 in main data. */
class FieldGlowParticleBatch : public FieldGlowParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldGlowParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldGlowParticleBatch()
    {
    }

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    u32 feature_mask();

    /**
     * @brief Restart the batch at the first row.
     * @param model Image model starting the pass; unused.
     */
    void reset_cursor(FieldScaledImageModel* model);

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 2500.
     */
    float bounds_padding();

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
     * @brief Do nothing when the image model clears its image.
     */
    void on_image_cleared();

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
};

/** Partial FieldGlowParticleBatch with vtable D_156C80 in main data. */
class FieldGlowParticles : public FieldGlowParticleBatch
{
public:
    virtual ~FieldGlowParticles();

    /**
     * @brief Move each live glow (and its tail) by its velocity, damping the velocity unless it floats; emit the glow and
     *        its tail, grow the vf26/vf27 bounds, fade it with its timer and retire it when the timer runs out.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldParticleOutput records, two per glow.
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
