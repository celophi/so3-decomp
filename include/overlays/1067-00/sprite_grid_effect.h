#ifndef SO3_OVERLAYS_1067_00_SPRITE_GRID_EFFECT_H
#define SO3_OVERLAYS_1067_00_SPRITE_GRID_EFFECT_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

class FieldPrecipitationGrid;
class FieldPrecipitationCell;
class FieldPrecipitationCellArray;
struct FieldVec4A;
struct FieldVec4B;

/** Complete 128-byte falling sprite cell with vtable D_1550E8 in main data; its frame motion state is at 0x30. */
class FieldPrecipitationCell : public FieldGridElement, public FieldCellPositionColor, public FieldGridFrameMotion
{
public:
    /** @brief Start with a zero vector and a zero scalar. */
    FieldPrecipitationCell();

    virtual ~FieldPrecipitationCell();

    FieldVec4A velocity;
    float floor;
    float size;
    float life;
    u8 variant;
};

/** Image model made by FieldPrecipitationEffect, with a scale after the Lib model. */
class FieldScaledImageModel : public LibImageModel
{
public:
    /** @brief Construct the model with a unit scale. */
    FieldScaledImageModel()
    {
        sprite_scale = 1.0f;
    }

    virtual ~FieldScaledImageModel();

    float sprite_scale;
};

enum
{
    GRID_EFFECT_EXTRA_MODEL_COUNT = 2
};

/**
 * Partial FieldParticleEffect with vtable D_1552A0 in main data: sprites spawned around the camera focus, or a fixed
 * centre, falling with wind drift and fading once below a floor height; drawn by a main and two extra image models.
 */
class FieldPrecipitationEffect : public FieldParticleEffect
{
public:
    /** @brief Start with one step, an unset position and no extra image models. */
    FieldPrecipitationEffect()
    {
#ifdef SO3_FIELD_1070
        spawn_count = 5;
#else
        spawn_count = 1;
#endif
        primitive_scale = 1.0f;
        ramp_and_wind.x = 0.0f;
        ramp_and_wind.y = 0.0f;
        floor_height = 0.0f;
        ramp_and_wind.z = 5.0f;
#ifndef SO3_FIELD_1070
        start_delay = 0.0f;
#endif
        use_fixed_centre = false;
        land_on_ground = false;
        extra_models[0] = 0;
        extra_models[1] = 0;
        key = 0;
    }

    /** @brief Release both extra image models, then destroy the object. */
    virtual ~FieldPrecipitationEffect();

    /** @brief Create the linked objects once the field has a current object, then run the queued steps after the delay. */
    virtual void update();

    /** @brief Step the effect: move its cells about with random spread and claim grid cells for them. */
    virtual void emit_step();

    /** @brief Create the grid for this object. */
    virtual void create_grid();

    /**
     * @brief Create and attach the linked image model and the two extra ones.
     * @return The linked image model.
     */
    virtual LibImageModel* create_model();

    /**
     * @brief Set up the linked image model: primitive scaled by primitive_scale (its sign picks the mode), fog on, flags,
     *        and FISP image 0.
     * @param target Linked image model.
     */
    virtual void setup_model(LibImageModel* target);

    /**
     * @brief Report the fixed value.
     * @return Always 240.
     */
    virtual s32 prewarm_step_count();

    /** @brief Release both extra image models, the linked image model and any unborrowed grid. */
    virtual void release_model_and_grid();

    /**
     * @brief Set or clear bit 0 of the draw flags of every linked image model.
     * @param enabled Nonzero to set the flag.
     */
    virtual void set_hidden(s32 enabled);

    s32 spawn_count;
    float primitive_scale;
    FieldVec4A ramp_and_wind;
    float wind_heading;
    float floor_height;
    float start_delay;
    u8 unk4c[4];
    FieldVec4A fixed_centre;
    LibImageModel* extra_models[GRID_EFFECT_EXTRA_MODEL_COUNT];
    u8 use_fixed_centre : 1;
    u8 land_on_ground : 1;
    u8 unk68_2_7 : 6;
};

/** Partial grid of FieldPrecipitationCell cells with vtable D_1552E0 in main data. */
class FieldPrecipitationCellArray : public FieldGrid
{
public:
    /** @brief Start with no storage. */
    FieldPrecipitationCellArray();

    /** @brief Release the cells, the bit set and the secondary elements. */
    virtual ~FieldPrecipitationCellArray();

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
     * @brief Return a cell.
     * @param index Cell index.
     * @return The cell.
     */
    FieldPrecipitationCell* cell(s32 index);

    /**
     * @brief Return a secondary element of a cell.
     * @param row Cell index.
     * @param column Secondary element index within the cell.
     * @return The element.
     */
    FieldGridSubElementData* sub_element_at(s32 row, s32 column);

    /**
     * @brief Return the bit set of live cells.
     * @return The bit set.
     */
    FieldGridBitset* get_live_cells();

    /**
     * @brief Report the cell count.
     * @return The row count.
     */
    s32 get_cell_count();

    /**
     * @brief Report the column count: secondary elements per cell plus one.
     * @return The column count.
     */
    s32 get_columns();

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 0x20.
     */
    virtual u32 feature_mask();

    /**
     * @brief Report whether the cells are allocated.
     * @return True once the grid has cells.
     */
    bool has_storage();

    /**
     * @brief Copy another grid's size and reallocate this grid to match.
     * @param other Grid whose size is copied.
     */
    void copy_settings(const FieldPrecipitationCellArray* other);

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

    FieldPrecipitationCell* cells;
    FieldPrecipitationCell* cell_storage;
    FieldGridBitset* live_cells;
    FieldGridSubElementData* sub_elements;
    FieldGridSubElement* sub_element_storage;
};

/** Partial FieldPrecipitationCellArray with vtable D_155100 in main data. */
class FieldPrecipitationBatch : public FieldPrecipitationCellArray
{
public:
    /** @brief Start the cursor at the first row. */
    FieldPrecipitationBatch()
    {
        cursor = 0;
    }

    virtual ~FieldPrecipitationBatch()
    {
    }

    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 0x3.
     */
    u32 feature_mask();

    /**
     * @brief Report how far the cells reach past their positions; image models add it to their bounds.
     * @return Always 2500.
     */
    float bounds_padding();

    /**
     * @brief Report whether the cells changed since the last pass.
     * @return Always true.
     */
    bool cells_changed();

    /**
     * @brief Do nothing in place of writing the batch's second stream.
     * @param count Number of entries supplied by the caller.
     * @param buffer Scratch buffer supplied by the caller.
     * @param flag Callback option flag.
     */
    void skip_second_stream(s32 count, void* buffer, bool flag);

    /**
     * @brief Report the value handed back with a claimed cell.
     * @return Always zero.
     */
    s32 cell_value();

    /**
     * @brief Take a frame header and records without keeping them.
     * @param header Resource header supplied by the caller.
     * @param records Resource records supplied by the caller.
     */
    void ignore_frames(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    /**
     * @brief Do nothing when the image model clears its image.
     */
    void on_image_cleared();

    s32 cursor;
};

/** Partial FieldPrecipitationBatch with vtable D_1551D0 in main data. */
class FieldAnimatedPrecipitationBatch : public FieldPrecipitationBatch
{
public:
    /** @brief Start with no frame resource. */
    FieldAnimatedPrecipitationBatch()
    {
        frame_header = 0;
        frame_records = 0;
        skip_frame_playback = 0;
    }

    virtual ~FieldAnimatedPrecipitationBatch()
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

/** Complete 0xF0-byte FieldAnimatedPrecipitationBatch with vtable D_154F30 in main data: falling sprite cells and floor areas. */
class FieldPrecipitationGrid : public FieldAnimatedPrecipitationBatch
{
public:
    /** @brief Start enabled with a 128.0 extent. */
    FieldPrecipitationGrid()
    {
        track_bounds = 1;
        default_height = 0.0f;
        area_count = 0;
        sprite_scale = 128.0f;
    }

    virtual ~FieldPrecipitationGrid();

    // TODO: Nothing in this class is named for these slots: its vtable points at bodies shared with other classes or
    // under other names, so they are declared without definitions.
    virtual void update(void* model);

    virtual void fill_trail_samples(s32 capacity, void* output, u32 stamp);

    /**
     * @brief Move the live cells by their velocity, copy them into an output batch with the column offsets applied,
     *        grow the vf26/vf27 bounds and retire cells whose time runs out above their height limit.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output FieldParticleOutput records, one per column.
     * @return Entries used.
     */
    virtual s32 fill_batch(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual s32 func_slot20(s32 index);

    virtual void* cell_at(s32 row, s32 column);

    virtual void after_rebuild();

    virtual bool rebuilds_every_frame();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual float get_particle_size();

    virtual void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records);

    virtual void clear_grid_frame_resource(s32 skip_playback);

    virtual void resize(s32 rows, s32 columns);

    /**
     * @brief Restart the row cursor and take the sprite scale from an image model.
     * @param source Image model whose scale is copied.
     */
    void reset_cursor(const FieldScaledImageModel* source);

    /**
     * @brief Find the height of the first area holding a point.
     * @param point Point to look up, or null for the default height.
     * @return The area's height, or the default height.
     */
    float height_at(const FieldVec4A* point)
    {
        if (point != 0)
        {
            for (s32 i = 0; i < area_count; i++)
            {
                if (this->area_bounds[i].x <= point->x && this->area_bounds[i].y <= point->z && this->area_bounds[i].z > point->x && area_bounds[i].w > point->z)
                {
                    return area_heights[i];
                }
            }
        }

        return default_height;
    }

    float default_height;
    u8 unk3C[4];
    FieldVec4A area_bounds[8];
    float area_heights[8];
    u8 area_count;
    float sprite_scale;
};

#endif
