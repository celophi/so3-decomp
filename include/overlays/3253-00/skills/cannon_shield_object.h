#ifndef SO3_OVERLAYS_3253_00_SKILLS_CANNON_SHIELD_OBJECT_H
#define SO3_OVERLAYS_3253_00_SKILLS_CANNON_SHIELD_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_flight.h"
#include "overlays/3454-00/battle_root_particle.h"
#include "overlays/3253-00/characters/character_animation.h"

class BattleCannonShieldEffect;
class BattleCannonShieldMissile;
class BattleBurstEffect;
class BattleRogerActor;
struct Battle2C74B0Object3;

class FieldVec4A;

/** Battle object with vtable D_15BAF0 in main data. */
class BattleCannonShieldMissile : public BattleGeneralFlight
{
public:
    BattleCannonShieldMissile()
    {
        waypoint_timer = 0;
        has_hit_ground = 0;
    }

    virtual ~BattleCannonShieldMissile();

    virtual void on_hit_ground();

    virtual void update_homing();

    /**
     * @brief End the flight where the missile touched the ground, and remember that it did.
     * @param origin Position the hit comes from.
     * @param point Position of the contact.
     */
    void finish_cannon_shield_missile_on_ground(const FieldVec4A* origin, const FieldVec4A* point);

    /**
     * @brief Turn a missile toward a waypoint that is chosen again at a fixed interval. Far from the target the waypoint lies up to 300 units ahead with a random
     * offset, close to it the waypoint is the target.
     * @param position Position of the missile.
     * @param target_position Position of the target.
     * @param direction Direction of the flight, which is turned.
     */
    void update_cannon_missile_homing(const FieldVec4A* position, const FieldVec4A* target_position, FieldVec4A* direction);

    FieldVec4A waypoint;
    float waypoint_timer;
    u8 has_hit_ground;
    u8 unk525[0xB];
};

/** Battle object with vtable D_15BB80 in main data. */
class BattleCannonShieldEffect : public BattleEffect
{
public:
    BattleCannonShieldEffect()
    {
        state = 0;
        trail_particles = 0;
        burst_effect = 0;

        for (s32 i = 0; i < 9; i++)
        {
            missiles[i] = 0;
        }
    }

    virtual ~BattleCannonShieldEffect();

    virtual void update();

    virtual void fade_out();

    /**
     * @brief Fire one missile from a node of the cannon. A lobbed missile goes up and comes down at a random place near the cannon, the others look for the target.
     * @param node_name Name of the node the missile starts at.
     * @param is_lobbed 1 for a lobbed missile.
     * @return The missile, or null if it could not be made.
     */
    BattleCannonShieldMissile* create_cannon_missile(void* node_name, u8 is_lobbed);

    /** @brief Fade out the cannon and stop firing. */
    void fade_out_cannon_shield();

    BattleRogerActor* caster;
    s32 missile_model_data;
    s32 missile_animation_data;
    s32 missile_shape_data;
    s32 missile_shape_size;
    s32 burst_data;
    s32 trail_data;
    s32 explosion_model_data;
    s32 explosion_animation_data;
    s32 explosion_shape_data;
    s32 explosion_shape_size;
    BattleRootParticle* trail_particles;
    BattleBurstEffect* burst_effect;
    BattleCannonShieldMissile* missiles[9];
    u8 unk4b8[0x8];
};

class BattleParticleBurst;

/** Battle object with vtable D_16A0E0 in main data. */
class BattleBurstEffect : public BattleModelEffect
{
public:
    BattleBurstEffect()
    {
        bursts = 0;
    }

    virtual ~BattleBurstEffect();

    virtual void update();

    /**
     * @brief Add a burst to the list and give it the emitters.
     * @param burst Burst to add.
     */
    void add_burst(BattleParticleBurst* burst);

    /**
     * @brief Set the particle size of the first two emitters.
     * @param first_size Size for the first emitter.
     * @param second_size Size for the second emitter.
     */
    void set_burst_particle_sizes(float first_size, float second_size);

    void* bursts;
    u8 unk224[0xC];
};

/** Battle list node with vtable D_15B0C0 in main data. */
class BattleParticleBurst : public LibListSentinel
{
public:
    BattleParticleBurst()
    {
        unk24 = 0;
        unk30 = 0;
        unk40 = 0;
        unk4c = 0;
    }

    virtual ~BattleParticleBurst();

    FieldVec4A unk10;
    float unk20;
    s32 unk24;
    s32 unk28;
    float unk2c;
    s32 unk30;
    s32 unk34;
    float unk38;
    float unk3c;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    u8 unk4c;
    u8 unk4d[0x3];
};

/**
 * @brief Jump to a time of the motions of a part set.
 * @param motions Part set to change.
 * @param frame Time to jump to.
 */
void battle_set_part_frame(BattlePartSet* motions, float frame);

#endif
