#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ISERIA_QUEEN_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ISERIA_QUEEN_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_laser.h"

class BattleScreenFade;
class BattleActor;
class BattleEffect;
class BattleGeneralAttack;
class FieldVec4A;
struct Battle31AFF0Object4;
struct Battle31B310Object3;
struct Battle31B480Object6;
struct Battle31B480Object7;
struct Battle31B480Object8;
struct Battle31B8F0Object;
class BattleGeneralAttack;
/** Battle object with vtable D_163AE0 in main data. */
class BattleIseriaQueenLaser : public BattleGeneralLaser
{
public:
    BattleIseriaQueenLaser()
    {
        unk284 = 0;
        shooter = 0;
    }

    virtual ~BattleIseriaQueenLaser();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    s32 shooter;
    s32 unk284;
    s32 star_index;
    s32 bounce_count;
};

/** Battle object with vtable D_163B50 in main data. */
class BattleIseriaQueenActor : public BattleEnemyActor
{
public:
    BattleIseriaQueenActor();

    virtual ~BattleIseriaQueenActor();

    virtual void update();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_special_attack_1();

    virtual void start_skill(s32 value0, s32 value1);

    /**
     * @brief Start a skill. Binding Field is refused while the last field is still there.
     * @param action Action number of the skill.
     * @param target Target of the skill.
     * @param unused Not used.
     */
    void start_iseria_queen_skill(s32 action, s32 target, s32 unused);

    u8 unk2f90[0x4];
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<BattleEffect> star_effect;
    BattleSequencer* skill_sequencer;
    s32 star_nodes[2][12];
    float star_glow_times[12];
    float star_hit_delays[12];
    float star_hit_times[12];
    BattleObjectRef<BattleGeneralAttack> binding_field;
    LibTransform* cylinder_node;
    void* wave_node;
    s32 binding_result;
    BattleScreenFade* screen_fade;
    s16 screen_fade_slot;
    s16 screen_fade_pool;
    BattleActor* bound_actor;
    void* judgment_nodes[3];
    void* judgment_animations[3];
    float judgment_times[3];
    float judgment_key_times[3];
};

/**
 * @brief Hit every player character near a star, measured on the ground.
 * @param self Enemy that acts.
 * @param star Number of the star. The row is in the upper bits.
 * @param attack_kind Kind of the attack, 1 for actions and skills.
 * @param attack_index Action number of the attack.
 * @param range Distance added to her radius.
 */
void hit_actors_near_star(Battle31AFF0Object4* self, s32 star, s32 attack_kind, s32 attack_index, float range);

/**
 * @brief Create the attack on the ground below a star.
 * @param self Enemy that acts.
 * @param star Number of the star.
 */
void create_star_explosion(Battle31B310Object3* self, s32 star);

/**
 * @brief Shoot a laser from one star to another.
 * @param self Enemy that acts.
 * @param from_star Star to start at. Below zero to start above the center of the field.
 * @param to_star Star to end at. The row is in the upper bits.
 * @param laser_settings Speed and lengths of the laser.
 * @param ref Receives the handle of the laser. May be null.
 * @return The laser, or 0 when it could not be created.
 */
s32 shoot_iseria_queen_laser(Battle31B480Object6* self, s32 from_star, s32 to_star, Battle31B480Object7* laser_settings, Battle31B480Object8* ref);

/**
 * @brief Show a wave of two rings at a star.
 * @param self Enemy that acts.
 * @param kind Entry of the table with the sizes.
 * @param star Number of the star. Below zero to use the position.
 * @param position Place of the wave when no star is given.
 * @param first_height Height of the first ring.
 * @param second_height Height of the second ring.
 */
void create_star_wave(Battle31B8F0Object* self, s32 kind, s32 star, FieldVec4A* position, float first_height, float second_height);

#endif
