#ifndef SO3_OVERLAYS_LIB_GROUND_H
#define SO3_OVERLAYS_LIB_GROUND_H

#include "overlays/lib/vector.h"

class LibModel;

/** Ground that shadows are cast on and particles are measured against. The running overlay installs one of its own. */
class LibGround
{
public:
    /**
     * @brief Find the height of the ground under a point. Heights grow downwards.
     * @param point Point.
     * @param model Shadow model asking, or null.
     * @return Ground height.
     */
    virtual float ground_height_at(const FieldVec4B* point, LibModel* model) = 0;
};

/** Ground the shadow models are cast on. */
extern LibGround* g_shadow_model_ground;

/** Ground the shadow casters look for under their light. */
extern LibGround* g_shadow_caster_ground;

/** Ground that ends particles which hit it. */
extern LibGround* g_particle_grid_ground;

/** Ground that the particle scripts wait for. */
extern LibGround* g_particle_step_ground;

/** Ground the link system tests its free links against; without an overlay's own test it is flat at height zero. */
class LibLinkGround
{
public:
    /**
     * @brief Test whether a point has sunk into the ground.
     * @param point Point to test.
     * @param height Receives the ground height when it has.
     * @param depth Receives how deep links may sink when it has.
     * @return One for a point below the ground, otherwise zero.
     */
    virtual s32 test(const FieldVec4A* point, float* height, float* depth)
    {
        if (!(point->y <= 0.0f))
        {
            *height = 0.0f;
            *depth = 0.05f;
            return 1;
        }

        return 0;
    }
};

/** Ground of the link system. */
extern LibLinkGround* g_link_ground;

#endif
