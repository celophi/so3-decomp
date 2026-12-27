#ifndef SO3_OVERLAYS_3253_00_ENEMIES_ENEMY_INLINES_H
#define SO3_OVERLAYS_3253_00_ENEMIES_ENEMY_INLINES_H

#include "types.h"
#include "overlays/lib/vector.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_vectors.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/effects/effect_owner.h"

class LibDisplay;

extern const char g_base_polygon_object_h_name[];

void debug_show_errors(LibDisplay* display);

/**
 * @brief Get the joint that breaths and shots leave from.
 * @param self Enemy that acts.
 * @return Joint, or null.
 */
static inline LibTransform* get_muzzle_joint(BattleActor* self)
{
    return self->control_joint3;
}

/**
 * @brief Find where the surface of an actor faces a point.
 * @param contact Result: the point on the actor's radius.
 * @param point Point the hit comes from.
 * @param middle Middle of the actor.
 * @param radius Radius of the actor.
 */
static inline void find_contact_point(FieldVec4A* contact, const FieldVec4A* point, const FieldVec4A* middle, const float& radius)
{
    *contact = *middle;
    contact->x = point->x - contact->x;
    contact->y = point->y - contact->y;
    contact->z = point->z - contact->z;
    contact->w = point->w;
    lib_normalize_vector3((float*)contact);
    scale_vector(*contact, radius);
    contact->x += middle->x;
    contact->y += middle->y;
    contact->z += middle->z;
    contact->w = middle->w;
}

#endif
