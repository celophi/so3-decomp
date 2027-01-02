#ifndef SO3_OVERLAYS_3454_00_EFFECTS_BASE_POLYGON_OBJECT_H
#define SO3_OVERLAYS_3454_00_EFFECTS_BASE_POLYGON_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_effect.h"

class LibTransform;

/** Child effect that stays at a control node of the effect it belongs to, with vtable D_16F520 in main data. */
class BattlePolygonFilter : public BattleEffect
{
public:
    virtual ~BattlePolygonFilter();

    /** @brief Update the effect and move it to its node. */
    virtual void update();

    LibTransform* node;
};

#endif
