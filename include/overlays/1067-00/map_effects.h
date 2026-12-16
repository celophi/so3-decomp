#ifndef SO3_OVERLAYS_1067_00_MAP_EFFECTS_H
#define SO3_OVERLAYS_1067_00_MAP_EFFECTS_H

#include "types.h"
#include "overlays/1067-00/character_actor.h"

#ifdef __cplusplus
struct LibBlendSubTarget;
class LibModel;
#else
typedef struct LibBlendSubTarget LibBlendSubTarget;
typedef struct LibModel LibModel;
#endif

#ifdef __cplusplus

/** Map effect that pulses a model's colour and glow and scrolls its second texture coordinates, with vtable D_157080. */
class FieldColorPulseEffect : public FieldMapEffect
{
public:
    /** @brief Start with no scroll, no glow and the cycle at its start. */
    FieldColorPulseEffect()
    {
        scroll_y = 0.0f;
        scroll_w = 0.0f;
        timer = 0.0f;
    }

    /** @brief Scroll the coordinates, then pulse the colour over a 200-tick cycle and the glow if there is one. */
    virtual void update();

    float scroll_y;
    float scroll_w;
    LibModel* model;
    LibBlendSubTarget* glow;
    float timer;
};

/** Map effect that scrolls two pairs of targets in opposite directions, with vtable D_157090. */
class FieldScrollPairEffect : public FieldMapEffect
{
public:
    /** @brief Start with both offsets at zero. */
    FieldScrollPairEffect()
    {
        u = 0.0f;
        v = 0.0f;
    }

    /** @brief Scroll both offsets a 64-unit cycle per second and apply them to the targets. */
    virtual void update();

    float u;
    float v;
    LibBlendSubTarget* targets[4];
};

/** Map effect that scrolls one target's texture offset, with vtable D_1570A0. */
class FieldScrollEffect : public FieldMapEffect
{
public:
    /** @brief Start with the offset at zero. */
    FieldScrollEffect()
    {
        offset = 0.0f;
    }

    /** @brief Advance the offset, wrapping it at 128, and apply it to the target. */
    virtual void update();

    float speed;
    float offset;
    float cycle;
    LibBlendSubTarget* target;
};
#endif

#endif
