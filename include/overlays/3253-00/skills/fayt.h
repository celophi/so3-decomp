#ifndef SO3_OVERLAYS_3253_00_SKILLS_FAYT_H
#define SO3_OVERLAYS_3253_00_SKILLS_FAYT_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_player_actor.h"

class BattleEnchantWeaponEffect;

class Battle2B4BD0Object;
struct Battle2B54D0Object;
class LibColorModel;
class BattleEffect;
class BattleGeneralAttack;

/** Battle object with vtable D_15B140 in main data. */
class BattleFaytActor : public BattlePlayerActor
{
public:
    virtual ~BattleFaytActor();

    virtual void update();

    virtual void on_model_created();

    virtual void func_slot30(void* value0);

    virtual void on_state_change(u8 value0, u8 value1);

    virtual void record_damage_dealt(void* value0, s32 value1, s32 value2, s32 value3, s32 value4, u8 value5);

    virtual float set_action(s32 value0);

    virtual void update_movement_motion();

    virtual void clear_attack_hits();

    virtual void update_attack();

    virtual void update_ability();

    BattleEffectHandle<BattleGeneralAttack> ability_effect;
    u8 unk2ecc[0x1C];
    s16 unk2ee8;
    u8 unk2eea[0x6];
    BattleEffectHandle<BattleGeneralAttack> attack_effect;
    float strayer_void_timer;
    u8 unk2f00[0xC];
    LibColorModel* sword_shape;
    BattleEnchantWeaponEffect* enchant_effect;
    s32 enchant_effect_slot;
    s32 enchant_effect_serial;
    s32 enchant_elements;
    BattleEffect* enchant_particles;
    BattleEffect* divine_weapon_angel;
    void* hit_actors[8];
    s16 long_heavy_step;
    u8 continues_high_attack;
    u8 unk2f2b[0x15];
};

/**
 * @brief Update the attack in which Fayt jumps toward his target and dives down on it. An ability button can cancel it.
 * @param self Fayt.
 */
void update_fayt_jump_attack(BattleFaytActor* self);

/**
 * @brief Update the heavy attack against a target high above. It can go on with a light attack while the target stays up there.
 * @param self Fayt.
 * @return Nonzero if another action was started.
 */
u8 update_high_heavy_attack(BattleFaytActor* self);

/**
 * @brief Update the heavy attack from a distance: jump, come down and go on with a light or heavy attack if the button was pressed.
 * @param self Fayt.
 * @return Nonzero if another action was started.
 */
u8 update_long_heavy_attack(BattleFaytActor* self);

/**
 * @brief Update the heavy attack at close range. Its second part needs the button and fury.
 * @param self Fayt.
 * @return Nonzero if another action was started.
 */
u8 update_short_heavy_attack(BattleFaytActor* self);

/**
 * @brief Update the light attack against a target high above. Every actor it hits is lifted up again.
 * @param self Fayt.
 */
void update_high_light_attack(BattleFaytActor* self);

/**
 * @brief Update the light attack from a distance: slide forward in a cloud of dust and strike. Its second part needs the button and fury.
 * @param self Fayt.
 * @return Nonzero if another action was started.
 */
u8 update_long_light_attack(Battle2B4BD0Object* self);

/**
 * @brief Update the light attack at close range. Its second part needs the button and fury.
 * @param self Fayt.
 * @return Nonzero if another action was started.
 */
u8 update_short_light_attack(BattleFaytActor* self);

/**
 * @brief Create Fayt with no running effects.
 * @param self Actor to set up.
 * @return The actor.
 */
void* func_002BB7E0(Battle2B54D0Object* self);

/**
 * @brief Stop the attack without the sword: show the sword again and fade the hit effect out.
 * @param self Fayt.
 */
void stop_swordless_attack(BattleFaytActor* self);

/**
 * @brief Update the ability in which Fayt fades his sword away, hits many times and gets the sword back.
 * @param self Fayt.
 */
void update_swordless_attack(BattleFaytActor* self);

#endif
