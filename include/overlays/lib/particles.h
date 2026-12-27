#ifndef SO3_OVERLAYS_LIB_PARTICLES_H
#define SO3_OVERLAYS_LIB_PARTICLES_H

#include "overlays/lib/image_model.h"
#include "overlays/lib/particle_grid.h"

#ifdef SO3_FIELD_1070
extern const char g_progparticles_h_name[];
extern const char g_progparticles_h_name_2[];
extern const char g_progparticles_h_name_3[];
#endif

/** Decides when a particle that ends at a collision has hit something. */
class LibGridCollider
{
public:
    /**
     * @brief Test a particle.
     * @param transform Transform of the particle's grid.
     * @param position Particle position.
     * @param color Particle color.
     * @param travel Way the particle came in this step.
     * @param limit End limit of the grid. Only 0 asks for the test against the ground.
     * @return Whether the particle has sunk into the ground, or true for any other limit.
     */
    virtual bool collide(const LibVector4* transform, const LibVector4* position, const void* color, const void* travel,
                         float limit);
};

/** Collision test of the running field or battle. */
extern LibGridCollider* g_grid_collider;



/** Instructions of a particle script. Most of them take a vector. */
enum LibParticleOpcode
{
    LIB_PARTICLE_SET_VELOCITY = 1,
    LIB_PARTICLE_SET_ACCELERATION = 2,
    LIB_PARTICLE_SET_ANGLE_VELOCITY = 3,
    LIB_PARTICLE_SET_ANGLE_ACCELERATION = 4,
    LIB_PARTICLE_SET_RADIUS_VELOCITY = 5,
    LIB_PARTICLE_SET_RADIUS_ACCELERATION = 6,
    LIB_PARTICLE_SCALE_ACCELERATION = 7,
    LIB_PARTICLE_SCALE_ANGLE_ACCELERATION = 8,
    LIB_PARTICLE_SCALE_RADIUS_ACCELERATION = 9,
    LIB_PARTICLE_PAUSE_SPRITE = 10,
    LIB_PARTICLE_PLAY_SPRITE = 11,
    LIB_PARTICLE_SET_COLOR_VELOCITY = 12,
    LIB_PARTICLE_SET_COLOR_ACCELERATION = 13,
    LIB_PARTICLE_SCALE_COLOR_ACCELERATION = 14,
    LIB_PARTICLE_COLOR_STEADY = 15,
    LIB_PARTICLE_COLOR_FLICKER = 16,
    LIB_PARTICLE_COLOR_WAVE_SPEED = 17,
    LIB_PARTICLE_COLOR_WAVE_SIZE = 18,
    LIB_PARTICLE_END = 19,
    LIB_PARTICLE_WAIT_AGE = 20,
    LIB_PARTICLE_WAIT_DISTANCE = 21,
    LIB_PARTICLE_WAIT_FADED = 22,
    LIB_PARTICLE_WAIT_BLACK = 23,
    LIB_PARTICLE_WAIT_SPRITE_LOOPS = 24,
    LIB_PARTICLE_WAIT_BOUNCE = 25,
    LIB_PARTICLE_WAIT_GROUND = 26,
    LIB_PARTICLE_WAIT_HEIGHT = 27,
    LIB_PARTICLE_WAIT_COLLISION = 28,
    LIB_PARTICLE_EMIT = 29,
    LIB_PARTICLE_SET_ROTATION_SPEED = 30,
    LIB_PARTICLE_SET_SCALE_SPEED = 31,
    LIB_PARTICLE_JITTER_VELOCITY = 32,
    LIB_PARTICLE_JITTER_ACCELERATION = 33,
    LIB_PARTICLE_JITTER_ANGLE_VELOCITY = 34,
    LIB_PARTICLE_JITTER_ANGLE_ACCELERATION = 35,
    LIB_PARTICLE_JITTER_RADIUS_VELOCITY = 36,
    LIB_PARTICLE_JITTER_RADIUS_ACCELERATION = 37,
    LIB_PARTICLE_JITTER_COLOR_VELOCITY = 38,
    LIB_PARTICLE_JITTER_COLOR_ACCELERATION = 39,
    LIB_PARTICLE_JITTER_ROTATION_SPEED = 40,
    LIB_PARTICLE_JITTER_SCALE_SPEED = 41
};

/** How a script changes a particle's colour on top of its colour velocity. */
enum LibParticleColorMode
{
    LIB_PARTICLE_COLOR_MODE_STEADY = 0,
    LIB_PARTICLE_COLOR_MODE_FLICKER = 1,
    LIB_PARTICLE_COLOR_MODE_WAVE = 2
};

/** Flags of a scripted particle. */
enum LibParticleFlags
{
    LIB_PARTICLE_SPRITE_PAUSED = 0x02
};

/** What a scripted particle waits for before its script goes on. */
enum LibParticleWait
{
    LIB_PARTICLE_WAITS_FOR_NOTHING = 0,
    LIB_PARTICLE_WAITS_FOR_AGE = 1,
    LIB_PARTICLE_WAITS_FOR_DISTANCE = 2,
    LIB_PARTICLE_WAITS_FOR_FADED = 3,
    LIB_PARTICLE_WAITS_FOR_BLACK = 4,
    LIB_PARTICLE_WAITS_FOR_SPRITE_LOOPS = 5,
    LIB_PARTICLE_WAITS_FOR_BOUNCE = 6,
    LIB_PARTICLE_WAITS_FOR_GROUND = 7,
    LIB_PARTICLE_WAITS_FOR_HEIGHT = 8,
    LIB_PARTICLE_WAITS_FOR_COLLISION = 9
};

/** Particles that stay where they were put. */
template <class Cell> class LibStillParticles : public LibGridEmitter<Cell>
{
public:
    LibStillParticles()
    {
    }

    virtual ~LibStillParticles()
    {
    }

    /** @brief Write the next live cells. */
    virtual s32 fill_batch(s32 capacity, void* vertices);

    /** @brief Tell that the particles only have to be drawn again when they change. */
    virtual bool rebuilds_every_frame()
    {
        return false;
    }
};

/** Particles that stay where they were put and are drawn with the grid's particle size. */
template <class Cell> class LibStillSizedParticles : public LibGridEmitter<Cell>
{
public:
    LibStillSizedParticles()
    {
    }

    virtual ~LibStillSizedParticles()
    {
    }

    /** @brief Write the next live cells, with their size. */
    virtual s32 fill_batch(s32 capacity, void* vertices);

    /** @brief Tell that the particles only have to be drawn again when they change. */
    virtual bool rebuilds_every_frame()
    {
        return false;
    }
};

/** Particles that move. */
template <class Cell> class LibMovingParticles : public LibGridEmitter<Cell>
{
public:
    LibMovingParticles()
    {
    }

    virtual ~LibMovingParticles()
    {
    }

    /** @brief Move the next live cells on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);
};

/** Particles that move and change their colour. */
template <class Cell> class LibFadingParticles : public LibGridEmitter<Cell>
{
public:
    LibFadingParticles()
    {
    }

    virtual ~LibFadingParticles()
    {
    }

    /** @brief Move the next live cells on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);
};

/** Particles that circle around their path and change their colour. */
template <class Cell> class LibSwirlingParticles : public LibGridEmitter<Cell>
{
public:
    LibSwirlingParticles()
    {
    }

    virtual ~LibSwirlingParticles()
    {
    }

    /** @brief Move the next live cells on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);
};

/** Particles that are pushed by lights and bounce off colliders. */
template <class Cell> class LibCollidingParticles : public LibGridEmitter<Cell>
{
public:
    /** @brief Start without lights and colliders. */
    LibCollidingParticles()
    {
        lights = 0;
        colliders = 0;
    }

    virtual ~LibCollidingParticles()
    {
    }

    /** @brief Start over at the first cell and bring the lights and colliders into the model's space. */
    virtual void begin_pass(LibTransform* model);

    /** @brief Move the next live cells on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);

    /** @brief Set the lights that push the particles. */
    virtual void set_lights(LibLightPointerList* value)
    {
        lights = value;
    }

    /** @brief Get the lights that push the particles. */
    virtual LibLightPointerList* get_lights()
    {
        return lights;
    }

    /** @brief Set the colliders that the particles bounce off. */
    virtual void set_colliders(LibColliderList* value)
    {
        colliders = value;
    }

    /** @brief Get the colliders that the particles bounce off. */
    virtual LibColliderList* get_colliders()
    {
        return colliders;
    }

    /** @brief Copy the settings of another grid and make room for as many particles. */
    virtual void copy_settings(const LibGrid* source);

    LibLightPointerList* lights;
    LibColliderList* colliders;
    u8 unkb8[8];
};

/** Particles that run a script, are pushed by lights and bounce off colliders. */
template <class Cell> class LibScriptedParticles : public LibGridEmitter<Cell>
{
public:
    /** @brief Start without a script. */
    LibScriptedParticles();

    /** @brief Free the script unless another grid owns it. */
    virtual ~LibScriptedParticles();

    /** @brief Start over at the first cell and bring the lights and colliders into the model's space. */
    virtual void begin_pass(LibTransform* model);

    /** @brief Run the scripts of the next live cells, move them on and write them. */
    virtual s32 fill_batch(s32 capacity, void* vertices);

    /** @brief Do nothing: the next pass starts over by itself. */
    virtual void after_rebuild()
    {
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Start a new particle's script and place its trail along the way it would have come. */
    virtual void place_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* velocity,
                             const LibVector4* angles, const LibVector4* radius, const LibVector4* angle_velocity,
                             const LibVector4* radius_velocity);

    /** @brief Start a new particle's script and put its whole trail at one point. */
    virtual void collapse_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* point);

    /** @brief Set the lights that push the particles. */
    virtual void set_lights(LibLightPointerList* value)
    {
        lights = value;
    }

    /** @brief Get the lights that push the particles. */
    virtual LibLightPointerList* get_lights()
    {
        return lights;
    }

    /** @brief Set the colliders that the particles bounce off. */
    virtual void set_colliders(LibColliderList* value)
    {
        colliders = value;
    }

    /** @brief Get the colliders that the particles bounce off. */
    virtual LibColliderList* get_colliders()
    {
        return colliders;
    }

    /** @brief Copy the settings of another grid, borrow its script and make room for as many particles. */
    virtual void copy_settings(const LibGrid* source);

    /**
     * @brief Put a particle at the start of the script.
     * @param cell The particle.
     */
    void start_script(LibScriptedCell* cell)
    {
        cell->script_position = 0;
        cell->color_mode = 0;
        cell->flags = 0;
        cell->wait_mode = 0;
    }

    /**
     * @brief Make room for a script.
     * @param capacity Number of instructions that fit.
     */
    void allocate_script(s32 capacity)
    {
        borrowed_script = 0;
        opcodes = LIB_NEW(101, g_progparticles_h_name_3) u8[capacity];
        operands = LIB_NEW(102, g_progparticles_h_name_2) LibVectorEntry[capacity];
        script_capacity = capacity;
        script_length = 0;
    }

    /**
     * @brief Add an instruction to the script. A full script ignores it.
     * @param opcode LibParticleOpcode value.
     * @param operand Vector of the instruction, or null.
     */
    void add_instruction(u8 opcode, const LibVector4* operand);

    /**
     * @brief Add an instruction to the script. A full script ignores it.
     * @param opcode LibParticleOpcode value.
     * @param operand Vector of the instruction.
     */
    void add_instruction(u8 opcode, const FieldVec4A& operand)
    {
        add_instruction(opcode, reinterpret_cast<const LibVector4*>(&operand));
    }

    u8* opcodes;
    LibVectorEntry* operands;
    LibLightPointerList* lights;
    LibColliderList* colliders;
    s32 script_capacity;
    s32 script_length;
    u8 swirl;
    u8 borrowed_script;
    u8 unkca[6];
};

/** Particles of a scene file that stay where they were put. */
class LibSceneStillParticles : public LibStillParticles<LibParticleCell>
{
public:
    LibSceneStillParticles()
    {
    }

    virtual ~LibSceneStillParticles()
    {
    }

    /** @brief Get no sprite motion. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return 0;
    }
};

/** Points of a scene file that are joined to one strip, so they are written without gaps. */
class LibSceneStillStrip : public LibGridEmitter<LibParticleCell>
{
public:
    LibSceneStillStrip()
    {
    }

    virtual ~LibSceneStillStrip();

    /** @brief Write the next live cells. */
    virtual s32 fill_batch(s32 capacity, void* vertices);

    /** @brief Get no sprite motion. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return 0;
    }

    /** @brief Tell that the points only have to be drawn again when they change. */
    virtual bool rebuilds_every_frame()
    {
        return false;
    }
};

/** Particles of a scene file that stay where they were put and have a size. */
class LibSceneStillSizedParticles : public LibStillSizedParticles<LibParticleCell>
{
public:
    LibSceneStillSizedParticles()
    {
    }

    virtual ~LibSceneStillSizedParticles()
    {
    }

    /** @brief Get no sprite motion. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return 0;
    }
};

/** Sprites of a scene file that stay where they were put. */
class LibSceneStillSprites : public LibStillParticles<LibSpriteCell>
{
public:
    LibSceneStillSprites()
    {
    }

    virtual ~LibSceneStillSprites()
    {
    }

    /** @brief Tell that the sprites have to be drawn again every frame when they are animated. */
    virtual bool rebuilds_every_frame()
    {
        return sprite_header->frame_count != 1;
    }
};

/** Sprites of a scene file that stay where they were put and have a size. */
class LibSceneStillSizedSprites : public LibStillSizedParticles<LibSpriteCell>
{
public:
    LibSceneStillSizedSprites()
    {
    }

    virtual ~LibSceneStillSizedSprites()
    {
    }

    /** @brief Tell that the sprites have to be drawn again every frame when they are animated. */
    virtual bool rebuilds_every_frame()
    {
        return sprite_header->frame_count != 1;
    }
};

/** Moving particles of a scene file. */
class LibSceneMovingParticles : public LibMovingParticles<LibMovingCell>
{
public:
    LibSceneMovingParticles()
    {
    }

    virtual ~LibSceneMovingParticles()
    {
    }

    /** @brief Get no sprite motion. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return 0;
    }
};

/** Moving sprites of a scene file. */
class LibSceneMovingSprites : public LibMovingParticles<LibMovingSpriteCell>
{
public:
    LibSceneMovingSprites()
    {
    }

    virtual ~LibSceneMovingSprites()
    {
    }
};

/** Particles of a scene file that move and change their colour. */
class LibSceneFadingParticles : public LibFadingParticles<LibFadingCell>
{
public:
    LibSceneFadingParticles()
    {
    }

    virtual ~LibSceneFadingParticles()
    {
    }

    /** @brief Get no sprite motion. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return 0;
    }
};

/** Sprites of a scene file that move and change their colour. */
class LibSceneFadingSprites : public LibFadingParticles<LibFadingSpriteCell>
{
public:
    LibSceneFadingSprites()
    {
    }

    virtual ~LibSceneFadingSprites()
    {
    }
};

/** Circling particles of a scene file. */
class LibSceneSwirlingParticles : public LibSwirlingParticles<LibSwirlingCell>
{
public:
    LibSceneSwirlingParticles()
    {
    }

    virtual ~LibSceneSwirlingParticles()
    {
    }

    /** @brief Get no sprite motion. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return 0;
    }
};

/** Circling sprites of a scene file. */
class LibSceneSwirlingSprites : public LibSwirlingParticles<LibSwirlingSpriteCell>
{
public:
    LibSceneSwirlingSprites()
    {
    }

    virtual ~LibSceneSwirlingSprites()
    {
    }
};

/** Particles of a scene file that are pushed by lights and bounce off colliders. */
class LibSceneCollidingParticles : public LibCollidingParticles<LibFadingCell>
{
public:
    LibSceneCollidingParticles()
    {
    }

    virtual ~LibSceneCollidingParticles()
    {
    }

    /** @brief Get no sprite motion. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return 0;
    }
};

/** Sprites of a scene file that are pushed by lights and bounce off colliders. */
class LibSceneCollidingSprites : public LibCollidingParticles<LibFadingSpriteCell>
{
public:
    LibSceneCollidingSprites()
    {
    }

    virtual ~LibSceneCollidingSprites()
    {
    }
};

/** Particles of a scene file that run a script. */
class LibSceneScriptedParticles : public LibScriptedParticles<LibScriptedCell>
{
public:
    LibSceneScriptedParticles()
    {
    }

    virtual ~LibSceneScriptedParticles()
    {
    }

    /** @brief Get no sprite motion. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return 0;
    }
};

/** Sprites of a scene file that run a script. The script can pause their animation and count its loops. */
class LibSceneScriptedSprites : public LibScriptedParticles<LibScriptedSpriteCell>
{
public:
    LibSceneScriptedSprites()
    {
    }

    virtual ~LibSceneScriptedSprites();

    /** @brief Animate the next live sprites that aren't paused and write their shapes. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Start a new sprite's script and place its trail along the way it would have come. */
    virtual void place_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* velocity,
                             const LibVector4* angles, const LibVector4* radius, const LibVector4* angle_velocity,
                             const LibVector4* radius_velocity);

    /** @brief Start a new sprite's script and put its whole trail at one point. */
    virtual void collapse_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* point);
};

#endif
