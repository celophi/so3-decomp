#ifndef SO3_OVERLAYS_3253_00_ENEMIES_BIO_CHIMERA_H
#define SO3_OVERLAYS_3253_00_ENEMIES_BIO_CHIMERA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle3169E0Object2;
struct Battle3169E0Object3;
struct Battle316B20Object3;
struct Battle316B20Object4;
struct Battle316B20Object5;
struct Battle316B20Object6;
class Battle3173A0Object2;
class BattleBreathObject;
class BattleEffect;
class BattleMudmanActor;

/** Battle object with vtable D_15D2B0 in main data. */
class BattleBioChimeraShot : public BattleGeneralFlightModel
{
public:
    BattleBioChimeraShot()
    {
        shooter = 0;
    }

    virtual ~BattleBioChimeraShot();

    virtual void on_hit_ground();

    void* shooter;
    s32 action;
    u8 unk2d8[0x8];
};

/** Battle object with vtable D_15DAD0 in main data. */
class BattleBioChimeraActor : public BattleEnemyActor
{
public:
    BattleBioChimeraActor();

    virtual ~BattleBioChimeraActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_pushed();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_special_attack_1();

    s32 variant;
    BattleBreathObject* breath;
    BattleObjectRef<BattleEffect> vortices[4];
    BattleObjectRef<BattleEffect> skill_effect;
    Battle3173A0Object2* gas;
    u8 wants_rage_skill;
    u8 unk2fed[0x3];
    float rage_skill_delay;
    u8 unk2ff4[0xC];
};

/**
 * @brief Create the attack a shot leaves at the place it hit, with the values of the action that shot it.
 * @param self Enemy that shot.
 * @param position Place of the hit.
 * @param action Action whose values the attack uses.
 * @param target Actor the attack is meant for.
 */
void create_biochimera_shot_explosion(BattleMudmanActor* self, void* position, s32 action, s32 target);

void shoot_biochimera_shot(void* receiver, void* homing_settings, float homing_time);

/**
 * @brief Start the breath when the action reaches its first frame, and go on to the next step.
 * @param self Enemy that acts.
 * @param breath_entries Joint and file entries of the breath.
 * @param breath_length Reach of the breath.
 */
void start_biochimera_breath(Battle3169E0Object2* self, Battle3169E0Object3* breath_entries, float breath_length);

/**
 * @brief Create an effect from the file of the enemy.
 * @param self Enemy that acts.
 * @param entries File entries of the effect.
 * @param position Place of the effect. May be null.
 * @param rotation Rotation of the effect. May be null.
 * @param model Model the effect is tied to, or 0.
 * @param ref Receives the handle of the effect. May be null.
 * @param duration Time the effect lasts. Zero lasts until its animation ends, below zero has no limit.
 * @return The effect, or null when it could not be created.
 * TODO: My guess is that a time of zero means until the animation ends and a negative one means no limit.
 */
void* create_biochimera_effect(BattleBioChimeraActor* self, Battle316B20Object3* entries, Battle316B20Object4* position, Battle316B20Object5* rotation, s32 model, Battle316B20Object6* ref, float duration);

#endif
