#ifndef SO3_OVERLAYS_3454_00_SKILLS_FATE_ENCHANT_WEAPON_H
#define SO3_OVERLAYS_3454_00_SKILLS_FATE_ENCHANT_WEAPON_H

#include "types.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_effect.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_player_actor.h"

struct Battle2B2BA0Object;
class BattleFaytActor;
class Battle2B3610Object4;
class BattleEffect;
class BattleFaytActor;

/** Battle object with vtable D_15FA10 in main data. */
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

/** Battle object with vtable D_15FA90 in main data. */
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

    /**
     * @brief Load the effect and let its motion stop at the end.
     * @param model_data Model file.
     * @param animation_data Animation file, or zero.
     * @param shape_data Hit shape file, or zero.
     * @param owns_shape_data Nonzero to free the shape file with the effect.
     * @return Whether loading worked.
     */
    s32 load_enchant_weapon_effect(void* model_data, s32 animation_data, s32 shape_data, s32 owns_shape_data);

    /** @brief Let the weapon give off more particles while its owner attacks and fewer otherwise. */
    void update_enchant_emission();

    Battle2B2BA0Object* emitter;
    s32 enchant_kind;
    float emission_scale;
    float duration;
    u8 is_active;
    u8 has_ended;
    u8 unk472[0xE];
};

/**
 * @brief Update the abilities that enchant the weapon.
 *
 * Three of them give the attacks an element. The fourth is the divine weapon, which also calls the angel.
 *
 * @param self Fayt.
 */
void update_enchant_weapon(Battle2B3610Object4* self);

#endif
