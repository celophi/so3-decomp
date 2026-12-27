#ifndef SO3_OVERLAYS_1067_00_SCENE_PARTICLES_H
#define SO3_OVERLAYS_1067_00_SCENE_PARTICLES_H

#include "types.h"
#include "overlays/lib/particles.h"
#include "overlays/lib/scene.h"
#include "overlays/1067-00/field_object.h"
#include "overlays/1067-00/field_shapes.h"

/**
 * Start delay and owner id that the field's link list keeps after its Lib array: FieldShapeDelay's layout, but with an
 * out-of-line constructor.
 */
struct FieldListDelay
{
    /** @brief Start with a five-tick delay and no owner. */
    FieldListDelay();

    /**
     * @brief Count the delay down by the frame ticks.
     * @return Whether the delay has run out; a negative delay never does.
     */
    bool elapsed()
    {
        if (delay < 0.0f)
        {
            return false;
        }

        if (delay > 0.0f)
        {
            delay -= g_frame_ticks;

            if (delay > 0.0f)
            {
                return false;
            }

            delay = 0.0f;
        }

        return true;
    }

    float delay;
    s32 owner_id;
};

/** Field LibBoxCollider shape that starts updating after a delay, with vtable D_157420 in main data. */
class FieldDelayedBox : public LibBoxCollider, public FieldShapeDelay
{
public:
    virtual ~FieldDelayedBox();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/** Field LibSphereShape shape that starts updating after a delay, with vtable D_1574B0 in main data. */
class FieldDelayedSphere : public LibSphereShape, public FieldShapeDelay
{
public:
    virtual ~FieldDelayedSphere();

    /** @brief Update the shape once the start delay has run out. */
    virtual void update();
};

/** The field's LibScene, with vtable D_158820 in main data: it adds the field's particle grids and object kinds. */
class FieldScene : public LibScene
{
public:
    virtual ~FieldScene();

    /**
     * @brief Create an object of the given kind.
     * @param kind Object kind.
     * @return The new object, or null.
     */
    virtual void* create_object(u8 kind);

    /**
     * @brief Create a particle grid for a scene record.
     * @param record Scene record.
     * @return The new grid, or null.
     */
    virtual void* create_particle_grid(void* record);

    /**
     * @brief Create a kind 0x11 object; the shape and data are unused.
     * @param shape Unused shape.
     * @param data Unused shape data.
     * @return The new object, or null.
     */
    virtual void* create_emitter(u8 shape, void* data);
};

/** Scales the sprites of a grid with the field object that was being built when the grid was made. */
struct FieldParticleScale
{
    /** @brief Follow the object being built. */
    FieldParticleScale()
    {
        object = g_building_object;
    }

    /**
     * @brief Scale the size of the next live sprites by the object's largest scale axis.
     * @param vertex First vertex.
     * @param capacity Number of vertices to scale.
     * @param index First cell.
     * @param columns Vertices per cell.
     * @param cell_count Number of cells.
     * @param live_cells Bits of the live cells.
     */
    void scale_vertices(LibParticleVertex* vertex, s32 capacity, s32 index, s32 columns, s32 cell_count, const u64* live_cells);

    FieldObject* object;
};

/** Sprites that run a script, scaled with the field object that they belong to. */
class FieldScriptedSprites : public LibSceneScriptedSprites, public FieldParticleScale
{
public:
    FieldScriptedSprites()
    {
    }

    virtual ~FieldScriptedSprites();

    /** @brief Animate the next live sprites, write their shapes and scale them. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Make room for another number of sprites on the default heap. */
    virtual void resize(s32 new_cell_count, s32 new_columns);
};

/** Sprites that are pushed by lights and bounce off colliders, scaled with the field object that they belong to. */
class FieldCollidingSprites : public LibSceneCollidingSprites, public FieldParticleScale
{
public:
    FieldCollidingSprites()
    {
    }

    virtual ~FieldCollidingSprites();

    /** @brief Animate the next live sprites, write their shapes and scale them. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Make room for another number of sprites on the default heap. */
    virtual void resize(s32 new_cell_count, s32 new_columns);
};

/** Sprites that circle around their path, scaled with the field object that they belong to. */
class FieldSwirlingSprites : public LibSceneSwirlingSprites, public FieldParticleScale
{
public:
    FieldSwirlingSprites()
    {
    }

    virtual ~FieldSwirlingSprites();

    /** @brief Animate the next live sprites, write their shapes and scale them. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Make room for another number of sprites on the default heap. */
    virtual void resize(s32 new_cell_count, s32 new_columns);
};

/** Moving sprites whose colour changes, scaled with the field object that they belong to. */
class FieldFadingSprites : public LibSceneFadingSprites, public FieldParticleScale
{
public:
    FieldFadingSprites()
    {
    }

    virtual ~FieldFadingSprites();

    /** @brief Animate the next live sprites, write their shapes and scale them. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Make room for another number of sprites on the default heap. */
    virtual void resize(s32 new_cell_count, s32 new_columns);
};

/** Moving sprites, scaled with the field object that they belong to. */
class FieldMovingSprites : public LibSceneMovingSprites, public FieldParticleScale
{
public:
    FieldMovingSprites()
    {
    }

    virtual ~FieldMovingSprites();

    /** @brief Animate the next live sprites, write their shapes and scale them. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Make room for another number of sprites on the default heap. */
    virtual void resize(s32 new_cell_count, s32 new_columns);
};

/** Sprites that stay where they were put and have a size, scaled with the field object that they belong to. */
class FieldStillSizedSprites : public LibSceneStillSizedSprites, public FieldParticleScale
{
public:
    FieldStillSizedSprites()
    {
    }

    virtual ~FieldStillSizedSprites();

    /** @brief Animate the next live sprites, write their shapes and scale them. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Make room for another number of sprites on the default heap. */
    virtual void resize(s32 new_cell_count, s32 new_columns);
};

/** Sprites that stay where they were put, scaled with the field object that they belong to. */
class FieldStillSprites : public LibSceneStillSprites, public FieldParticleScale
{
public:
    FieldStillSprites()
    {
    }

    virtual ~FieldStillSprites();

    /** @brief Animate the next live sprites, write their shapes and scale them. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Make room for another number of sprites on the default heap. */
    virtual void resize(s32 new_cell_count, s32 new_columns);
};

/** Water grid with vtable D_158800 in main data that updates with a fixed time step when that's enabled. */
class FieldFixedStepWaterGrid : public LibWaterGrid
{
public:
    virtual ~FieldFixedStepWaterGrid();

    /**
     * @brief Return the entry's type code.
     * @return 35.
     */
    virtual s32 func_slot14();

    /**
     * @brief Run the base update, with a fixed 1/60 s frame time while fixed stepping is on.
     * @return The base update's result.
     */
    virtual s32 func_slot1C(LibTransform* root);
};

#endif
