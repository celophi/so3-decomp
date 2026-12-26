#ifndef SO3_OVERLAYS_3253_00_INTERFACE_GHOST_TRAIL_H
#define SO3_OVERLAYS_3253_00_INTERFACE_GHOST_TRAIL_H

#include "types.h"

struct Battle259500Object3;
struct Battle259500Object4;
struct Battle259730Object4;
struct Battle259730Object5;
struct Battle259990Object6;
struct Battle259E20Object10;
struct Battle25A7A0Object;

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

s32 construct_trail_shape(Battle259990Object6* self);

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

void* construct_ghost_trail(Battle25A7A0Object* self, void* actor);

#endif
