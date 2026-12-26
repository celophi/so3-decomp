#ifndef SO3_OVERLAYS_1067_00_FOUNTAIN_EFFECT_H
#define SO3_OVERLAYS_1067_00_FOUNTAIN_EFFECT_H

#include "types.h"
#include "overlays/1067-00/arc_effect.h"

struct FieldVec4A;

/** 160-byte fountain cell with vtable D_15A5B0 in main data; its frame motion state is at 0x30. */
class FieldFountainParticle : public FieldGridElement, public FieldCellPositionColor, public FieldGridFrameMotion
{
public:
    FieldFountainParticle();

    virtual ~FieldFountainParticle();

    u8 unk60[0x40];
};

/** Grid of FieldFountainParticle fountain cells with vtable D_15A5C0 in main data. */
class FieldFountainParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldFountainParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldFountainParticleArray();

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
     * @return The mask 32.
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
    void copy_settings(const FieldFountainParticleArray* other);

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    void resize(s32 rows, s32 columns);

    u8* cells;
    FieldFountainParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always one.
     */
    float bounds_padding();
};

/** Partial FieldFountainParticleArray with vtable D_15A3D0 in main data. */
class FieldFountainParticleBatch : public FieldFountainParticleArray
{
public:
    /** @brief Start the batch cursor at the first row. */
    FieldFountainParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldFountainParticleBatch()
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
     * @return The padding.
     */
    float bounds_padding();

    /**
     * @brief Report whether the cells changed since the last pass.
     * @return Always one.
     */
    s32 cells_changed();

    /**
     * @brief Do nothing in place of writing the batch's second stream.
     */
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

/** Partial FieldFountainParticleBatch with vtable D_15A4A0 in main data. */
class FieldAnimatedFountainParticleBatch : public FieldFountainParticleBatch
{
public:
    /** @brief Start with no frame resource bound. */
    FieldAnimatedFountainParticleBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedFountainParticleBatch();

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

inline FieldAnimatedFountainParticleBatch::~FieldAnimatedFountainParticleBatch()
{
}

/** Partial FieldAnimatedFountainParticleBatch with vtable D_15A300 in main data. */
class FieldFountainParticles : public FieldAnimatedFountainParticleBatch
{
public:
    virtual ~FieldFountainParticles();

    /**
     * @brief Move and grow the live cells, copy them into the output, grow the vf26/vf27 bounds, and once their delay runs
     *        out fade them and retire the transparent ones.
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
