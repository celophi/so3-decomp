#ifndef SO3_OVERLAYS_LIB_PARTICLE_CELLS_H
#define SO3_OVERLAYS_LIB_PARTICLE_CELLS_H

#include "types.h"
#include "overlays/lib/grid_object.h"
#include "overlays/lib/vector.h"

/** What a particle grid's cells carry; every larger kind of cell adds a bit. */
enum LibCellFeatures
{
    LIB_CELL_POSITION = 0x01,
    LIB_CELL_MOTION = 0x02,
    LIB_CELL_FADE = 0x04,
    LIB_CELL_SWIRL = 0x08,
    LIB_CELL_SCRIPT = 0x10,
    LIB_CELL_SPRITE = 0x20
};

/** How a particle is drawn. A sprite uses all four words; the other primitives only use the size. */
union LibParticleShape
{
    unsigned __int128 packed;
    float floats[4];
    float size;
    u32 size_bits;

    struct
    {
        float rotation;
        float width;
        float height;
        s32 frame_index;
    } sprite;
};

/** What a sprite does when it reaches the last image of its animation. */
enum LibSpriteLoopMode
{
    LIB_SPRITE_WRAP = 0,
    LIB_SPRITE_PING_PONG = 1,
    LIB_SPRITE_HOLD_LAST = 2
};

/** Where a sprite is in its animation. */
struct LibSpritePlayback
{
    s32 reverse;
    s32 frame_index;
    float remaining_time;
    s32 boundary_count;
};

/** A sprite's shape, how fast the shape changes, and its animation. */
struct LibSpriteMotion
{
    LibParticleShape shape;
    LibParticleShape rate;
    LibSpritePlayback playback;
};

/** One image of a sprite animation, with its duration in frames. */
struct LibSpriteFrame
{
    u8 unk00[0xC];
    float duration_frames;
    u8 unk10[0x40];
};

/** Draw record of one particle, or of one element of its trail. */
struct LibParticleVertex
{
    /**
     * @brief Set the color.
     * @param value Color to copy.
     */
    void set_color(const FieldVec4A& value)
    {
        *reinterpret_cast<unsigned __int128*>(&color) = *reinterpret_cast<const unsigned __int128*>(&value);
    }

    FieldVec4B position;
    FieldVec4A color;
    LibParticleShape shape;
};

/** A particle that stays where it was put. It is also the base of every other cell. */
class LibParticleCell : public LibGridObject
{
public:
    enum
    {
        FEATURES = LIB_CELL_POSITION
    };

    LibParticleCell()
    {
    }

    virtual ~LibParticleCell()
    {
    }

    /** @brief Get the position. */
    const FieldVec4B& get_position() const
    {
        return position;
    }

    /** @brief Get the position, to change it. */
    FieldVec4B& get_position()
    {
        return position;
    }

    /** @brief Get the color. */
    const FieldVec4A& get_color() const
    {
        return color;
    }

    /** @brief Get the color, to change it. */
    FieldVec4A& get_color()
    {
        return color;
    }

    u8 unk04[0xC];
    FieldVec4B position;
    FieldVec4A color;
};

/** An older position of a particle, drawn as part of its trail. */
class LibTrailElement : public LibParticleCell
{
public:
    LibTrailElement()
    {
    }

    virtual ~LibTrailElement()
    {
    }

    /** @brief Get the shape. */
    const LibParticleShape& get_shape() const
    {
        return shape;
    }

    /** @brief Get the shape, to change it. */
    LibParticleShape& get_shape()
    {
        return shape;
    }

    LibParticleShape shape;
};

/** A moving particle. Its velocity's w counts down to the next particle it emits, and travel holds the distance and the age. */
class LibMovingCell : public LibParticleCell
{
public:
    enum
    {
        FEATURES = LibParticleCell::FEATURES | LIB_CELL_MOTION
    };

    LibMovingCell()
    {
    }

    virtual ~LibMovingCell()
    {
    }

    FieldVec4B velocity;
    FieldVec4B acceleration;
    FieldVec4B travel;
};

/** A moving particle whose colour changes. */
class LibFadingCell : public LibMovingCell
{
public:
    enum
    {
        FEATURES = LibMovingCell::FEATURES | LIB_CELL_FADE
    };

    LibFadingCell()
    {
    }

    virtual ~LibFadingCell()
    {
    }

    FieldVec4B color_velocity;
    FieldVec4B color_acceleration;
};

/** A particle that also circles around its path. */
class LibSwirlingCell : public LibFadingCell
{
public:
    enum
    {
        FEATURES = LibFadingCell::FEATURES | LIB_CELL_SWIRL
    };

    LibSwirlingCell()
    {
    }

    virtual ~LibSwirlingCell()
    {
    }

    FieldVec4B angle;
    FieldVec4B angle_velocity;
    FieldVec4B angle_acceleration;
    FieldVec4B radius;
    FieldVec4B radius_velocity;
    FieldVec4B radius_acceleration;
    FieldVec4B swirl;
};

/** A particle that runs a script. */
class LibScriptedCell : public LibSwirlingCell
{
public:
    enum
    {
        FEATURES = LibSwirlingCell::FEATURES | LIB_CELL_SCRIPT
    };

    LibScriptedCell()
    {
    }

    virtual ~LibScriptedCell()
    {
    }

    FieldVec4B color_range;
    FieldVec4B color_wave_size;
    FieldVec4B color_wave;
    FieldVec4B color_wave_angles;
    u8 script_position;
    u8 flags;
    u8 color_mode;
    u8 wait_mode;
    float wait_value;
};

/** A particle drawn as a sprite that stays where it was put. */
class LibSpriteCell : public LibParticleCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LibParticleCell::FEATURES | LIB_CELL_SPRITE
    };

    LibSpriteCell()
    {
    }

    virtual ~LibSpriteCell()
    {
    }
};

/** A moving particle drawn as a sprite. */
class LibMovingSpriteCell : public LibMovingCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LibMovingCell::FEATURES | LIB_CELL_SPRITE
    };

    LibMovingSpriteCell()
    {
    }

    virtual ~LibMovingSpriteCell()
    {
    }
};

/** A particle with a changing colour, drawn as a sprite. */
class LibFadingSpriteCell : public LibFadingCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LibFadingCell::FEATURES | LIB_CELL_SPRITE
    };

    LibFadingSpriteCell()
    {
    }

    virtual ~LibFadingSpriteCell()
    {
    }
};

/** A circling particle drawn as a sprite. */
class LibSwirlingSpriteCell : public LibSwirlingCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LibSwirlingCell::FEATURES | LIB_CELL_SPRITE
    };

    LibSwirlingSpriteCell()
    {
    }

    virtual ~LibSwirlingSpriteCell()
    {
    }
};

/** A particle that runs a script, drawn as a sprite. */
class LibScriptedSpriteCell : public LibScriptedCell, public LibSpriteMotion
{
public:
    enum
    {
        FEATURES = LibScriptedCell::FEATURES | LIB_CELL_SPRITE
    };

    LibScriptedSpriteCell()
    {
    }

    virtual ~LibScriptedSpriteCell()
    {
    }
};

// TODO: The grids of particles without a sprite read a sprite motion too, from behind the end of the cell. My guess is
// that the original cast to the sprite cell in one shared template. Nothing uses the result while no sprite is bound.
/**
 * @brief Get the sprite motion that belongs to a cell.
 * @param cell Cell, or null.
 * @return The cell's sprite motion, or null.
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibParticleCell* cell)
{
    return static_cast<LibSpriteCell*>(cell);
}

/**
 * @copydoc lib_cell_sprite_motion(LibParticleCell*)
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibMovingCell* cell)
{
    return static_cast<LibMovingSpriteCell*>(cell);
}

/**
 * @copydoc lib_cell_sprite_motion(LibParticleCell*)
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibFadingCell* cell)
{
    return static_cast<LibFadingSpriteCell*>(cell);
}

/**
 * @copydoc lib_cell_sprite_motion(LibParticleCell*)
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibSwirlingCell* cell)
{
    return static_cast<LibSwirlingSpriteCell*>(cell);
}

/**
 * @copydoc lib_cell_sprite_motion(LibParticleCell*)
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibScriptedCell* cell)
{
    return static_cast<LibScriptedSpriteCell*>(cell);
}

/**
 * @copydoc lib_cell_sprite_motion(LibParticleCell*)
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibSpriteCell* cell)
{
    return cell;
}

/**
 * @copydoc lib_cell_sprite_motion(LibParticleCell*)
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibMovingSpriteCell* cell)
{
    return cell;
}

/**
 * @copydoc lib_cell_sprite_motion(LibParticleCell*)
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibFadingSpriteCell* cell)
{
    return cell;
}

/**
 * @copydoc lib_cell_sprite_motion(LibParticleCell*)
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibSwirlingSpriteCell* cell)
{
    return cell;
}

/**
 * @copydoc lib_cell_sprite_motion(LibParticleCell*)
 */
static inline LibSpriteMotion* lib_cell_sprite_motion(LibScriptedSpriteCell* cell)
{
    return cell;
}

#endif
