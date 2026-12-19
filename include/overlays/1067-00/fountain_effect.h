#ifndef SO3_OVERLAYS_1067_00_FOUNTAIN_EFFECT_H
#define SO3_OVERLAYS_1067_00_FOUNTAIN_EFFECT_H

#include "types.h"
#include "overlays/1067-00/arc_effect.h"

struct FieldFountainArrayView;
struct FieldVec4A;

/**
 * @brief Report the cell features the emitters may fill in.
 * @param object Receiver of the call.
 * @return The mask 3.
 */
int fountain_feature_mask(void* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Receiver of the call.
 * @return Always 2500.
 */
float fountain_bounds_padding(void* object);

/**
 * @brief Report whether the cells changed since the last pass.
 * @param object Receiver of the call.
 * @return Always one.
 */
int fountain_cells_changed(void* object);

/**
 * @brief Do nothing in place of writing the batch's second stream.
 * @param object Receiver of the call.
 */
void fountain_skip_second_stream(void* object);

/**
 * @brief Bind the frame header and records, playing the frames unless the header's first byte is one.
 * @param batch Animated batch to bind.
 * @param header Frame header to bind.
 * @param records Frame records to bind.
 */
void bind_fountain_frames(struct FieldAnimatedFountainBatchView* batch, u8* header, u32 records);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver of the call.
 * @return Always zero.
 */
int fountain_cell_value(void* object);

/**
 * @brief Do nothing when an image model finishes a draw pass.
 * @param object Receiver of the call.
 */
void fountain_finish_pass(void* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Receiver of the call.
 * @return Always 100.
 */
float fountain_batch_bounds_padding(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A40(void* object);

/**
 * @brief Take a frame header and records without keeping them.
 * @param object Receiver of the call.
 */
void fountain_ignore_frames(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A60(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A70(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A80(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2A90(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2AA0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2AB0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2AC0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2AD0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2AE0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2AF0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B00(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B10(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B20(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B30(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2B40(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B50(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2B60(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B70(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C2B80(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2B90(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2BA0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2BB0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2BC0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C2BD0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C2BE0(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C2BF0(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver of the call.
 */
void fountain_on_image_cleared(void* object);

/**
 * @brief Find a fountain grid's cell.
 * @param object The grid.
 * @param index Cell index.
 * @return The 160-byte cell.
 */
char* get_cell(FieldFountainArrayView* object, s32 index);

/**
 * @brief Find a fountain grid's secondary element by row and column.
 * @param object The grid.
 * @param row Row index.
 * @param column Column index.
 * @return The 64-byte element.
 */
char* get_row_element(FieldFountainArrayView* object, s32 row, s32 column);

/**
 * @brief Get a fountain grid's live-cell bit set.
 * @param object The grid.
 * @return The bit set.
 */
s32 get_live_cells(FieldFountainArrayView* object);

/**
 * @brief Get a fountain grid's row count.
 * @param object The grid.
 * @return Rows allocated.
 */
s32 get_cell_count(FieldFountainArrayView* object);

/**
 * @brief Get a fountain grid's column count.
 * @param object The grid.
 * @return Secondary elements per cell plus one.
 */
s32 get_columns(FieldFountainArrayView* object);

/**
 * @brief Report the cell features the emitters may fill in.
 * @param object The grid; unused.
 * @return The mask 32.
 */
int fountain_array_feature_mask(void* object);

/**
 * @brief Report whether a fountain grid's cells are allocated.
 * @param object The grid.
 * @return Whether the cells exist.
 */
bool has_storage(FieldFountainArrayView* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Receiver of the call.
 * @return Always one.
 */
float fountain_array_bounds_padding(void* object);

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
    virtual void setup_model(LibObject1751A0* target);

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
