#ifndef SO3_OVERLAYS_LIB_COLLIDERS_H
#define SO3_OVERLAYS_LIB_COLLIDERS_H

#include "types.h"
#include "vu0.h"
#include "overlays/lib/pointer_list.h"
#include "overlays/lib/transform.h"

class LibClass173490;
class LibWaterGrid;

/** Partial transform base with vtable D_173BB0 in main data; its subclasses fill in its two extra slots. */
class LibClass173BB0 : public LibTransform
{
public:
    /** @brief Clear the two leading floats. */
    LibClass173BB0()
    {
        unk210 = 0.0f;
        unk214 = 0.0f;
    }

    virtual ~LibClass173BB0()
    {
    }

    virtual void func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* second, const LibMatrix44Value* third) = 0;

    /**
     * @brief Test a moving point against the collider and push it out on a hit.
     * @param previous Position before the step.
     * @param position Position after the step.
     * @param velocity Velocity over the step.
     * @param out_velocity Receives the velocity after the bounce.
     * @param out_position Receives the corrected position.
     * @return Whether the point hit the collider.
     */
    virtual bool collide(const LibVector4* previous, const LibVector4* position, const LibVector4* velocity, LibVector4* out_velocity, LibVector4* out_position) = 0;

    float unk210;
    float unk214;
    u8 unk218[8];
    u8 started;
    u8 unk221;
    u8 unk222[2];
    float radius;
    union
    {
        float radius_squared;
        LibWaterGrid* splash;
    };
    LibClass173490* ripple;
};

/** Colliders a particle grid tests its moving particles against. */
class LibColliderList : public LibPointerList
{
public:
    /**
     * @brief Allocate room for a number of colliders.
     * @param size Capacity to allocate.
     */
    LibColliderList(s32 size) : LibPointerList(size)
    {
    }

    virtual ~LibColliderList()
    {
    }

    /**
     * @brief Move a grid's colliders with the transform it emits from.
     * @param source Transform.
     */
    void run_against(LibTransform* source);

    u8 hit;
};

/**
 * @brief Run a moving point through every collider in a list.
 * @param list Colliders to test.
 * @param previous Position before the step.
 * @param position Position after the step.
 * @param velocity Velocity over the step.
 * @param out_velocity Receives the velocity after the last bounce, or zero.
 * @param out_position Receives the corrected position.
 * @return Whether any collider was hit.
 */
bool lib_collide_moving_point(LibColliderList* list, const LibVector4* previous, const LibVector4* position,
                              const LibVector4* velocity, LibVector4* out_velocity, LibVector4* out_position);

/** Partial transform with vtable D_173B10 in main data. */
class LibClass173B10 : public LibClass173BB0
{
public:
    /** @brief Start as a type-0x601 collider at rest that has not started. */
    LibClass173B10()
    {
        type_id = 0x601;
        started = 0;
        *(unsigned __int128*)&velocity = 0;
    }

    virtual ~LibClass173B10();

    virtual void update();

    virtual void func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* second, const LibMatrix44Value* third);

    virtual bool collide(const LibVector4* previous, const LibVector4* position, const LibVector4* velocity, LibVector4* out_velocity, LibVector4* out_position);

    float unk230;
    float unk234;
    float unk238;
    u8 unk23c[4];
    LibVector4 centre;
    FieldVec4B previous_position;
    FieldVec4B velocity;
};

/** Partial transform with vtable D_173C40 in main data. */
class LibClass173C40 : public LibClass173BB0
{
public:
    /** @brief Start as a type-0x600 collider that has not started. */
    LibClass173C40()
    {
        type_id = 0x600;
        started = 0;
        unk221 = 0;
        unk222[0] = 0;
    }

    virtual ~LibClass173C40();

    virtual void update();

    virtual void func_slot84(const LibMatrix44Value* matrix, const LibMatrix44Value* second, const LibMatrix44Value* third);

    virtual bool collide(const LibVector4* previous, const LibVector4* position, const LibVector4* velocity, LibVector4* out_velocity, LibVector4* out_position);

    float half_width;
    float unk234;
    float half_depth;
    u8 unk23c[0x14];
    LibVector4 bounce;
    FieldVec4B plane_point;
    FieldVec4B plane_normal;
    FieldVec4B previous_plane_point;
    FieldVec4B previous_plane_normal;
    FieldVec4B previous_position;
    FieldVec4B velocity;
    LibMatrix44Value world_to_local;
    LibMatrix44Value previous_transform;
    LibMatrix44Value unk340;
};

#endif
