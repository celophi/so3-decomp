#ifndef SO3_OVERLAYS_3454_00_ENEMIES_EXECUTIONER03_H
#define SO3_OVERLAYS_3454_00_ENEMIES_EXECUTIONER03_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_laser.h"

class Battle3180E0Object3;
class Battle3180E0Object4;
class BattleEffect;
class BattleExecutioner03Actor;
class BattleGeneralAttack;
struct Battle317E20Object5;
class FieldVec4A;
struct Battle317E20Object7;
class BattleExecutioner03Actor;
/** Battle object with vtable D_1620F0 in main data. */
class BattleExecutioner03Laser : public BattleGeneralLaser
{
public:
    BattleExecutioner03Laser()
    {
        shooter = 0;
    }

    virtual ~BattleExecutioner03Laser();

    virtual void on_hit_ground();

    void* shooter;
    u8 unk284[0xC];
};

/** Battle object with vtable D_163840 in main data. */
class BattleExecutioner03Actor : public BattleEnemyActor
{
public:
    BattleExecutioner03Actor();

    virtual ~BattleExecutioner03Actor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_special_attack_1();

    /**
     * @brief Shoot a laser.
     * @param model_entry File entry of the laser.
     * @param laser_settings Speed and lengths of the laser.
     * @param position Place the laser starts at.
     * @param rotation Rotation the direction is taken from.
     * @param hit_flash Kind of the flash on a hit.
     * @param ref Receives the handle of the laser. May be null.
     * @return The laser, or 0 when it could not be created.
     */
    s32 shoot_enforcer_laser(s32 model_entry, Battle317E20Object5* laser_settings, void* position, FieldVec4A* rotation, u8 hit_flash, Battle317E20Object7* ref);

    /** @brief Keep the effect on the ground under the flight of Destruction, and let it fade when the flight is over. */
    void update_enforcer_ground_effect();

    /** @brief Run a special attack: create the attack with one hit window and start its sequence. */
    void update_enforcer_special_attack();

    s32 variant;
    BattleObjectRef<BattleEffect> effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> destruction_flight;
    BattleObjectRef<BattleEffect> ground_effect;
    Battle3180E0Object3* first_dummy_node;
    Battle3180E0Object4* second_dummy_node;
    u8 unk2fdc[0x4];
};

#endif
