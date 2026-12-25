#ifndef SO3_OVERLAYS_3454_00_SKILLS_CANNON_SHIELD_OBJECT_H
#define SO3_OVERLAYS_3454_00_SKILLS_CANNON_SHIELD_OBJECT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_flight.h"

class BattleCannonShieldEffect;
class BattleRogerActor;
struct Battle2C6CB0Object7;
struct Battle2C74B0Object3;
struct Battle2C7520Object;

/** Battle object with vtable D_1604D0 in main data. */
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

    u8 waypoint[0x10];
    s32 waypoint_timer;
    s8 has_hit_ground;
    u8 unk525[0xB];
};

/** Battle object with vtable D_160560 in main data. */
class BattleCannonShieldEffect : public BattleEffect
{
public:
    BattleCannonShieldEffect();

    virtual ~BattleCannonShieldEffect();

    virtual void update();

    virtual void fade_out();

    void* caster;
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
    Battle2C6CB0Object7* trail_particles;
    void* burst_effect;
    void* missiles[9];
    u8 unk4b8[0x8];
};

/** Battle object with vtable D_170350 in main data. */
class BattleClass170350 : public BattleModelEffect
{
public:
    BattleClass170350()
    {
        bursts = 0;
    }

    virtual ~BattleClass170350();

    virtual void update();

    void* bursts;
    u8 unk224[0xC];
};

/** Battle list node with vtable D_15FA70 in main data. */
class BattleClass15FA70 : public LibListSentinel
{
public:
    BattleClass15FA70()
    {
        unk24 = 0;
        unk30 = 0;
        unk40 = 0;
        unk4c = 0;
    }

    virtual ~BattleClass15FA70();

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
    u8 unk44[0x8];
    u8 unk4c;
    u8 unk4d[0x3];
};

/**
 * @brief Fire one missile from a node of the cannon. A lobbed missile goes up and comes down at a random place near the cannon, the others look for the target.
 * @param self Cannon effect.
 * @param node_name Name of the node the missile starts at.
 * @param is_lobbed 1 for a lobbed missile.
 * @return The missile, or null if it could not be made.
 */
void* create_cannon_missile(BattleCannonShieldEffect* self, void* node_name, u8 is_lobbed);

/**
 * @brief Skip the rest of the shots: go to the end of the motion and let the trail and the bursts end.
 * @param self Cannon effect.
 */
void cancel_cannon_shield(Battle2C74B0Object3* self);

/**
 * @brief Set how many missiles each of the three shots fires: one, two from level 4 and three from level 8.
 * @param self Cannon effect.
 * @param level Level of the ability.
 */
void set_cannon_shield_level(Battle2C7520Object* self, u32 level);

/**
 * @brief Stop Cannon Shield: release the sounds and skip the shots that are left.
 * @param self Roger.
 */
void stop_cannon_shield(BattleRogerActor* self);

#endif
