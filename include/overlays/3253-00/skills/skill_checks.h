#ifndef SO3_OVERLAYS_3253_00_SKILLS_SKILL_CHECKS_H
#define SO3_OVERLAYS_3253_00_SKILLS_SKILL_CHECKS_H

#include "types.h"
#include "overlays/3253-00/battle_debug.h"
#include "overlays/3253-00/skills/skill_strings.h"
#include "overlays/3253-00/effects/general_attack_object.h"
#include "overlays/3253-00/effects/general_laser_object.h"
#include "overlays/3253-00/effects/spark_object.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_emitters.h"
#include "overlays/3454-00/battle_laser.h"
#include "overlays/3454-00/battle_sounds.h"
#include "overlays/lib/vector.h"
#include "overlays/3253-00/skills/skill_inlines.h"

/** The members of a flight that a skill sets when it launches one. They lie over BattleFlightStateData. */
struct SkillFlightSettings
{
    FieldVec4A speed;
    u8 unk10[0x40];
    FieldVec4A homing;
    s32 homing_mode;
    void* tail_node;
    u8 unk68[0x10];
    float homing_time;
    u8 unk7c[0xC];
    float unk88;
    u8 unk8c[0x4];
    u8 hit_target_flags;
    u8 unk91[0x2];
    u8 is_homing;
    u8 unk94;
    u8 unk95;
    u8 unk96[0x2];
    u8 can_hit;
    u8 unk99;
    u8 unk9a[0x2];
    u8 unk9c;
    u8 unk9d[0x3];
};

/**
 * @brief Get the flight settings of a flying object.
 * @param flight Object that flies.
 * @return Its settings.
 */
template <class T> static inline SkillFlightSettings* get_flight_settings(T* flight)
{
    return (SkillFlightSettings*)flight->unk460;
}

/**
 * @brief Set how a flying object homes in on its target.
 * @param flight Object that flies.
 * @param mode How it turns.
 * @param turn How fast it turns and how that grows.
 * @param time Ticks for which it homes.
 */
template <class T> static inline void set_homing(T* flight, s32 mode, const FieldVec4A& turn, float time)
{
    get_flight_settings(flight)->homing_mode = mode;
    get_flight_settings(flight)->homing = turn;
    get_flight_settings(flight)->homing_time = time;
    get_flight_settings(flight)->is_homing = 1;
}

/**
 * @brief Have an effect take over what it needs from the actor it belongs to.
 * @param effect Effect whose owner is set.
 */
static inline void link_effect(BattleEffectOwner& effect)
{
    effect.link_owner();
}

/**
 * @brief Tell an effect whom it belongs to and whom it is aimed at.
 * @param effect Effect to set up.
 * @param target Actor it is aimed at, or null.
 * @param attacker Actor it belongs to.
 */
static inline void set_effect_actors(BattleEffectOwner& effect, void* target, void* attacker)
{
    effect.target = target;
    effect.attacker = attacker;
    effect.link_owner();
}

/**
 * @brief Choose the attack data an effect hits with.
 * @param effect Effect to set up.
 * @param kind Kind of attack.
 * @param index Index of the attack within its kind.
 */
static inline void set_effect_attack(BattleEffectOwner& effect, s32 kind, s32 index)
{
    effect.attack_kind = kind;
    effect.attack_index = index;
}

/**
 * @brief Create a laser object.
 * @param line Source line of the request.
 * @param file Source file name.
 * @return The laser, or null when there is no memory left.
 */
static inline BattleGeneralLaser* create_laser(s32 line, const char* file)
{
    void* memory = operator new(sizeof(BattleGeneralLaser), line, file);

    if (memory != 0)
    {
        memory = func_003C31A0((Battle3C7DA0Object*)memory);
    }

    return (BattleGeneralLaser*)memory;
}

/**
 * @brief Create an emitter of sparks.
 * @param line Source line of the request.
 * @param file Source file name.
 * @return The emitter, or null when there is no memory left.
 */
static inline BattleSparkEmitter* create_spark_emitter(s32 line, const char* file)
{
    BattleSparkEmitter* emitter = (BattleSparkEmitter*)operator new(sizeof(BattleSparkEmitter), line, file);

    if (emitter != 0)
    {
        emitter = (BattleSparkEmitter*)func_00395AE0((FieldArgumentStore12*)emitter);
    }

    return emitter;
}

/**
 * @brief Get the height of an actor.
 * @param actor Actor.
 * @return Its height.
 */
static inline float get_height(const BattleActor* actor)
{
    return actor->height;
}

/**
 * @brief Get the side an actor fights on.
 * @param actor Actor.
 * @return One for the enemies.
 */
static inline u8 get_side(const BattleActor* actor)
{
    return actor->is_enemy;
}

/**
 * @brief Add a span of frames in which an attack hits.
 * @param attack Attack.
 * @param shape_mask Shapes that hit in it.
 * @param start_frame First frame.
 * @param end_frame Last frame.
 * @return Index of the window.
 */
static inline s32 add_attack_window(BattleGeneralAttack* attack, s32 shape_mask, float start_frame, float end_frame)
{
    return add_attack_window((Battle3C8390Object2*)attack, shape_mask, start_frame, end_frame);
}

/**
 * @brief Get an attack as the table of its hit windows.
 * @param attack Attack.
 * @return The table.
 */
static inline IndexedRecordTableOwnertext_003C1A40* get_attack_windows(BattleGeneralAttack* attack)
{
    return (IndexedRecordTableOwnertext_003C1A40*)attack;
}

/**
 * @brief Let one hit window of an attack hit.
 * @param attack Attack.
 * @param index Index of the window.
 */
static inline void enable_attack_window(BattleGeneralAttack* attack, s32 index)
{
    attack->unk460[index * 0x24 + 0x22] = 1;
}

/** How a laser aims. The members lie over the unknown ones behind its speed. */
struct SkillLaserAim
{
    float range;
    float unk4;
};

/**
 * @brief Get the aim settings of a laser.
 * @param laser Laser to set up.
 * @return Its settings.
 */
static inline SkillLaserAim* get_laser_aim(BattleGeneralLaser* laser)
{
    return (SkillLaserAim*)&laser->range;
}

/**
 * @brief Report a joint that does not exist.
 * @param node Joint.
 * @param line Source line of the check.
 * @param file Source file name.
 */
static inline void check_node(const void* node, s32 line, const char* file)
{
    if (node == 0)
    {
        func_115C20(line, file, 0x18A89, 0, 0, 0, 0);
    }
}

/**
 * @brief Report a joint of an actor that was never looked up.
 * @param joint Joint.
 * @param line Source line of the check.
 * @param file Source file name.
 */
static inline void check_joint(const void* joint, s32 line, const char* file)
{
    if (joint == 0)
    {
        func_115C20(line, file, 0x18A88, 0, 0, 0, 0);
    }
}

#endif
