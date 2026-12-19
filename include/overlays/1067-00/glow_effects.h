#ifndef SO3_OVERLAYS_1067_00_GLOW_EFFECTS_H
#define SO3_OVERLAYS_1067_00_GLOW_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/particle_effects.h"

class FieldGlowBurst;
class FieldGlowParticleArray;
struct FieldGlowParticleBatchView;
struct FieldVec4A;

/** Slot view of a particle batch, holding its cursor. */
typedef struct FieldGlowParticlesView
{
    /**
     * @brief Report the cell features the emitters may fill in.
     * @return The mask 3.
     */
    u32 feature_mask();

    /**
     * @brief Restart the batch at the first row.
     * @param model Image model starting the pass; unused.
     */
    void reset_cursor(FieldScaledImageModelView* model);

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

    u8 unk00[0x28];
    s32 cursor;
} FieldGlowParticlesView;

/**
 * @brief Do nothing when an image model finishes a draw pass.
 * @param object Callback receiver.
 */
void glow_finish_pass(FieldGlowParticleBatchView* object);

/**
 * @brief Report how far the cells reach past their positions; image models add it to their bounds.
 * @param object Callback receiver.
 * @return Always 100.
 */
float glow_batch_bounds_padding(FieldGlowParticleBatchView* object);

/**
 * @brief Leave the callback receiver unchanged.
 * @param object Callback receiver.
 */
void func_00289470(FieldGlowParticleBatchView* object);

/**
 * @brief Take a frame header and records without keeping them.
 * @param object Callback receiver.
 * @param header Frame header supplied by the caller.
 * @param records Frame records supplied by the caller.
 */
void glow_ignore_frames(FieldGlowParticleBatchView* object, FieldGridFrameHeader* header, FieldGridFrameRecord* records);

/**
 * @brief Get the first default element count.
 * @param object Callback receiver.
 * @return Always zero.
 */
s32 func_002894D0(FieldGlowParticleBatchView* object);

/**
 * @brief Get the second default element count.
 * @param object Callback receiver.
 * @return Always zero.
 */
s32 func_00289510(FieldGlowParticleBatchView* object);

/**
 * @brief Handle the floating-point callback without changing the receiver.
 * @param object Callback receiver.
 * @param value Floating-point value supplied by the dispatcher.
 */
void func_002895A0(FieldGlowParticleBatchView* object, float value);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_002895B0(FieldGlowParticleBatchView* object);

/**
 * @brief Return the default floating-point value.
 * @param object Callback receiver.
 * @return Always 0.
 */
float func_00289620(FieldGlowParticleBatchView* object);

/**
 * @brief Get the default byte mode.
 * @param object Callback receiver.
 * @return Always zero.
 */
u8 func_002895E0(FieldGlowParticleBatchView* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002892C0(void* object);

/**
 * @brief Return the fixed value 4.
 * @param object Receiver or first argument; unused.
 * @return Always 4.
 */
s32 func_00289430(void* object);

/**
 * @brief Report the value handed back with a claimed cell.
 * @param object Receiver or first argument; unused.
 * @return Always zero.
 */
s32 glow_cell_value(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289490(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894B0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894E0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002894F0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289500(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289520(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289530(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289540(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289550(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289560(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289570(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289580(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289590(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002895C0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002895D0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_002895F0(void* object);

/**
 * @brief Return the fixed value 0.
 * @param object Receiver or first argument; unused.
 * @return Always 0.
 */
s32 func_00289600(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_00289610(void* object);

/**
 * @brief Do nothing when the image model clears its image.
 * @param object Receiver or first argument; unused.
 */
void glow_on_image_cleared(void* object);

/** Partial 112-byte grid element with vtable D_156E80 in main data. */
class FieldGlowParticle : public FieldGridElement
{
public:
    /** @brief Start with a 15-tick timer and duration, neither trailing nor floating. */
    FieldGlowParticle();

    virtual ~FieldGlowParticle();

    u8 unk04[0x5C];
    float timer;
    float duration;
    u8 unk68[4];
    u8 trailing : 1;
    u8 floating : 1;
    u8 unk6C_2_7 : 6;
    u8 unk6D[3];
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

    s32 cursor;
};

/** Partial FieldGlowParticleBatch with vtable D_156C80 in main data. */
class FieldGlowParticles : public FieldGlowParticleBatch
{
public:
    virtual ~FieldGlowParticles();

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
 * Glow burst at a position: a sound and a white screen fade, then a ring of glows thrown from its FieldGlowEffect
 * child (vtable D_156E60 in main data).
 */
class FieldGlowBurst : public FieldListObject
{
public:
    /** @brief Create the glow effect child and add it to the context's effect list. */
    FieldGlowBurst();

    virtual ~FieldGlowBurst();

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
