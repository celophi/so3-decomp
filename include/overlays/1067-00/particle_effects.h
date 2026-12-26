#ifndef SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H
#define SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/field_loader.h"

class FieldSparkParticleArray;
class FieldDebrisParticleArray;
class FieldSmokeParticleArray;
class FieldDustParticleArray;
class FieldTrailParticleArray;
class FieldBurstParticleArray;
class FieldScaledImageModel;
struct FieldVec4A;
struct FieldVec4B;

/** Hit sound that counts against its actor's playing hit sounds (vtable D_155810 in main data). */
class FieldImpactSound : public FieldPlacedSound
{
public:
    /** @brief Mark the sound as an impact sound and clear the owner's actor ID. */
    inline FieldImpactSound();

    virtual ~FieldImpactSound();

    /** @brief Drop the owner actor's playing hit sound count, then delete this object. */
    virtual void release();

    /** @brief Run the base handler, detach the object and delete it. */
    virtual void stop_or_suspend();

    u32 owner_id;
};

/** Burst of light-blue cells thrown out of a sphere around an actor (vtable D_155B40 in main data). */
class FieldActorBurstEffect : public FieldEffect
{
public:
    /** @brief Use key 0x13 and queue 30 cells. */
    FieldActorBurstEffect()
    {
        key = 0x13;
        pending_cells = 0x1E;
    }

    virtual ~FieldActorBurstEffect();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 7.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Spawn the queued burst cells around this object's position, then finish once no cell is live. */
    virtual void emit_step();

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update, then centre the image model's bounds on the burst and spawn the queued cells. */
    virtual void update();

    u8 unk28[8];
    FieldVec4A centre;
    float radius;
    s32 pending_cells;
};

/** White trail cells emitted above and ahead of the player (vtable D_155D20 in main data). */
class FieldPlayerTrailEffect : public FieldEffect
{
public:
    /** @brief Use key 8 and emit for 60 ticks. */
    FieldPlayerTrailEffect()
    {
        key = 8;
        emit_time = 60.0f;
    }

    virtual ~FieldPlayerTrailEffect();

    /** @brief Move the emit point above and ahead of the player, then run the base update and emit while live. */
    virtual void update();

    /**
     * @brief Set up the linked image model: primitive 2, fog on, flags.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief While time runs, emit a trail cell near the effect until its timer runs out, then finish once empty. */
    virtual void emit_step();

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    u8 unk28[8];
    FieldVec4A emit_position;
    float emit_time;
};

/** 0x80-byte burst particle (vtable D_1565E0 in main data): position, colour, velocity, fade delay and size. */
class FieldBurstParticle : public FieldGridElement
{
public:
    FieldBurstParticle();

    virtual ~FieldBurstParticle();

    u8 unk04[0xC];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    FieldVec4B velocity;
    float delay;
    float size;
    u8 unk78[8];
};

/** 0x60-byte debris particle (vtable D_156620 in main data): position, colour, fade timer, size, ground height, velocity and a bright flag. */
class FieldDebrisParticle : public FieldGridElement
{
public:
    /** @brief Start with a random timer of 60 to 120 ticks, no ground height and the dim greys. */
    FieldDebrisParticle();

    virtual ~FieldDebrisParticle();

    u8 unk04[0xC];
    FieldVec4B position;
    FieldVec4B colour;
    float timer;
    float size;
    float ground;
    u8 unk3c[4];
    FieldVec4B velocity;
    s8 bright;
    u8 unk51[0xF];
};

/** 0x80-byte smoke particle (vtable D_156610 in main data): position, colour, frame motion, size, floor height and velocity. */
class FieldSmokeParticle : public FieldGridElement
{
public:
    /** @brief Start with a unit scale. */
    FieldSmokeParticle();

    virtual ~FieldSmokeParticle();

    u8 unk04[0xC];
    FieldVec4B position;
    FieldVec4A colour;
    FieldGridFrameMotion motion;
    float size;
    float floor;
    u8 unk68[8];
    FieldVec4B velocity;
};

/** 0x70-byte falling dust particle (vtable D_156600 in main data): position, colour, floor height and size. */
class FieldDustParticle : public FieldGridElement
{
public:
    /** @brief Start with a zero floor and a unit size. */
    FieldDustParticle();

    virtual ~FieldDustParticle();

    u8 unk04[0xC];
    FieldVec4B position;
    FieldVec4A colour;
    u8 unk30[0x30];
    float floor;
    float size;
    u8 unk68[8];
};

/** 0x50-byte trail particle (vtable D_1565F0 in main data): position, colour, velocity, fade timer and a started flag. */
class FieldTrailParticle : public FieldGridElement
{
public:
    /** @brief Start with a 64-tick timer, already started. */
    FieldTrailParticle();

    virtual ~FieldTrailParticle();

    u8 unk04[0xC];
    FieldVec4B position;
    FieldVec4A colour;
    FieldVec4B velocity;
    float timer;
    u8 started : 1;
    u8 unk44_1_7 : 7;
    u8 unk45[0xB];
};

/** Partial grid of FieldDebrisParticle cells with vtable D_156710 in main data. */
class FieldDebrisParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldDebrisParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldDebrisParticleArray();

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
    void copy_settings(const FieldDebrisParticleArray* other);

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
    FieldDebrisParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial grid of FieldSmokeParticle cells with vtable D_1567E0 in main data. */
class FieldSmokeParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldSmokeParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldSmokeParticleArray();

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
    void copy_settings(const FieldSmokeParticleArray* other);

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
    FieldSmokeParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial grid of FieldDustParticle cells with vtable D_1568B0 in main data. */
class FieldDustParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldDustParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldDustParticleArray();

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
    void copy_settings(const FieldDustParticleArray* other);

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
    FieldDustParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial grid of FieldTrailParticle cells with vtable D_156980 in main data. */
class FieldTrailParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldTrailParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldTrailParticleArray();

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
    void copy_settings(const FieldTrailParticleArray* other);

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
    FieldTrailParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial grid of FieldBurstParticle cells with vtable D_156A50 in main data. */
class FieldBurstParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldBurstParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldBurstParticleArray();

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
    void copy_settings(const FieldBurstParticleArray* other);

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
    FieldBurstParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** 0x80-byte spark particle (vtable D_156630 in main data): position, colour, frame motion, size, floor height and velocity. */
class FieldSparkParticle : public FieldGridElement
{
public:
    /** @brief Start with a unit size and a zero floor. */
    FieldSparkParticle();

    virtual ~FieldSparkParticle();

    u8 unk04[0xC];
    FieldVec4B position;
    FieldVec4A colour;
    FieldGridFrameMotion motion;
    float size;
    float floor;
    u8 unk68[8];
    FieldVec4B velocity;
};

/** Partial grid of FieldSparkParticle cells with vtable D_156640 in main data. */
class FieldSparkParticleArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldSparkParticleArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldSparkParticleArray();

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
    void copy_settings(const FieldSparkParticleArray* other);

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
    FieldSparkParticle* cell_storage;
    FieldGridBitset* live_cells;
    u8* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial FieldBurstParticleArray with vtable D_1559A0 in main data. */
class FieldBurstParticleBatch : public FieldBurstParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldBurstParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldBurstParticleBatch()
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
     * @param header Frame header.
     * @param records Frame records.
     */
    void ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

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

/** Partial FieldTrailParticleArray with vtable D_155C50 in main data. */
class FieldTrailParticleBatch : public FieldTrailParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldTrailParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldTrailParticleBatch()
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

/** Partial FieldDustParticleArray with vtable D_155E60 in main data. */
class FieldDustParticleBatch : public FieldDustParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldDustParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldDustParticleBatch()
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

/** Partial FieldSparkParticleArray with vtable D_156080 in main data. */
class FieldSparkParticleBatch : public FieldSparkParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldSparkParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldSparkParticleBatch()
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
     * @brief Perform no work.
     */
    void skip_second_stream();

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

/** Partial FieldSmokeParticleArray with vtable D_156220 in main data. */
class FieldSmokeParticleBatch : public FieldSmokeParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldSmokeParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldSmokeParticleBatch()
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
     * @brief Do nothing in place of writing the batch's second stream.
     */
    void skip_second_stream();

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

/** Partial FieldDebrisParticleArray with vtable D_1564D0 in main data. */
class FieldDebrisParticleBatch : public FieldDebrisParticleArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldDebrisParticleBatch()
    {
        cursor = 0;
    }

    virtual ~FieldDebrisParticleBatch()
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

/** Partial FieldBurstParticleBatch with vtable D_155A70 in main data. */
class FieldAnimatedBurstParticleBatch : public FieldBurstParticleBatch
{
public:
    /** @brief Start with no frames bound and playback on. */
    FieldAnimatedBurstParticleBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedBurstParticleBatch()
    {
    }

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

/** Partial FieldTrailParticleBatch with vtable D_155B80 in main data. */
class FieldTrailParticles : public FieldTrailParticleBatch
{
public:
    /** @brief Clear state bit 0. */
    FieldTrailParticles()
    {
        fading = 0;
    }

    virtual ~FieldTrailParticles();

    /**
     * @brief Move the live cells and emit two records each, a head ahead of the cell and its previous position; jitter
     *        the velocity while emitting, else count the cells down and retire them.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldParticleOutput records, two per cell.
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

    u8 fading : 1;
    u8 unk2c_1_7 : 7;
    u8 unk2d[3];
};

/** Partial FieldDustParticleBatch with vtable D_155D90 in main data. */
class FieldDustParticles : public FieldDustParticleBatch
{
public:
    virtual ~FieldDustParticles();

    /**
     * @brief Copy the live cells into an output batch, grow the vf26/vf27 bounds, let them fall with a random sideways
     *        jitter and retire cells that drop below their floor.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldParticleOutput records, one per column.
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

/** Partial FieldSparkParticleBatch with vtable D_155FB0 in main data. */
class FieldAnimatedSparkParticleBatch : public FieldSparkParticleBatch
{
public:
    /** @brief Start with no frames bound and playback on. */
    FieldAnimatedSparkParticleBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedSparkParticleBatch()
    {
    }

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

/** Partial FieldSmokeParticleBatch with vtable D_1562F0 in main data. */
class FieldAnimatedSmokeParticleBatch : public FieldSmokeParticleBatch
{
public:
    /** @brief Start with no frames bound and playback on. */
    FieldAnimatedSmokeParticleBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedSmokeParticleBatch()
    {
    }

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

/** Partial FieldDebrisParticleBatch with vtable D_156400 in main data. */
class FieldDebrisParticles : public FieldDebrisParticleBatch
{
public:
    virtual ~FieldDebrisParticles();

    /**
     * @brief Emit each live debris cell as a head and a tail record, grow the vf26/vf27 bounds, move it under gravity
     *        with a new random grey, and retire it when its timer runs out or it falls below its ground height.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldParticleOutput records, two per cell.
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

/** Partial FieldAnimatedBurstParticleBatch with vtable D_1558D0 in main data. */
class FieldBurstParticles : public FieldAnimatedBurstParticleBatch
{
public:
    virtual ~FieldBurstParticles();

    /**
     * @brief Move the live cells, copy them into an output batch, grow the vf26/vf27 bounds, and once their delay runs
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

/** Partial FieldAnimatedSmokeParticleBatch with vtable D_156150 in main data. */
class FieldSmokeParticles : public FieldAnimatedSmokeParticleBatch
{
public:
    virtual ~FieldSmokeParticles();

    /**
     * @brief Copy the live cells into an output batch, grow the vf26/vf27 bounds, move and grow them and retire cells
     *        once their colour fades out.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldParticleOutput records, one per column.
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

/** Base of FieldSparkEffect: key 3 with a 300-cell FieldSparkParticles grid (vtable D_156C40 in main data). */
class FieldSparkEffectBase : public FieldParticleEffect
{
public:
    /** @brief Use key 3 and clear the word at 0x28. */
    FieldSparkEffectBase()
    {
        key = 3;
        unk28 = 0;
    }

    virtual ~FieldSparkEffectBase()
    {
    }

    /** @brief Run the base update, then slot 0x20 while bit 2 is set. */
    virtual void update();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 2.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Do nothing. */
    virtual void emit_step();

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    u32 unk28;
};

/** The field's spark burst effect (vtable D_155F70 in main data); g_spark_effect holds the one instance. */
class FieldSparkEffect : public FieldSparkEffectBase
{
public:
    /** @brief Clear g_spark_effect if it refers to this object, then destroy the object. */
    virtual ~FieldSparkEffect();

    /** @brief Run the FieldSparkEffectBase update. */
    virtual void update();

    /**
     * @brief Claim up to 32 particle cells around a position, one per unit of the vector's length, and launch each
     *        with a random pale cyan colour, size and upward velocity that grows with the length.
     * @param position Centre of the burst.
     * @param vector Vector whose length sets the cell count and launch speed.
     */
    void burst(const FieldVec4A* position, const FieldVec4A* vector);
};

extern FieldSparkEffect* g_spark_effect;

/** Grey debris thrown from hits that falls to the ground (vtable D_1565A0); g_debris_effect holds it. */
class FieldDebrisEffect : public FieldParticleEffect
{
public:
    /** @brief Use key 4. */
    FieldDebrisEffect()
    {
        key = 4;
    }

    /** @brief Clear g_debris_effect if it refers to this object, then destroy the object. */
    virtual ~FieldDebrisEffect();

    /**
     * @brief Set up the linked image model: primitive 2, fog off, flags.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update. */
    virtual void update();
};

/** Faint grey dust that sinks with a sideways jitter (vtable D_155F30 in main data); g_falling_dust_effect holds it. */
class FieldFallingDustEffect : public FieldParticleEffect
{
public:
    /** @brief Use key 6. */
    FieldFallingDustEffect()
    {
        key = 6;
    }

    /** @brief Clear g_falling_dust_effect if it refers to this object, then destroy the object. */
    virtual ~FieldFallingDustEffect();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 3.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update. */
    virtual void update();
};

/** Grey smoke puffs that grow and fade (vtable D_1563C0 in main data); g_smoke_effect holds it. */
class FieldSmokeEffect : public FieldParticleEffect
{
public:
    /** @brief Use key 5. */
    FieldSmokeEffect()
    {
        key = 5;
    }

    /** @brief Clear g_smoke_effect if it refers to this object, then destroy the object. */
    virtual ~FieldSmokeEffect();

    /**
     * @brief Set up the linked image model: primitive, fog off, flags, and the field's FISP image 1.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /** @brief Run the base update. */
    virtual void update();
};

/** Hit box of the shared camera image: a LibTransform with box extents (vtable D_155840 in main data). */
class FieldHitBoxTransform : public LibTransform
{
public:
    virtual ~FieldHitBoxTransform()
    {
    }

    /**
     * @brief Default transform hook that performs no work.
     */
    virtual void render();

    /**
     * @brief Store the translation coordinates and mark the transform dirty.
     * @param x Horizontal translation.
     * @param y Vertical translation.
     * @param z Third translation component.
     */
    virtual void set_translation(float x, float y, float z);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void set_translation_vector(const LibVector4* value);

    /**
     * @brief Copy the translation vector and mark the transform dirty.
     * @param value Translation vector to copy.
     */
    virtual void copy_translation(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from three angles and mark the transform dirty.
     * @param x First rotation angle.
     * @param y Second rotation angle.
     * @param z Third rotation angle.
     */
    virtual void set_rotation(float x, float y, float z);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void set_rotation_vector(const LibVector4* value);

    /**
     * @brief Build the rotation quaternion from an angle vector and mark the transform dirty.
     * @param value Rotation angles to convert.
     */
    virtual void convert_rotation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void set_orientation(const LibVector4* value);

    /**
     * @brief Copy the rotation quaternion and mark the transform dirty.
     * @param value Quaternion to copy.
     */
    virtual void copy_orientation(const LibVector4* value);

    /**
     * @brief Store the quaternion components and mark the transform dirty.
     * @param x First quaternion component.
     * @param y Second quaternion component.
     * @param z Third quaternion component.
     * @param w Scalar quaternion component.
     */
    virtual void set_orientation_components(float x, float y, float z, float w);

    /**
     * @brief Store the scale components and mark the transform dirty.
     * @param x Horizontal scale factor.
     * @param y Vertical scale factor.
     * @param z Third scale factor.
     */
    virtual void set_scale(float x, float y, float z);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void set_scale_vector(const LibVector4* value);

    /**
     * @brief Copy the scale vector and mark the transform dirty.
     * @param value Scale vector to copy.
     */
    virtual void copy_scale(const LibVector4* value);

    /**
     * @brief Clear the inherited state byte.
     */
    virtual void set_default_draw_bucket();

    /**
     * @brief Default output hook that returns zero.
     * @param output Caller output; unused.
     * @return Zero.
     */
    virtual s32 get_box_cull_center(void* output);

    /**
     * @brief Test whether the supplied value is negative.
     * @param value Value to test.
     * @param mode Additional caller mode; unused.
     * @return One if the value is negative, otherwise zero.
     */
    virtual s32 set_fade_alpha(float value, float mode);

    /**
     * @brief Read the stored translation vector.
     * @return Pointer to the translation vector.
     */
    virtual const LibVector4* get_bounding_sphere();

    /**
     * @brief Default matrix hook that performs no work.
     * @param matrix Caller matrix; unused.
     * @param context Caller context; unused.
     */
    virtual void build_packet(const void* matrix, void* context);

    /**
     * @brief Return the default transform creation result.
     * @return Null.
     */
    virtual LibTransformOwner* clone();

    /**
     * @brief Default receiver hook that performs no work.
     */
    virtual void release_clone();

    /**
     * @brief Read the additional local translation.
     * @return Stored translation vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_translation() const;

    /**
     * @brief Read the additional local rotation.
     * @return Stored quaternion in x, y, z, w order.
     */
    virtual const LibVector4* get_offset_rotation() const;

    /**
     * @brief Read the additional local scale.
     * @return Stored scale vector; only xyz is used to build the offset matrix.
     */
    virtual const LibVector4* get_offset_scale() const;

    /**
     * @brief Return the object transformation matrix.
     * @return Transformation matrix.
     */
    virtual const LibMatrix44Value* get_transform_matrix();

    /**
     * @brief Copy the extents, then the offset translation, rotation and scale, from another hit box.
     * @param source Hit box to copy from.
     */
    virtual void copy_offset_transform_state(const FieldHitBoxTransform* source);

    FieldVec4A extents;
};

/**
 * Shared camera image (the field's FISP image 1) with its hit box, counted by the actors using it; g_shared_camera_image holds
 * the one instance (vtable D_155D60 in main data).
 */
class FieldSharedCameraImage : public FieldController
{
public:
    FieldSharedCameraImage();

    virtual ~FieldSharedCameraImage();

    /**
     * @brief Report this image's default list kind.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Destroy the image object, then detach this object and queue it for release. */
    virtual void release();

    /** @brief Destroy the image object and clear the user count. */
    void reset_image();

    /** @brief Drop one user and destroy the image object when none remain. */
    void release_reference();

    /** @brief Take a reference on the shared image object, creating and registering it on the first one. */
    void acquire_image_reference();

    /** @brief Detach and destroy the image object, then clear the pointer. */
    void release_held_object();

    ResidentImageObject* image;
    u8 unk24[0xC];
    FieldHitBoxTransform hit_box;
    s32 users;
};

#endif
