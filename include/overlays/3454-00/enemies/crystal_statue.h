#ifndef SO3_OVERLAYS_3454_00_ENEMIES_CRYSTAL_STATUE_H
#define SO3_OVERLAYS_3454_00_ENEMIES_CRYSTAL_STATUE_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleActor;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_166630 in main data. */
class BattleCrystalStatueActor : public BattleEnemyActor
{
public:
    BattleCrystalStatueActor();

    virtual ~BattleCrystalStatueActor();

    virtual void update();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_taken(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, s32 value5);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual void update_attack();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    /**
     * @brief Start a motion. The idle motion is sometimes replaced with a variation.
     * @param motion Motion number.
     * @param blend_frames Frames to blend from the last motion.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to keep the time of the last motion.
     */
    void set_crystal_statue_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time);

    s32 variant;
    s32 counter_step;
    BattleObjectRef<BattleEffect> skill_attacks[3];
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleActor* last_attacker;
    s32 last_hit_actor;
    s32 sound_handles[2];
    u8 is_idle_variation;
    u8 unk2fe9[0x7];
};

#endif
