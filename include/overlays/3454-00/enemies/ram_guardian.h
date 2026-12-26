#ifndef SO3_OVERLAYS_3454_00_ENEMIES_RAM_GUARDIAN_H
#define SO3_OVERLAYS_3454_00_ENEMIES_RAM_GUARDIAN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class LibTransform;

struct Battle3250E0Object4;
class FieldVec4A;
struct Battle325660Object3;
class FieldVec4A;
struct Battle325660Object5;
struct Battle325660Object6;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_164720 in main data. */
class BattleRamGuardianActor : public BattleEnemyActor
{
public:
    BattleRamGuardianActor();

    virtual ~BattleRamGuardianActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    /**
     * @brief Create an effect from the enemy's records.
     * @param files Record numbers of the model and the shape, and flags.
     * @param position Position, or null.
     * @param rotation Rotation, or null.
     * @param parent Model to follow, or zero.
     * @param handle Receives slot and serial of the effect, or null.
     * @param duration Life time in ticks. Zero and negative values select other end rules.
     * @return The effect, or null if it could not be made.
     */
    void* create_ram_guardian_effect(Battle325660Object3* files, FieldVec4A* position, Battle325660Object5* rotation, s32 parent, Battle325660Object6* handle, float duration);

    s32 variant;
    LibTransform* blast_node;
    float hit_delays[1];
    u8 unk2f9c[0x28];
    BattleObjectRef<BattleEffect> skill_effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    u8 unk2fe4[0xC];
};

/**
 * @brief Hit every opponent near a point.
 *
 * Each one can be hit again only after a delay.
 *
 * @param self Enemy.
 * @param center Center of the blast.
 * @param radius Radius of the blast.
 */
void hit_actors_in_ram_guardian_blast(Battle3250E0Object4* self, FieldVec4A* center, float radius);

/**
 * @brief Shoot a flying attack.
 * @param actor Enemy that shoots.
 * @param file_data Record numbers of the model and the shape.
 * @param position_data Start of the flight.
 * @param direction_data Direction of the flight.
 * @param rotation_data Rotation.
 * @param duration Life time in ticks.
 */
void shoot_ram_guardian_flight(void* actor, void* file_data, void* position_data, void* direction_data, void* rotation_data, float duration);

/**
 * @brief Create a sphere that grows and fades.
 * @param self Enemy.
 * @param color Color of the sphere.
 * @param position Center of the sphere.
 * @param grow_time Time to grow in ticks.
 * @param fade_rate Fade per tick.
 * @param end_radius Radius at the end.
 * TODO: My guess is that fade_rate is how fast the sphere fades.
 */
void create_ram_guardian_sphere(void* self, s32 color, void* position, float grow_time, float fade_rate, float end_radius);

#endif
