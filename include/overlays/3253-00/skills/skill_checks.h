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

/**
 * @brief Have an effect take over what it needs from the actor it belongs to.
 * @param effect Effect whose owner is set.
 */
static inline void link_effect(BattleEffectOwner& effect)
{
    effect.link_owner();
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
    return new (line, file) BattleSparkEmitter;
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
        debug_report_error(line, file, 0x18A89, 0, 0, 0, 0);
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
        debug_report_error(line, file, 0x18A88, 0, 0, 0, 0);
    }
}

#endif
