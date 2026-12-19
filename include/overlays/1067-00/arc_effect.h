#ifndef SO3_OVERLAYS_1067_00_ARC_EFFECT_H
#define SO3_OVERLAYS_1067_00_ARC_EFFECT_H

#include "types.h"
#include "overlays/1067-00/dust_effect.h"

class FieldStreamEffect;
struct FieldStreamArrayView;
struct FieldEntry50;
struct FieldStreamLengthView;
struct FieldVec4A;
struct FieldWord0C;
struct FieldWord10;
struct FieldWord14;
struct FieldWord1C;
struct FieldWord28;

/**
 * @brief Report the cell features the emitters may fill in.
 * @param object Receiver of the call.
 * @return The mask 3.
 */
int stream_feature_mask(void* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param self Receiver.
 * @return Always self->value.
 */
float stream_bounds_padding(const FieldStreamLengthView* self);

/**
 * @brief Report whether the cells changed since the last pass.
 * @param object Receiver of the call.
 * @return Always one.
 */
int stream_cells_changed(void* object);

/**
 * @brief Address an indexed 0x50-byte record.
 * @param self Record collection.
 * @param index Record index.
 * @return Indexed record.
 */
FieldEntry50* get_cell(FieldStreamArrayView* self, s32 index);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1370(void* object);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver of the call.
 * @return Always zero.
 */
int stream_cell_value(void* object);

/**
 * @brief Do nothing when an image model finishes a draw pass.
 * @param object Receiver of the call.
 */
void stream_finish_pass(void* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Receiver of the call.
 * @return Always 100.
 */
float stream_batch_bounds_padding(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C15B0(void* object);

/**
 * @brief Take a frame header and records without keeping them.
 * @param object Receiver of the call.
 */
void stream_ignore_frames(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C15D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C15E0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C15F0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1600(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1610(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1620(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1630(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1640(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1650(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1660(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1670(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1680(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1690(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C16A0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C16B0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C16C0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C16D0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C16E0(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C16F0(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1700(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1710(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1720(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1730(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver of the call.
 * @return The fixed value.
 */
int func_002C1740(void* object);

/**
 * @brief Perform no action for this receiver.
 * @param object Receiver of the call.
 */
void func_002C1750(void* object);

/**
 * @brief Return the fixed float value 0.0f.
 * @param object Receiver of the call.
 * @return The fixed float value.
 */
float func_002C1760(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver of the call.
 */
void stream_on_image_cleared(void* object);

/**
 * @brief Report the cell features the emitters may fill in.
 * @param object Receiver of the call.
 * @return The mask 1.
 */
int stream_array_feature_mask(void* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Receiver of the call.
 * @return Always one.
 */
float stream_array_bounds_padding(void* object);

/** 80-byte stream cell with vtable D_15A220 in main data; its only virtual is the destructor. */
class FieldStreamParticle : public FieldGridElement
{
public:
    FieldStreamParticle();

    virtual ~FieldStreamParticle();

    u8 unk04[0x4C];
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
     * @brief Update the base; fill the whole tube with cells once, then start new cells at its entry on a timer, and
     *        boost or calm the grid as the script's grid effect flag changes.
     */
    virtual void update();

    /**
     * @brief Set the image model to primitive kind 2 without blending, and turn its fog off.
     * @param target The image model.
     */
    virtual void setup_model(LibObject1751A0* target);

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

struct FieldWord1C
{
    /**
     * @brief Read the word at offset 0x1C.
     * @return The stored word.
     */
    u32 get_stream_live_cells() const;

    /**
     * @brief Read the word at offset 0x1C.
     * @return The stored word.
     */
    u32 get_capture_smoke_live_cells() const;

    u8 pad[0x1C];
    u32 value;
};

struct FieldWord0C
{
    /**
     * @brief Read the word at offset 0x0C.
     * @return The stored word.
     */
    u32 get_stream_row_count() const;

    /**
     * @brief Read the word at offset 0xC.
     * @return The stored word.
     */
    u32 get_capture_smoke_row_count() const;

    u8 pad[0xC];
    u32 value;
};

struct FieldWord10
{
    /**
     * @brief Read the word at offset 0x10.
     * @return The stored word.
     */
    u32 get_stream_column_count() const;

    /**
     * @brief Read the word at offset 0x10.
     * @return The stored word.
     */
    u32 get_capture_smoke_column_count() const;

    u8 pad[0x10];
    u32 value;
};

struct FieldWord14
{
    /**
     * @brief Test the word at offset 0x14.
     * @return True when the word is nonzero.
     */
    bool has_stream_storage() const;

    /**
     * @brief Test the word at offset 0x14.
     * @return True when the word is nonzero.
     */
    bool has_capture_smoke_storage() const;

    u8 pad[0x14];
    u32 value;
};

struct FieldWord28
{
    /**
     * @brief Clear the word at offset 0x28.
     */
    void reset_stream_cursor();

    /**
     * @brief Clear the word at offset 0x28.
     */
    void reset_fountain_cursor();

    u8 pad[0x28];
    u32 cursor;
};

#endif
