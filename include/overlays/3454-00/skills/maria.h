#ifndef SO3_OVERLAYS_3454_00_SKILLS_MARIA_H
#define SO3_OVERLAYS_3454_00_SKILLS_MARIA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2D6F30Object5;
struct Battle2D7110Object5;
struct Battle2D7720Object3;
struct Battle2D8380Object;
class BattleEffect;

/** Battle object with vtable D_160CC0 in main data. */
class BattleMariaActor : public BattlePlayerActor
{
public:
    virtual ~BattleMariaActor();

    virtual void update();

    virtual void on_model_created();

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void clear_attack_hits();

    virtual void update_attack();

    virtual void update_ability();

    virtual void update_back_dodge();

    virtual void update_dodge();

    BattleEffectHandle<BattleEffect> ability_effect;
    u8 unk2ecc[0x24];
    FieldVec4A unk2ef0;
    FieldVec4A unk2f00;
    float skill_timer;
    u8 unk2f14[0xC];
    u8 unk2f20;
    u8 unk2f21[0x3];
    float radiation_bit_duration;
    BattleEffectHandle<BattleEffect> magnetic_field_effect;
    BattleEffectHandle<BattleEffect> gravity_bullet_effect;
    BattleEffectHandle<BattleEffect> radiation_bits[4];
    FieldVec4A aim_direction;
    void* gun_joint;
    s32 support_joint;
    u8 has_shot;
    u8 is_aiming;
    u8 aim_flags;
    u8 is_dodge_attack;
    u8 unk2f8c[0x4];
};

/**
 * @brief Stop what is left of Maria's earlier skills: the sounds, the magnetic field, the gravity bullet and the four bits.
 * @param self Maria.
 */
void stop_maria_skill_effects(BattleMariaActor* self);

/**
 * @brief Point Maria's gun at the target. Without the flag for exact aim the direction gets a random error.
 *
 * With the lowest flag set the other hand is moved to the gun as well.
 *
 * @param self Maria.
 */
void aim_maria_gun(Battle2D7720Object3* self);

/**
 * @brief Update one shot: turn to the target, show the flash and fire the laser at the frame listed for the shot.
 * @param self Maria.
 * @param shot Entry of the frame table. Entry 2 fires where the gun points without aiming, and can be canceled.
 */
void update_maria_shot(BattleMariaActor* self, s32 shot);

void* func_002D8380(Battle2D8380Object* self);

/**
 * @brief Show the flash of a shot at Maria's gun.
 * @param self Maria.
 * @param color Color of its two emitters.
 */
void create_muzzle_flash(BattleMariaActor* self, Battle2D6F30Object5* color);

/**
 * @brief Fire a laser from Maria's gun, with its sound.
 * @param self Maria.
 * @param step_count Number of steps the laser moves in one update.
 * @param attack_kind Kind of the attack.
 * @param speed Speed of the laser.
 * @param max_length Greatest length of the laser.
 * @param aim_range Range in which the laser is aimed.
 * @param attack_index Index of the attack.
 * @param fixed_direction Direction of the shot, or null for the one Maria faces.
 * @param power Power in sixteenths.
 */
void create_laser_shot(BattleMariaActor* self, s32 step_count, s32 attack_kind, float speed, float max_length, float aim_range, s32 attack_index, Battle2D7110Object5* fixed_direction, u8 power);

#endif
