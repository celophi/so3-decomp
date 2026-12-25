#ifndef SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_MARIA_H
#define SO3_OVERLAYS_3454_00_ENEMIES_ENEMY_MARIA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class Battle306D60Object;
class Battle307890Object;
class BattleEffect;
class BattleEnemyMariaActor;
class BattleGeneralAttack;
class LibTransform;
struct Battle306ED0Object3;
struct Battle307090Object4;

/** Battle object with vtable D_162A60 in main data. */
class BattleEnemyMariaActor : public BattleEnemyActor
{
public:
    BattleEnemyMariaActor();

    virtual ~BattleEnemyMariaActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void clear_attack_hits();

    virtual void update_approach();

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    BattleEffectHandle<BattleEffect> skill_effect;
    BattleEffectHandle<BattleEffect> unk2f9c;
    BattleEffectHandle<BattleEffect> unk2fa8;
    BattleEffectHandle<BattleEffect> unk2fb4;
    BattleEffectHandle<BattleGeneralAttack> skill_attack;
    u8 unk2fcc[0x4];
    FieldVec4A aim_direction;
    void* right_hand_node;
    LibTransform* left_hand_node;
    u8 has_fired;
    u8 is_aiming;
    u8 aim_flags;
    u8 dodge_motion;
    u8 unk2fec[0x4];
};

/**
 * @brief Stop Laser Blast: release the sequence and end the effect.
 * @param self Enemy that acts.
 */
void stop_enemy_maria_laser_blast(BattleEnemyMariaActor* self);

/**
 * @brief Stop Triple Kick: release the sequence and let the effect fade.
 * @param self Enemy that acts.
 */
void stop_enemy_maria_triple_kick(BattleEnemyMariaActor* self);

/**
 * @brief Run the hop to the side.
 * @param self Enemy that acts.
 * @return 1 when the hop is over, 0 while it lasts.
 */
s32 update_enemy_maria_dodge(Battle306D60Object* self);

/**
 * @brief Show the flash at the gun.
 * @param self Enemy that acts.
 * @param color Color of the flash.
 */
void create_enemy_maria_muzzle_flash(BattleEnemyMariaActor* self, Battle306ED0Object3* color);

/**
 * @brief Shoot a laser from the gun.
 * @param self Enemy that acts.
 * @param hit_count Number of actors the laser can hit.
 * @param attack_kind Kind of the attack, 1 for actions and skills.
 * @param speed Speed of the laser.
 * @param range Distance over which the laser grows.
 * @param length Largest length of the laser.
 * @param attack_index Action number of the attack.
 * @param direction Direction to shoot in. Null to shoot where she looks.
 * TODO: My guess is that hit_count limits how many actors one laser can hit.
 */
void shoot_enemy_maria_laser(BattleEnemyMariaActor* self, s32 hit_count, s32 attack_kind, float speed, float range, float length, s32 attack_index, Battle307090Object4* direction);

/**
 * @brief Bend the gun arm so that it points at the target, and keep the direction. The aim sways a little unless that
 *        is turned off, and the other hand can be put to the gun.
 * @param self Enemy that acts.
 */
void aim_enemy_maria_gun(BattleEnemyMariaActor* self);

/**
 * @brief Run one shot: turn to the target, aim, flash and shoot a laser.
 * @param self Enemy that acts.
 * @param shot_index Entry of the table with the frames of the shot.
 */
void update_enemy_maria_shot(BattleEnemyMariaActor* self, s32 shot_index);

/**
 * @brief Run the light attack for the close distance. In 5 percent of the cases, or when the target attacks in her
 *        direction, she hops aside and shoots instead.
 * @param self Enemy that acts.
 */
void update_enemy_maria_close_light_attack(Battle307890Object* self);

#endif
