#include "include_asm.h"
#include "overlays/lib/particle_grid.h"
#include "overlays/lib/particle_history.h"
#include "overlays/lib/particle_step.h"
#include "overlays/lib/grid_types.h"
#include "overlays/lib/image_model.h"
#include "vu0.h"
#include "ee.h"
#include "overlays/lib/grid_frame.h"
#include "overlays/lib/grid_frame_vu0.h"
#include "overlays/lib/emission_vu0.h"
#include "overlays/lib/particle_step_vu0.h"
#include "main/resident_data.h"
#include "overlays/lib/palette_blend_channel.h"
#include "overlays/lib/skin_vu0.h"
#include "overlays/lib/texture_scroll_channel.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/model.h"
#include "overlays/lib/model_packet.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "clamp.h"
#include "gs.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/grid_emission.h"
#include "overlays/lib/morph_vu0.h"
#include "overlays/lib/bounding_sphere_vu0.h"
#include "overlays/lib/matrix_vu0.h"
#include "main/object_list.h"
#include "overlays/lib/link_vu0.h"

/** Particle cell of the 0x60-byte grids; travel holds the distance moved in xyz and the age in w. */
struct LibGridCell60View
{
    u8 unk00[0x10];
    LibGridVector4 position;
    LibGridVector4 color;
    LibGridVector4 velocity;
    LibGridVector4 acceleration;
    LibGridVector4 travel;
};

extern "C" void func_004A1D10(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A1E90(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

/**
 * @brief Step the live particles of a grid with 0x60-byte cells (colliders, trails, no color fade) into draw
 *        records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_0049B2D0(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = object->cell_count;
    active_word = words[word_index++];
    float limit = object->unk30;
    vu0_set_emission_delta(g_frame_seconds);
    bool trail = object->unk38 != 1.0f ? true : false;

    while (consumed < capacity && index < cells)
    {
        u64 active = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (active == 0)
        {
            index++;
            continue;
        }

        LibGridCell60View* cell = &static_cast<LibGridCell60View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        void* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        vu0_particle_step(travel);
        LibGridVector4* color = &cell->color;
        output->color.packed = color->packed;
        vu0_extend_bounds_vf1();
        vu0_particle_store_position(output);
        output += columns;
        consumed += columns;

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_motion(travel, position, velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1D10(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_motion_travel_length(travel, position, velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1D10(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_motion_local(travel, position, velocity, &local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1D10(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_motion(travel, position, velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, color, travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1D10(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            default:
                vu0_particle_store_motion(travel, position, velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first = output - columns;

            vu0_particle_load_position(first);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A1E90(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

typedef struct FourQuadwordCopyTargetOwnertext_0049B820
{
    u8 pad00[0x2C];
    u32 unk2C;
    u8 pad30[0x30];
    unsigned __int128 values60[4];
} FourQuadwordCopyTargetOwnertext_0049B820;
typedef struct FourQuadwordCopySourceOwnertext_0049B820
{
    u8 pad00[0x150];
    unsigned __int128 values150[4];
} FourQuadwordCopySourceOwnertext_0049B820;

/** Particle cell of the 0x80-byte grids; travel holds the distance moved in xyz and the age in w. */
struct LibGridCell80View
{
    u8 unk00[0x10];
    LibGridVector4 position;
    LibGridVector4 color;
    LibGridVector4 velocity;
    LibGridVector4 acceleration;
    LibGridVector4 travel;
    LibGridVector4 color_velocity;
    LibGridVector4 color_acceleration;
};

/** Particle cell of the 0xB0-byte grids; travel holds the distance moved in xyz and the age in w. */
struct LibGridCellB0View
{
    u8 unk00[0x10];
    LibGridVector4 position;
    LibGridVector4 color;
    LibGridVector4 velocity;
    LibGridVector4 acceleration;
    LibGridVector4 travel;
    LibGridVector4 color_velocity;
    LibGridVector4 color_acceleration;
    u8 unk80[0x30];
};

/** Particle cell of the 0x90-byte grids; travel holds the distance moved in xyz and the age in w. */
struct LibGridCell90View
{
    u8 unk00[0x10];
    LibGridVector4 position;
    LibGridVector4 color;
    LibGridVector4 velocity;
    LibGridVector4 acceleration;
    LibGridVector4 travel;
    u8 unk60[0x30];
};

// TODO: Only here for the collide call's colour argument. Written as &cell->color the argument moves are
// issued in the wrong order.
/**
 * @brief Get a 0x80-byte cell's colour vector.
 * @param cell Particle cell.
 * @return The particle's colour.
 */
static inline LibGridVector4* lib_grid_cell_color(LibGridCell80View* cell)
{
    return &cell->color;
}

/**
 * @brief Get a 0xB0-byte cell's colour vector.
 * @param cell Particle cell.
 * @return The particle's colour.
 */
static inline LibGridVector4* lib_grid_cell_color(LibGridCellB0View* cell)
{
    return &cell->color;
}

extern "C" void func_004A1320(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A14A0(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A1670(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A17F0(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A19C0(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A1B40(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

/**
 * @brief Step the live particles of a grid with 0x90-byte cells (colliders, trails, no color fade) into draw
 *        records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_0049B820(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = object->cell_count;
    active_word = words[word_index++];
    float limit = object->unk30;
    vu0_set_emission_delta(g_frame_seconds);
    bool trail = object->unk38 != 1.0f ? true : false;

    while (consumed < capacity && index < cells)
    {
        u64 active = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (active == 0)
        {
            index++;
            continue;
        }

        LibGridCell90View* cell = &static_cast<LibGridCell90View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        void* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        vu0_particle_step(travel);
        LibGridVector4* color = &cell->color;
        output->color.packed = color->packed;
        vu0_extend_bounds_vf1();
        vu0_particle_store_position(output);
        output += columns;
        consumed += columns;

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_motion(travel, position, velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A19C0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_motion_travel_length(travel, position, velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A19C0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_motion_local(travel, position, velocity, &local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A19C0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_motion(travel, position, velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, color, travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A19C0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            default:
                vu0_particle_store_motion(travel, position, velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first = output - columns;

            vu0_particle_load_position(first);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A1B40(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Step the live particles of a grid with 0x80-byte cells (color fade, colliders, trails) into draw
 *        records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_0049BD70(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = object->cell_count;
    active_word = words[word_index++];
    float limit = object->unk30;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = object->unk38 != 1.0f ? true : false;

    while (consumed < capacity && index < cells)
    {
        u64 active = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (active == 0)
        {
            index++;
            continue;
        }

        LibGridCell80View* cell = &static_cast<LibGridCell80View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        void* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        void* color = &cell->color;
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        void* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);
        vu0_particle_step_color(color_acceleration, output);
        output += columns;
        consumed += columns;

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_color_state_travel_length(travel, position, velocity, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            default:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first = output - columns;

            vu0_particle_load_position(first);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A17F0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Step the live particles of a grid with 0xB0-byte cells (color fade, colliders, trails) into draw
 *        records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_0049C3E0(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = object->cell_count;
    active_word = words[word_index++];
    float limit = object->unk30;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = object->unk38 != 1.0f ? true : false;

    while (consumed < capacity && index < cells)
    {
        u64 active = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (active == 0)
        {
            index++;
            continue;
        }

        LibGridCellB0View* cell = &static_cast<LibGridCellB0View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        void* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        void* color = &cell->color;
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        void* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);
        vu0_particle_step_color(color_acceleration, output);
        output += columns;
        consumed += columns;

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_color_state_travel_length(travel, position, velocity, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            default:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first = output - columns;

            vu0_particle_load_position(first);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A14A0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/** Swirling particle cell of the 0xF0-byte grids; travel holds the distance moved in xyz and the age in w. */
struct LibGridCellF0View
{
    u8 unk00[0x10];
    LibGridVector4 position;
    LibGridVector4 color;
    LibGridVector4 velocity;
    LibGridVector4 acceleration;
    LibGridVector4 travel;
    LibGridVector4 color_velocity;
    LibGridVector4 color_acceleration;
    LibGridVector4 angle;
    LibGridVector4 angle_velocity;
    LibGridVector4 angle_acceleration;
    LibGridVector4 radius;
    LibGridVector4 radius_velocity;
    LibGridVector4 radius_acceleration;
    LibGridVector4 swirl;
};

/** Swirling particle cell of the 0x120-byte grids; travel holds the distance moved in xyz and the age in w. */
struct LibGridCell120View
{
    u8 unk00[0x10];
    LibGridVector4 position;
    LibGridVector4 color;
    LibGridVector4 velocity;
    LibGridVector4 acceleration;
    LibGridVector4 travel;
    LibGridVector4 color_velocity;
    LibGridVector4 color_acceleration;
    LibGridVector4 angle;
    LibGridVector4 angle_velocity;
    LibGridVector4 angle_acceleration;
    LibGridVector4 radius;
    LibGridVector4 radius_velocity;
    LibGridVector4 radius_acceleration;
    LibGridVector4 swirl;
    u8 unkf0[0x30];
};

/**
 * @brief Get a 0xF0-byte cell's colour vector.
 * @param cell Particle cell.
 * @return The particle's colour.
 */
static inline LibGridVector4* lib_grid_cell_color(LibGridCellF0View* cell)
{
    return &cell->color;
}

/**
 * @brief Get a 0x120-byte cell's colour vector.
 * @param cell Particle cell.
 * @return The particle's colour.
 */
static inline LibGridVector4* lib_grid_cell_color(LibGridCell120View* cell)
{
    return &cell->color;
}

extern "C" void func_004A0FD0(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A1150(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A0C80(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A0E00(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

/**
 * @brief Step the live particles of a grid with 0xF0-byte cells (swirl, color fade, colliders, trails) into
 *        draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_0049CA60(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = object->cell_count;
    float limit = object->unk30;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = object->unk38 != 1.0f ? true : false;

    while (consumed < capacity && index < cells)
    {
        u64 active = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (active == 0)
        {
            index++;
            continue;
        }

        LibGridCellF0View* cell = &static_cast<LibGridCellF0View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        LibGridVector4* angle = &cell->angle;
        LibGridVector4* radius = &cell->radius;
        vu0_particle_load_radius(radius);
        vu0_particle_load_angle(angle);
        void* radius_velocity = &cell->radius_velocity;
        vu0_particle_load_radius_velocity(radius_velocity);
        void* angle_velocity = &cell->angle_velocity;
        vu0_particle_load_angle_velocity(angle_velocity);
        void* velocity = &cell->velocity;
        LibGridVector4* swirl = &cell->swirl;
        vu0_particle_swirl_advance(velocity);
        vu0_particle_store_radius(radius);
        vu0_particle_store_angle(angle);
        LibVector4 second;
        LibVector4 first;
        LibVector4 delta;
        lib_compute_sine_cosine_pair(angle->floats[0], &first);
        lib_compute_sine_cosine_pair(angle->floats[1], &second);
        float x = first.z * (radius->floats[0] * second.z);
        delta.x = x - swirl->floats[0];
        swirl->floats[0] = x;
        float y = radius->floats[1] * first.w;
        delta.y = y - swirl->floats[1];
        swirl->floats[1] = y;
        float z = first.z * (radius->floats[2] * second.w);
        delta.z = z - swirl->floats[2];
        swirl->floats[2] = z;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        void* color = &cell->color;
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        vu0_particle_load_color_acceleration(&cell->color_acceleration);
        vu0_particle_load_swirl_delta(&delta);
        vu0_particle_load_radius_acceleration(&cell->radius_acceleration);
        void* angle_acceleration = &cell->angle_acceleration;
        vu0_particle_load_angle_acceleration(angle_acceleration);
        vu0_particle_load_radius_velocity(radius_velocity);
        vu0_particle_load_angle_velocity(angle_velocity);
        vu0_particle_step_swirl(angle_acceleration);
        vu0_particle_store_position(output);
        vu0_particle_store_output_color(output);
        output += columns;
        consumed += columns;

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0FD0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0FD0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_swirl_state_travel_length(travel, position, velocity, color, color_velocity,
                                                             radius_velocity, angle_velocity, angle_acceleration);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0FD0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_store_radius_velocity(radius_velocity);
                vu0_particle_store_angle_velocity(angle_velocity);
                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0FD0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0FD0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            default:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first_point = output - columns;

            vu0_particle_load_position(first_point);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first_point[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A1150(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Step the live particles of a grid with 0x120-byte cells (swirl, color fade, colliders, trails) into
 *        draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_0049D260(LibGridEmitter* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = object->cell_count;
    float limit = object->unk30;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = object->unk38 != 1.0f ? true : false;

    while (consumed < capacity && index < cells)
    {
        u64 active = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (active == 0)
        {
            index++;
            continue;
        }

        LibGridCell120View* cell = &static_cast<LibGridCell120View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        LibGridVector4* angle = &cell->angle;
        LibGridVector4* radius = &cell->radius;
        vu0_particle_load_radius(radius);
        vu0_particle_load_angle(angle);
        void* radius_velocity = &cell->radius_velocity;
        vu0_particle_load_radius_velocity(radius_velocity);
        void* angle_velocity = &cell->angle_velocity;
        vu0_particle_load_angle_velocity(angle_velocity);
        void* velocity = &cell->velocity;
        LibGridVector4* swirl = &cell->swirl;
        vu0_particle_swirl_advance(velocity);
        vu0_particle_store_radius(radius);
        vu0_particle_store_angle(angle);
        LibVector4 second;
        LibVector4 first;
        LibVector4 delta;
        lib_compute_sine_cosine_pair(angle->floats[0], &first);
        lib_compute_sine_cosine_pair(angle->floats[1], &second);
        float x = first.z * (radius->floats[0] * second.z);
        delta.x = x - swirl->floats[0];
        swirl->floats[0] = x;
        float y = radius->floats[1] * first.w;
        delta.y = y - swirl->floats[1];
        swirl->floats[1] = y;
        float z = first.z * (radius->floats[2] * second.w);
        delta.z = z - swirl->floats[2];
        swirl->floats[2] = z;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        void* color = &cell->color;
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        vu0_particle_load_color_acceleration(&cell->color_acceleration);
        vu0_particle_load_swirl_delta(&delta);
        vu0_particle_load_radius_acceleration(&cell->radius_acceleration);
        void* angle_acceleration = &cell->angle_acceleration;
        vu0_particle_load_angle_acceleration(angle_acceleration);
        vu0_particle_load_radius_velocity(radius_velocity);
        vu0_particle_load_angle_velocity(angle_velocity);
        vu0_particle_step_swirl(angle_acceleration);
        vu0_particle_store_position(output);
        vu0_particle_store_output_color(output);
        output += columns;
        consumed += columns;

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0C80(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0C80(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_swirl_state_travel_length(travel, position, velocity, color, color_velocity,
                                                             radius_velocity, angle_velocity, angle_acceleration);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0C80(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_store_radius_velocity(radius_velocity);
                vu0_particle_store_angle_velocity(angle_velocity);
                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0C80(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A0C80(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            default:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first_point = output - columns;

            vu0_particle_load_position(first_point);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first_point[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A0E00(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Copy another grid's size, emission settings, frame data and the two words at 0xB0: the settings copy of
 *        LibClass175900 (vtable slot 0xB4, also inherited by LibClass175830).
 * @param object Grid to update.
 * @param other Grid to copy.
 */
extern "C" void func_0049DA60(LibGridEmitterB0* object, const LibGridEmitterB0* other)
{
    object->cell_count = other->cell_count;
    object->columns = other->columns;
    object->resize(object->cell_count, object->columns);
    object->unk28 = other->unk28;
    object->unk30 = other->unk30;
    object->unk34 = other->unk34;
    object->unk38 = other->unk38;
    object->primary_emitter = other->primary_emitter;
    object->unk4C = other->unk4C;
    object->unk4D = other->unk4D;
    object->primary_emission_flags = other->primary_emission_flags;
    object->primary_emission_count = other->primary_emission_count;
    object->secondary_emitter = other->secondary_emitter;
    object->secondary_emission_flags = other->secondary_emission_flags;
    object->secondary_emission_count = other->secondary_emission_count;
    object->unk3C = other->unk3C;
    object->frame_header = other->frame_header;
    object->frame_records = other->frame_records;
    object->unkb0 = other->unkb0;
    object->unkb4 = other->unkb4;
}

/**
 * @brief Add up the force a grid's force field gives at a point.
 * @param force Force field.
 * @param point Point.
 * @param velocity Velocity at the point.
 * @param result Receives the force.
 */
extern "C" void func_004348E0(void* force, const LibVector4* point, const LibVector4* velocity, LibVector4* result);

/**
 * @brief Step the live particles of a grid with 0x80-byte cells (force field, colliders, trails) into draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_0049DB40(LibGridEmitterB0* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = object->cell_count;
    float limit = object->unk30;
    bool trail = object->unk38 != 1.0f ? true : false;
    LibVector4 scratch;
    LibVector4 corrected;

    while (consumed < capacity && index < cells)
    {
        u64 active = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (active == 0)
        {
            index++;
            continue;
        }

        LibGridCell80View* cell = &static_cast<LibGridCell80View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        void* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        void* color = &cell->color;
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        void* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);

        if (object->unkb0 && static_cast<u8*>(object->unkb0)[0x20])
        {
            func_004348E0(object->unkb0, (LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_force(&scratch);
        }

        vu0_particle_step_with_force(color_acceleration);
        vu0_particle_store_position(output);

        if (object->unkb4)
        {
            vu0_particle_store_velocity(velocity);

            if (func_0043CBF0(static_cast<LibColliderList*>(object->unkb4), (LibVector4*)position, (LibVector4*)output,
                             (LibVector4*)velocity, &scratch, &corrected))
            {
                vu0_particle_load_bounce(&scratch);
                vu0_particle_load_position(&corrected);
                output->position.packed = *(unsigned __int128*)&corrected;
                vu0_particle_add_bounce();
            }
        }

        vu0_particle_store_output_color(output);
        output += columns;
        consumed += columns;

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_state_travel_length(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, &cell->color, travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1670(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            default:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first = output - columns;

            vu0_particle_load_position(first);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A17F0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Update a grid's force from the transform it emits from.
 * @param force Force record; its vector is at 0x10.
 * @param source Transform.
 */
extern "C" void func_004349D0(void* force, LibTransform* source);

/**
 * @brief Start a grid's emission pass: reset its cursor, copy the source's transposed transform, update its colliders
 *        and force, and load the force, frame time and color limit into VU0.
 * @param object Grid.
 * @param source Transform the grid emits from.
 */
extern "C" void func_0049E270(LibGridEmitterB0* object, LibTransform* source)
{
    object->index = 0;
    object->unk60.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    object->unk70.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    object->unk80.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    object->unk90.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (object->unkb4)
    {
        func_0043CCE0(static_cast<LibColliderList*>(object->unkb4), source);
    }

    if (object->unkb0)
    {
        func_004349D0(object->unkb0, source);
        vu0_load_grid_force(static_cast<u8*>(object->unkb0) + 0x10);
    }
    else
    {
        vu0_clear_grid_force();
    }

    vu0_clear_grid_vf10();
    vu0_set_emission_delta(g_frame_seconds);

    FieldVec4A limit(255.0f, 255.0f, 255.0f, 255.0f);
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&limit);
}

/**
 * @brief Copy another grid's size, emission settings, frame data and the two words at 0xB0: the settings copy of
 *        LibClass175760 (vtable slot 0xB4, also inherited by LibClass175690).
 * @param object Grid to update.
 * @param other Grid to copy.
 */
extern "C" void func_0049E360(LibGridEmitterB0* object, const LibGridEmitterB0* other)
{
    object->cell_count = other->cell_count;
    object->columns = other->columns;
    object->resize(object->cell_count, object->columns);
    object->unk28 = other->unk28;
    object->unk30 = other->unk30;
    object->unk34 = other->unk34;
    object->unk38 = other->unk38;
    object->primary_emitter = other->primary_emitter;
    object->unk4C = other->unk4C;
    object->unk4D = other->unk4D;
    object->primary_emission_flags = other->primary_emission_flags;
    object->primary_emission_count = other->primary_emission_count;
    object->secondary_emitter = other->secondary_emitter;
    object->secondary_emission_flags = other->secondary_emission_flags;
    object->secondary_emission_count = other->secondary_emission_count;
    object->unk3C = other->unk3C;
    object->frame_header = other->frame_header;
    object->frame_records = other->frame_records;
    object->unkb0 = other->unkb0;
    object->unkb4 = other->unkb4;
}

/**
 * @brief Step the live particles of a grid with 0xB0-byte cells (force field, colliders, trails) into draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_0049E440(LibGridEmitterB0* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = object->index;
    s32 columns = object->columns;
    u64* words = object->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = object->cell_count;
    float limit = object->unk30;
    bool trail = object->unk38 != 1.0f ? true : false;
    LibVector4 scratch;
    LibVector4 corrected;

    while (consumed < capacity && index < cells)
    {
        u64 active = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (active == 0)
        {
            index++;
            continue;
        }

        LibGridCellB0View* cell = &static_cast<LibGridCellB0View*>(object->cells)[index];
        void* position = &cell->position;
        vu0_particle_load_position(position);
        void* velocity = &cell->velocity;
        vu0_particle_load_velocity(velocity);
        void* travel = &cell->travel;
        vu0_particle_load_travel(travel);
        void* acceleration = &cell->acceleration;
        vu0_particle_load_acceleration(acceleration);
        void* color = &cell->color;
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        void* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);

        if (object->unkb0 && static_cast<u8*>(object->unkb0)[0x20])
        {
            func_004348E0(object->unkb0, (LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_force(&scratch);
        }

        vu0_particle_step_with_force(color_acceleration);
        vu0_particle_store_position(output);

        if (object->unkb4)
        {
            vu0_particle_store_velocity(velocity);

            if (func_0043CBF0(static_cast<LibColliderList*>(object->unkb4), (LibVector4*)position, (LibVector4*)output,
                             (LibVector4*)velocity, &scratch, &corrected))
            {
                vu0_particle_load_bounce(&scratch);
                vu0_particle_load_position(&corrected);
                output->position.packed = *(unsigned __int128*)&corrected;
                vu0_particle_add_bounce();
            }
        }

        vu0_particle_store_output_color(output);
        output += columns;
        consumed += columns;

        switch (object->unk4C)
        {
            case 1:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 2:
            {
                LibVector4 length;

                vu0_particle_store_state_travel_length(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_travel_length(&length);

                if (!(length.x < limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&object->unk60);
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (D_001B6540 && D_001B6540->collide(reinterpret_cast<const LibVector4*>(&object->unk60), position, &cell->color, travel, limit))
                {
                    object->active->clear_bit(index);

                    if (object->primary_emitter)
                    {
                        func_004A1320(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            default:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                break;
        }

        if (trail)
        {
            LibGridParticleOutput20* first = output - columns;

            vu0_particle_load_position(first);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (object->secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A14A0(object, (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    object->index = index;
    return consumed;
}

/**
 * @brief Start a grid's emission pass: reset its cursor, copy the source's transposed transform, update its colliders
 *        and force, and load the force, frame time and color limit into VU0.
 * @param object Grid.
 * @param source Transform the grid emits from.
 */
extern "C" void func_0049EB80(LibGridEmitterB0* object, LibTransform* source)
{
    object->index = 0;
    object->unk60.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    object->unk70.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    object->unk80.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    object->unk90.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (object->unkb4)
    {
        func_0043CCE0(static_cast<LibColliderList*>(object->unkb4), source);
    }

    if (object->unkb0)
    {
        func_004349D0(object->unkb0, source);
        vu0_load_grid_force(static_cast<u8*>(object->unkb0) + 0x10);
    }
    else
    {
        vu0_clear_grid_force();
    }

    vu0_clear_grid_vf10();
    vu0_set_emission_delta(g_frame_seconds);

    FieldVec4A limit(255.0f, 255.0f, 255.0f, 255.0f);
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&limit);
}

/**
 * @brief Copy another grid's size, emission settings and storage settings.
 * @param source Grid to copy.
 */
void LibClass177090::copy_settings(const LibClass173A40* source)
{
    const LibClass177090* other = static_cast<const LibClass177090*>(source);

    unk0c = other->unk0c;
    unk10 = other->unk10;
    resize(unk0c, unk10);
    unk28 = other->unk28;
    unk30 = other->unk30;
    unk34 = other->unk34;
    unk38 = other->unk38;
    unk48 = other->unk48;
    unk4c = other->unk4c;
    unk4d = other->unk4d;
    unk4e = other->unk4e;
    unk4f = other->unk4f;
    unk50 = other->unk50;
    unk54 = other->unk54;
    unk55 = other->unk55;
    unk3c = other->unk3c;
    unka0 = other->unka0;
    unka4 = other->unka4;
    unkb8 = other->unkb8;
    unkbc = other->unkbc;
    unkc0 = other->unkc0;
    unkc4 = other->unkc4;
    unkc8 = other->unkc8;
    // TODO: The copy marks its own storage borrowed by storing the same pointers back. I think this was
    // an inline setter given unkb0 and unkb4, but every helper form I tried loads them in the other order.
    u8* first = unkb0;
    LibClass173490Entry* second = unkb4;
    unkc9 = 1;
    unkb0 = first;
    unkb4 = second;
    unkc4 = 0;
}

extern "C" void func_004A08F0(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

extern "C" void func_004A0A70(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale);

/**
 * @brief Run each live particle's script and step it (force field, colliders, swirl, color jitter, trails) into
 *        draw records.
 * @param object Grid.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
extern "C" s32 func_0049ED80(LibClass177090* object, s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    LibVector4 scratch;
    LibVector4 corrected;
    s32 index = object->unk2c;
    s32 columns = object->unk10;
    u64* words = object->unk1c->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = object->unk0c;
    float limit = object->unk30;
    bool trail = object->unk38 != 0.0f ? true : false;

    while (consumed < capacity && index < cells)
    {
        u64 active = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (active == 0)
        {
            index++;
            continue;
        }

        LibVector4 second;
        LibVector4 first;
        LibVector4 delta;
        u8 stop_on_hit = 0;
        LibClass1741F8* element = &object->unk14[index];
        LibGridParticleCell* cell = reinterpret_cast<LibGridParticleCell*>(element);
        void* acceleration = &cell->acceleration;
        void* position = &cell->position;
        s32 state = 0;
        void* velocity = &cell->velocity;
        void* travel = &cell->travel;
        void* color = &cell->color;

        while (state != 2)
        {
            s32 wait = cell->wait_mode;

            if (wait == 0)
            {
                s32 pc = cell->script_pc;

                while (state == 0)
                {
                    LibClass173490Entry* arg = &object->unkb4[pc];

                    switch (object->unkb0[pc])
                    {
                    case 1:
                        cell->velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case 2:
                        cell->acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case 3:
                        cell->angle_velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case 4:
                        cell->angle_acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case 5:
                        cell->radius_velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case 6:
                        cell->radius_acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case 7:
                        cell->acceleration.floats[0] = arg->x * cell->velocity.floats[0];
                        cell->acceleration.floats[1] = arg->y * cell->velocity.floats[1];
                        cell->acceleration.floats[2] = arg->z * cell->velocity.floats[2];
                        break;
                    case 8:
                        cell->angle_acceleration.floats[0] = arg->x * cell->angle_velocity.floats[0];
                        cell->angle_acceleration.floats[1] = arg->y * cell->angle_velocity.floats[1];
                        cell->angle_acceleration.floats[2] = arg->z * cell->angle_velocity.floats[2];
                        break;
                    case 9:
                        cell->radius_acceleration.floats[0] = arg->x * cell->radius_velocity.floats[0];
                        cell->radius_acceleration.floats[1] = arg->y * cell->radius_velocity.floats[1];
                        cell->radius_acceleration.floats[2] = arg->z * cell->radius_velocity.floats[2];
                        break;
                    case 10:
                        cell->flags |= 2;
                        break;
                    case 11:
                        cell->flags &= ~2;
                        break;
                    case 12:
                        cell->color_velocity.packed = *(unsigned __int128*)arg;
                        break;
                    case 13:
                        cell->color_acceleration.packed = *(unsigned __int128*)arg;
                        break;
                    case 14:
                        cell->color_acceleration.floats[0] = arg->x * cell->color_velocity.floats[0];
                        cell->color_acceleration.floats[1] = arg->y * cell->color_velocity.floats[1];
                        cell->color_acceleration.floats[2] = arg->z * cell->color_velocity.floats[2];
                        cell->color_acceleration.floats[3] = arg->w * cell->color_velocity.floats[3];
                        break;
                    case 15:
                        cell->color_mode = 0;
                        break;
                    case 16:
                        cell->color_mode = 1;
                        cell->unkf0.packed = *(unsigned __int128*)arg;
                        break;
                    case 17:
                        cell->color_mode = 2;
                        cell->unkf0.packed = *(unsigned __int128*)arg;
                        break;
                    case 18:
                    {
                        cell->color_mode = 2;
                        cell->unk100.packed = *(unsigned __int128*)arg;
                        lib_grid_clear_vector(&cell->unk110);
                        lib_grid_clear_vector(&cell->unk120);
                        break;
                    }
                    case 19:
                        state = 2;
                        break;
                    case 20:
                        state = 1;
                        cell->wait_mode = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 21:
                        cell->wait_mode = 2;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 22:
                        state = 1;
                        cell->wait_mode = 3;
                        break;
                    case 23:
                        state = 1;
                        cell->wait_mode = 4;
                        break;
                    case 24:
                        cell->wait_mode = 5;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 25:
                        state = 1;
                        cell->wait_mode = 6;
                        break;
                    case 26:
                        state = 1;
                        cell->wait_mode = 7;
                        break;
                    case 27:
                        cell->wait_mode = 8;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 28:
                        cell->wait_mode = 9;
                        state = 1;
                        cell->wait_value = arg->w;
                        break;
                    case 29:
                        if (object->unk48)
                        {
                            object->unk4f = (s32)arg->w;
                            func_004A08F0(reinterpret_cast<LibGridEmitter*>(object), (LibVector4*)position, (LibVector4*)velocity,
                                          (LibVector4*)acceleration, (LibVector4*)color);
                        }

                        break;
                    case 30:
                        static_cast<LibGridFrameMotion*>(reinterpret_cast<LibGridCell170*>(element))->rate.floats[0] = arg->w;
                        break;
                    case 31:
                    {
                        LibGridFrameMotion* motion = static_cast<LibGridFrameMotion*>(reinterpret_cast<LibGridCell170*>(element));
                        motion->rate.floats[1] = arg->x;
                        motion->rate.floats[2] = arg->y;
                        break;
                    }
                    case 32:
                    {
                        LibGridVector4* target = &cell->velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 33:
                    {
                        LibGridVector4* target = &cell->acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 34:
                    {
                        LibGridVector4* target = &cell->angle_velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 35:
                    {
                        LibGridVector4* target = &cell->angle_acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 36:
                    {
                        LibGridVector4* target = &cell->radius_velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 37:
                    {
                        LibGridVector4* target = &cell->radius_acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        break;
                    }
                    case 38:
                    {
                        LibGridVector4* target = &cell->color_velocity;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        target->floats[3] += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case 39:
                    {
                        LibGridVector4* target = &cell->color_acceleration;
                        target->floats[0] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[1] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        target->floats[2] += arg->z * (vu0_random_next() - 1.0f) - 0.5f * arg->z;
                        target->floats[3] += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case 40:
                    {
                        LibGridFrameMotion* motion = static_cast<LibGridFrameMotion*>(reinterpret_cast<LibGridCell170*>(element));
                        LibGridVector4* target = &motion->rate;
                        target->floats[0] += arg->w * (vu0_random_next() - 1.0f) - 0.5f * arg->w;
                        break;
                    }
                    case 41:
                    {
                        LibGridFrameMotion* motion = static_cast<LibGridFrameMotion*>(reinterpret_cast<LibGridCell170*>(element));
                        LibGridVector4* target = &motion->rate;
                        target->floats[1] += arg->x * (vu0_random_next() - 1.0f) - 0.5f * arg->x;
                        target->floats[2] += arg->y * (vu0_random_next() - 1.0f) - 0.5f * arg->y;
                        break;
                    }
                    }

                    if (state == 2)
                    {
                        object->unk1c->clear_bit(index);
                    }
                    else
                    {
                        pc++;
                    }
                }

                cell->script_pc = pc;
            }
            else
            {
                state = 0;

                if (!(reinterpret_cast<float*>(travel)[3] < limit))
                {
                    wait = 0;
                }

                switch (wait)
                {
                case 1:
                {
                    float value = cell->wait_value;

                    if (!(reinterpret_cast<float*>(travel)[3] < value))
                    {
                        wait = 0;
                    }

                    break;
                }
                case 2:
                {
                    LibVector4 length;
                    vu0_particle_load_travel(travel);
                    vu0_particle_squared_travel();
                    vu0_particle_store_squared_travel(&length);

                    if (!(length.x < cell->wait_value))
                    {
                        wait = 0;
                    }

                    break;
                }
                case 3:
                    if (reinterpret_cast<float*>(color)[3] < 1.0f)
                    {
                        wait = 0;
                    }

                    break;
                case 4:
                    if (reinterpret_cast<float*>(color)[0] < 1.0f && reinterpret_cast<float*>(color)[1] < 1.0f &&
                        reinterpret_cast<float*>(color)[2] < 1.0f)
                    {
                        wait = 0;
                    }

                    break;
                case 5:
                    if (reinterpret_cast<s32*>(position)[3] > (s32)cell->wait_value)
                    {
                        wait = 0;
                    }

                    break;
                case 6:
                    stop_on_hit = 1;
                    break;
                case 7:
                {
                    LibVector4 local;
                    vu0_particle_point_through(position, object->unk60, &local);

                    if (D_001B654C->height(&local, 0) <= local.y)
                    {
                        wait = 0;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case 8:
                {
                    LibVector4 local;
                    vu0_particle_point_through(position, object->unk60, &local);

                    if (!(local.y < cell->wait_value))
                    {
                        wait = 0;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case 9:
                    if (D_001B6540 && D_001B6540->collide(object->unk60, reinterpret_cast<const LibVector4*>(position), lib_grid_particle_color(cell), travel, limit))
                    {
                        wait = 0;
                    }

                    break;
                }

                if (wait != 0)
                {
                    break;
                }

                cell->wait_mode = 0;
            }
        }

        if (object->unkc8)
        {
            LibGridVector4* radius = &cell->radius;
            LibGridVector4* angle = &cell->angle;
            vu0_particle_load_radius(radius);
            vu0_particle_load_angle(angle);
            LibGridVector4* radius_velocity = &cell->radius_velocity;
            vu0_particle_load_radius_velocity(radius_velocity);
            LibGridVector4* angle_velocity = &cell->angle_velocity;
            vu0_particle_load_angle_velocity(angle_velocity);
            LibGridVector4* swirl = &cell->swirl;
            vu0_particle_swirl_advance(&cell->velocity);
            vu0_particle_store_radius(radius);
            vu0_particle_store_angle(angle);
            lib_compute_sine_cosine_pair(angle->floats[0], &first);
            lib_compute_sine_cosine_pair(angle->floats[1], &second);
            float x = first.z * (radius->floats[0] * second.z);
            delta.x = x - swirl->floats[0];
            swirl->floats[0] = x;
            float y = radius->floats[1] * first.w;
            delta.y = y - swirl->floats[1];
            swirl->floats[1] = y;
            float z = first.z * (radius->floats[2] * second.w);
            delta.z = z - swirl->floats[2];
            swirl->floats[2] = z;
            vu0_particle_load_swirl_delta(&delta);
            vu0_particle_load_radius_velocity(radius_velocity);
            vu0_particle_load_radius_acceleration(&cell->radius_acceleration);
            vu0_particle_load_angle_velocity(angle_velocity);
            vu0_particle_load_angle_acceleration(&cell->angle_acceleration);
            vu0_particle_swirl_accelerate();
            vu0_particle_store_radius_velocity(radius_velocity);
            vu0_particle_store_angle_velocity(angle_velocity);
        }
        else
        {
            vu0_particle_clear_swirl_delta();
        }

        s32 mode = cell->color_mode;

        if (mode)
        {
            LibGridVector4* range = &cell->unkf0;

            if (mode == 1)
            {
                LibVector4 offset;
                offset.x = range->floats[0] * (vu0_random_next() - 1.0f) - 0.5f * range->floats[0];
                offset.y = range->floats[1] * (vu0_random_next() - 1.0f) - 0.5f * range->floats[1];
                offset.z = range->floats[2] * (vu0_random_next() - 1.0f) - 0.5f * range->floats[2];
                offset.w = range->floats[3] * (vu0_random_next() - 1.0f) - 0.5f * range->floats[3];
                vu0_particle_load_color_offset(&offset);
            }
            else
            {
                LibVector4 rotation;
                LibVector4 saved;
                LibGridVector4* base = &cell->unk100;
                LibGridVector4* angles = &cell->unk120;
                vu0_particle_load_spin_angles(angles);
                vu0_particle_save_swirl_delta(&saved);
                func_004CA090((FieldVec4A*)&rotation, angles->floats[0], angles->floats[1], angles->floats[2]);
                rotation.w = lib_sine_degree9(angles->floats[3]);
                vu0_particle_load_swirl_delta(&saved);
                vu0_particle_clear_script_force();
                vu0_particle_load_spin_rate(range);
                vu0_particle_load_spin_rotation(&rotation);
                vu0_particle_load_spin_offset(base);
                LibGridVector4* rotated = &cell->unk110;
                vu0_particle_load_spin_previous(rotated);
                vu0_particle_spin();
                vu0_particle_store_spin_angles(angles);
                vu0_particle_store_spin_offset(rotated);
            }
        }
        else
        {
            vu0_particle_clear_color_offset();
        }

        vu0_particle_load_position(position);
        vu0_particle_load_velocity(velocity);
        vu0_particle_load_acceleration(acceleration);
        vu0_particle_load_travel(travel);
        vu0_particle_load_color(color);
        void* color_velocity = &cell->color_velocity;
        vu0_particle_load_color_velocity(color_velocity);
        void* color_acceleration = &cell->color_acceleration;
        vu0_particle_load_color_acceleration(color_acceleration);

        if (object->unkb8 && static_cast<u8*>(object->unkb8)[0x20])
        {
            func_004348E0(object->unkb8, (LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_script_force(&scratch);
        }

        vu0_particle_step_scripted(color_acceleration);
        vu0_particle_store_position(output);

        if (object->unkbc)
        {
            vu0_particle_store_velocity(velocity);

            if (func_0043CBF0(static_cast<LibColliderList*>(object->unkbc), (LibVector4*)position, (LibVector4*)output,
                              (LibVector4*)velocity, &scratch, &corrected))
            {
                if (stop_on_hit)
                {
                    cell->wait_mode = 0;
                }

                vu0_particle_load_bounce(&scratch);
                vu0_particle_load_position(&corrected);
                output->position.packed = *(unsigned __int128*)&corrected;
                vu0_particle_add_bounce();
            }
        }

        vu0_particle_store_output_color(output);
        vu0_particle_store_travel(travel);
        vu0_particle_store_position(position);
        vu0_particle_store_velocity(velocity);
        vu0_particle_store_acceleration(acceleration);
        vu0_particle_store_color(color);
        vu0_particle_store_color_velocity(color_velocity);

        if (trail)
        {
            vu0_particle_load_position(output);
            vu0_particle_trail_start(object->unk38);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&output[i]);
            }
        }

        if (object->unk50 && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A0A70(reinterpret_cast<LibGridEmitter*>(object), (LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        output += columns;
        consumed += columns;
        index++;
    }

    object->unk2c = index;
    return consumed;
}

/**
 * @brief Start the grid's emission pass: reset its cursor, copy the source's transposed transform, update its
 *        colliders and force, and load the force, frame time and color limit into VU0.
 * @param object Grid.
 * @param source Transform the grid emits from.
 */
extern "C" void func_004A02D0(LibClass177090* object, LibTransform* source)
{
    object->unk2c = 0;
    *reinterpret_cast<unsigned __int128*>(&object->unk60[0]) =
        reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    *reinterpret_cast<unsigned __int128*>(&object->unk60[1]) =
        reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    *reinterpret_cast<unsigned __int128*>(&object->unk60[2]) =
        reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    *reinterpret_cast<unsigned __int128*>(&object->unk60[3]) =
        reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (object->unkbc)
    {
        func_0043CCE0(static_cast<LibColliderList*>(object->unkbc), source);
    }

    if (object->unkb8)
    {
        func_004349D0(object->unkb8, source);
        vu0_load_grid_force_vf18(static_cast<u8*>(object->unkb8) + 0x10);
    }
    else
    {
        vu0_clear_grid_force_vf18();
    }

    vu0_clear_grid_vf17();
    vu0_set_emission_delta(g_frame_seconds);

    FieldVec4A limit(255.0f, 255.0f, 255.0f, 255.0f);
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&limit);
}

/** @brief Free the storage unless it's borrowed, then destroy the grid. */
LibClass177090::~LibClass177090()
{
    if (!unkc9)
    {
        delete[] unkb0;
        delete[] unkb4;
    }
}

/** @brief Start with no storage. */
LibClass177090::LibClass177090()
{
    unkc8 = 0;
    unkc9 = 0;
    unkb8 = 0;
    unkbc = 0;
    unkb0 = 0;
    unkb4 = 0;
}

/** @brief Start with no storage. */
LibClass174120::LibClass174120()
{
    unkc8 = 0;
    unkc9 = 0;
    unkb8 = 0;
    unkbc = 0;
    unkb0 = 0;
    unkb4 = 0;
}

/**
 * @brief Copy another grid's size and emission settings.
 * @param source Grid to copy.
 */
void LibClass176FC0::copy_settings(const LibClass173A40* source)
{
    const LibClass176FC0* other = static_cast<const LibClass176FC0*>(source);

    unk0c = other->unk0c;
    unk10 = other->unk10;
    resize(unk0c, unk10);
    unk28 = other->unk28;
    unk30 = other->unk30;
    unk34 = other->unk34;
    unk38 = other->unk38;
    unk48 = other->unk48;
    unk4c = other->unk4c;
    unk4d = other->unk4d;
    unk4e = other->unk4e;
    unk4f = other->unk4f;
    unk50 = other->unk50;
    unk54 = other->unk54;
    unk55 = other->unk55;
    unk3c = other->unk3c;
    unka0 = other->unka0;
    unka4 = other->unka4;
}

void func_004A06B0(void* object, const void* source)
{
    FourQuadwordCopyTargetOwnertext_0049B820* receiver = static_cast<FourQuadwordCopyTargetOwnertext_0049B820*>(object);
    const FourQuadwordCopySourceOwnertext_0049B820* values = static_cast<const FourQuadwordCopySourceOwnertext_0049B820*>(source);
    receiver->unk2C = 0;
    receiver->values60[0] = values->values150[0];
    receiver->values60[1] = values->values150[1];
    receiver->values60[2] = values->values150[2];
    receiver->values60[3] = values->values150[3];
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass1771A0::copy_settings(const LibClass173A40* source)
{
    unk0c = source->unk0c;
    unk10 = source->unk10;
    resize(unk0c, unk10);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass177270::copy_settings(const LibClass173A40* source)
{
    unk0c = source->unk0c;
    unk10 = source->unk10;
    resize(unk0c, unk10);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass177340::copy_settings(const LibClass173A40* source)
{
    unk0c = source->unk0c;
    unk10 = source->unk10;
    resize(unk0c, unk10);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass177410::copy_settings(const LibClass173A40* source)
{
    unk0c = source->unk0c;
    unk10 = source->unk10;
    resize(unk0c, unk10);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass1774E0::copy_settings(const LibClass173A40* source)
{
    unk0c = source->unk0c;
    unk10 = source->unk10;
    resize(unk0c, unk10);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass1775B0::copy_settings(const LibClass173A40* source)
{
    unk0c = source->unk0c;
    unk10 = source->unk10;
    resize(unk0c, unk10);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass177680::copy_settings(const LibClass173A40* source)
{
    unk0c = source->unk0c;
    unk10 = source->unk10;
    resize(unk0c, unk10);
}

void func_004A08A0(void* object)
{
}

s32 func_004A08B0(void* object)
{
    return 1;
}

typedef struct MappedEntry004A08C0
{
    u8 unk00[0x140];
} MappedEntry004A08C0;

typedef struct MappedOwner004A08C0
{
    u8 unk00[0x14];
    MappedEntry004A08C0* entries;
} MappedOwner004A08C0;

extern "C" void* func_004A08C0(const void* object, s32 index)
{
    const MappedOwner004A08C0* owner = (const MappedOwner004A08C0*)object;
    MappedEntry004A08C0* item = &owner->entries[index];
    void* result = item;

    if (item != 0)
    {
        result = (u8*)item + 0x140;
    }

    return result;
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A08F0(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A0A70(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(grid, position, first_offset, second_offset, color_scale);
}

void func_004A0C40(void* object)
{
}

s32 func_004A0C50(void* object)
{
    return 0;
}

void func_004A0C60(void* object)
{
}

s32 func_004A0C70(void* object)
{
    return 0;
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A0C80(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A0E00(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A0FD0(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A1150(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A1320(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A14A0(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A1670(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A17F0(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A19C0(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A1B40(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A1D10(LibGridEmitter* grid, const LibVector4* position, const LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(grid, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param grid Grid.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
extern "C" void func_004A1E90(LibGridEmitter* grid, const LibVector4* position, LibVector4* first_offset,
                              const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(grid, position, first_offset, second_offset, color_scale);
}

/** @brief Start with no storage. */
LibClass174240::LibClass174240()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
}

/** @brief Start with no storage. */
LibClass177750::LibClass177750()
{
    unk04 = 0;
    unk14 = 0;
    unk18 = 0;
    unk1c = 0;
    unk20 = 0;
    unk24 = 0;
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibClass177750::~LibClass177750()
{
    delete[] unk18;
    delete unk1c;
    delete[] unk24;
}

float func_004A2200(void* object)
{
    return 1.0f;
}

float func_004A2210(void* object)
{
    return 1.0f;
}

float func_004A2220(void* object)
{
    return 1.0f;
}

float func_004A2230(void* object)
{
    return 1.0f;
}

float func_004A2240(void* object)
{
    return 1.0f;
}

float func_004A2250(void* object)
{
    return 1.0f;
}

float func_004A2260(void* object)
{
    return 1.0f;
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass177750::copy_settings(const LibClass173A40* source)
{
    unk0c = source->unk0c;
    unk10 = source->unk10;
    resize(unk0c, unk10);
}

/** @brief Destroy the list receiver and its sentinel. */
inline LibListReceiver::~LibListReceiver()
{
}
