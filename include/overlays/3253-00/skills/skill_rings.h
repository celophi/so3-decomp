#ifndef SO3_OVERLAYS_3253_00_SKILLS_SKILL_RINGS_H
#define SO3_OVERLAYS_3253_00_SKILLS_SKILL_RINGS_H

#include "types.h"
#include "overlays/3454-00/battle_models.h"
#include "overlays/3454-00/battle_vu0.h"
#include "overlays/lib/vector.h"

/** How one edge of a shock wave grows and fades. The members lie over the ones of BattleShockWaveModel. */
struct SkillRingGrowth
{
    FieldVec4A speed;
    FieldVec4A acceleration;
    FieldVec4A size;
    float alpha_speed;
    float alpha_acceleration;

    /**
     * @brief Set how the edge grows and fades.
     * @param new_speed Speed to grow with.
     * @param change Change of the speed.
     * @param new_alpha_speed Speed to fade with.
     * @param alpha_change Change of the fade speed.
     */
    void set(const FieldVec4A& new_speed, const FieldVec4A& change, float new_alpha_speed, float alpha_change)
    {
        speed = new_speed;
        vu0_scale_xyz(&acceleration, &change, 0.5f);
        alpha_speed = new_alpha_speed;
        alpha_acceleration = alpha_change;
        alpha_acceleration *= 0.5f;
    }
};

/** How one edge of a wave starts and spreads. It is one of the entries that reset_wave_ring returns. */
struct SkillWaveRing
{
    FieldVec4A speed;
    FieldVec4A acceleration;
    u8 unk20[0x10];
    float unk30;
    float unk34;
    float radius;
    u8 unk3c[0x8];
    s32 color;
    u8 unk48[0x8];
};

/**
 * @brief Set the size and the colors of a ring.
 * @param ring Ring to change.
 * @param outer_color Color of the outer edge.
 * @param inner_color Color of the inner edge.
 * @param outer_radius Radius of the outer edge.
 * @param inner_radius Radius of the inner edge.
 * @param height Height between the edges.
 */
static inline void set_skill_ring_shape(BattleRingModel* ring, u32 outer_color, u32 inner_color, float outer_radius, float inner_radius, float height)
{
    // TODO: My guess is that the sizes are floats; BattleRingModel declares them as words.
    *(float*)&ring->outer_radius = outer_radius;
    ring->outer_color = outer_color;
    *(float*)&ring->outer_alpha = (float)((outer_color >> 24) & 0xFF);
    *(float*)&ring->inner_radius = inner_radius;
    ring->inner_color = inner_color;
    *(float*)&ring->inner_alpha = (float)((inner_color >> 24) & 0xFF);
    *(float*)&ring->height = height;
}

#endif
