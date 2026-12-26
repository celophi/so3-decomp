#ifndef SO3_OVERLAYS_3253_00_ENEMIES_BAT_H
#define SO3_OVERLAYS_3253_00_ENEMIES_BAT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_enemy_actor.h"

class BattleGeneralAttack;
struct Battle34FBC0Object5;
struct Battle34FBC0Object6;
struct Battle34FBC0Object7;
struct Battle34FBC0Object8;
struct Battle350230Object5;

/** Battle object with vtable D_162DA0 in main data. */
class BattleBatActor : public BattleEnemyActor
{
public:
    BattleBatActor();

    virtual ~BattleBatActor();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void update_attack();

    virtual void update_skill_1();

    virtual void update_skill_2();

    virtual void update_special_attack_1();

    s32 variant;
    float wave_interval;
    BattleObjectRef<BattleGeneralAttack> attack;
    float vertical_speed;
    u8 unk2fac[0x4];
};

/**
 * @brief Send out a sound wave that grows while it flies.
 * @param self Enemy that acts.
 * @param record Record of the wave.
 * @param position Place to start from.
 * @param direction Direction to fly in.
 * @param range Distance it flies.
 */
void shoot_bat_sound_wave(Battle34FBC0Object5* self, Battle34FBC0Object6* record, Battle34FBC0Object7* position, Battle34FBC0Object8* direction, float range);

/**
 * @brief Move the bat down to its target and back up to its flight height in step with the motion.
 * @param self Enemy that acts.
 * @param sound Sound of the dive, or a negative number.
 * @param volume Volume of the sound.
 * @param is_high Nonzero to dive less deep.
 */
void update_bat_dive(Battle350230Object5* self, s32 sound, s32 volume, s32 is_high);

#endif
