#ifndef SO3_OVERLAYS_1067_00_DUST_EFFECT_H
#define SO3_OVERLAYS_1067_00_DUST_EFFECT_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/grid_frame.h"


/**
 * Footstep dust (key 10) with vtable D_159DD0 in main data: its update slot is FieldEffect::kick_up_dust, which puffs
 * grey dust behind the moving characters' feet.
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

/** 144-byte footstep dust cell with vtable D_159E40 in main data; its frame motion state is at 0x30. */
class FieldFootstepDustParticle : public FieldGridElement, public FieldCellPositionColor, public FieldGridFrameMotion
{
public:
    FieldFootstepDustParticle();

    virtual ~FieldFootstepDustParticle();

    float size;
    float alpha;
    float alpha_limit;
    u8 unk6c[4];
    FieldVec4B velocity;
    u8 fading : 1;
    u8 unk80_1_7 : 7;
};

/** Grid of FieldFootstepDustParticle footstep dust cells with vtable D_159E50 in main data. */
class FieldFootstepDustParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldFootstepDustParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldFootstepDustParticleArray();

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
     * @return The mask 0x20.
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
    void copy_settings(const FieldFootstepDustParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    u8* cells;
    FieldFootstepDustParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();
};

/** Partial FieldFootstepDustParticleArray with vtable D_159C30 in main data. */
class FieldFootstepDustParticleBatch : public FieldFootstepDustParticleArray
{
public:
    /** @brief Start the batch cursor at the first row. */
    FieldFootstepDustParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldFootstepDustParticleBatch()
    {
    }

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    s32 feature_mask() const;

    /** @brief Restart the batch at the first row. */
    void reset_cursor();

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 2500.
     */
    float bounds_padding() const;

    /**
     * @brief Report whether the cells changed since the last pass.
     * @return Always one.
     */
    u8 cells_changed() const;

    /** @brief Do nothing in place of writing the batch's second stream. */
    void skip_second_stream();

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
};

/** Partial FieldFootstepDustParticleBatch with vtable D_159D00 in main data. */
class FieldAnimatedFootstepDustParticleBatch : public FieldFootstepDustParticleBatch
{
public:
    /** @brief Start with no frame resource bound. */
    FieldAnimatedFootstepDustParticleBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedFootstepDustParticleBatch();

    /**
     * @brief Advance the active cells' frame vectors and playback state into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldGridOutputRecord records, each cell written at the start of its row.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    /**
     * @brief Bind the frame header and records, playing the frames unless the header holds a single frame.
     * @param header Frame header to bind.
     * @param records Frame records to bind.
     */
    void bind_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    FieldGridFrameHeader* frame_header;
    FieldGridFrameRecord* frame_records;
    u8 skip_frame_playback;
};

inline FieldAnimatedFootstepDustParticleBatch::~FieldAnimatedFootstepDustParticleBatch()
{
}

/** Partial FieldAnimatedFootstepDustParticleBatch with vtable D_159B60 in main data. */
class FieldFootstepDustParticles : public FieldAnimatedFootstepDustParticleBatch
{
public:
    virtual ~FieldFootstepDustParticles();

    /**
     * @brief Copy the live cells into the output, grow the vf26/vf27 bounds, fade each cell in to its limit and then out
     *        again (retiring it once transparent), and move and grow it.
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
