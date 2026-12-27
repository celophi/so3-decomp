#ifndef SO3_OVERLAYS_1067_00_GRID_EFFECT_H
#define SO3_OVERLAYS_1067_00_GRID_EFFECT_H

#include "types.h"
#include "overlays/lib/image_model.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/1067-00/field_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/field_vector4.h"
#include "ee.h"
#include "main/utility.h"

class FieldParticleEffect;
class FieldEffectList;
class FieldEffect;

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
    LibGrid* particle_grid;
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
