#ifndef SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H
#define SO3_OVERLAYS_1067_00_PARTICLE_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/field_sounds.h"
#include "overlays/1067-00/effect_grids.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/field_loader.h"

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

/** One light of FieldBurstParticles. */
class FieldBurstParticle : public LibParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LIB_CELL_SPRITE
    };

    FieldBurstParticle()
    {
    }

    virtual ~FieldBurstParticle()
    {
    }

    FieldVec4B velocity;
    float delay;
    float size;
    u8 unk78[8];
};

/** One piece of FieldDebrisParticles. */
class FieldDebrisParticle : public LibParticleCell
{
public:
    /** @brief Start with a random timer of 60 to 120 ticks, no ground height and the dim greys. */
    FieldDebrisParticle()
    {
        timer = resident_random_range(60, 120);
        bright = 0;
        ground = 0;
    }

    virtual ~FieldDebrisParticle()
    {
    }

    float timer;
    float size;
    float ground;
    u8 unk3c[4];
    FieldVec4B velocity;
    s8 bright;
    u8 unk51[0xF];
};

/** One puff of FieldSmokeParticles. */
class FieldSmokeParticle : public LibParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LIB_CELL_SPRITE
    };

    /** @brief Start with a unit scale. */
    FieldSmokeParticle()
    {
        size = 1.0f;
    }

    virtual ~FieldSmokeParticle()
    {
    }

    float size;
    float floor;
    u8 unk68[8];
    FieldVec4B velocity;
};

/** One speck of FieldDustParticles. */
class FieldDustParticle : public LibParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LIB_CELL_SPRITE
    };

    /** @brief Start with a zero floor and a unit size. */
    FieldDustParticle()
    {
        floor = 0;
        size = 1.0f;
    }

    virtual ~FieldDustParticle()
    {
    }

    float floor;
    float size;
    u8 unk68[8];
};

/** One streak of FieldTrailParticles. */
class FieldTrailParticle : public LibParticleCell
{
public:
    /** @brief Start with a 64-tick timer, already started. */
    FieldTrailParticle()
    {
        timer = 64.0f;
        started = 1;
    }

    virtual ~FieldTrailParticle()
    {
    }

    FieldVec4B velocity;
    float timer;
    u8 started : 1;
    u8 unk44_1_7 : 7;
    u8 unk45[0xB];
};

/** One spark of FieldSparkParticles. */
class FieldSparkParticle : public LibParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LIB_CELL_SPRITE
    };

    /** @brief Start with a unit size and a zero floor. */
    FieldSparkParticle()
    {
        size = 1.0f;
        floor = 0;
    }

    virtual ~FieldSparkParticle()
    {
    }

    /** @brief Get the sprite of the spark. */
    LibSpriteMotion& get_sprite()
    {
        return *this;
    }

    float size;
    float floor;
    u8 unk68[8];
    FieldVec4B velocity;
};

/** Streaks around the player that wander until they fade, for FieldPlayerTrailEffect. */
class FieldTrailParticles : public FieldEffectGrid<FieldTrailParticle>
{
public:
    /** @brief Clear state bit 0. */
    FieldTrailParticles()
    {
        fading = 0;
    }

    virtual ~FieldTrailParticles();

    /** @brief Start over at the first cell. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Tell which features the cells have. */
    virtual u32 feature_mask()
    {
        return LIB_CELL_POSITION | LIB_CELL_MOTION;
    }

    /** @brief Get how far the particles reach past their positions. */
    virtual float get_particle_size()
    {
        return FIELD_PARTICLE_BOUNDS_PADDING;
    }

    /** @brief Move the next live particles on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);

    u8 fading : 1;
    u8 unk2c_1_7 : 7;
    u8 unk2d[3];
};

/** Dust that falls to the floor, for FieldFallingDustEffect. */
class FieldDustParticles : public FieldEffectGrid<FieldDustParticle>
{
public:
    virtual ~FieldDustParticles();

    /** @brief Start over at the first cell. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Tell which features the cells have. */
    virtual u32 feature_mask()
    {
        return LIB_CELL_POSITION | LIB_CELL_MOTION;
    }

    /** @brief Get how far the particles reach past their positions. */
    virtual float get_particle_size()
    {
        return FIELD_PARTICLE_BOUNDS_PADDING;
    }

    /** @brief Move the next live particles on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);
};

/** Sparks that fall to the floor, for FieldSparkEffect. */
class FieldSparkParticles : public FieldSpriteEffectGrid<FieldSparkParticle>
{
public:
    virtual ~FieldSparkParticles();

    /** @brief Start over at the first cell. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void advance_trails(s32 capacity, void* vertices, bool write_size)
    {
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Tell which features the cells have. */
    virtual u32 feature_mask()
    {
        return LIB_CELL_POSITION | LIB_CELL_MOTION;
    }

    /** @brief Get how far the particles reach past their positions. */
    virtual float get_particle_size()
    {
        return FIELD_PARTICLE_BOUNDS_PADDING;
    }

    /** @brief Move the next live particles on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);
};

/** Debris that falls to the ground and fades, for FieldDebrisEffect. */
class FieldDebrisParticles : public FieldEffectGrid<FieldDebrisParticle>
{
public:
    virtual ~FieldDebrisParticles();

    /** @brief Start over at the first cell. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Tell which features the cells have. */
    virtual u32 feature_mask()
    {
        return LIB_CELL_POSITION | LIB_CELL_MOTION;
    }

    /** @brief Get how far the particles reach past their positions. */
    virtual float get_particle_size()
    {
        return FIELD_PARTICLE_BOUNDS_PADDING;
    }

    /** @brief Move the next live particles on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);
};

/** Light that flies out of an actor and then fades, for FieldActorBurstEffect. */
class FieldBurstParticles : public FieldSpriteEffectGrid<FieldBurstParticle>
{
public:
    virtual ~FieldBurstParticles();

    /** @brief Start over at the first cell. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Tell which features the cells have. */
    virtual u32 feature_mask()
    {
        return LIB_CELL_POSITION | LIB_CELL_MOTION;
    }

    /** @brief Get how far the particles reach past their positions. */
    virtual float get_particle_size()
    {
        return FIELD_PARTICLE_BOUNDS_PADDING;
    }

    /** @brief Move the next live particles on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);
};

/** Smoke that rises, for FieldSmokeEffect. */
class FieldSmokeParticles : public FieldSpriteEffectGrid<FieldSmokeParticle>
{
public:
    virtual ~FieldSmokeParticles();

    /** @brief Start over at the first cell. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
    }

    /** @brief Do nothing: these particles have no trails. */
    virtual void advance_trails(s32 capacity, void* vertices, bool write_size)
    {
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Tell which features the cells have. */
    virtual u32 feature_mask()
    {
        return LIB_CELL_POSITION | LIB_CELL_MOTION;
    }

    /** @brief Get how far the particles reach past their positions. */
    virtual float get_particle_size()
    {
        return FIELD_PARTICLE_BOUNDS_PADDING;
    }

    /** @brief Move the next live particles on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);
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
