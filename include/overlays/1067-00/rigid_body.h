#ifndef SO3_OVERLAYS_1067_00_RIGID_BODY_H
#define SO3_OVERLAYS_1067_00_RIGID_BODY_H

#include "types.h"
#include "overlays/lib/transform_vu0.h"
#include "overlays/1067-00/actor_base.h"

#ifdef __cplusplus
class FieldClass1504F0;
class FieldClass151640;
class FieldClass153330;
struct FieldShapeData10;
struct FieldShapeOwner18;
struct FieldVec4A;
struct FieldVec4B;
#else
typedef struct FieldClass1504F0 FieldClass1504F0;
typedef struct FieldClass151640 FieldClass151640;
typedef struct FieldClass153330 FieldClass153330;
typedef struct FieldShapeData10 FieldShapeData10;
typedef struct FieldShapeOwner18 FieldShapeOwner18;
typedef struct FieldVec4A FieldVec4A;
typedef struct FieldVec4B FieldVec4B;
#endif

/** Partial receiver with a bit flag at byte offset 0x8C. */
typedef struct FieldFlags8C
{
    u8 unk00[0x8C];
    u8 low : 5;
    u8 bit5 : 1;
    u8 high : 2;
} FieldFlags8C;

/** Partial receiver with rows of six signed bytes at offset 0x66. */
typedef struct FieldRows66
{
    u8 unk00[0x66];
    s8 rows[4][6];
} FieldRows66;

/** Partial receiver with eight box corner flags at offset 0x8A, followed by the six face flags. */
typedef struct FieldBoxFlags8A
{
    u8 unk00[0x8A];
    u8 corners[8];
    u8 faces[6];
} FieldBoxFlags8A;

/** Partial receiver with an aligned 128-bit slot at offset 0x20. */
typedef struct FieldVectorSlot20
{
    u8 unk00[0x20];
    unsigned __int128 value;
} FieldVectorSlot20;

#ifdef __cplusplus
extern "C" {
#endif

/** Partial rigid body: linear velocity at 0x300, angular velocity at 0x320 and centre of rotation at 0x460. */
typedef struct FieldRigidBody246B50
{
    u8 unk00[0x300];
    LibVector4 linear_velocity;
    u8 unk310[0x10];
    LibVector4 angular_velocity;
    u8 unk330[0x130];
    LibVector4 centre;
} FieldRigidBody246B50;
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/** The current FieldClass1504F0, or null. */
extern "C" FieldClass1504F0* D_001B6428;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Find a specialized node passing the shape test and its vertical offset.
 * @param object Shape list and resource owner.
 * @param other Other descriptor to test.
 * @param data Resource supplying the other descriptor's records.
 * @param height Receives the transformed record's vertical offset.
 * @return Matching specialized node, or null.
 */
struct FieldClass1515B0* func_0020CB70(struct FieldClass151640* object,
    struct FieldShapeOwner18* other, struct FieldShapeData10* data, float* height);

extern struct FieldShapeRecord20* D_001B6570;

/**
 * @brief Update bit five of the receiver byte when enabled.
 * @param object Receiver containing the flag byte.
 * @param value Bit is set when this value is zero.
 * @param enable Nonzero to update the bit.
 */
void func_0023D3E0(FieldFlags8C* object, u32 value, u32 enable);

/**
 * @brief Copy a 128-bit value into the receiver when one is supplied.
 * @param object Receiver containing the destination slot.
 * @param value Optional aligned value to copy.
 */
void func_0023D420(FieldVectorSlot20* object, const unsigned __int128* value);

/**
 * @brief Set each corner flag whose three adjoining face flags are all set; clear flags are left as they are.
 * @param box Receiver holding the corner and face flags.
 */
void func_0023D750(FieldBoxFlags8A* box);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0023D390(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0023D3A0(void* object);

/**
 * @brief Perform no work.
 * @param object Receiver or first argument; unused.
 */
void func_0023D3B0(void* object);

/** Triples of values that func_0023D5D0 looks for in a row. */
extern const s8 D_3025B0[][3];

/**
 * @brief Report whether a row holds at least two values of a reference triple before its first 0xFF.
 * @param object Receiver with the rows.
 * @param set Reference triple index.
 * @param row Row index.
 * @return One when at least two matches are found, otherwise zero.
 */
s32 func_0023D5D0(FieldRows66* object, s32 set, s32 row);

extern const s8 D_302570[][2];

/**
 * @brief Report whether two rows together hold at least four values of a reference pair before their first 0xFF.
 * @param object Receiver with the rows.
 * @param rows Index of the pair of rows to search.
 * @param pair Index of the reference pair.
 * @return True when at least four matches are found.
 */
bool func_0023D680(FieldRows66* object, s32 rows, s32 pair);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

/**
 * @brief Transform each of the body's shapes by its matrix and work out the box around all of them: the corners of
 *        each box shape, or the box around each sphere shape.
 * @param body Body owning the shapes.
 * @param min Receives the minimum corner.
 * @param max Receives the maximum corner.
 */
extern "C" void func_0023DB10(FieldClass153330* body, FieldVec4A* min, FieldVec4A* max);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Intersect a line with a plane.
 * @param plane 16-byte aligned plane: normal in x, y and z, distance in w.
 * @param origin 16-byte aligned point on the line.
 * @param direction 16-byte aligned line direction.
 * @param output 16-byte aligned destination; receives the intersection with w = 1.
 */
void func_0023E2A0(const void* plane, const void* origin, const void* direction, void* output);

/**
 * @brief Project a triangle onto an axis.
 * @param object Unused.
 * @param axis Axis to project onto.
 * @param vertices The triangle's three vertices.
 * @param min Receives the smallest projection.
 * @param max Receives the largest projection.
 */
void func_00243AB0(void* object, const FieldVec4A* axis, const FieldVec4A* const* vertices, float* min, float* max);

/**
 * @brief Compute the plane through a triangle; FieldClass150250 uses it for each face of its box.
 * @param triangle Three 16-byte aligned points.
 * @param plane 16-byte aligned destination: unit normal in x, y and z, distance in w.
 */
void func_0023E2F0(const FieldVec4A* triangle, FieldVec4A* plane);

/**
 * @brief Compute the velocity of a point on the body, with w set to one.
 * @param body Rigid body.
 * @param point Aligned point.
 * @param velocity Aligned vector receiving the velocity.
 */
void func_00246B50(const FieldRigidBody246B50* body, const LibVector4* point, LibVector4* velocity);
#ifdef __cplusplus
}
#endif

/** Nonzero while hits on the current object are ignored. */
extern "C" u8 D_001B6440;
#ifdef __cplusplus

/** One 0x20-byte record of a FieldNameGroup24BE00. */
struct FieldNameRecord24BE00
{
    u8 unk00[8];
    u8 unk08;
    u8 unk09;
    u8 unk0a[2];
    s16 name_index;
    u8 unk0E[0x12];
};

/** 16-byte aligned 4x4 float matrix stored as four rows; column 3 of the first three rows holds the translation. */
struct FieldMatrix44
{
    float m[4][4];
} __attribute__((aligned(16)));

/** Partial source record for FieldClass150220: three floats followed by a vector at offset 0x10. */
struct FieldRecord150220
{
    float unk00;
    float unk04;
    float unk08;
    u8 unk0c[4];
    FieldVec4A unk10;
};

/** 0x30-byte contact record in a body's contact table. */
struct FieldContact
{
    /** @brief Start inactive, with the second vector at (0, 0, 0, 1) and the fields after it clear. */
    FieldContact()
    {
        active = 0;
        unk10 = FieldVec4B(0.0f, 0.0f, 0.0f, 1.0f);
        unk20 = 0;
        unk24 = 0;
    }

    FieldVec4A position;
    FieldVec4B unk10;
    u32 unk20;
    u8 unk24;
    u8 active : 1;
    u8 unk25_1_7 : 7;
    u8 unk26[0xA];
};

/** Contact table of a body: a header vector, a block cleared on reset, and eight contact records. */
struct FieldContactTable
{
    FieldVec4A unk00;
    u8 unk10[0xC0];
    FieldContact records[8];
};

/**
 * Partial FieldClass152430 with vtable D_153330 in main data. Its constructor sets type bit 0x400 in unk78. Its
 * seven new virtual slots (32-38) are not declared yet.
 */
class FieldClass153330 : public FieldClass152430
{
public:
    /**
     * @brief Release through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Initialize the actor and set type bit 0x400. */
    FieldClass153330();

    /** @brief Destroy the object. */
    virtual ~FieldClass153330();

    /** @brief Update the node list, then apply gravity and update the children while the body is active. */
    virtual void update();

    /**
     * @brief Run the base handler, free the buffer at offset 0x4B8, clear the attached objects and set bit 0 at 0x8C.
     * @param value Release mode; the release ring passes zero.
     */
    virtual void func_00204E40(s32 value);

    /**
     * @brief Allocate the actor's attachment buffer.
     * @return One on success.
     */
    virtual s32 func_00205140();

    /** @brief Update the motion of the actor. */
    virtual void func_001DE3D0();

    /** @brief Virtual handler slot 0x64. */
    virtual void func_00227CC0();

    /**
     * @brief While the body has a time step and is active, select the default shape layers; unless the body is
     * frozen, step the body and mark it stepped.
     */
    virtual void func_001DE3C0();

    /** @brief Virtual handler slot 0x74. */
    virtual void func_00228DD0();

    /**
     * @brief Set up the body from its transform owner and shapes: create the shapes, find the centre of mass, and
     *        build the inertia tensor, its inverse and the inverse in the current rotation.
     * @param arg0 Transform owner.
     * @param arg1 Root shape owner.
     * @param arg2 Shape data.
     * @param value Value stored at offset 0x4A8.
     */
    virtual void func_002485B0(void* arg0, void* arg1, void* arg2, float value);

    /**
     * @brief Default handler that performs no work.
     * @param position Hit position the overrides use.
     * @param vector Vector whose length the overrides use.
     */
    virtual void func_0023D390(const FieldVec4A* position, const FieldVec4A* vector);

    /**
     * @brief Default handler that performs no work.
     * @param position Position passed by the caller.
     * @param vector Vector passed by the caller.
     * @param id ID passed by the caller.
     */
    virtual void func_0023D3A0(const FieldVec4A* position, const FieldVec4A* vector, u32 id);

    /**
     * @brief Default handler that performs no work.
     * @param position Point the overrides use.
     * @param level Surface height the overrides use.
     */
    virtual void func_0023D3B0(const FieldVec4A* position, float level);

    /** @brief Virtual handler slot 36. */
    virtual void func_00247940();

    /**
     * @brief Virtual handler slot 37.
     * @param flag Value whose meaning is not yet known; func_001DD860 passes 1.
     */
    virtual void func_0023DE90(s32 flag);

    /**
     * @brief Set bit 0 of the flag byte at offset 0x4B5.
     * @param value New bit value.
     */
    virtual void func_0023D3C0(u8 value);

    FieldVec4A unk2f0;
    FieldVec4A unk300;
    FieldVec4A unk310;
    FieldVec4A unk320;
    FieldVec4A unk330;
    FieldVec4A unk340;
    u8 unk350[0x80];
    FieldClass1502A0 unk3d0;
    void* unk448;
    u8 unk44c[0x18];
    float unk464;
    u8 unk468[0x18];
    FieldVec4A unk480;
    FieldVec4A unk490;
    u8 unk4a0[4];
    float unk4a4;
    float unk4a8;
    float unk4ac;
    float unk4b0;
    u8 unk4b4;
    u8 unk4b5_0 : 1;
    u8 unk4b5_1 : 1;
    u8 unk4b5_2 : 1;
    u8 unk4b5_3 : 1;
    u8 unk4b5_4 : 1;
    u8 unk4b5_5 : 1;
    u8 unk4b5_6 : 1;
    u8 unk4b5_7 : 1;
    u8 unk4b6_0 : 1;
    u8 unk4b6_1 : 1;
    u8 unk4b6_2 : 1;
    u8 unk4b6_3 : 1;
    u8 unk4b6_4_7 : 4;
    u8 unk4b7;
    FieldContactTable* contacts;
};

/**
 * @brief Copy a vector into place through a pointer to it.
 * @param destination Vector receiving the copy.
 * @param value Vector to copy.
 */
static inline void field_copy_vector(FieldVec4B* destination, const FieldVec4B& value)
{
    const FieldVec4B* source = &value;
    destination->set(*source);
}
#endif

/**
 * @brief Build the rotation matrix of a quaternion.
 * @param matrix Receives the matrix.
 * @param quaternion 16-byte aligned quaternion.
 */
static inline void quaternion_matrix(LibMatrix44Value* matrix, const void* quaternion)
{
    vu0_start_microprogram_720_vf5(quaternion);
    matrix_row_vector(*matrix, 3).x = 0.0f;
    matrix_row_vector(*matrix, 3).y = 0.0f;
    matrix_row_vector(*matrix, 3).z = 0.0f;
    matrix_row_vector(*matrix, 3).w = 1.0f;
    vu0_wait_microprogram();
    vu0_store_rows_vf8_vf10(matrix);
}

/**
 * @brief Dot product of two vectors' first three components.
 * @param left First vector.
 * @param right Second vector.
 * @return The dot product.
 */
static inline float dot3(const void* left, const void* right)
{
    FieldVec4A result;
    vu0_dot_xyz(&result, left, right);
    return result.x;
}

/**
 * @brief Test whether a field list walk is back at its head.
 * @param list List head.
 * @param node Current node.
 * @return True at the head.
 */
static inline bool object_list_end(const FieldClass150060* list, const FieldClass150060* node)
{
    if (list == node)
    {
        return true;
    }

    return false;
}

#endif
