#ifndef SO3_OVERLAYS_LIB_EMISSION_H
#define SO3_OVERLAYS_LIB_EMISSION_H

#include "overlays/lib/transform.h"
#include "main/main.h"

class LibImageModel;

/** Secondary polymorphic base of the Lib grid emitter. */
class LibClass173A28 : public LibLink
{
public:
    virtual ~LibClass173A28()
    {
    }

    /**
     * @brief Free an object through the heap at g_field_allocation_heap when one is set, otherwise through operator delete.
     * @param object Object storage, or null.
     */
    static void operator delete(void* object);

    /**
     * @brief Free an object whose construction failed, the same way as operator delete(void*).
     * @param object Object storage, or null.
     * @param heap Heap selector the object was allocated with.
     */
    static void operator delete(void* object, s32 heap);

    /**
     * @brief Allocate an object from the heap at g_field_allocation_heap when one is set, otherwise through operator
     *        new.
     * @param size Size in bytes.
     * @param heap Heap selector passed on to operator new.
     * @return The allocation.
     */
    static void* operator new(u32 size, s32 heap);

    /**
     * @brief Allocate an array from the heap at g_field_allocation_heap when one is set, otherwise through operator new.
     * @param size Size in bytes.
     * @param heap Heap selector passed on to operator new.
     * @return The allocation.
     */
    static void* operator new[](u32 size, s32 heap);

    /**
     * @brief Free an array through the heap at g_field_allocation_heap when one is set, otherwise through operator delete.
     * @param object Array storage, or null.
     */
    static void operator delete[](void* object);

    /**
     * @brief Free an array whose construction failed, the same way as operator delete[](void*).
     * @param object Array storage, or null.
     * @param heap Heap selector the array was allocated with.
     */
    static void operator delete[](void* object, s32 heap);

#ifdef SO3_FIELD_1070
    /**
     * @brief Allocate an object like operator new(u32, s32), recording where the allocation was made.
     * @param size Size in bytes.
     * @param line Source line of the allocation.
     * @param file Source file name.
     * @return The allocation.
     */
    static void* operator new(u32 size, s32 line, const char* file);

    /** @brief Placement delete matching the debug operator new; does nothing. */
    static void operator delete(void* object, s32 line, const char* file)
    {
    }
#endif
};

class LibImageModel;
/** 0x4A0-byte emitter whose remaining resource and grid settings are unrecovered. */
class LibParticleEmitter : public LibTransform, public LibClass173A28
{
public:
    /** @brief Initialize the emitter's resources and grid settings. */
    LibParticleEmitter();

    /** @brief Release the emitter's resource and storage. */
    virtual ~LibParticleEmitter();

    /**
     * @brief Report the emitter object kind.
     * @return Six.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach and queue the emitter. */
    virtual void destroy();

    /** @brief Update the emitter and its attached grid. */
    virtual void update();

    /**
     * @brief Claim grid cells for new particles and fill them from the emitter's shape, colour, motion and rotation modes.
     * @param count Number of particles to emit.
     * @param position_offset World-space position added after the emitter's rotation, or null.
     * @param first_offset Velocity added before the rotation, or null.
     * @param second_offset Acceleration added before the rotation, or null.
     * @param color_scale Colour multiplier (0-255 per channel), or null.
     * @param extra6 Angles added to the picked ones (and the starting angles), or null.
     * @param extra7 Angle velocity added to the picked one, or null.
     * @param extra8 Angle acceleration added to the picked one, or null.
     * @param extra9 Scale added to the picked one (and the starting scale), or null.
     * @param extra10 Scale velocity added to the picked one, or null.
     * @param extra11 Scale acceleration added to the picked one, or null.
     */
    virtual void emit_entries(s32 count, const LibVector4* position_offset, const LibVector4* first_offset, const LibVector4* second_offset,
                              const LibVector4* color_scale, const LibVector4* extra6, const LibVector4* extra7, const LibVector4* extra8,
                              const LibVector4* extra9, const LibVector4* extra10, const LibVector4* extra11);

    /**
     * @brief Copy emission settings from another emitter.
     * @param other Emitter supplying the settings.
     */
    virtual void copy_state(const LibParticleEmitter* other);

    /** @brief Stop using the source image model, destroying it when this was its last user. */
    void release_source();

    /**
     * @brief Store unk428.
     * @param value Word to store.
     */
    void func_00435190(u32 value);

    /**
     * @brief Store unk49c bit 2 and the bytes unk492 and unk493.
     * @param flag Low bit goes to unk49c bit 2.
     * @param first Stored in unk492.
     * @param second Stored in unk493.
     */
    void func_004351A0(u32 flag, u8 first, u8 second);

    /**
     * @brief Store unk49c bit 1 and two angles, and cache the squared cosines of their halves.
     * @param flag Low bit goes to unk49c bit 1.
     * @param first Angle stored in unk410.
     * @param second Angle stored in unk414.
     */
    void func_004351D0(u32 flag, float first, float second);

    /**
     * @brief Store unk49b bit 7, unk49c bit 0, unk491 and unk40c.
     * @param first_flag Low bit goes to unk49b bit 7.
     * @param second_flag Low bit goes to unk49c bit 0.
     * @param value Stored in unk491.
     * @param factor Stored in unk40c.
     */
    void func_00435270(bool first_flag, bool second_flag, u8 value, float factor);

    /**
     * @brief Store unk49b bit 6 and the floats unk404 and unk408.
     * @param flag Low bit goes to unk49b bit 6.
     * @param first Stored in unk404.
     * @param second Stored in unk408.
     */
    void func_004352B0(u32 flag, float first, float second);

    /**
     * @brief Store a point in the entry table, when there is one.
     * @param index Entry index.
     * @param value Point to store.
     */
    void set_entry(s32 index, const LibVectorEntry* value)
    {
        if (entries)
        {
            entries[index] = *value;
        }
    }

    /**
     * @brief Attach a source image model, clear the pending emissions and count the emitter as one of the source's users.
     * @param source Image model to draw from.
     */
    void attach_source(LibImageModel* source);

    u8 unk214[0xC];
    FieldVec4A unk220;
    FieldVec4A unk230;
    FieldVec4A unk240;
    FieldVec4A unk250;
    FieldVec4A unk260;
    FieldVec4A unk270;
    FieldVec4A unk280;
    FieldVec4A unk290;
    FieldVec4A unk2a0;
    FieldVec4A unk2b0;
    FieldVec4A unk2c0;
    FieldVec4A unk2d0;
    FieldVec4A unk2e0;
    FieldVec4A unk2f0;
    FieldVec4A unk300;
    FieldVec4A unk310;
    FieldVec4A unk320;
    FieldVec4A unk330;
    FieldVec4A unk340;
    FieldVec4A unk350;
    FieldVec4A unk360;
    FieldVec4A unk370;
    FieldVec4A unk380;
    FieldVec4A unk390;
    FieldVec4A unk3a0;
    FieldVec4A unk3b0;
    float unk3c0[8];
    LibVectorEntry* entries;
    LibImageModel* source;
    u32 unk3e8;
    float emission_rate;
    float unk3f0;
    float unk3f4;
    float unk3f8;
    float unk3fc;
    float unk400;
    float unk404;
    float unk408;
    float unk40c;
    float unk410;
    float unk414;
    float unk418;
    float unk41c;
    float unk420;
    s32 entry_count;
    u32 unk428;
    u32 unk42c;
    s32 unk430;
    float unk434;
    float unk438;
    float unk43c;
    float unk440;
    u8 unk444[0xC];
    FieldVec4A velocity;
    FieldVec4A previous_position;
    FieldVec4A position_delta;
    u8 unk480[8];
    u8 unk488[8];
    u8 unk490;
    u8 unk491;
    u8 unk492;
    u8 unk493;
    u8 unk494;
    u8 unk495;
    u8 unk496;
    u8 unk497;
    u8 unk498;
    u8 unk499_0 : 1;
    u8 unk499_1 : 1;
    u8 unk499_2_7 : 6;
    u8 unk49a;
    u8 unk49b_0 : 1;
    u8 unk49b_1 : 1;
    u8 unk49b_2 : 1;
    u8 unk49b_3 : 1;
    u8 unk49b_4 : 1;
    u8 unk49b_5 : 1;
    u8 unk49b_6 : 1;
    u8 unk49b_7 : 1;
    u8 unk49c_0 : 1;
    u8 unk49c_1 : 1;
    u8 unk49c_2 : 1;
    u8 unk49c_3 : 1;
    u8 unk49c_4 : 1;
    u8 unk49c_5 : 1;
    u8 unk49c_6 : 1;
    u8 unk49c_7 : 1;
    u8 unk49d[3];
};

/**
 * Grid cell fields LibParticleEmitter::emit_entries fills. The grid's cell class decides how much of this exists: every
 * cell has the colour and motion, the larger ones the tint (LibGridFadingCell) and the rotation block (LibGridSwirlCell).
 */
struct LibEmitterCell
{
    u8 unk00[0x10];
    FieldVec4A position;
    FieldVec4A color;
    FieldVec4A velocity;
    FieldVec4A acceleration;
    FieldVec4A unk50;
    FieldVec4A tint;
    FieldVec4A tint_scale;
    FieldVec4A angles;
    FieldVec4A angle_velocity;
    FieldVec4A angle_acceleration;
    FieldVec4A scale;
    FieldVec4A scale_velocity;
    FieldVec4A scale_acceleration;
    FieldVec4A offset;
};

/** Quadword of a claimed cell's record: four floats, some of them used as integers (a frame index, a cleared word). */
typedef union LibEmitterQuad
{
    float floats[4];
    s32 words[4];
} LibEmitterQuad;

/** Header of a mesh part record as the emitter reads it: where its positions and normals start, from the header. */
struct LibEmitterMeshPart
{
    u8 unk00[0x14];
    u16 flags;
    s16 vertex_count;
    u16 positions;
    u16 normals;
};

#endif
