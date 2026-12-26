#ifndef SO3_OVERLAYS_3253_00_SKILLS_FATE_ENCHANT_WEAPON_H
#define SO3_OVERLAYS_3253_00_SKILLS_FATE_ENCHANT_WEAPON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2B2BA0Object;
class BattleEffect;
class BattleFaytActor;

/** Battle object with vtable D_15B060 in main data. */
class BattleDivineWeaponAngel : public BattleEffect
{
public:
    BattleDivineWeaponAngel()
    {
        is_ending = 0;
    }

    virtual ~BattleDivineWeaponAngel();

    virtual void update();

    u8 is_ending;
    u8 unk461[0xF];
};

/** Battle object with vtable D_15B0E0 in main data. */
class BattleEnchantWeaponEffect : public BattleEffect
{
public:
    BattleEnchantWeaponEffect()
    {
        emitter = 0;
        is_active = 0;
        has_ended = 0;
    }

    virtual ~BattleEnchantWeaponEffect();

    virtual void update();

    virtual u8 load(void* value0, s32 value1, s32 value2, s32 value3);

    Battle2B2BA0Object* emitter;
    s32 enchant_kind;
    float emission_scale;
    float duration;
    u8 is_active;
    u8 has_ended;
    u8 unk472[0xE];
};

/**
 * @brief Let the weapon give off more particles while its owner attacks and fewer otherwise.
 * @param self Weapon effect.
 */
void update_enchant_emission(BattleEnchantWeaponEffect* self);

/**
 * @brief Create the angel that appears while the divine weapon is cast.
 * @param self Fayt.
 */
void create_divine_weapon_angel(BattleFaytActor* self);

/**
 * @brief Cancel an enchantment that was interrupted before it took hold. The element is taken away from the attacks again.
 * @param self Fayt.
 */
void cancel_enchant_weapon(BattleFaytActor* self);

/**
 * @brief End the enchantment: let its effects run out and take the element away from the attacks.
 * @param self Fayt.
 */
void end_enchant_weapon(BattleFaytActor* self);

/**
 * @brief Watch a running enchantment, and clean up once its effect has ended or the battle is over.
 * @param self Fayt.
 */
void update_active_enchant(BattleFaytActor* self);

/**
 * @brief Update the abilities that enchant the weapon.
 *
 * Three of them give the attacks an element. The fourth is the divine weapon, which also calls the angel.
 *
 * @param self Fayt.
 */
void update_enchant_weapon(BattleFaytActor* self);

#endif
