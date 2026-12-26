#ifndef SO3_OVERLAYS_3454_00_SKILLS_MARIA_H
#define SO3_OVERLAYS_3454_00_SKILLS_MARIA_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class LibTransform;
class LibTransform;

struct Battle2D6F30Object5;
class FieldVec4A;
class BattleMariaActor;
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

    /**
     * @brief Point Maria's gun at the target. Without the flag for exact aim the direction gets a random error.
     *
     * With the lowest flag set the other hand is moved to the gun as well.
     *
     */
    void aim_maria_gun();

    /** @brief Stop Radiation Device if Maria is interrupted before the bits are out. */
    void cancel_radiation_device();

    /**
     * @brief Stop the running ability when Maria is hurt, pushed or disabled or its button is used to cancel.
     * @param state New state.
     * @param previous_state State she leaves.
     */
    void change_maria_state(u8 state, s32 previous_state);

    /** @brief Let Maria attack out of a dodge: remember the button and start the shot at frame 21, still sliding in the direction of the dodge. */
    void check_maria_dodge_attack();

    /**
     * @brief Fire a laser from Maria's gun, with its sound.
     * @param step_count Number of steps the laser moves in one update.
     * @param attack_kind Kind of the attack.
     * @param speed Speed of the laser.
     * @param max_length Greatest length of the laser.
     * @param aim_range Range in which the laser is aimed.
     * @param attack_index Index of the attack.
     * @param fixed_direction Direction of the shot, or null for the one Maria faces.
     * @param power Power in sixteenths.
     */
    void create_laser_shot(s32 step_count, s32 attack_kind, float speed, float max_length, float aim_range, s32 attack_index, FieldVec4A* fixed_direction, u8 power);

    /**
     * @brief Show the flash of a shot at Maria's gun.
     * @param color Color of its two emitters.
     */
    void create_muzzle_flash(Battle2D6F30Object5* color);

    /** @brief Stop Burst Emission: end its sounds and tell the burst to end. */
    void stop_burst_emission();

    /** @brief Stop Crescent Locus: release its sounds and fade the hit effect out if it can still hit. */
    void stop_crescent_locus();

    /** @brief Stop Laser Emission: release its sounds and end the beam quickly if it has just started. */
    void stop_laser_emission();

    /** @brief Stop what is left of Maria's earlier skills: the sounds, the magnetic field, the gravity bullet and the four bits. */
    void stop_maria_skill_effects();

    /** @brief Stop Pulse Emission: release its sounds and end the effect. */
    void stop_pulse_emission();

    /** @brief Stop Trident Arts: release its sounds and fade the hit effect out. */
    void stop_trident_arts();

    /** @brief Update Crescent Locus: create an attack that can hit from frame 20 to 50 and wait for the end of the motion. */
    void update_crescent_locus_skill();

    /**
     * @brief Update one shot: turn to the target, show the flash and fire the laser at the frame listed for the shot.
     * @param shot Entry of the frame table. Entry 2 fires where the gun points without aiming, and can be canceled.
     */
    void update_maria_shot(s32 shot);

    /**
     * @brief Update Aiming Device: aim with the beam at the target until the marker of the motion, then fire one laser.
     */
    void update_aiming_device_skill();

    /**
     * @brief Update Burst Emission. The firing part repeats as long as the button is pressed again in time and the fury can be paid.
     */
    void update_burst_emission_skill();

    /**
     * @brief Update Gravity Bullet: create the bullet in front of the gun and let it go at the marker of the motion.
     */
    void update_gravity_bullet_skill();

    /** @brief Update Laser Emission: create the beam at Maria's place and wait for the end of the motion. */
    void update_laser_emission_skill();

    /** @brief Update Magnetic Field: create the field around Maria and wait for the end of the motion. */
    void update_magnetic_field_skill();

    /**
     * @brief Update Pluto Horn: aim, then fire 5, 7 or 10 lasers by the level of the ability. All but the first are scattered.
     */
    void update_pluto_horn_skill();

    /** @brief Run Maria's Pulse Emission. Each of its volleys fires more lasers at higher skill levels. */
    void update_maria_pulse_emission();

    /**
     * @brief Update Radiation Device: release four bits in front of Maria at frame 29. They stay 300, 480 or 720 frames by the level of the ability.
     */
    void update_radiation_device_skill();

    /**
     * @brief Update Trident Arts: create an attack with three hit windows. Maria turns to the target before the second and the third kick.
     */
    void update_trident_arts_skill();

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
    LibTransform* gun_joint;
    LibTransform* support_joint;
    u8 has_shot;
    u8 is_aiming;
    u8 aim_flags;
    u8 is_dodge_attack;
    u8 unk2f8c[0x4];
};

void* func_002D8380(Battle2D8380Object* self);

#endif
