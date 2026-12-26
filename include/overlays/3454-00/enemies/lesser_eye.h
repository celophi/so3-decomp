#ifndef SO3_OVERLAYS_3454_00_ENEMIES_LESSER_EYE_H
#define SO3_OVERLAYS_3454_00_ENEMIES_LESSER_EYE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

class BattleLesserEyeActor;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_163240 in main data. */
class BattleLesserEyeActor : public BattleEnemyActor
{
public:
    BattleLesserEyeActor();

    virtual ~BattleLesserEyeActor();

    virtual void update();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void update_appearance();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    BattleObjectRef<BattleEffect> skill_effect;
    BattleObjectRef<BattleGeneralAttack> attack;
    void* emitter_nodes[6];
    float shadow_follow_rate;
    float shadow_follow_goal;
    BattleObjectRef<BattleGeneralAttack> shadow;
    void* second_shadow_node;
    s32 third_shadow_node;
    u8 unk2fec[0x4];
    FieldVec4A shadow_position;
    float shadow_turn_time;
    u8 is_playing_idle_motion;
    u8 unk3005[0xB];
};

/**
 * @brief Shoot a projectile of a random kind from one of the emitters, roughly backward and upward.
 * @param self Enemy that acts.
 * @param emitter_index Number of the emitter, 0 to 5.
 */
void shoot_lesser_eye_projectile(BattleLesserEyeActor* self, s32 emitter_index);

#endif
