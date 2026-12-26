#ifndef SO3_OVERLAYS_3454_00_BATTLE_OCCLUSION_FADER_H
#define SO3_OVERLAYS_3454_00_BATTLE_OCCLUSION_FADER_H

#include "types.h"
#include "overlays/lib/clip_region.h"
#include "overlays/lib/vector.h"

/** Fades out the actors that block the camera's view, with vtable D_15EA30 in main data. */
class BattleOcclusionFader : public LibListObject
{
public:
    /** @brief Start with an empty sphere at the origin. */
    BattleOcclusionFader();

    virtual ~BattleOcclusionFader();

    /**
     * @brief Report the default list kind.
     * @return Five.
     */
    virtual s32 get_default_list_kind();

    /** @brief Fade out actors that come too close to the camera and fade them in again when they are gone. */
    virtual void update();

    FieldVec4A sphere;
};

#endif
