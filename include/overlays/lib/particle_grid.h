#ifndef SO3_OVERLAYS_LIB_PARTICLE_GRID_H
#define SO3_OVERLAYS_LIB_PARTICLE_GRID_H

#include "types.h"
#include "ee.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/lib/emission.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/grid_bitset.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/grid_object.h"
#include "overlays/lib/particle_cells.h"
#include "overlays/lib/particle_step_vu0.h"
#include "overlays/lib/vector.h"

class LibColliderList;
struct LibImageEntry;
class LibLightPointerList;

/** What ends a particle's life. The grid's end limit says how much of it is needed. */
enum LibParticleEnd
{
    LIB_PARTICLE_END_NEVER = 0,
    LIB_PARTICLE_END_AGE = 1,
    LIB_PARTICLE_END_DISTANCE = 2,
    LIB_PARTICLE_END_FADED = 3,
    LIB_PARTICLE_END_SPRITE_LOOPS = 4,
    LIB_PARTICLE_END_HEIGHT = 5,
    LIB_PARTICLE_END_COLLISION = 6
};

/** What a particle passes on to the particles that it emits. */
enum LibEmissionInputFlags
{
    LIB_EMISSION_POSITION = 0x01,
    LIB_EMISSION_VELOCITY = 0x02,
    LIB_EMISSION_ACCELERATION = 0x04,
    LIB_EMISSION_COLOR = 0x08
};

/** How the elements of a trail are coloured. */
enum LibTrailColorMode
{
    LIB_TRAIL_COLOR_FOLLOW = 0,
    LIB_TRAIL_COLOR_OWN = 1,
    LIB_TRAIL_COLOR_FOLLOW_FADING = 2,
    LIB_TRAIL_COLOR_OWN_FADING = 3
};

/** Where the elements of a particle's trail go. */
enum LibTrailMode
{
    /** Every element moves to where the one before it was. */
    LIB_TRAIL_FOLLOW = 0,

    /** The elements stay where they are. */
    LIB_TRAIL_STAY = 1,

    /** All elements lie on a sphere around the origin, in the direction of the particle. */
    LIB_TRAIL_ON_SPHERE = 2
};

/** Particles that an image model draws: every cell is one particle, and the other columns of its row are its trail. */
class LibGrid : public LibGridObject
{
public:
    /** @brief Start without users. */
    LibGrid()
    {
        user_count = 0;
    }

    virtual ~LibGrid()
    {
    }

    /**
     * @brief Start over at the first cell, for another pass over all particles.
     * @param model Image model that draws the particles.
     */
    virtual void begin_pass(LibTransform* model) = 0;

    /**
     * @brief Animate the sprites of the next live cells and write their shapes. A plain grid does nothing.
     * @param capacity Number of vertices that fit.
     * @param output First vertex; every cell starts a row of the grid's columns.
     * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
     */
    virtual void advance_sprites(s32 capacity, void* output, bool keep_trail_shape)
    {
    }

    /**
     * @brief Move the trails of the next live cells on and write them. A plain grid does nothing.
     * @param capacity Number of vertices that fit.
     * @param output First vertex; every cell starts a row of the grid's columns.
     * @param write_size Whether to write the particle size too.
     */
    virtual void advance_trails(s32 capacity, void* output, bool write_size)
    {
    }

    /**
     * @brief Move the next live cells on and write them.
     * @param capacity Number of vertices that fit.
     * @param output First vertex; every cell starts a row of the grid's columns.
     * @return Number of vertices written, 0 when no cells are left.
     */
    virtual s32 fill_batch(s32 capacity, void* output) = 0;

    /**
     * @brief Get a cell.
     * @param index Cell index.
     * @return The cell.
     */
    virtual LibParticleCell* get_cell(s32 index) = 0;

    /**
     * @brief Get the sprite motion of a cell.
     * @param index Cell index.
     * @return The sprite motion, or null when the cells have none.
     */
    virtual LibSpriteMotion* get_sprite_motion(s32 index) = 0;

    /**
     * @brief Get an element of a cell's trail.
     * @param row Cell index.
     * @param column Element index, starting after the cell itself.
     * @return The trail element.
     */
    virtual LibTrailElement* get_trail_element(s32 row, s32 column) = 0;

    /** @brief Called after a rebuilt draw buffer has been sent. */
    virtual void after_rebuild() = 0;

    /**
     * @brief Tell whether the draw buffer has to be built again every frame.
     * @return Whether it has to be.
     */
    virtual bool rebuilds_every_frame() = 0;

    /**
     * @brief Get the bits of the live cells.
     * @return The bit set.
     */
    virtual LibGridBitset* get_live_cells() = 0;

    /**
     * @brief Get the number of cells.
     * @return Cell count.
     */
    virtual s32 get_cell_count() = 0;

    /**
     * @brief Get the number of vertices per cell: the cell itself and its trail.
     * @return Column count.
     */
    virtual s32 get_columns() = 0;

    /**
     * @brief Tell which features the cells have.
     * @return LibCellFeatures bits; all of them for a plain grid.
     */
    virtual u32 feature_mask()
    {
        return -1;
    }

    /**
     * @brief Place a new particle's trail along the way it would have come.
     * @param cell The particle.
     * @param trail First element of its trail.
     * @param write_size Nonzero to give the elements the particle size.
     * @param velocity Movement per element, or null to put the whole trail at the particle.
     * @param angles Angles the particle circles at, or null when it doesn't circle.
     * @param radius Radius per axis of the circle.
     * @param angle_velocity Change of the angles per element.
     * @param radius_velocity Change of the radius per element.
     */
    virtual void place_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* velocity,
                             const LibVector4* angles, const LibVector4* radius, const LibVector4* angle_velocity,
                             const LibVector4* radius_velocity) = 0;

    /**
     * @brief Put a new particle's whole trail at one point.
     * @param cell The particle.
     * @param trail First element of its trail.
     * @param write_size Not used.
     * @param point The point, or null for the particle's position.
     */
    virtual void collapse_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* point) = 0;

    /**
     * @brief Get the size that the particles are drawn with.
     * @return Particle size.
     */
    virtual float get_particle_size() = 0;

    /**
     * @brief Set the size that the particles are drawn with.
     * @param value Particle size.
     */
    virtual void set_particle_size(float value) = 0;

    /**
     * @brief Animate the particles with an image. A single image isn't played.
     * @param header Header of the animation.
     * @param frames Images of the animation.
     */
    virtual void bind_sprite(LibImageEntry* header, LibSpriteFrame* frames) = 0;

    /**
     * @brief Take the image away.
     * @param skip_playback Nonzero to also stop playing.
     */
    virtual void clear_sprite(s32 skip_playback) = 0;

    /**
     * @brief Make room for another number of particles. The particles are lost.
     * @param cell_count Number of particles.
     * @param columns Vertices per particle: one, and one more for every trail element.
     */
    virtual void resize(s32 cell_count, s32 columns) = 0;

    /**
     * @brief Choose how the trails are coloured.
     * @param mode LibTrailColorMode value.
     */
    virtual void set_trail_color_mode(u8 mode) = 0;

    /**
     * @brief Get how the trails are coloured.
     * @return LibTrailColorMode value.
     */
    virtual u8 get_trail_color_mode() = 0;

    /**
     * @brief Set how much alpha a trail loses per element.
     * @param value Alpha step.
     */
    virtual void set_trail_alpha_step(float value) = 0;

    /**
     * @brief Choose how the size changes along the trails.
     * @param mode Trail mode.
     */
    virtual void set_trail_mode(u8 mode) = 0;

    /**
     * @brief Get how the size changes along the trails.
     * @return Trail mode.
     */
    virtual u8 get_trail_mode() = 0;

    /**
     * @brief Set how much the size changes per trail element.
     * @param value Scale.
     */
    virtual void set_trail_scale(float value) = 0;

    /**
     * @brief Get how much the size changes per trail element.
     * @return Scale.
     */
    virtual float get_trail_scale() = 0;

    /**
     * @brief Set how far apart the elements of a trail are; 1 leaves them where they are.
     * @param value Spacing.
     */
    virtual void set_trail_spacing(float value) = 0;

    /**
     * @brief Set the emitter that starts new particles where a particle ends.
     * @param emitter Emitter, or null for none.
     */
    virtual void set_end_emitter(LibParticleEmitter* emitter) = 0;

    /**
     * @brief Get the emitter that starts new particles where a particle ends.
     * @return Emitter, or null.
     */
    virtual LibParticleEmitter* get_end_emitter() = 0;

    /**
     * @brief Set how many particles start where a particle ends.
     * @param count Number of particles.
     */
    virtual void set_end_emission_count(u8 count) = 0;

    /**
     * @brief Choose what an ending particle passes on.
     * @param flags LibEmissionInputFlags bits.
     */
    virtual void set_end_emission_flags(u8 flags) = 0;

    /**
     * @brief Set the emitter that starts new particles along the way of a particle.
     * @param emitter Emitter, or null for none.
     */
    virtual void set_flight_emitter(LibParticleEmitter* emitter) = 0;

    /**
     * @brief Get the emitter that starts new particles along the way of a particle.
     * @return Emitter, or null.
     */
    virtual LibParticleEmitter* get_flight_emitter() = 0;

    /**
     * @brief Set how many particles start each time along the way.
     * @param count Number of particles.
     */
    virtual void set_flight_emission_count(u8 count) = 0;

    /**
     * @brief Set the time between two emissions along the way.
     * @param value Interval.
     */
    virtual void set_flight_emission_interval(float value) = 0;

    /**
     * @brief Set how much of a particle's velocity the particles along its way get.
     * @param value Scale.
     */
    virtual void set_flight_emission_scale(float value) = 0;

    /**
     * @brief Choose what a particle passes on along its way.
     * @param flags LibEmissionInputFlags bits.
     */
    virtual void set_flight_emission_flags(u8 flags) = 0;

    /**
     * @brief Set the lights that push the particles.
     * @param lights Lights, or null for none.
     */
    virtual void set_lights(LibLightPointerList* lights) = 0;

    /**
     * @brief Get the lights that push the particles.
     * @return Lights, or null.
     */
    virtual LibLightPointerList* get_lights() = 0;

    /**
     * @brief Set the colliders that the particles bounce off.
     * @param colliders Colliders, or null for none.
     */
    virtual void set_colliders(LibColliderList* colliders) = 0;

    /**
     * @brief Get the colliders that the particles bounce off.
     * @return Colliders, or null.
     */
    virtual LibColliderList* get_colliders() = 0;

    /**
     * @brief Copy the settings of another grid of the same class and make room for as many particles.
     * @param source Grid to copy.
     */
    virtual void copy_settings(const LibGrid* source) = 0;

    /**
     * @brief Set how much of the end condition a particle can take.
     * @param value Limit, in the unit of the end condition.
     */
    virtual void set_end_limit(float value) = 0;

    /**
     * @brief Get how much of the end condition a particle can take.
     * @return Limit, in the unit of the end condition.
     */
    virtual float get_end_limit() = 0;

    /**
     * @brief Tell whether there is room for any particles.
     * @return Whether the cells are allocated.
     */
    virtual bool has_cells() = 0;

    u8 track_bounds;
    s32 user_count;
    s32 cell_count;
    s32 columns;
};

/** Grid that owns its cells and their trails. */
template <class Cell> class LibCellGrid : public LibGrid
{
public:
    /** @brief Start without cells. */
    LibCellGrid();

    /** @brief Free the cells, their bits and their trails. */
    virtual ~LibCellGrid();

    /** @brief Get a cell. */
    virtual LibParticleCell* get_cell(s32 index)
    {
        return &cells[index];
    }

    /** @brief Get an element of a cell's trail. */
    virtual LibTrailElement* get_trail_element(s32 row, s32 column)
    {
        return &trails[row * (columns - 1) + column];
    }

    /** @brief Get the bits of the live cells. */
    virtual LibGridBitset* get_live_cells()
    {
        return live_cells;
    }

    /** @brief Get the number of cells. */
    virtual s32 get_cell_count()
    {
        return cell_count;
    }

    /** @brief Get the number of vertices per cell. */
    virtual s32 get_columns()
    {
        return columns;
    }

    /** @brief Tell which features the cells have. */
    virtual u32 feature_mask()
    {
        return Cell::FEATURES;
    }

    /** @brief Get the size that particles without other settings are drawn with. */
    virtual float get_particle_size()
    {
        return 1.0f;
    }

    /** @brief Make room for another number of particles. */
    virtual void resize(s32 new_cell_count, s32 new_columns);

    /** @brief Make room for as many particles as another grid has. */
    virtual void copy_settings(const LibGrid* source)
    {
        cell_count = source->cell_count;
        columns = source->columns;
        resize(cell_count, columns);
    }

    /** @brief Tell whether the cells are allocated. */
    virtual bool has_cells()
    {
        return cells != 0;
    }

    Cell* cells;
    Cell* cell_storage;
    LibGridBitset* live_cells;
    LibTrailElement* trails;
    LibTrailElement* trail_storage;
};

/** Grid whose particles have a sprite, a trail and an end, and can emit other particles. */
template <class Cell> class LibGridEmitter : public LibCellGrid<Cell>
{
public:
    /** @brief Start with particles that never end, one per emission, and without other emitters. */
    LibGridEmitter()
    {
        trail_spacing = 1.0f;
        trail_scale = 0.0f;
        end_emitter = 0;
        end_condition = LIB_PARTICLE_END_NEVER;
        trail_color_mode = LIB_TRAIL_COLOR_FOLLOW;
        end_emission_count = 1;
        flight_emitter = 0;
        flight_emission_count = 1;
        trail_mode = LIB_TRAIL_FOLLOW;
        skip_playback = 0;
        track_bounds = 1;
    }

    virtual ~LibGridEmitter()
    {
    }

    /** @brief Start over at the first cell and keep the model's transform. */
    virtual void begin_pass(LibTransform* model)
    {
        cursor = 0;
        *reinterpret_cast<unsigned __int128*>(&transform_rows[0]) =
            reinterpret_cast<const unsigned __int128*>(&model->transposed_transform)[0];
        *reinterpret_cast<unsigned __int128*>(&transform_rows[1]) =
            reinterpret_cast<const unsigned __int128*>(&model->transposed_transform)[1];
        *reinterpret_cast<unsigned __int128*>(&transform_rows[2]) =
            reinterpret_cast<const unsigned __int128*>(&model->transposed_transform)[2];
        *reinterpret_cast<unsigned __int128*>(&transform_rows[3]) =
            reinterpret_cast<const unsigned __int128*>(&model->transposed_transform)[3];
    }

    /** @brief Animate the sprites of the next live cells and write their shapes. */
    virtual void advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape);

    /** @brief Move the trails of the next live cells on and write them. */
    virtual void advance_trails(s32 capacity, void* vertices, bool write_size);

    /** @brief Get the sprite motion of a cell. */
    virtual LibSpriteMotion* get_sprite_motion(s32 index)
    {
        return lib_cell_sprite_motion(&cells[index]);
    }

    /** @brief Do nothing: the next pass starts over by itself. */
    virtual void after_rebuild()
    {
    }

    /** @brief Tell that the particles have to be drawn again every frame. */
    virtual bool rebuilds_every_frame()
    {
        return true;
    }

    /** @brief Place a new particle's trail along the way it would have come. */
    virtual void place_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* velocity,
                             const LibVector4* angles, const LibVector4* radius, const LibVector4* angle_velocity,
                             const LibVector4* radius_velocity);

    /** @brief Put a new particle's whole trail at one point. */
    virtual void collapse_trail(LibParticleCell* cell, LibTrailElement* trail, bool write_size, const LibVector4* point);

    /** @brief Get the size that the particles are drawn with. */
    virtual float get_particle_size()
    {
        return particle_size;
    }

    /** @brief Set the size that the particles are drawn with. */
    virtual void set_particle_size(float value)
    {
        particle_size = value;
    }

    /** @brief Animate the particles with an image. */
    virtual void bind_sprite(LibImageEntry* header, LibSpriteFrame* frames)
    {
        sprite_header = header;
        sprite_frames = frames;

        if (sprite_header->frame_count == 1)
        {
            skip_playback = 1;
        }
        else
        {
            skip_playback = 0;
        }
    }

    /** @brief Take the image away. */
    virtual void clear_sprite(s32 stop)
    {
        sprite_header = 0;
        sprite_frames = 0;

        if (stop)
        {
            skip_playback = 1;
        }
        else
        {
            skip_playback = 0;
        }
    }

    /** @brief Choose how the trails are coloured. */
    virtual void set_trail_color_mode(u8 mode)
    {
        trail_color_mode = mode;
    }

    /** @brief Get how the trails are coloured. */
    virtual u8 get_trail_color_mode()
    {
        return trail_color_mode;
    }

    /** @brief Set how much alpha a trail loses per element. */
    virtual void set_trail_alpha_step(float value)
    {
        trail_alpha_step = value;
    }

    /** @brief Choose how the size changes along the trails. */
    virtual void set_trail_mode(u8 mode)
    {
        trail_mode = mode;
    }

    /** @brief Get how the size changes along the trails. */
    virtual u8 get_trail_mode()
    {
        return trail_mode;
    }

    /** @brief Set how much the size changes per trail element. */
    virtual void set_trail_scale(float value)
    {
        trail_scale = value;
    }

    /** @brief Get how much the size changes per trail element. */
    virtual float get_trail_scale()
    {
        return trail_scale;
    }

    /** @brief Set how far apart the elements of a trail are. */
    virtual void set_trail_spacing(float value)
    {
        trail_spacing = value;
    }

    /** @brief Set the emitter that starts new particles where a particle ends. */
    virtual void set_end_emitter(LibParticleEmitter* emitter)
    {
        end_emitter = emitter;
    }

    /** @brief Get the emitter that starts new particles where a particle ends. */
    virtual LibParticleEmitter* get_end_emitter()
    {
        return end_emitter;
    }

    /** @brief Set how many particles start where a particle ends. */
    virtual void set_end_emission_count(u8 count)
    {
        end_emission_count = count;
    }

    /** @brief Choose what an ending particle passes on. */
    virtual void set_end_emission_flags(u8 flags)
    {
        end_emission_flags = flags;
    }

    /** @brief Set the emitter that starts new particles along the way of a particle. */
    virtual void set_flight_emitter(LibParticleEmitter* emitter)
    {
        flight_emitter = emitter;
    }

    /** @brief Get the emitter that starts new particles along the way of a particle. */
    virtual LibParticleEmitter* get_flight_emitter()
    {
        return flight_emitter;
    }

    /** @brief Set how many particles start each time along the way. */
    virtual void set_flight_emission_count(u8 count)
    {
        flight_emission_count = count;
    }

    /** @brief Set the time between two emissions along the way. */
    virtual void set_flight_emission_interval(float value)
    {
        flight_emission_interval = value;
    }

    /** @brief Set how much of a particle's velocity the particles along its way get. */
    virtual void set_flight_emission_scale(float value)
    {
        flight_emission_scale = value;
    }

    /** @brief Choose what a particle passes on along its way. */
    virtual void set_flight_emission_flags(u8 flags)
    {
        flight_emission_flags = flags;
    }

    /** @brief Do nothing: these particles aren't pushed. */
    virtual void set_lights(LibLightPointerList* lights)
    {
    }

    /** @brief Get no lights. */
    virtual LibLightPointerList* get_lights()
    {
        return 0;
    }

    /** @brief Do nothing: these particles don't bounce. */
    virtual void set_colliders(LibColliderList* colliders)
    {
    }

    /** @brief Get no colliders. */
    virtual LibColliderList* get_colliders()
    {
        return 0;
    }

    /** @brief Copy the settings of another grid and make room for as many particles. */
    virtual void copy_settings(const LibGrid* source)
    {
        const LibGridEmitter* other = static_cast<const LibGridEmitter*>(source);

        cell_count = other->cell_count;
        columns = other->columns;
        resize(cell_count, columns);
        particle_size = other->particle_size;
        end_limit = other->end_limit;
        trail_alpha_step = other->trail_alpha_step;
        trail_spacing = other->trail_spacing;
        end_emitter = other->end_emitter;
        end_condition = other->end_condition;
        trail_color_mode = other->trail_color_mode;
        end_emission_flags = other->end_emission_flags;
        end_emission_count = other->end_emission_count;
        flight_emitter = other->flight_emitter;
        flight_emission_flags = other->flight_emission_flags;
        flight_emission_count = other->flight_emission_count;
        flight_emission_interval = other->flight_emission_interval;
        sprite_header = other->sprite_header;
        sprite_frames = other->sprite_frames;
    }

    /** @brief Set how much of the end condition a particle can take. */
    virtual void set_end_limit(float value)
    {
        end_limit = value;
    }

    /** @brief Get how much of the end condition a particle can take. */
    virtual float get_end_limit()
    {
        return end_limit;
    }

    /**
     * @brief Set what ends a particle.
     * @param condition LibParticleEnd value.
     * @param limit How much of it a particle can take.
     */
    void set_end(u8 condition, float limit)
    {
        end_condition = condition;
        end_limit = limit;
    }

    /**
     * @brief End a particle, emitting from the emitter that takes over where particles end.
     * @param index Cell of the particle.
     * @param position Position.
     * @param velocity Velocity.
     * @param acceleration Acceleration.
     * @param color Color, or null.
     */
    void end_particle(s32 index, const FieldVec4B* position, const FieldVec4B* velocity, const FieldVec4B* acceleration, const FieldVec4A* color)
    {
        live_cells->clear_bit(index);

        if (end_emitter)
        {
            emit_at_end((const LibVector4*)position, (const LibVector4*)velocity, (const LibVector4*)acceleration, (const LibVector4*)color);
        }
    }

    /**
     * @brief Move the trail of a written particle so that its elements keep their distance.
     * @param first The particle's vertex; its trail follows.
     * @param count Vertices of the particle and its trail.
     */
    void space_trail(LibParticleVertex* first, const s32& count)
    {
        vu0_particle_load_position(first);
        vu0_particle_trail_start(trail_spacing);

        for (s32 i = 1; i < count; i++)
        {
            vu0_particle_trail_step(&first[i]);
        }
    }

    /**
     * @brief Start new particles where a particle ends.
     * @param position Position of the particle.
     * @param velocity Velocity of the particle.
     * @param acceleration Acceleration of the particle.
     * @param color Colour of the particle, or null.
     */
    void emit_at_end(const LibVector4* position, const LibVector4* velocity, const LibVector4* acceleration,
                     const LibVector4* color);

    /**
     * @brief Start new particles along the way of a particle and restart its emission timer.
     * @param position Position of the particle.
     * @param velocity Velocity of the particle; its w receives the time until the next emission.
     * @param acceleration Acceleration of the particle.
     * @param color Colour of the particle, or null.
     */
    void emit_in_flight(const LibVector4* position, LibVector4* velocity, const LibVector4* acceleration,
                        const LibVector4* color);

    float particle_size;
    s32 cursor;
    float end_limit;
    float trail_alpha_step;
    float trail_spacing;
    float flight_emission_interval;
    float flight_emission_scale;
    float trail_scale;
    LibParticleEmitter* end_emitter;
    u8 end_condition;
    u8 trail_color_mode;
    u8 end_emission_flags;
    u8 end_emission_count;
    LibParticleEmitter* flight_emitter;
    u8 flight_emission_flags;
    u8 flight_emission_count;
    u8 trail_mode;
    u8 skip_playback;
    u8 unk58[8];
    LibVector4 transform_rows[4];
    LibImageEntry* sprite_header;
    LibSpriteFrame* sprite_frames;
    u8 unka8[8];
};

#endif
