// Name the debug build gives particleobject.h in this file.
extern const char g_particleobject_h_name_4[];
#define LIB_PARTICLE_OBJECT_FILE g_particleobject_h_name_4

#include "types.h"
#include "main/resident_data.h"
#include "overlays/lib/lights.h"
#include "overlays/lib/particle_steps.h"
#include "overlays/lib/scene_particles.h"
#include "overlays/1067-00/delayed_link_list.h"
#include "overlays/1067-00/scene_particles.h"
#include "overlays/lib/vector_inlines.h"

/** The string "FldSsfHandler.cpp". */
extern const char g_fld_ssf_handler_cpp_name[];

static const float FIXED_FRAME_SECONDS = 1.0f / 60.0f;

// TODO: Lib's destructor is out of line elsewhere but inlined here, so it is only inline in this unit.
/** @brief Destroy the array and release both buffers. */
inline LibLinkNodeArray::~LibLinkNodeArray()
{
    delete[] unk24;
    delete[] unk28;
    delete[] unk2c;
}

/**
 * @brief Run the base update, with a fixed 1/60 s frame time while fixed stepping is on.
 * @param root Model transform, passed on.
 * @return The base update's result.
 */
s32 FieldFixedStepWaterGrid::func_slot1C(LibTransform* root)
{
    float previous = g_frame_seconds;
    u8 result;

    if (g_fixed_frame_step)
    {
        g_frame_seconds = FIXED_FRAME_SECONDS;
    }

    result = LibWaterGrid::func_slot1C(root);
    g_frame_seconds = previous;
    return result;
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
void FieldParticleScale::scale_vertices(LibParticleVertex* vertex, s32 capacity, s32 index, s32 columns, s32 cell_count,
                                        const u64* live_cells)
{
    if (!object)
    {
        return;
    }

    const FieldVec4A* axes = &object->scale;
    float scale;

    if (!(axes->x <= axes->y))
    {
        scale = axes->x;
    }
    else
    {
        scale = axes->y;
    }

    if (!(axes->z <= scale))
    {
        scale = axes->z;
    }

    LibParticleVertex* output = vertex;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 bits = live_cells[word_index];
    live_cells = &live_cells[word_index + 1];
    s32 visited = 0;

    while (visited < capacity && index < cell_count)
    {
        u64 is_live = bits & mask;
        mask <<= 1;

        if (mask == 0)
        {
            bits = *live_cells++;
            mask = 1;
        }

        if (!is_live)
        {
            index++;
            continue;
        }

        for (s32 i = 0; i < columns; i++)
        {
            output->shape.sprite.width *= scale;
            output->shape.sprite.height *= scale;
            output++;
        }

        visited += columns;
        index++;
    }
}

/**
 * @brief Create the grid for sprites that scale with their object, or pass other records on to the base scene.
 * @param record Scene record.
 * @return The new grid, or null.
 */
void* FieldScene::create_particle_grid(void* record)
{
    LibSceneParticleRecord* source = static_cast<LibSceneParticleRecord*>(record);
    LibGrid* grid = 0;

    switch (source->kind)
    {
    case 0:
        switch (source->shape)
        {
        case 3:
        case 5:
        case 6:
            grid = new (53, g_fld_ssf_handler_cpp_name) FieldStillSprites;

            if (!grid)
            {
                return 0;
            }

            break;
        case 4:
            grid = new (62, g_fld_ssf_handler_cpp_name) FieldStillSizedSprites;

            if (!grid)
            {
                return 0;
            }

            break;
        }

        break;
    case 1:
        switch (source->shape)
        {
        case 3:
        case 4:
        case 5:
        case 6:
        {
            FieldMovingSprites* sprites = new (78, g_fld_ssf_handler_cpp_name) FieldMovingSprites;
            grid = sprites;

            if (!sprites)
            {
                return 0;
            }

            switch (source->end_condition)
            {
            case LIB_SCENE_PARTICLE_END_AGE:
                sprites->set_end(LIB_PARTICLE_END_AGE, source->end_limit);
                break;
            case LIB_SCENE_PARTICLE_END_DISTANCE:
                sprites->set_end(LIB_PARTICLE_END_DISTANCE, source->end_limit * source->end_limit);
                break;
            case LIB_SCENE_PARTICLE_END_SPRITE_LOOPS:
                sprites->set_end(LIB_PARTICLE_END_SPRITE_LOOPS, source->end_limit);
                break;
            case LIB_SCENE_PARTICLE_END_HEIGHT:
                sprites->set_end(LIB_PARTICLE_END_HEIGHT, source->end_limit);
                break;
            case LIB_SCENE_PARTICLE_END_COLLISION:
                sprites->set_end(LIB_PARTICLE_END_COLLISION, source->end_limit);
                break;
            }

            break;
        }
        }

        break;
    case 2:
        switch (source->shape)
        {
        case 3:
        case 4:
        case 5:
        case 6:
        {
            FieldFadingSprites* sprites = new (111, g_fld_ssf_handler_cpp_name) FieldFadingSprites;
            grid = sprites;

            if (!sprites)
            {
                return 0;
            }

            lib_set_sprite_end(sprites, source);

            break;
        }
        }

        break;
    case 3:
        switch (source->shape)
        {
        case 3:
        case 4:
        case 5:
        case 6:
        {
            FieldSwirlingSprites* sprites = new (147, g_fld_ssf_handler_cpp_name) FieldSwirlingSprites;
            grid = sprites;

            if (!sprites)
            {
                return 0;
            }

            lib_set_sprite_end(sprites, source);

            break;
        }
        }

        break;
    case 4:
        switch (source->shape)
        {
        case 3:
        case 4:
        case 5:
        case 6:
        {
            FieldCollidingSprites* sprites = new (183, g_fld_ssf_handler_cpp_name) FieldCollidingSprites;
            grid = sprites;

            if (!sprites)
            {
                return 0;
            }

            lib_set_sprite_end(sprites, source);

            break;
        }
        }

        break;
    case 5:
        switch (source->shape)
        {
        case 3:
        case 4:
        case 5:
        case 6:
        {
            FieldScriptedSprites* sprites = new (219, g_fld_ssf_handler_cpp_name) FieldScriptedSprites;
            grid = sprites;

            if (!sprites)
            {
                return 0;
            }

            sprites->set_end(LIB_PARTICLE_END_AGE, source->end_limit);

            if (source->swirls)
            {
                sprites->swirl = 1;
            }

            const LibSceneParticleInstruction* instruction = lib_get_particle_script(source);
            s32 count = source->instruction_count;
            sprites->allocate_script(count);

            for (s32 i = 0; i < count; i++)
            {
                sprites->add_instruction(instruction->opcode,
                                         FieldVec4A(instruction->x, instruction->y, instruction->z, instruction->w));
                instruction++;
            }

            break;
        }
        }

        break;
    }

    if (grid)
    {
        return grid;
    }

    return LibScene::create_particle_grid(record);
}

/**
 * @brief Create an object of a field kind, or pass other kinds on to the base scene.
 * @param kind Object kind.
 * @return The new object, or null.
 */
void* FieldScene::create_object(u8 kind)
{
    switch (kind)
    {
    case 0:
        return new (21, g_fld_ssf_handler_cpp_name) FieldExtraMatrixTransform;
    case 0x24:
        return new (23, g_fld_ssf_handler_cpp_name) FieldDelayedLinkList;
    case 0x25:
        return new (25, g_fld_ssf_handler_cpp_name) FieldDelayedCapsule;
    case 0x26:
        return new (27, g_fld_ssf_handler_cpp_name) FieldDelayedSphere;
    case 0x27:
        return new (29, g_fld_ssf_handler_cpp_name) FieldDelayedPlane;
    case 0x2B:
        return new (31, g_fld_ssf_handler_cpp_name) FieldDelayedBox;
    case 0x1B:
        return new (33, g_fld_ssf_handler_cpp_name) FieldFixedStepWaterGrid;
    case 0x2F:
        return new (35, g_fld_ssf_handler_cpp_name) LibRectCollider;
    }

    return LibScene::create_object(kind);
}

/** @brief Start with a five-tick delay and no owner. */
FieldListDelay::FieldListDelay()
{
    delay = 5.0f;
    owner_id = -1;
}

// TODO: Lib's scene inlines this constructor, but the field calls an out-of-line copy defined after its factory.
/** @brief Start empty with the default flag byte and word, and mark the object. */
LibLinkNodeArray::LibLinkNodeArray()
{
    node_count = 0;
    unk16 = 0;
    unk1a = 0;
    unk24 = 0;
    unk28 = 0;
    unk2c = 0;
    unk30 = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    unk4c = 0;
    skip_mask = g_default_skip_mask;
    unk1b = g_link_arrays_use_retained;
    object_kind |= 4;
}

// TODO: Lib keeps this destructor out of line, but the field inlines it here, so it is only inline in this unit.
/** @brief Destroy the shape. */
inline LibBoxCollider::~LibBoxCollider()
{
}

// TODO: The game calls the grandparent shape's inline destructor out of line here, which only an inline depth of
// one reproduces (as in the other field shapes).
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the shape. */
FieldDelayedBox::~FieldDelayedBox()
{
}
#pragma pop

/** @brief Update the shape once the start delay has run out. */
void FieldDelayedBox::update()
{
    if (elapsed())
    {
        LibBoxCollider::update();
    }
}

// TODO: Lib keeps this destructor out of line, but the field inlines it here, so it is only inline in this unit.
/** @brief Destroy the shape. */
inline LibSphereShape::~LibSphereShape()
{
}

// TODO: The game calls the grandparent shape's inline destructor out of line here, which only an inline depth of
// one reproduces (as in the other field shapes).
#pragma push
#pragma inline_depth(1)
/** @brief Destroy the shape. */
FieldDelayedSphere::~FieldDelayedSphere()
{
}
#pragma pop

/** @brief Update the shape once the start delay has run out. */
void FieldDelayedSphere::update()
{
    if (elapsed())
    {
        LibSphereShape::update();
    }
}

// TODO: Lib keeps this destructor out of line, but the field inlines it here, so it is only inline in this unit.
/** @brief Free the script unless another grid owns it. */
inline LibSceneScriptedSprites::~LibSceneScriptedSprites()
{
}

FieldScriptedSprites::~FieldScriptedSprites()
{
}

/**
 * @brief Animate the next live sprites, write their shapes and scale them with the object.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
 */
void FieldScriptedSprites::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    LibSceneScriptedSprites::advance_sprites(capacity, vertices, keep_trail_shape);
    scale_vertices(static_cast<LibParticleVertex*>(vertices), capacity, cursor, columns, cell_count, live_cells->bits);
}

/**
 * @brief Make room for another number of sprites on the default heap. The sprites are lost.
 * @param new_cell_count Number of sprites.
 * @param new_columns Vertices per sprite: one, and one more for every trail element.
 */
void FieldScriptedSprites::resize(s32 new_cell_count, s32 new_columns)
{
    void* heap = resident_exchange_allocation_heap(0);
    LibSceneScriptedSprites::resize(new_cell_count, new_columns);
    resident_exchange_allocation_heap(heap);
}

FieldCollidingSprites::~FieldCollidingSprites()
{
}

/**
 * @brief Animate the next live sprites, write their shapes and scale them with the object.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
 */
void FieldCollidingSprites::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    LibSceneCollidingSprites::advance_sprites(capacity, vertices, keep_trail_shape);
    scale_vertices(static_cast<LibParticleVertex*>(vertices), capacity, cursor, columns, cell_count, live_cells->bits);
}

/**
 * @brief Make room for another number of sprites on the default heap. The sprites are lost.
 * @param new_cell_count Number of sprites.
 * @param new_columns Vertices per sprite: one, and one more for every trail element.
 */
void FieldCollidingSprites::resize(s32 new_cell_count, s32 new_columns)
{
    void* heap = resident_exchange_allocation_heap(0);
    LibSceneCollidingSprites::resize(new_cell_count, new_columns);
    resident_exchange_allocation_heap(heap);
}

FieldSwirlingSprites::~FieldSwirlingSprites()
{
}

/**
 * @brief Animate the next live sprites, write their shapes and scale them with the object.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
 */
void FieldSwirlingSprites::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    LibSceneSwirlingSprites::advance_sprites(capacity, vertices, keep_trail_shape);
    scale_vertices(static_cast<LibParticleVertex*>(vertices), capacity, cursor, columns, cell_count, live_cells->bits);
}

/**
 * @brief Make room for another number of sprites on the default heap. The sprites are lost.
 * @param new_cell_count Number of sprites.
 * @param new_columns Vertices per sprite: one, and one more for every trail element.
 */
void FieldSwirlingSprites::resize(s32 new_cell_count, s32 new_columns)
{
    void* heap = resident_exchange_allocation_heap(0);
    LibSceneSwirlingSprites::resize(new_cell_count, new_columns);
    resident_exchange_allocation_heap(heap);
}

FieldFadingSprites::~FieldFadingSprites()
{
}

/**
 * @brief Animate the next live sprites, write their shapes and scale them with the object.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
 */
void FieldFadingSprites::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    LibSceneFadingSprites::advance_sprites(capacity, vertices, keep_trail_shape);
    scale_vertices(static_cast<LibParticleVertex*>(vertices), capacity, cursor, columns, cell_count, live_cells->bits);
}

/**
 * @brief Make room for another number of sprites on the default heap. The sprites are lost.
 * @param new_cell_count Number of sprites.
 * @param new_columns Vertices per sprite: one, and one more for every trail element.
 */
void FieldFadingSprites::resize(s32 new_cell_count, s32 new_columns)
{
    void* heap = resident_exchange_allocation_heap(0);
    LibSceneFadingSprites::resize(new_cell_count, new_columns);
    resident_exchange_allocation_heap(heap);
}

FieldMovingSprites::~FieldMovingSprites()
{
}

/**
 * @brief Animate the next live sprites, write their shapes and scale them with the object.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
 */
void FieldMovingSprites::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    LibSceneMovingSprites::advance_sprites(capacity, vertices, keep_trail_shape);
    scale_vertices(static_cast<LibParticleVertex*>(vertices), capacity, cursor, columns, cell_count, live_cells->bits);
}

/**
 * @brief Make room for another number of sprites on the default heap. The sprites are lost.
 * @param new_cell_count Number of sprites.
 * @param new_columns Vertices per sprite: one, and one more for every trail element.
 */
void FieldMovingSprites::resize(s32 new_cell_count, s32 new_columns)
{
    void* heap = resident_exchange_allocation_heap(0);
    LibSceneMovingSprites::resize(new_cell_count, new_columns);
    resident_exchange_allocation_heap(heap);
}

FieldStillSizedSprites::~FieldStillSizedSprites()
{
}

/**
 * @brief Animate the next live sprites, write their shapes and scale them with the object.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
 */
void FieldStillSizedSprites::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    LibSceneStillSizedSprites::advance_sprites(capacity, vertices, keep_trail_shape);
    scale_vertices(static_cast<LibParticleVertex*>(vertices), capacity, cursor, columns, cell_count, live_cells->bits);
}

/**
 * @brief Make room for another number of sprites on the default heap. The sprites are lost.
 * @param new_cell_count Number of sprites.
 * @param new_columns Vertices per sprite: one, and one more for every trail element.
 */
void FieldStillSizedSprites::resize(s32 new_cell_count, s32 new_columns)
{
    void* heap = resident_exchange_allocation_heap(0);
    LibSceneStillSizedSprites::resize(new_cell_count, new_columns);
    resident_exchange_allocation_heap(heap);
}

FieldStillSprites::~FieldStillSprites()
{
}

/**
 * @brief Animate the next live sprites, write their shapes and scale them with the object.
 * @param capacity Number of vertices that fit.
 * @param vertices First vertex; every cell starts a row of the grid's columns.
 * @param keep_trail_shape Whether to leave the size of the newest trail element alone.
 */
void FieldStillSprites::advance_sprites(s32 capacity, void* vertices, bool keep_trail_shape)
{
    LibSceneStillSprites::advance_sprites(capacity, vertices, keep_trail_shape);
    scale_vertices(static_cast<LibParticleVertex*>(vertices), capacity, cursor, columns, cell_count, live_cells->bits);
}

/**
 * @brief Make room for another number of sprites on the default heap. The sprites are lost.
 * @param new_cell_count Number of sprites.
 * @param new_columns Vertices per sprite: one, and one more for every trail element.
 */
void FieldStillSprites::resize(s32 new_cell_count, s32 new_columns)
{
    void* heap = resident_exchange_allocation_heap(0);
    LibSceneStillSprites::resize(new_cell_count, new_columns);
    resident_exchange_allocation_heap(heap);
}

FieldFixedStepWaterGrid::~FieldFixedStepWaterGrid()
{
}

/**
 * @brief Return the entry's type code.
 * @return 35.
 */
s32 FieldFixedStepWaterGrid::func_slot14()
{
    return 35;
}

/** @brief Destroy the scene. */
FieldScene::~FieldScene()
{
}

/**
 * @brief Create a kind 0x11 object; the shape and data are unused.
 * @param shape Unused shape.
 * @param data Unused shape data.
 * @return The new object, or null.
 */
void* FieldScene::create_emitter(u8 shape, void* data)
{
    return create_object(0x11);
}
