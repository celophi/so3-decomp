#ifndef SO3_OVERLAYS_1067_00_DUST_EFFECT_H
#define SO3_OVERLAYS_1067_00_DUST_EFFECT_H

#include "types.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/grid_frame.h"

struct FieldCell40;
struct FieldFootstepDustArrayView;
struct FieldEntry90;
struct FieldGrid40;
struct FieldAnimatedFootstepDustBatchView;
struct FieldPointer14;
struct FieldSignedWord0C;
struct FieldSignedWord10;
struct FieldSignedWord1C;

/** Slot view of the footstep dust batch, holding its cursor. */
typedef struct FieldFootstepDustParticlesView
{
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

    u8 unk00[0x28];
    u32 cursor;
} FieldFootstepDustParticlesView;

/**
 * @brief Bind the frame header and records, playing the frames unless the header's first byte is one.
 * @param batch Animated batch to bind.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void bind_footstep_dust_frames(FieldAnimatedFootstepDustBatchView* batch, const u8* header, s32 records);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver of the call.
 * @return Always zero.
 */
int footstep_dust_cell_value(void* object);

/**
 * @brief Do nothing when an image model finishes a draw pass.
 * @param object Receiver of the call.
 */
void footstep_dust_finish_pass(void* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Receiver of the call.
 * @return Always 100.
 */
float footstep_dust_batch_bounds_padding(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF460(void* object);

/**
 * @brief Take a frame header and records without keeping them.
 * @param object Receiver of the call.
 */
void footstep_dust_ignore_frames(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF480(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF490(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4A0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4B0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF4C0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4E0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF4F0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF500(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF510(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF520(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF530(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF540(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF550(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF560(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF570(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF580(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF590(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002BF5A0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF5B0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF5C0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF5D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF5E0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002BF5F0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002BF600(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002BF610(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver of the call.
 */
void footstep_dust_on_image_cleared(void* object);

/**
 * @brief Find a footstep dust grid's cell.
 * @param self The grid.
 * @param index Cell index.
 * @return The cell.
 */
FieldEntry90* get_cell(FieldFootstepDustArrayView* self, s32 index);

/**
 * @brief Get a footstep dust grid's live-cell bit set.
 * @param self The grid.
 * @return The bit set.
 */
s32 get_live_cells(const FieldSignedWord1C* self);

/**
 * @brief Get a footstep dust grid's row count.
 * @param self The grid.
 * @return Rows allocated.
 */
s32 get_cell_count(const FieldSignedWord0C* self);

/**
 * @brief Get a footstep dust grid's column count.
 * @param self The grid.
 * @return Secondary elements per cell plus one.
 */
s32 get_columns(const FieldSignedWord10* self);

/**
 * @brief Report the cell features the emitters may fill in.
 * @param self The grid; unused.
 * @return The mask 0x20.
 */
s32 footstep_dust_array_feature_mask(void* self);

/**
 * @brief Report whether a footstep dust grid's cells are allocated.
 * @param self The grid.
 * @return Whether the cells exist.
 */
bool has_storage(const FieldPointer14* self);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Receiver of the call.
 * @return Always one.
 */
float footstep_dust_array_bounds_padding(void* object);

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
    virtual void setup_model(LibObject1751A0* target);

    /** @brief Create a grid of 200 single-column cells. */
    virtual void create_grid();
};

/** 144-byte footstep dust cell with vtable D_159E40 in main data; its frame motion state is at 0x30. */
class FieldFootstepDustParticle : public FieldGridElement, public FieldCellPositionColor, public FieldGridFrameMotion
{
public:
    FieldFootstepDustParticle();

    virtual ~FieldFootstepDustParticle();

    u8 unk60[0x30];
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

    // FieldGrid slot overrides; their bodies are still free functions at the slot addresses.
    virtual void func_slot0c();

    virtual s32 func_slot18(s32 capacity, void* output);

    virtual void* row_at(s32 index);

    virtual void func_slot20();

    virtual void* cell_at(s32 row, s32 column);

    virtual void func_slot28();

    virtual void func_slot2c();

    virtual FieldGridBitset* func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4c();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void resize(s32 rows, s32 columns);
};

/** Controller a script command adds to create the footstep dust effect, with vtable D_159E10 in main data. */
class FieldFootstepDustController : public FieldController
{
public:
    /** @brief Start with no effect created. */
    FieldFootstepDustController()
    {
        effect = 0;
    }

    virtual ~FieldFootstepDustController();

    /**
     * @brief Update the controller: on the first update, create the footstep dust effect and add it to the field's
     *        effect list; if the allocation fails, try again next update.
     */
    virtual void update();

    /** @brief Clear the controller's state bit. */
    virtual void clear_state_bit();

    FieldEffect* effect;
};

struct FieldCell40
{
    u8 data[0x40];
};

struct FieldGrid40
{
    /**
     * @brief Address an indexed 0x40-byte grid cell.
     * @param row Row index.
     * @param column Column index.
     * @return Indexed cell.
     */
    FieldCell40* get_stream_row_element(s32 row, s32 column);

    /**
     * @brief Address an indexed 0x40-byte grid cell.
     * @param row Row index.
     * @param column Column index.
     * @return Indexed cell.
     */
    FieldCell40* get_footstep_dust_row_element(s32 row, s32 column);

    u8 pad[0x10];
    s32 width;
    u8 pad14[0xC];
    FieldCell40* cells;
};

#endif
