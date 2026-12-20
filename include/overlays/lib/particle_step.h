#ifndef SO3_OVERLAYS_LIB_PARTICLE_STEP_H
#define SO3_OVERLAYS_LIB_PARTICLE_STEP_H

#include "types.h"
#include "overlays/lib/particle_grid.h"

/** Return the mapped entry after the indexed 0x140-byte record. */
void* func_004A08C0(const void* object, s32 index);

/** Return the floating-point value 1.0f. */
float func_004A2200(void* object);

/** Return the floating-point value 1.0f. */
float func_004A2210(void* object);

/** Return the floating-point value 1.0f. */
float func_004A2220(void* object);

/** Return the floating-point value 1.0f. */
float func_004A2230(void* object);

/** Return the floating-point value 1.0f. */
float func_004A2240(void* object);

/** Return the floating-point value 1.0f. */
float func_004A2250(void* object);

/** Return the floating-point value 1.0f. */
float func_004A2260(void* object);

/** Return the fixed integer value 1. */
s32 func_004A08B0(void* object);

/** Return the fixed value 0. */
s32 func_004A0C50(void* object);

/** Return the fixed value 0. */
s32 func_004A0C70(void* object);

void func_004A08A0(void* object);

void func_004A0C40(void* object);

void func_004A0C60(void* object);

/** Clear the word at receiver offset 0x2C and copy four aligned values from the source. */
void func_004A06B0(void* object, const void* source);

/** Partial grid with vtable D_177750 in main data. */
class LibGrid140 : public LibClass173A40
{
    public:
        /** @brief Start with no storage. */
        LibGrid140();

        /** @brief Release the grid's storage. */
        virtual ~LibGrid140();

        /**
         * @brief Copy another grid's size and resize this grid to match.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        /**
         * @brief Reallocate the cells, the bit set and the secondary elements for a new size.
         * @param rows Cell count.
         * @param columns Secondary elements per cell plus one.
         */
        virtual void resize(s32 rows, s32 columns);

        virtual void func_slot1C();

        virtual void func_slot24();

        virtual LibGridBitset* get_live_cells();

        virtual s32 get_cell_count();

        virtual s32 get_columns();

        virtual void func_slotC0();

        LibGridCell140* cells;
        LibGridCell140* cell_storage;
        LibGridBitset* active;
        LibGridRowElement* rows;
        LibGridRowElement* row_storage;
};

/** Partial grid that drives linked emitters, with vtable D_176FC0 in main data. */
class LibClass176FC0 : public LibGrid140
{
    public:
        /** @brief Start with default emission settings. */
        LibClass176FC0()
        {
            trail_spacing = 1.0f;
            trail_scale = 0;
            primary_emitter = 0;
            emission_kind = 0;
            trail_color_mode = 0;
            primary_emission_count = 1;
            secondary_emitter = 0;
            secondary_emission_count = 1;
            trail_mode = 0;
            skip_frame_playback = 0;
            track_bounds = 1;
        }

        virtual ~LibClass176FC0()
        {
        }

        /**
         * @brief Copy another grid's size and emission settings.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        virtual void func_slot0C();

        virtual void func_slot20();

        virtual void after_rebuild();

        virtual s32 rebuilds_every_frame();

        virtual void func_slot40();

        virtual void func_slot44();

        virtual float get_particle_size();

        virtual void set_particle_size(float value);

        virtual void bind_grid_frame_resource(void* header, void* records);

        virtual void clear_grid_frame_resource(s32 skip_playback);

        virtual void func_slot5C(u8 mode);

        virtual void func_slot60();

        virtual void func_slot64(float value);

        virtual void func_slot68(u8 value);

        virtual void func_slot6C();

        virtual void func_slot70(float value);

        virtual void func_slot74();

        virtual void func_slot78(float value);

        virtual void func_slot7C(u32 value);

        virtual void func_slot80();

        virtual void func_slot84(u8 value);

        virtual void func_slot88(u8 flags);

        virtual void func_slot8C(u32 value);

        virtual void func_slot90();

        virtual void func_slot94(u8 value);

        virtual void func_slot98(float value);

        virtual void func_slot9C(float value);

        virtual void func_slotA0(u8 flags);

        virtual void func_slotA4();

        virtual void func_slotA8();

        virtual void func_slotAC();

        virtual void func_slotB0();

        virtual void func_slotB8();

        virtual void func_slotBC();

        float particle_size;
        u32 index;
        float emission_value;
        float trail_alpha_step;
        float trail_spacing;
        float secondary_emission_interval;
        float secondary_emission_scale;
        u32 trail_scale;
        LibParticleEmitter* primary_emitter;
        u8 emission_kind;
        u8 trail_color_mode;
        u8 primary_emission_flags;
        u8 primary_emission_count;
        u32 secondary_emitter;
        u8 secondary_emission_flags;
        u8 secondary_emission_count;
        u8 trail_mode;
        u8 skip_frame_playback;
        u8 unk58[8];
        LibVector4 transform_rows[4];
        u32 frame_header;
        u32 frame_records;
        u8 unka8[8];

        /**
         * @brief Set how the grid emits and the value that goes with it.
         * @param kind Emission kind.
         * @param value Emission value.
         */
        void set_emission(u8 kind, float value)
        {
            emission_kind = kind;
            emission_value = value;
        }
};

class LibTransform;
struct LibGridParticleOutput20;

/** Partial LibClass176FC0 with vtable D_177090 in main data. */
class LibScriptedParticles140 : public LibClass176FC0
{
    public:
        /** @brief Start with no storage. */
        LibScriptedParticles140();

        /** @brief Free the storage unless it's borrowed, then destroy the grid. */
        virtual ~LibScriptedParticles140();

        /**
         * @brief Copy another grid's size, emission settings and storage settings.
         * @param source Grid to copy.
         */
        virtual void copy_settings(const LibClass173A40* source);

        virtual void fill_batch();

    /**
     * @brief Run each live particle's script and step it (force field, colliders, swirl, color jitter, trails) into
     *        draw records.
     * @param capacity Draw records available.
     * @param output Draw records; each live particle fills one row of the grid's columns.
     * @return Draw records used.
     */
    s32 func_0049ED80(s32 capacity, LibGridParticleOutput20* output);

    /**
     * @brief Start the grid's emission pass: reset its cursor, copy the source's transposed transform, update its
     *        colliders and force, and load the force, frame time and color limit into VU0.
     * @param source Transform the grid emits from.
     */
    void func_004A02D0(LibTransform* source);

        u8* script_opcodes;
        LibVectorEntry* script_operands;
        LibLightPointerList* lights;
        LibColliderList* colliders;
        u32 script_capacity;
        u32 script_length;
        u8 swirl;
        u8 borrowed_script;
        u8 unkca[6];
};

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

#endif
