#ifndef SO3_OVERLAYS_3454_00_INTERFACE_GHOST_TRAIL_H
#define SO3_OVERLAYS_3454_00_INTERFACE_GHOST_TRAIL_H

#include "types.h"
#include "overlays/lib/model.h"
#include "overlays/lib/clip_region.h"

struct Battle259500Object3;
struct Battle259500Object4;
struct Battle259730Object4;
struct Battle259730Object5;
class BattleGhostTrailShape;
struct Battle259E20Object10;
class BattleGhostTrail;
class LibVectorCurveTrack;
struct LibEntryOutput;
class LibTransform;

class Battle25A650Object;
class Battle25A650Object2;

/** Fading trail behind an actor's weapon, with vtable D_15EA80 in main data. */
class BattleGhostTrail : public LibListObject
{
public:
    BattleGhostTrail(void* actor);

    virtual ~BattleGhostTrail();

    /** Report the list kind of the ghost trail. */
    virtual s32 get_default_list_kind();

    /** Stop drawing a ghost trail and queue it for release. */
    virtual void destroy();

    /** Add the current edge to the trail, let it fade and hide it when nothing is left. It fades for good once the battle is over. */
    virtual void update();

    s8 unk14;
    s8 unk15;
    s8 unk16;
    s8 unk17;
    u8 unk18[0x1];
    s8 unk19;
    u8 unk1a[0x2];
    float unk1c;
    float unk20;
    s32 unk24;
    Battle25A650Object* model;
    Battle25A650Object2* shape;
    s32 actor;
    u8 unk34[0xC];
    FieldVec4A unk40;
    FieldVec4A unk50;
    FieldVec4A unk60;
    s32 unk70;
    u8 unk74[0xC];
};

/** Shape of a ghost trail, built from one smooth curve for each end of the weapon's edge, with vtable D_15EA50 in main data. */
class BattleGhostTrailShape : public LibClass1734B0
{
public:
    BattleGhostTrailShape();

    virtual ~BattleGhostTrailShape();

    /** Write the curve points of a ghost trail into the vertices that are about to be drawn. */
    virtual void func_slot10(LibEntryOutput* output, s32 index);

    /** Report the kind of the model entry that shapes a ghost trail. */
    virtual s32 func_slot14();

    /** Answer yes for the ghost trail's shape. */
    virtual s32 func_slot1C(LibTransform* root);

    /** Do nothing; the ghost trail's shape does not need this step. */
    virtual void func_00261F80();

    u8 unk30[0x140];
    FieldVec4A unk170[28];
    FieldVec4A unk330[28];
    s8 unk4f0[32];
    s32 unk510;
    LibVectorCurveTrack* curves[2];
    u8 unk51c[0x4];
};

/**
 * @brief Add the newest edge to a ghost trail and compute the smooth curve through the last ten.
 * @param self Trail shape.
 * @param edge Two ends of the weapon's edge.
 */
void add_trail_point(Battle259500Object3* self, Battle259500Object4* edge);

/**
 * @brief Put all points of a ghost trail at one edge, so that a new trail starts without length.
 * @param self Trail shape.
 * @param edge Two ends of the weapon's edge.
 */
void reset_trail_points(Battle259730Object4* self, Battle259730Object5* edge);

/**
 * @brief Move a ghost trail to the weapon's current edge. A hidden trail starts again there.
 * @param address Ghost trail.
 * @param points Two ends of the weapon's edge.
 * @param strength Strength of the trail, 0 to let it go.
 */
void set_ghost_trail_edge(s32 address, void* points, float strength);

/**
 * @brief Create the mesh, model and shape of a ghost trail and register the model with the renderer.
 * @param self Ghost trail.
 * @param radius Radius the mesh is culled with.
 * @return 1, or 0 if there was no memory.
 */
u8 set_up_ghost_trail(Battle259E20Object10* self, float radius);

#endif
