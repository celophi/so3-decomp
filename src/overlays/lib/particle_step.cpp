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
#include "overlays/lib/counted_list_inlines.h"
#include "overlays/lib/lights.h"

/**
 * @brief Step the live particles of a grid with 0x60-byte cells (colliders, trails, no color fade) into draw
 *        records.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 LibGridEmitter::func_0049B2D0(s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = this->index;
    s32 columns = this->columns;
    u64* words = this->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = cell_count;
    active_word = words[word_index++];
    float limit = emission_value;
    vu0_set_emission_delta(g_frame_seconds);
    bool trail = trail_spacing != 1.0f ? true : false;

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

        LibGridCell60View* cell = &static_cast<LibGridCell60View*>(this->cells)[index];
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

        switch (emission_kind)
        {
            case 1:
                vu0_particle_store_motion(travel, position, velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1D10((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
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
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1D10((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&unk60);
                vu0_particle_store_motion_local(travel, position, velocity, &local);

                if (limit <= local.y)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1D10((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_motion(travel, position, velocity);

                if (g_grid_collider && g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&unk60), position, color, travel, limit))
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1D10((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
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
            vu0_particle_trail_start(trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A1E90((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    this->index = index;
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

/**
 * @brief Step the live particles of a grid with 0x90-byte cells (colliders, trails, no color fade) into draw
 *        records.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 LibGridEmitter::func_0049B820(s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = this->index;
    s32 columns = this->columns;
    u64* words = this->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = cell_count;
    active_word = words[word_index++];
    float limit = emission_value;
    vu0_set_emission_delta(g_frame_seconds);
    bool trail = trail_spacing != 1.0f ? true : false;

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

        LibGridCell90View* cell = &static_cast<LibGridCell90View*>(this->cells)[index];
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

        switch (emission_kind)
        {
            case 1:
                vu0_particle_store_motion(travel, position, velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A19C0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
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
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A19C0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&unk60);
                vu0_particle_store_motion_local(travel, position, velocity, &local);

                if (limit <= local.y)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A19C0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_motion(travel, position, velocity);

                if (g_grid_collider && g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&unk60), position, color, travel, limit))
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A19C0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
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
            vu0_particle_trail_start(trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A1B40((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    this->index = index;
    return consumed;
}

/**
 * @brief Step the live particles of a grid with 0x80-byte cells (color fade, colliders, trails) into draw
 *        records.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 LibGridEmitter::func_0049BD70(s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = this->index;
    s32 columns = this->columns;
    u64* words = this->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = cell_count;
    active_word = words[word_index++];
    float limit = emission_value;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = trail_spacing != 1.0f ? true : false;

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

        LibGridCell80View* cell = &static_cast<LibGridCell80View*>(this->cells)[index];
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

        switch (emission_kind)
        {
            case 1:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (g_grid_collider &&
                    g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
            vu0_particle_trail_start(trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A17F0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    this->index = index;
    return consumed;
}

/**
 * @brief Step the live particles of a grid with 0xB0-byte cells (color fade, colliders, trails) into draw
 *        records.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 LibGridEmitter::func_0049C3E0(s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = this->index;
    s32 columns = this->columns;
    u64* words = this->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells = cell_count;
    active_word = words[word_index++];
    float limit = emission_value;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = trail_spacing != 1.0f ? true : false;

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

        LibGridCellB0View* cell = &static_cast<LibGridCellB0View*>(this->cells)[index];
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

        switch (emission_kind)
        {
            case 1:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);

                if (g_grid_collider &&
                    g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
            vu0_particle_trail_start(trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A14A0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    this->index = index;
    return consumed;
}

/**
 * @brief Step the live particles of a grid with 0xF0-byte cells (swirl, color fade, colliders, trails) into
 *        draw records.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 LibGridEmitter::func_0049CA60(s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = this->index;
    s32 columns = this->columns;
    u64* words = this->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = cell_count;
    float limit = emission_value;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = trail_spacing != 1.0f ? true : false;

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

        LibGridCellF0View* cell = &static_cast<LibGridCellF0View*>(this->cells)[index];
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

        switch (emission_kind)
        {
            case 1:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0FD0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0FD0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0FD0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_store_radius_velocity(radius_velocity);
                vu0_particle_store_angle_velocity(angle_velocity);
                vu0_particle_to_local(&unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0FD0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (g_grid_collider &&
                    g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0FD0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
            vu0_particle_trail_start(trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first_point[i]);
            }
        }

        if (secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A1150((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    this->index = index;
    return consumed;
}

/**
 * @brief Step the live particles of a grid with 0x120-byte cells (swirl, color fade, colliders, trails) into
 *        draw records.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 LibGridEmitter::func_0049D260(s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = this->index;
    s32 columns = this->columns;
    u64* words = this->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = cell_count;
    float limit = emission_value;
    vu0_set_emission_delta(g_frame_seconds);
    LibVector4 ceiling;
    ceiling.x = 255.0f;
    ceiling.y = 255.0f;
    ceiling.z = 255.0f;
    ceiling.w = 255.0f;
    vu0_clear_grid_vf30();
    vu0_load_grid_color_limit(&ceiling);
    bool trail = trail_spacing != 1.0f ? true : false;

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

        LibGridCell120View* cell = &static_cast<LibGridCell120View*>(this->cells)[index];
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

        switch (emission_kind)
        {
            case 1:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0C80((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0C80((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0C80((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_store_radius_velocity(radius_velocity);
                vu0_particle_store_angle_velocity(angle_velocity);
                vu0_particle_to_local(&unk60);
                vu0_particle_store_color_state(travel, position, velocity, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0C80((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_swirl_state(travel, position, velocity, color, color_velocity, radius_velocity,
                                               angle_velocity);

                if (g_grid_collider &&
                    g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&unk60), position, lib_grid_cell_color(cell), travel, limit))
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A0C80((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
            vu0_particle_trail_start(trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first_point[i]);
            }
        }

        if (secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A0E00((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    this->index = index;
    return consumed;
}

/**
 * @brief Copy another grid's size, emission settings, frame data and the two words at 0xB0: the settings copy of
 *        LibKind4Particles80 (vtable slot 0xB4, also inherited by LibSceneKind4Particles80).
 * @param other Grid to copy.
 */
void LibGridEmitterB0::func_0049DA60(const LibGridEmitterB0* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
    particle_size = other->particle_size;
    emission_value = other->emission_value;
    trail_alpha_step = other->trail_alpha_step;
    trail_spacing = other->trail_spacing;
    primary_emitter = other->primary_emitter;
    emission_kind = other->emission_kind;
    trail_color_mode = other->trail_color_mode;
    primary_emission_flags = other->primary_emission_flags;
    primary_emission_count = other->primary_emission_count;
    secondary_emitter = other->secondary_emitter;
    secondary_emission_flags = other->secondary_emission_flags;
    secondary_emission_count = other->secondary_emission_count;
    secondary_emission_interval = other->secondary_emission_interval;
    frame_header = other->frame_header;
    frame_records = other->frame_records;
    lights = other->lights;
    colliders = other->colliders;
}

/**
 * @brief Step the live particles of a grid with 0x80-byte cells (force field, colliders, trails) into draw records.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 LibGridEmitterB0::func_0049DB40(s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = this->index;
    s32 columns = this->columns;
    u64* words = this->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = cell_count;
    float limit = emission_value;
    bool trail = trail_spacing != 1.0f ? true : false;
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

        LibGridCell80View* cell = &static_cast<LibGridCell80View*>(this->cells)[index];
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

        if (lights && lights->has_positional)
        {
            lights->sum_lights((LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_force(&scratch);
        }

        vu0_particle_step_with_force(color_acceleration);
        vu0_particle_store_position(output);

        if (colliders)
        {
            vu0_particle_store_velocity(velocity);

            if (lib_collide_moving_point(colliders, (LibVector4*)position, (LibVector4*)output,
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

        switch (emission_kind)
        {
            case 1:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&unk60);
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (g_grid_collider && g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&unk60), position, &cell->color, travel, limit))
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1670((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
            vu0_particle_trail_start(trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A17F0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    this->index = index;
    return consumed;
}

/**
 * @brief Start a grid's emission pass: reset its cursor, copy the source's transposed transform, update its colliders
 *        and force, and load the force, frame time and color limit into VU0.
 * @param source Transform the grid emits from.
 */
void LibGridEmitterB0::func_0049E270(LibTransform* source)
{
    index = 0;
    unk60.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    unk70.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    unk80.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    unk90.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (colliders)
    {
        colliders->run_against(source);
    }

    if (lights)
    {
        lights->transform_into(source);
        vu0_load_grid_force(&lights->ambient);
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
 * @param other Grid to copy.
 */
void LibGridEmitterB0::func_0049E360(const LibGridEmitterB0* other)
{
    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
    particle_size = other->particle_size;
    emission_value = other->emission_value;
    trail_alpha_step = other->trail_alpha_step;
    trail_spacing = other->trail_spacing;
    primary_emitter = other->primary_emitter;
    emission_kind = other->emission_kind;
    trail_color_mode = other->trail_color_mode;
    primary_emission_flags = other->primary_emission_flags;
    primary_emission_count = other->primary_emission_count;
    secondary_emitter = other->secondary_emitter;
    secondary_emission_flags = other->secondary_emission_flags;
    secondary_emission_count = other->secondary_emission_count;
    secondary_emission_interval = other->secondary_emission_interval;
    frame_header = other->frame_header;
    frame_records = other->frame_records;
    lights = other->lights;
    colliders = other->colliders;
}

/**
 * @brief Step the live particles of a grid with 0xB0-byte cells (force field, colliders, trails) into draw records.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 LibGridEmitterB0::func_0049E440(s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    s32 index = this->index;
    s32 columns = this->columns;
    u64* words = this->active->bits;
    u64 mask = (u64)1 << (index & 63);
    s32 word_index = index / 64;
    u64 active_word;
    s32 cells;
    active_word = words[word_index++];
    cells = cell_count;
    float limit = emission_value;
    bool trail = trail_spacing != 1.0f ? true : false;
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

        LibGridCellB0View* cell = &static_cast<LibGridCellB0View*>(this->cells)[index];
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

        if (lights && lights->has_positional)
        {
            lights->sum_lights((LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_force(&scratch);
        }

        vu0_particle_step_with_force(color_acceleration);
        vu0_particle_store_position(output);

        if (colliders)
        {
            vu0_particle_store_velocity(velocity);

            if (lib_collide_moving_point(colliders, (LibVector4*)position, (LibVector4*)output,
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

        switch (emission_kind)
        {
            case 1:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (limit <= reinterpret_cast<float*>(travel)[3])
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            case 3:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (reinterpret_cast<float*>(color)[3] < 1.0f)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 5:
            {
                LibVector4 local;

                vu0_particle_to_local(&unk60);
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);
                vu0_particle_store_local(&local);

                if (limit <= local.y)
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
                    }
                }

                break;
            }
            case 6:
                vu0_particle_store_state(travel, position, velocity, acceleration, color, color_velocity);

                if (g_grid_collider && g_grid_collider->collide(reinterpret_cast<const LibVector4*>(&unk60), position, &cell->color, travel, limit))
                {
                    this->active->clear_bit(index);

                    if (primary_emitter)
                    {
                        func_004A1320((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, (LibVector4*)color);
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
            vu0_particle_trail_start(trail_spacing);

            for (s32 i = 1; i < columns; i++)
            {
                vu0_particle_trail_step(&first[i]);
            }
        }

        if (secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            func_004A14A0((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        index++;
    }

    this->index = index;
    return consumed;
}

/**
 * @brief Start a grid's emission pass: reset its cursor, copy the source's transposed transform, update its colliders
 *        and force, and load the force, frame time and color limit into VU0.
 * @param source Transform the grid emits from.
 */
void LibGridEmitterB0::func_0049EB80(LibTransform* source)
{
    index = 0;
    unk60.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    unk70.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    unk80.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    unk90.packed = reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (colliders)
    {
        colliders->run_against(source);
    }

    if (lights)
    {
        lights->transform_into(source);
        vu0_load_grid_force(&lights->ambient);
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
void LibScriptedParticles140::copy_settings(const LibClass173A40* source)
{
    const LibScriptedParticles140* other = static_cast<const LibScriptedParticles140*>(source);

    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
    particle_size = other->particle_size;
    emission_value = other->emission_value;
    trail_alpha_step = other->trail_alpha_step;
    trail_spacing = other->trail_spacing;
    primary_emitter = other->primary_emitter;
    emission_kind = other->emission_kind;
    trail_color_mode = other->trail_color_mode;
    primary_emission_flags = other->primary_emission_flags;
    primary_emission_count = other->primary_emission_count;
    secondary_emitter = other->secondary_emitter;
    secondary_emission_flags = other->secondary_emission_flags;
    secondary_emission_count = other->secondary_emission_count;
    secondary_emission_interval = other->secondary_emission_interval;
    frame_header = other->frame_header;
    frame_records = other->frame_records;
    lights = other->lights;
    colliders = other->colliders;
    script_capacity = other->script_capacity;
    script_length = other->script_length;
    swirl = other->swirl;
    // TODO: The copy marks its own storage borrowed by storing the same pointers back. I think this was
    // an inline setter given unkb0 and unkb4, but every helper form I tried loads them in the other order.
    u8* first = script_opcodes;
    LibVectorEntry* second = script_operands;
    borrowed_script = 1;
    script_opcodes = first;
    script_operands = second;
    script_length = 0;
}

/**
 * @brief Run each live particle's script and step it (force field, colliders, swirl, color jitter, trails) into
 *        draw records.
 * @param capacity Draw records available.
 * @param output Draw records; each live particle fills one row of the grid's columns.
 * @return Draw records used.
 */
s32 LibScriptedParticles140::func_0049ED80(s32 capacity, LibGridParticleOutput20* output)
{
    s32 consumed = 0;
    LibVector4 scratch;
    LibVector4 corrected;
    s32 cursor = index;
    s32 column_count = columns;
    u64* words = active->bits;
    u64 mask = (u64)1 << (cursor & 63);
    s32 word_index = cursor / 64;
    u64 active_word;
    s32 cell_limit;
    active_word = words[word_index++];
    cell_limit = cell_count;
    float limit = emission_value;
    bool trail = trail_spacing != 0.0f ? true : false;

    while (consumed < capacity && cursor < cell_limit)
    {
        u64 live = active_word & mask;
        mask <<= 1;

        if (mask == 0)
        {
            mask = 1;
            active_word = words[word_index++];
        }

        if (live == 0)
        {
            cursor++;
            continue;
        }

        LibVector4 second;
        LibVector4 first;
        LibVector4 delta;
        u8 stop_on_hit = 0;
        LibGridCell140* element = &cells[cursor];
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
                    LibVectorEntry* arg = &script_operands[pc];

                    switch (script_opcodes[pc])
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
                        if (primary_emitter)
                        {
                            primary_emission_count = (s32)arg->w;
                            reinterpret_cast<LibGridEmitter*>(this)->func_004A08F0((LibVector4*)position, (LibVector4*)velocity,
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
                        active->clear_bit(cursor);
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
                    vu0_particle_point_through(position, transform_rows, &local);

                    if (g_particle_step_ground->height(&local, 0) <= local.y)
                    {
                        wait = 0;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case 8:
                {
                    LibVector4 local;
                    vu0_particle_point_through(position, transform_rows, &local);

                    if (!(local.y < cell->wait_value))
                    {
                        wait = 0;
                    }

                    vu0_particle_restore_time_step(g_frame_seconds);
                    break;
                }
                case 9:
                    if (g_grid_collider &&
                        g_grid_collider->collide(transform_rows, reinterpret_cast<const LibVector4*>(position), lib_grid_particle_color(cell), travel, limit))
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

        if (swirl)
        {
            LibGridVector4* radius = &cell->radius;
            LibGridVector4* angle = &cell->angle;
            vu0_particle_load_radius(radius);
            vu0_particle_load_angle(angle);
            LibGridVector4* radius_velocity = &cell->radius_velocity;
            vu0_particle_load_radius_velocity(radius_velocity);
            LibGridVector4* angle_velocity = &cell->angle_velocity;
            vu0_particle_load_angle_velocity(angle_velocity);
            LibGridVector4* cell_swirl = &cell->swirl;
            vu0_particle_swirl_advance(&cell->velocity);
            vu0_particle_store_radius(radius);
            vu0_particle_store_angle(angle);
            lib_compute_sine_cosine_pair(angle->floats[0], &first);
            lib_compute_sine_cosine_pair(angle->floats[1], &second);
            float x = first.z * (radius->floats[0] * second.z);
            delta.x = x - cell_swirl->floats[0];
            cell_swirl->floats[0] = x;
            float y = radius->floats[1] * first.w;
            delta.y = y - cell_swirl->floats[1];
            cell_swirl->floats[1] = y;
            float z = first.z * (radius->floats[2] * second.w);
            delta.z = z - cell_swirl->floats[2];
            cell_swirl->floats[2] = z;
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
                lib_sine3((FieldVec4A*)&rotation, angles->floats[0], angles->floats[1], angles->floats[2]);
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

        if (lights && lights->has_positional)
        {
            lights->sum_lights((LibVector4*)position, (LibVector4*)velocity, &scratch);
            vu0_particle_load_script_force(&scratch);
        }

        vu0_particle_step_scripted(color_acceleration);
        vu0_particle_store_position(output);

        if (colliders)
        {
            vu0_particle_store_velocity(velocity);

            if (lib_collide_moving_point(colliders, (LibVector4*)position, (LibVector4*)output,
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
            vu0_particle_trail_start(trail_spacing);

            for (s32 i = 1; i < column_count; i++)
            {
                vu0_particle_trail_step(&output[i]);
            }
        }

        if (secondary_emitter && reinterpret_cast<float*>(velocity)[3] <= 0.0f)
        {
            reinterpret_cast<LibGridEmitter*>(this)->func_004A0A70((LibVector4*)position, (LibVector4*)velocity, (LibVector4*)acceleration, 0);
        }

        output += column_count;
        consumed += column_count;
        cursor++;
    }

    index = cursor;
    return consumed;
}

/**
 * @brief Start the grid's emission pass: reset its cursor, copy the source's transposed transform, update its
 *        colliders and force, and load the force, frame time and color limit into VU0.
 * @param source Transform the grid emits from.
 */
void LibScriptedParticles140::func_004A02D0(LibTransform* source)
{
    index = 0;
    *reinterpret_cast<unsigned __int128*>(&transform_rows[0]) =
        reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[0];
    *reinterpret_cast<unsigned __int128*>(&transform_rows[1]) =
        reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[1];
    *reinterpret_cast<unsigned __int128*>(&transform_rows[2]) =
        reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[2];
    *reinterpret_cast<unsigned __int128*>(&transform_rows[3]) =
        reinterpret_cast<const unsigned __int128*>(&source->transposed_transform)[3];

    if (colliders)
    {
        colliders->run_against(source);
    }

    if (lights)
    {
        lights->transform_into(source);
        vu0_load_grid_force_vf18(&lights->ambient);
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
LibScriptedParticles140::~LibScriptedParticles140()
{
    if (!borrowed_script)
    {
        delete[] script_opcodes;
        delete[] script_operands;
    }
}

/** @brief Start with no storage. */
LibScriptedParticles140::LibScriptedParticles140()
{
    swirl = 0;
    borrowed_script = 0;
    lights = 0;
    colliders = 0;
    script_opcodes = 0;
    script_operands = 0;
}

/** @brief Start with no storage. */
LibScriptedParticles::LibScriptedParticles()
{
    swirl = 0;
    borrowed_script = 0;
    lights = 0;
    colliders = 0;
    script_opcodes = 0;
    script_operands = 0;
}

/**
 * @brief Copy another grid's size and emission settings.
 * @param source Grid to copy.
 */
void LibClass176FC0::copy_settings(const LibClass173A40* source)
{
    const LibClass176FC0* other = static_cast<const LibClass176FC0*>(source);

    cell_count = other->cell_count;
    columns = other->columns;
    resize(cell_count, columns);
    particle_size = other->particle_size;
    emission_value = other->emission_value;
    trail_alpha_step = other->trail_alpha_step;
    trail_spacing = other->trail_spacing;
    primary_emitter = other->primary_emitter;
    emission_kind = other->emission_kind;
    trail_color_mode = other->trail_color_mode;
    primary_emission_flags = other->primary_emission_flags;
    primary_emission_count = other->primary_emission_count;
    secondary_emitter = other->secondary_emitter;
    secondary_emission_flags = other->secondary_emission_flags;
    secondary_emission_count = other->secondary_emission_count;
    secondary_emission_interval = other->secondary_emission_interval;
    frame_header = other->frame_header;
    frame_records = other->frame_records;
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
void LibGrid60::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass177270::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibGrid90::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass177410::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibGridB0::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibClass1775B0::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
}

/**
 * @brief Copy another grid's size and resize this grid to match.
 * @param source Grid to copy.
 */
void LibGrid120::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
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

void* func_004A08C0(const void* object, s32 index)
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
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A08F0(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A0A70(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(this, position, first_offset, second_offset, color_scale);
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
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A0C80(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A0E00(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A0FD0(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A1150(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A1320(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A14A0(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A1670(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A17F0(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A19C0(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A1B40(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's primary linked emitter.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A1D10(const LibVector4* position, const LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_primary(this, position, first_offset, second_offset, color_scale);
}

/**
 * @brief Emit entries through the grid's secondary linked emitter, if it has one.
 * @param position Position transformed when the position flag is set.
 * @param first_offset First offset, transformed when its flag is set; its fourth component receives the grid's unk3C.
 * @param second_offset Second offset, transformed when its flag is set.
 * @param color_scale Color multiplier used when its flag is set.
 */
void LibGridEmitter::func_004A1E90(const LibVector4* position, LibVector4* first_offset, const LibVector4* second_offset, const LibVector4* color_scale)
{
    lib_grid_emit_secondary(this, position, first_offset, second_offset, color_scale);
}

/** @brief Start with no storage. */
LibGrid170::LibGrid170()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

/** @brief Start with no storage. */
LibGrid140::LibGrid140()
{
    track_bounds = 0;
    cells = 0;
    cell_storage = 0;
    active = 0;
    rows = 0;
    row_storage = 0;
}

/** @brief Release the cells, the bit set and the secondary elements. */
LibGrid140::~LibGrid140()
{
    delete[] cell_storage;
    delete active;
    delete[] row_storage;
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
void LibGrid140::copy_settings(const LibClass173A40* source)
{
    cell_count = source->cell_count;
    columns = source->columns;
    resize(cell_count, columns);
}
