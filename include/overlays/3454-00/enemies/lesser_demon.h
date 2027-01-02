#ifndef SO3_OVERLAYS_3454_00_ENEMIES_LESSER_DEMON_H
#define SO3_OVERLAYS_3454_00_ENEMIES_LESSER_DEMON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_object_ref.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_flight.h"

struct Battle337800Object2;
struct Battle3381F0Object5;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_165F10 in main data. */
class BattleLesserDemonShot : public BattleGeneralFlight
{
public:
    BattleLesserDemonShot()
    {
        step = 0;
        color_time = 0.0f;
        animated_node = 0;
        FieldVec4A vector;
        vector.x = 0.1f;
        vector.y = 0.0f;
        vector.z = 0.1f;
        vector.w = 1.0f;
        speed = vector;
    }

    virtual ~BattleLesserDemonShot();

    virtual void update();

    virtual void on_hit_actor(const FieldVec4A* origin, const FieldVec4A* point, BattleActor* actor);

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    /**
     * @brief Load the shot and find its animated node.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_lesser_demon_shot(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    s32 step;
    float color_time;
    void* animated_node;
    u8 unk51c[0x4];
};

/** Battle object with vtable D_165FA0 in main data. */
class BattleLesserDemonActor : public BattleEnemyActor
{
public:
    BattleLesserDemonActor();

    virtual ~BattleLesserDemonActor();

    virtual void update();

    virtual void on_model_created();

    virtual void set_motion(s32 value0, float value1, s32 value2, s32 value3);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_skill_3();

    virtual void update_skill_4();

    virtual void update_skill_5();

    virtual void update_special_attack_1();

    virtual void begin_attack();

    virtual void begin_skill(s32 value0);

    virtual void begin_special_attack();

    virtual void start_random_attack();

    virtual void start_skill(s32 value0, s32 value1);

    virtual void start_special_in_reach();

    /**
     * @brief Begin a skill. In the air it is canceled.
     * @param announces Nonzero to show the name of the skill.
     * @param unused Unused.
     */
    void begin_lesser_demon_skill(s32 announces, s32 unused);

    /**
     * @brief Start a motion. Motion 10 has another version for the air.
     * @param motion Motion number.
     * @param blend_frames Frames to blend from the last motion.
     * @param is_looping Nonzero to repeat the motion.
     * @param keeps_time Nonzero to keep the time of the last motion.
     */
    void set_lesser_demon_motion(s32 motion, float blend_frames, bool is_looping, s32 keeps_time);

    /**
     * @brief Start the special attack when a character is in reach, but only on the ground.
     * @return Whether it was started.
     */
    s32 start_lesser_demon_special_in_reach();

    /**
     * @brief Start a ring around the enemy.
     * @param waves Holder of the rings.
     */
    void start_lesser_demon_wave(void* waves);

    s32 variant;
    BattleObjectRef<BattleGeneralAttack> attack;
    BattleObjectRef<Battle337800Object2> shot;
    BattleObjectRef<BattleEffect> skill_effect;
    Battle3381F0Object5* wave_model;
    u8 wants_to_switch_flight;
    u8 unk2fc9[0x3];
    float flight_switch_delay;
    float vertical_speed;
    u8 unk2fd4[0xC];
};

/**
 * @brief Create the holder of the rings around the enemy.
 * @param actor Enemy.
 * @return The holder, or null if it could not be made.
 */
void* create_lesser_demon_waves(void* actor);

s32 shoot_lesser_demon_shot(void* actor, void* file_data, void* position_data, void* velocity_data, void* handle_data, float duration);

#endif
