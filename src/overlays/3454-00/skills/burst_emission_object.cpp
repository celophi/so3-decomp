#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/characters/character_animation.h"
#include "overlays/3454-00/effects/base_polygon_object.h"
#include "overlays/3454-00/effects/root_particle_object.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/skills/souffle_dance_object.h"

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
    Battle2D5310Object* unk470;
    s32 unk474;
};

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

    virtual u8 func_slot50(s32 value0, s32 value1, s32 value2);

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C(void* value0, s32 value1);

    u8 unk04[0xCC];
    s32 unkd0;
    s32 unkd4;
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
    Battle2D5310Object* particles = self->unk470;

    if (particles != 0)
    {
        particles->func_slot5C(&hit_position, 1);
        return;
    }

    Battle2D5310Object* made = (Battle2D5310Object*)operator new(0x240, 0);

    if (made != 0)
    {
        made = (Battle2D5310Object*)func_0039DE90((Battle39DE90Object*)made);
    }

    Battle2D5310Object* new_particles = made;

    if (new_particles != 0)
    {
        bool has_failed = 1;

        if (made->func_slot50(self->unk474, 0, 0) & 0xFF)
        {
            s32 effect_slot = battle_add_effect((Battle243E90Object3*)g_battle->app->effects, new_particles, 1, 0);

            if (effect_slot >= 0)
            {
                new_particles->func_slot5C(&hit_position, 1);
                new_particles->unkd0 = 0;
                has_failed = 0;
                new_particles->unkd4 = effect_slot;
            }
        }

        if (has_failed)
        {
            new_particles->func_slot10();
            new_particles = 0;
            FlushCache(0);
        }
    }

    self->unk470 = new_particles;
}
