#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3253-00/characters/character_animation.h"
#include "overlays/3253-00/effects/base_polygon_object.h"
#include "overlays/3253-00/effects/root_particle_object.h"
#include "overlays/3253-00/interface/effect_manager.h"
#include "overlays/3253-00/skills/burst_emission.h"
#include "overlays/3253-00/skills/skill_checks.h"
#include "overlays/3253-00/skills/souffle_dance_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_root_particle.h"

/**
 * @brief Fade out the burst and leave its loop.
 * @param self Burst effect.
 */
void fade_out_burst_emission(BattleSouffleDanceEffect* self)
{
    fade_out_effect((Battle3B24E0Object6*)self);

    if (self->has_started_fading != 0)
    {
        set_motion_repeat(&self->part_set, 0);
        self->state = 2;
    }

    if (self->is_finished != 0)
    {
        self->advances_motion = 0;
        self->state = 3;
    }
}

/** The slots of BattleRootParticle, to ask for new particles with the position and the count. */
class Battle2D5310Object
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C(void* value0, s32 value1);
};

/**
 * @brief Hit an actor and give off particles at the side of its body that faces the burst.
 * @param self Burst effect.
 * @param origin Point the hit comes from.
 * @param contact_point Point of contact. Only its height is used.
 * @param actor Actor that was hit.
 */
void hit_actor_with_burst_emission(BattleBurstEmissionEffect* self, FieldVec4A* origin, const FieldVec4A* contact_point, BattleActor* actor)
{
    FieldVec4A hit_position = actor->position;
    hit_position.y = contact_point->y;
    float x = origin->x - hit_position.x;
    float z = origin->z - hit_position.z;
    float inverse_distance = ee_rsqrt(1.0f, x * x + z * z);
    x *= inverse_distance;
    z *= inverse_distance;
    float radius = actor->radius;
    hit_position.x += x * radius;
    hit_position.z += z * radius;
    check_attacker(self->attacker, 183, D_3E3910);
    check_attack_number(self->attack_kind, 184, D_3E3910);
    check_attack_number(self->attack_index, 185, D_3E3910);
    battle_apply_attack_hit(self->attacker, actor, &hit_position, self->attack_kind, self->attack_index, origin, 0x100, 0, 0);

    if (self->hit_particles != 0)
    {
        ((Battle2D5310Object*)self->hit_particles)->func_slot5C(&hit_position, 1);
    }
    else
    {
        BattleRootParticle* particles = new (195, D_3E3910) BattleRootParticle;

        if (particles != 0)
        {
            bool has_failed = 1;

            if (particles->load((void*)self->hit_particle_data, 0, 0) & 0xFF)
            {
                s32 slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, particles, 1, 0);

                if (slot >= 0)
                {
                    ((Battle2D5310Object*)particles)->func_slot5C(&hit_position, 1);
                    particles->pool = 0;
                    has_failed = 0;
                    particles->slot = slot;
                }
            }

            if (has_failed)
            {
                particles->destroy();
                particles = 0;
                FlushCache(0);
            }
        }

        self->hit_particles = particles;

        if (particles == 0)
        {
            battle_show_debug_text(new (214, D_3E3910) BattleDebugText, D_3E3930);
        }
    }
}
