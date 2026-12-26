#ifndef SO3_OVERLAYS_3454_00_ENEMIES_EARTH_DRAGON_H
#define SO3_OVERLAYS_3454_00_ENEMIES_EARTH_DRAGON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEarthDragonActor;
class FieldVec4A;
struct Battle35CC10Object3;
class FieldVec4A;
struct Battle35CC10Object5;
struct Battle35CC10Object6;
class BattleBreathObject;
class BattleEffect;

/** Battle object with vtable D_16A380 in main data. */
class BattleEarthDragonActor : public BattleEnemyActor
{
public:
    BattleEarthDragonActor();

    virtual ~BattleEarthDragonActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    virtual void begin_attack();

    virtual void begin_skill(s32 value0);

    virtual void begin_special_attack();

    virtual void start_random_attack();

    virtual void start_skill(s32 value0, s32 value1);

    virtual void start_special_in_reach();

    /**
     * @brief Begin a skill if it fits: skill 2 works in the air only, all others on the ground only. Otherwise it is canceled.
     * @param announces Nonzero to show the name of the skill.
     * @param unused Unused.
     * @param unused2 Unused.
     */
    void begin_earth_dragon_skill(s32 announces, s32 unused, s32 unused2);

    /**
     * @brief Create an effect for the dragon and place it.
     * @param records Records of the effect.
     * @param position Position, or null.
     * @param rotation Rotation, or null.
     * @param parent Model it hangs on, or 0.
     * @param handle Receives the effect slot and the effect, or null.
     * @param duration Time it lasts, or 0 to keep it until it is released.
     * @return Effect, or null if it could not be created.
     */
    void* create_earth_dragon_effect(Battle35CC10Object3* records, FieldVec4A* position, Battle35CC10Object5* rotation, s32 parent, Battle35CC10Object6* handle, float duration);

    /**
     * @brief Start the special attack when a character is in reach, but only on the ground.
     * @return Whether it was started.
     */
    s32 start_earth_dragon_special_in_reach();

    /**
     * @brief Run a breath skill of the dragon while the hit window is open.
     * @param kind 0 for skill 1, 1 for skill 2.
     */
    void update_earth_dragon_breath(s32 kind);

    BattleObjectRef<BattleEffect> effect;
    BattleBreathObject* breath;
    float unk2fa4[1];
    u8 unk2fa8[0x28];
    u8 wants_flight_change;
    u8 unk2fd1[0x3];
    float flight_change_delay;
    float vertical_speed;
    u8 unk2fdc[0x4];
};

/**
 * @brief Hit every character within a radius of a point, each one again only after the hit interval.
 * @param self Enemy that acts.
 * @param position Middle of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_earth_dragon(BattleEarthDragonActor* self, FieldVec4A* position, float radius);

#endif
