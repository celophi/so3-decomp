#ifndef SO3_OVERLAYS_LIB_COLLIDERS_H
#define SO3_OVERLAYS_LIB_COLLIDERS_H

#include "types.h"
#include "vu0.h"
#include "overlays/lib/grid_cells.h"

#ifdef __cplusplus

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

#endif
