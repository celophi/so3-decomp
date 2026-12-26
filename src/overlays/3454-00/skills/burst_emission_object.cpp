#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/battle_effect_manager.h"
#include "overlays/3454-00/skills/souffle_dance_object.h"
#include "overlays/3454-00/skills/burst_emission.h"
#include "overlays/3454-00/battle_root_particle.h"

/**
 * @brief Fade out the burst and leave its loop.
 */
void BattleSouffleDanceEffect::fade_out_burst_emission()
{
    fade_out_effect((Battle3B24E0Object6*)this);

    if (has_started_fading != 0)
    {
        set_motion_repeat(&part_set, 0);
        state = 2;
    }

    if (is_finished != 0)
    {
        advances_motion = 0;
        state = 3;
    }
}

struct Battle2D5310Object4
{
    u8 unk00[0x4];
    float unk04;
};

struct Battle2D5310Object2
{
    u8 unk00[0x338];
    void* unk338;
    u8 unk33c[0x1C];
    s32 unk358;
    s32 unk35c;
    u8 unk360[0x30];
    s32 unk390;
    float unk394;
    u8 unk398[0xD8];
    BattleRootParticle* unk470;
    s32 unk474;
};

/**
 * @brief Hit an actor and give off particles at the side of its body that faces the burst.
 * @param self Burst effect.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact. Only its height is used.
 * @param actor Actor that was hit.
 */
void hit_actor_with_burst_emission(Battle2D5310Object2* self, FieldVec4A* origin, Battle2D5310Object4* contact_point, Battle2B7510Object7* actor)
{
    FieldVec4A hit_position = actor->unk60;
    hit_position.y = contact_point->unk04;
    float x = origin->x - hit_position.x;
    float z = origin->z - hit_position.z;
    float inverse_distance = ee_rsqrt(1.0f, x * x + z * z);
    x *= inverse_distance;
    z *= inverse_distance;
    float actor_radius = actor->unk520;
    hit_position.x += x * actor_radius;
    hit_position.z += z * actor_radius;
    battle_apply_attack_hit(self->unk338, actor, &hit_position, self->unk358, self->unk35c, origin, self->unk394 * self->unk390, 0, 0);
    BattleRootParticle* particles = self->unk470;

    if (particles != 0)
    {
        particles->queue_particle_request((const FieldVec4A*)&hit_position, 1);
        return;
    }

    BattleRootParticle* made = new (0) BattleRootParticle;

    BattleRootParticle* new_particles = made;

    if (new_particles != 0)
    {
        bool has_failed = 1;

        if (made->load((void*)self->unk474, 0, 0) & 0xFF)
        {
            s32 effect_slot = g_battle->app->effects->add(new_particles, 1, 0);

            if (effect_slot >= 0)
            {
                new_particles->queue_particle_request((const FieldVec4A*)&hit_position, 1);
                new_particles->pool = 0;
                has_failed = 0;
                new_particles->slot = effect_slot;
            }
        }

        if (has_failed)
        {
            new_particles->destroy();
            new_particles = 0;
            FlushCache(0);
        }
    }

    self->unk470 = new_particles;
}
