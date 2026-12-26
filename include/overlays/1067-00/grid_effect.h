#ifndef SO3_OVERLAYS_1067_00_GRID_EFFECT_H
#define SO3_OVERLAYS_1067_00_GRID_EFFECT_H

#include "types.h"
#include "overlays/lib/image_model.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/field_vector4.h"
#include "overlays/1067-00/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "ee.h"
#include "main/utility.h"

#ifdef SO3_FIELD_1070
#include "overlays/1070-00/debug_build.h"

extern const char D_334988[];

#define FIELD_GRID_NEW(line, file) new (line, file)
#else
#define FIELD_GRID_NEW(line, file) new (0)
#endif

struct FieldGridBitset;
struct FieldGridColliderList;
struct FieldGridLightList;
class FieldGrid;
class FieldParticleEffect;
class FieldEffectList;
class FieldEffect;

/** Partial FieldObjectRoot with vtable D_154D40 in main data; its only virtual is the destructor. */
class FieldGridObject : public FieldObjectRoot
{
public:
    FieldGridObject()
    {
    }

    virtual ~FieldGridObject()
    {
    }

    /**
     * @brief Allocate storage through the Lib allocator.
     * @param size Byte count.
     * @param heap Lib heap selector.
     * @return Object storage.
     */
    static void* operator new(u32 size, s32 heap);

    /**
     * @brief Release the object's storage through the Lib allocator.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Release the object's storage when its construction throws.
     * @param object Storage to release.
     * @param heap Lib heap selector passed to operator new.
     */
    static void operator delete(void* object, s32 heap);

    /**
     * @brief Allocate array storage through the Lib allocator.
     * @param size Byte count, including the array cookie.
     * @param heap Lib heap selector.
     * @return Array storage.
     */
    static void* operator new[](u32 size, s32 heap);

    /**
     * @brief Release array storage through the Lib allocator.
     * @param object Storage to release.
     */
    static void operator delete[](void* object);

    /**
     * @brief Release array storage when its construction throws.
     * @param object Storage to release.
     * @param heap Lib heap selector passed to operator new[].
     */
    static void operator delete[](void* object, s32 heap);

#ifdef SO3_FIELD_1070
    /**
     * @brief Allocate storage through the Lib allocator, recording where the allocation was made.
     * @param size Byte count.
     * @param line Source line of the allocation.
     * @param file Source file name.
     * @return Object storage.
     */
    static void* operator new(u32 size, s32 line, const char* file);

    /**
     * @brief Allocate array storage through the Lib allocator, recording where the allocation was made.
     * @param size Byte count, including the array cookie.
     * @param line Source line of the allocation.
     * @param file Source file name.
     * @return Array storage.
     */
    static void* operator new[](u32 size, s32 line, const char* file);

    /** @brief Placement delete matching the debug operator new; does nothing. */
    static void operator delete(void* object, s32 line, const char* file)
    {
    }

    /** @brief Placement delete matching the debug operator new[]; does nothing. */
    static void operator delete[](void* object, s32 line, const char* file)
    {
    }
#endif
};

/** Bounds padding the particle grids report through vtable slot 0x48, at the particles and the batch level. */
static const float FIELD_PARTICLE_BOUNDS_PADDING = 2500.0f;
static const float FIELD_PARTICLE_BATCH_BOUNDS_PADDING = 100.0f;

/**
 * @brief Draw a random value in hundredths, the way the effects randomise angles and scales.
 * @param low Lowest value, in hundredths.
 * @param high Highest value, in hundredths.
 * @return The value divided by 100.
 */
static inline float random_hundredths(s32 low, s32 high)
{
    return 0.01f * resident_random_range(low, high);
}

/**
 * @brief Draw a random angle between -3.14 and 3.14 radians.
 * @return The angle.
 */
static inline float random_angle()
{
    return random_hundredths(-314, 314);
}

/** Partial FieldGridObject with vtable D_154E70 in main data; its only virtual is the destructor. */
class FieldGridElement : public FieldGridObject
{
public:
    FieldGridElement()
    {
    }

    virtual ~FieldGridElement()
    {
    }
};

/** Partial FieldGridElement with vtable D_154E60 in main data: the 64-byte secondary grid element. */
class FieldGridSubElement : public FieldGridElement
{
public:
    FieldGridSubElement();

    virtual ~FieldGridSubElement();

    u8 unk04[0xC];
    FieldVector4 position;
    FieldVector4 color;
    FieldVector4 frame_vector;
};

/** Bit set with vtable D_154E80 in main data; its data comes before the vptr. */
struct FieldGridBitset
{
    /**
     * @brief Allocate cleared-on-demand word storage for a bit count.
     * @param count Number of bits.
     */
    FieldGridBitset(u32 count)
    {
        bits = 0;
        borrowed = 0;
        resize(count);
    }

    /**
     * @brief Replace the word storage with room for a bit count.
     * @param count Number of bits.
     */
    void resize(u32 count)
    {
        if (!borrowed)
        {
            delete[] bits;
        }

        this->count = count;
        words = (count + 63) >> 6;
        bits = FIELD_GRID_NEW(52, D_334988) u64[words];
        borrowed = 0;
    }

    /**
     * @brief Read one bit.
     * @param index Bit to read.
     * @return Whether the bit is set.
     */
    bool test(u32 index) const
    {
        u32 bit = index & 63;
        return (bits[index >> 6] >> bit) & 1;
    }

    /**
     * @brief Clear one bit.
     * @param index Bit to clear.
     */
    void reset(u32 index)
    {
        u32 word = index >> 6;
        bits[word] &= ~((u64)1 << (index & 63));
    }

    /** @brief Clear every word. */
    void clear()
    {
        s32 words = this->words;

        for (s32 i = 0; i < words; i++)
        {
            bits[i] = 0;
        }
    }

    s32 count;
    s32 words;
    u64* bits;
    bool borrowed;

    /** @brief Release the word storage unless it is borrowed. */
    virtual ~FieldGridBitset();
};

/** Partial grid base with vtable D_154D50 in main data; its only virtual is the destructor. */
class FieldGrid : public FieldGridObject
{
public:
    /** @brief Start with storage of its own. */
    FieldGrid()
    {
        borrowed = 0;
    }

    virtual ~FieldGrid()
    {
    }

    // Virtuals in vtable order (byte offset in the name). Most slots are pure here
    // and filled by the grid classes; only the slots used so far are listed.
    /**
     * @brief Move the cells on by one frame.
     * @param model Image model that draws the grid.
     */
    virtual void update(void* model) = 0;

    /**
     * @brief Do nothing (shared by every grid).
     * @param capacity Output budget, counted in steps of the column count.
     * @param output Output records, one per column.
     * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
     */
    virtual void advance_into_batch(s32 capacity, void* output, s32 preserve_row_vector);

    /**
     * @brief Do nothing: a plain grid has no trail samples to write.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output Trail sample records.
     * @param stamp Nonzero to write the particle size into the control records.
     */
    virtual void fill_trail_samples(s32 capacity, void* output, u32 stamp);

    /**
     * @brief Advance the live cells and copy them into an output batch.
     * @param capacity Output budget, counted in steps of the column count.
     * @param output Output records, one per column.
     * @return Entries used.
     */
    virtual s32 fill_batch(s32 capacity, void* output) = 0;

    /**
     * @brief Find a row's primary cell.
     * @param index Row index.
     * @return The cell.
     */
    virtual void* row_at(s32 index) = 0;

    virtual s32 func_slot20(s32 index) = 0;

    /**
     * @brief Find a cell by row and column.
     * @param row Row index.
     * @param column Column index.
     * @return The cell.
     */
    virtual void* cell_at(s32 row, s32 column) = 0;

    /** @brief Run after a rebuilt draw buffer has been sent. */
    virtual void after_rebuild() = 0;

    /**
     * @brief Report whether the draw buffers must be rebuilt every frame.
     * @return Whether they must.
     */
    virtual bool rebuilds_every_frame() = 0;

    /**
     * @brief Get the bit set of live cells.
     * @return The bit set.
     */
    virtual FieldGridBitset* get_live_cells() = 0;

    /**
     * @brief Get the cell count.
     * @return Cell count.
     */
    virtual s32 get_cell_count() = 0;

    /**
     * @brief Get the column count: the cell plus its trail elements.
     * @return Column count.
     */
    virtual s32 get_columns() = 0;

    /**
     * @brief Report the cell features the emitters may fill in: every one.
     * @return The mask -1.
     */
    virtual u32 feature_mask();

    virtual void func_slot40() = 0;

    virtual void func_slot44() = 0;

    /**
     * @brief Get the size the image models draw each particle at.
     * @return Particle size.
     */
    virtual float get_particle_size() = 0;

    /**
     * @brief Set the size the image models draw each particle at.
     * @param value Particle size.
     */
    virtual void set_particle_size(float value) = 0;

    /**
     * @brief Bind a frame resource, skipping playback when it contains one frame.
     * @param header Frame resource header.
     * @param records Frame records containing duration values.
     */
    virtual void bind_grid_frame_resource(FieldGridFrameHeader* header, FieldGridFrameRecord* records) = 0;

    /**
     * @brief Clear the frame resource bindings and select whether playback is skipped.
     * @param skip_playback Nonzero to skip frame playback.
     */
    virtual void clear_grid_frame_resource(s32 skip_playback) = 0;

    /**
     * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
     * @param rows Cell count.
     * @param columns Secondary elements per cell plus one.
     */
    virtual void resize(s32 rows, s32 columns) = 0;

    u8 track_bounds;
    s32 borrowed;
    s32 cell_count;
    s32 columns;
};

/**
 * @brief Reallocate a particle grid's cells, live-cell bit set and secondary elements for a new size. The bit set comes
 *        from the field allocation heap when one is set; any failed allocation releases what was made so far.
 * @param grid Grid whose cells, cell_storage, live_cells, sub_elements and sub_element_storage are replaced.
 * @param rows Cell count.
 * @param columns Secondary elements per cell plus one.
 */
template <class Cell, class Grid>
#ifdef SO3_FIELD_1070
static inline void resize_particle_grid(Grid* grid, s32 rows, s32 columns, const char* file)
#else
static inline void resize_particle_grid(Grid* grid, s32 rows, s32 columns)
#endif
{
    grid->cells = 0;
    grid->sub_elements = 0;
    delete[] grid->cell_storage;
    grid->cell_storage = FIELD_GRID_NEW(236, file) Cell[rows + 2];

    if (grid->cell_storage == 0)
    {
        return;
    }

    delete grid->live_cells;

    if (g_field_allocation_heap != 0)
    {
        void* heap = resident_exchange_allocation_heap(g_field_allocation_heap);
        grid->live_cells = FIELD_GRID_NEW(243, file) FieldGridBitset(rows);

        if (grid->live_cells == 0)
        {
            delete[] grid->cell_storage;
            grid->cell_storage = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        if (grid->live_cells->bits == 0)
        {
            delete[] grid->cell_storage;
            grid->cell_storage = 0;
            delete grid->live_cells;
            grid->live_cells = 0;
            resident_exchange_allocation_heap(heap);
            return;
        }

        resident_exchange_allocation_heap(heap);
    }
    else
    {
        grid->live_cells = FIELD_GRID_NEW(261, file) FieldGridBitset(rows);

        if (grid->live_cells == 0)
        {
            delete[] grid->cell_storage;
            grid->cell_storage = 0;
            return;
        }

        if (grid->live_cells->bits == 0)
        {
            delete[] grid->cell_storage;
            grid->cell_storage = 0;
            delete grid->live_cells;
            grid->live_cells = 0;
            return;
        }
    }

    if (columns > 1)
    {
        delete[] grid->sub_element_storage;
        grid->sub_element_storage = FIELD_GRID_NEW(278, file) FieldGridSubElement[rows * (columns - 1) + 2];

        if (grid->sub_element_storage == 0)
        {
            delete[] grid->cell_storage;
            grid->cell_storage = 0;
            delete grid->live_cells;
            grid->live_cells = 0;
            return;
        }
    }
    else
    {
        delete[] grid->sub_element_storage;
        grid->sub_element_storage = 0;
    }

    if (grid->cell_storage != 0)
    {
        grid->cells = (u8*)(grid->cell_storage + 1);
    }

    if (grid->sub_element_storage != 0)
    {
        grid->sub_elements = (u8*)(grid->sub_element_storage + 1);
    }

    grid->cell_count = rows;
    grid->columns = columns;
    grid->live_cells->clear();
}

/**
 * @brief Advance the live cells' frame vectors into an output batch, stepping their frame playback unless the batch
 *        skips it, and copy each row's previous vector into its first secondary element.
 * @param batch Animated batch whose cells, live_cells, cursor, frame_header, frame_records, skip_frame_playback and
 *        sub_elements are used.
 * @param capacity Output budget, counted in steps of the column count.
 * @param output FieldGridOutputRecord records, each cell written at the start of its row.
 * @param preserve_row_vector Nonzero to keep the first secondary element's vector.
 */
template <class Cell, class Batch>
static inline void advance_frame_batch(Batch* batch, s32 capacity, void* output, s32 preserve_row_vector)
{
    if (batch->frame_header == 0)
    {
        return;
    }

    FieldGridOutputRecord* record = static_cast<FieldGridOutputRecord*>(output);
    s32 columns = batch->columns;
    s32 index = batch->cursor;
    s32 cell_count = batch->cell_count;
    u64* words = batch->live_cells->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word = words[word_index++];

    if (batch->skip_frame_playback != 0)
    {
        s32 consumed = 0;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<Cell*>(batch->cells)[index];
                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<Cell*>(batch->cells)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<Cell*>(batch->cells)[index];

                if (batch->sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldGridSubElementData*>(batch->sub_elements)[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = 0;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);
                index++;
                ee_prefetch(&reinterpret_cast<Cell*>(batch->cells)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
    else
    {
        s32 consumed = 0;
        s32 frame_count = batch->frame_header->frame_count;
        s32 loop_mode = batch->frame_header->loop_mode;
        float frame_seconds = 1.0f / 60.0f;
        vu0_set_grid_frame_delta(g_frame_seconds);

        if (columns == 1)
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<Cell*>(batch->cells)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;
                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * batch->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<Cell*>(batch->cells)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
        else
        {
            while (consumed < capacity && index < cell_count)
            {
                u64 active = active_word & mask;
                mask <<= 1;

                if (mask == 0)
                {
                    mask = 1;
                    active_word = words[word_index++];
                }

                if (active == 0)
                {
                    index++;
                    continue;
                }

                FieldGridFrameMotion* state = &reinterpret_cast<Cell*>(batch->cells)[index];
                FieldGridFrameState* frame = &state->frame;
                frame->remaining_time -= g_frame_seconds;
                s32 frame_index = frame->frame_index;

                if (batch->sub_elements != 0)
                {
                    FieldGridFrameVector* previous = &reinterpret_cast<FieldGridSubElementData*>(batch->sub_elements)[index * (columns - 1)].frame_vector;

                    if (preserve_row_vector == 0)
                    {
                        previous->packed = state->value.packed;
                    }

                    previous->components.frame_index = frame_index;
                }

                vu0_load_grid_frame_vectors(&state->value, &state->rate);

                while (frame->remaining_time <= 0.0f)
                {
                    frame_index += frame->reverse != 0 ? -1 : 1;

                    if (frame_index >= frame_count)
                    {
                        switch (loop_mode)
                        {
                        case FIELD_GRID_FRAME_WRAP:
                            frame_index = 0;
                            break;

                        case FIELD_GRID_FRAME_PING_PONG:
                            frame->reverse = 1;
                            frame_index--;
                            break;

                        case FIELD_GRID_FRAME_HOLD_LAST:
                            frame_index--;
                            break;
                        }

                        frame->boundary_count++;
                    }
                    else if (frame_index < 0)
                    {
                        frame->reverse = 0;
                        frame_index = 0;
                        frame->boundary_count++;
                    }

                    frame->frame_index = frame_index;
                    frame->remaining_time += frame_seconds * batch->frame_records[frame_index].duration_frames;
                }

                index++;
                ee_prefetch(&reinterpret_cast<Cell*>(batch->cells)[index]);
                vu0_advance_grid_frame_vector();
                consumed += columns;
                vu0_store_grid_frame_vector(&record->frame_vector);
                record->frame_vector.components.frame_index = frame_index;
                vu0_store_grid_frame_vector(&state->value);
                record += columns;
            }
        }
    }
}

class FieldVec4A;

/**
 * Base of the field's particle effects, kept in the context's effect list. On its first update with a current field
 * object it creates its grid and a Lib image model drawing it; its destructor releases both.
 */
class FieldEffect : public FieldListObject
{
public:
    /** @brief Initialize the list object and its state. */
    FieldEffect();

    /** @brief Release the model and the grid, then destroy the object. */
    virtual ~FieldEffect();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach, release the model and the grid, and queue this object for release once. */
    virtual void release();

    /** @brief Create the model once a field object is current, then run the prewarm steps if they are pending. */
    virtual void update();

    // Unnamed virtual handlers retain their slot offsets in the names.
    /**
     * @brief Set up the image model after it is created; nothing to do here.
     * @param target The new image model; unused.
     */
    virtual void setup_model(LibImageModel* target);

    /** @brief Run one emission step; nothing to do here. */
    virtual void emit_step();

    /**
     * @brief Report how many emission steps the prewarm runs.
     * @return Always 300.
     */
    virtual s32 prewarm_step_count();

    /** @brief Release the image model and the grid unless the grid is borrowed. */
    virtual void release_model_and_grid();

    /** @brief Make the next update create the model again, with the prewarm pending again if it is enabled. */
    virtual void restart();

    /** @brief Create the grid for this object. */
    virtual void create_grid() = 0;

    /**
     * @brief Create the grid and an image model drawing it, add the model to the renderer and set it up.
     * @return The image model.
     */
    virtual LibImageModel* create_model();

    /** @brief Retire every grid cell. */
    virtual void clear_cells();

    /**
     * @brief Hide or show the image model.
     * @param hidden Nonzero to hide the model.
     */
    virtual void set_hidden(s32 hidden);

    /**
     * @brief Report whether any grid cell is live.
     * @return One when a cell is live, otherwise zero.
     */
    s32 has_set_bits();

    /**
     * @brief Burst glows from a position: a ring of 64 white glows spread around the rotation given by the target angles,
     *        then 32 floating orange sparks with random velocities.
     * @param position Centre of the burst.
     * @param target Euler angles orienting the ring.
     */
    void burst_glows(FieldVec4A* position, FieldVec4A* target);

    /**
     * @brief Spawn drifting grey cells at a point.
     * @param position Spawn point.
     * @param direction Base drift direction; x and z are scaled randomly and y is replaced.
     * @param count Number of cells to try to claim.
     */
    void spawn_grey_cells(const FieldVec4A* position, const FieldVec4A* direction, s32 count);

    /**
     * @brief Run the effect update, then kick up dust behind the moving actors' feet: every 32 ticks of an actor's timer
     *        while it moves or is airborne, every 256 ticks while it stands.
     */
    void kick_up_dust();

    u32 key;
    LibImageModel* image_model;
    FieldGrid* particle_grid;
    u8 prewarm_pending : 1;
    u8 prewarm : 1;
    u8 model_created : 1;
    u8 released : 1;
    u8 keep_on_release : 1;
    u8 unk20_5_7 : 3;
    u8 unk21[7];
};

struct LibVector4;

/** Partial FieldEffect with vtable D_154E20 in main data, allocated from the Lib heap. */
class FieldParticleEffect : public FieldEffect
{
public:
    /** @brief Keep the effect in its list when the list is released. */
    FieldParticleEffect()
    {
        keep_on_release = 1;
    }

    virtual ~FieldParticleEffect();

    /**
     * @brief Allocate the object's storage through the Lib heap.
     * @param size Allocation size.
     * @return Storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /**
     * @brief Claim up to count dust cells at a position and give each a random grey colour, the floor height and a random
     * size.
     * @param position Position of the cells.
     * @param count Cells to claim.
     * @param floor Height below which the cells are dropped.
     */
    void claim_grey_cells(const LibVector4* position, s32 count, float floor);

    /**
     * @brief Claim count particle cells at a position, each resting on the ground below it with a random scale and a
     *        randomly scaled and shifted copy of a velocity.
     * @param origin Position of the cells.
     * @param direction Velocity each cell starts from.
     * @param count Cells to claim.
     * @param bounces Flag stored on each cell.
     */
    void scatter_cells(const FieldVec4A* origin, const FieldVec4A* direction, s32 count, u8 bounces);

    /**
     * @brief Claim particle cells at a position and launch each with a random grey colour, a size and the direction
     *        scaled and jittered per axis.
     * @param origin Position to claim the cells at.
     * @param direction Base launch velocity.
     * @param count Number of cells to claim.
     */
    void launch_cells(const FieldVec4B* origin, const FieldVec4B* direction, s32 count);
};

/** 0x90-byte field list with its secondary list base at offset 0x14. */
class FieldEffectList : public FieldListObject, public FieldUpdateList
{
public:
    /**
     * @brief Allocate through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object)
    {
        lib_free(object);
    }

    FieldEffectList()
    {
    }

    virtual ~FieldEffectList();

    /**
     * @brief Report this object's default list kind.
     * @return The class's default list kind.
     */
    virtual s32 get_default_list_kind();

    /** @brief Release the listed objects, detach this node and queue it for release. */
    virtual void release();

    /** @brief Advance the list's objects when their update conditions hold. */
    virtual void update();

    /** @brief Make every listed effect create its model again on its next update. */
    void reset_objects();

    /** @brief Retire every listed effect's grid cells. */
    void clear_objects();

    /**
     * @brief Release every listed effect: those kept on release only drop their model and grid, the rest are released.
     */
    void release_objects();

    /**
     * @brief Hide or show every listed effect's image model.
     * @param hidden Nonzero to hide the models.
     */
    void set_objects_hidden(s32 hidden);

    /**
     * @brief Find the next listed object with a key.
     * @param key Key to look for.
     * @param after Object to continue after, or null to search from the start.
     * @return The object found, or null.
     */
    FieldEffect* find_object(u32 key, FieldEffect* after);

    u8 unk8c[4];
};

#endif
