#ifndef SO3_OVERLAYS_3454_00_ENEMIES_MACHINE06_H
#define SO3_OVERLAYS_3454_00_ENEMIES_MACHINE06_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleEffect;
class BattleMachine06Actor;
struct Battle330370Object5;
struct Battle330370Object6;
struct Battle330370Object7;
struct Battle330370Object8;
struct Battle330370Object9;
struct Battle330610Object4;
struct Battle330610Object5;
struct Battle330830Object5;

/** Battle object with vtable D_165730 in main data. */
class BattleMachine06Actor : public BattleEnemyActor
{
public:
    BattleMachine06Actor();

    virtual ~BattleMachine06Actor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleEffect> flame_effect;
    u8 hit_delays[0x2C];
    s32 bomb_count;
    float bomb_delay;
    void* spinning_node;
    s32 spinning_node2;
    float spin_angle;
    float spin_angle2;
    s32 sound_handle;
    u8 unk2fec[0x4];
};

void drop_machine06_bomb(BattleMachine06Actor* self, Battle330370Object5* files, Battle330370Object6* position, Battle330370Object7* rotation, Battle330370Object8* direction, Battle330370Object9* velocity);

/**
 * @brief Hit every opponent near a point.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 * @param center Center of the area.
 * @param radius Radius of the area.
 */
void hit_actors_near_machine06_point(Battle330610Object4* self, Battle330610Object5* center, float radius);

/**
 * @brief Create a ring for the flame of the machine.
 * @param self Enemy.
 * @param position Center of the ring.
 * @param rotation Rotation of the ring.
 * @return The ring, or null if it could not be made.
 */
void* create_machine06_heat_ring(void* self, void* position, Battle330830Object5* rotation);

#endif
