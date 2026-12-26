#include "overlays/3253-00/system/character_records.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3253-00/characters/enemy_plan.h"

extern u8 D_3D8350[];
extern u16 D_3D8360[];

/**
 * @brief Store the base critical rate, limited to zero through 255.
 * @param record Character record.
 * @param rate Base critical rate.
 * @return Stored base rate, or zero for an invalid checksum.
 */
s32 lib_character_set_base_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum !=
        (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    rate = limit_value(rate, 0, 255);
    record->encoded_base_critical_rate = rate ^ 0x7E93;
    record->critical_rate_checksum = critical_rate_checksum(record);
    return rate;
}

/**
 * @brief Store the effective critical rate, limited to zero through 255, and lower the critical rate to it.
 * @param record Character record.
 * @param rate Effective critical rate.
 * @return Stored effective rate, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum !=
        (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    rate = limit_value(rate, 0, 255);
    record->encoded_effective_critical_rate = rate ^ 0x7E93;
    record->critical_rate_checksum = critical_rate_checksum(record);

    if (rate < character_critical_rate(record))
    {
        set_character_critical_rate(record, rate);
    }

    return rate;
}

/**
 * @brief Store the critical rate, limited to zero through 255 and the effective rate.
 * @param record Character record.
 * @param rate Critical rate to store.
 * @return Stored rate, or zero for an invalid checksum.
 */
s32 lib_character_set_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum !=
        (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    rate = limit_value(rate, 0, 255);

    if (rate > (record->encoded_effective_critical_rate ^ 0x7E93))
    {
        rate = record->encoded_effective_critical_rate ^ 0x7E93;
    }

    record->encoded_critical_rate = rate ^ 0x7E93;
    record->critical_rate_checksum = critical_rate_checksum(record);
    return rate;
}

/**
 * @brief Store the knockback resistance through its limit function.
 * @param record Character record.
 * @param resistance Knockback resistance to store.
 * @return Stored resistance, or zero for an invalid checksum.
 */
static inline s32 lower_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum !=
        (record->checksum_salt ^
         (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        return 0;
    }

    resistance = record->lib_character_limit_knockback_resistance(resistance);

    if (resistance > (record->encoded_effective_knockback_resistance ^ 0x7E93))
    {
        resistance = record->encoded_effective_knockback_resistance ^ 0x7E93;
    }

    record->encoded_knockback_resistance = resistance ^ 0x7E93;
    record->knockback_resistance_checksum = knockback_resistance_checksum(record);
    return resistance;
}

/**
 * @brief Store the effective knockback resistance, limited by type to 255, and lower the resistance to it.
 * @param record Character record.
 * @param resistance Effective knockback resistance.
 * @return Stored effective resistance, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum !=
        (record->checksum_salt ^
         (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        return 0;
    }

    resistance = limit_by_type(record, resistance, 255, 255);
    record->encoded_effective_knockback_resistance = resistance ^ 0x7E93;
    record->knockback_resistance_checksum = knockback_resistance_checksum(record);

    if (resistance < character_knockback_resistance(record))
    {
        lower_knockback_resistance(record, resistance);
    }

    return resistance;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Limit the knockback resistance by type to 255.
 * @param resistance Knockback resistance to limit.
 * @return Limited resistance.
 */
s32 LibCharacterRecord::lib_character_limit_knockback_resistance(s32 resistance) const
{
    return limit_by_type(this, resistance, 255, 255);
}
#pragma pop

/**
 * @brief Store the base knockback resistance, limited by type to 255.
 * @param record Character record.
 * @param resistance Base knockback resistance.
 * @return Stored base resistance, or zero for an invalid checksum.
 */
s32 lib_character_set_base_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum !=
        (record->checksum_salt ^
         (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        return 0;
    }

    resistance = limit_by_type(record, resistance, 255, 255);
    record->encoded_base_knockback_resistance = resistance ^ 0x7E93;
    record->knockback_resistance_checksum = knockback_resistance_checksum(record);
    return resistance;
}

/**
 * @brief Store the knockback resistance, limited by type to 255 and to the effective resistance.
 * @param record Character record.
 * @param resistance Knockback resistance to store.
 * @return Stored resistance, or zero for an invalid checksum.
 */
s32 lib_character_set_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum !=
        (record->checksum_salt ^
         (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        return 0;
    }

    resistance = limit_by_type(record, resistance, 255, 255);

    if (resistance > (record->encoded_effective_knockback_resistance ^ 0x7E93))
    {
        resistance = record->encoded_effective_knockback_resistance ^ 0x7E93;
    }

    record->encoded_knockback_resistance = resistance ^ 0x7E93;
    record->knockback_resistance_checksum = knockback_resistance_checksum(record);
    return resistance;
}

/**
 * @brief Store the knockback power through its limit function.
 * @param record Character record.
 * @param power Knockback power to store.
 * @return Stored power, or zero for an invalid checksum.
 */
static inline s32 lower_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum !=
        (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        return 0;
    }

    power = record->lib_character_limit_knockback_power(power);

    if (power > (record->encoded_effective_knockback_power ^ 0x7E93))
    {
        power = record->encoded_effective_knockback_power ^ 0x7E93;
    }

    record->encoded_knockback_power = power ^ 0x7E93;
    record->knockback_power_checksum = knockback_power_checksum(record);
    return power;
}

/**
 * @brief Store the effective knockback power, limited by type to 255, and lower the power to it.
 * @param record Character record.
 * @param power Effective knockback power.
 * @return Stored effective power, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum !=
        (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        return 0;
    }

    power = limit_by_type(record, power, 255, 255);
    record->encoded_effective_knockback_power = power ^ 0x7E93;
    record->knockback_power_checksum = knockback_power_checksum(record);

    if (power < character_knockback_power(record))
    {
        lower_knockback_power(record, power);
    }

    return power;
}

/**
 * @brief Limit the knockback power by type to 255.
 * @param power Knockback power to limit.
 * @return Limited power.
 */
s32 LibCharacterRecord::lib_character_limit_knockback_power(s32 power) const
{
    return limit_by_type(this, power, 255, 255);
}

/**
 * @brief Store the base knockback power, limited by type to 255.
 * @param record Character record.
 * @param power Base knockback power.
 * @return Stored base power, or zero for an invalid checksum.
 */
s32 lib_character_set_base_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum !=
        (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        return 0;
    }

    power = limit_by_type(record, power, 255, 255);
    record->encoded_base_knockback_power = power ^ 0x7E93;
    record->knockback_power_checksum = knockback_power_checksum(record);
    return power;
}

/**
 * @brief Store the knockback power, limited by type to 255 and to the effective power.
 * @param record Character record.
 * @param power Knockback power to store.
 * @return Stored power, or zero for an invalid checksum.
 */
s32 lib_character_set_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum !=
        (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        return 0;
    }

    power = limit_by_type(record, power, 255, 255);

    if (power > (record->encoded_effective_knockback_power ^ 0x7E93))
    {
        power = record->encoded_effective_knockback_power ^ 0x7E93;
    }

    record->encoded_knockback_power = power ^ 0x7E93;
    record->knockback_power_checksum = knockback_power_checksum(record);
    return power;
}

/**
 * @brief Store the effective intelligence, limited by type to 9999, and lower the intelligence to it.
 * @param record Character record.
 * @param intelligence Effective intelligence.
 * @return Stored effective intelligence, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);
    record->encoded_effective_intelligence = intelligence ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);

    if (intelligence < character_intelligence(record))
    {
        set_character_intelligence(record, intelligence);
    }

    return intelligence;
}

/**
 * @brief Store the base intelligence, limited by type to 9999.
 * @param record Character record.
 * @param intelligence Base intelligence.
 * @return Stored base intelligence, or zero for an invalid checksum.
 */
s32 lib_character_set_base_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);
    record->encoded_base_intelligence = intelligence ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return intelligence;
}

/**
 * @brief Store intelligence, limited by type to 9999 and to the effective intelligence.
 * @param record Character record.
 * @param intelligence Intelligence to store.
 * @return Stored intelligence, or zero for an invalid checksum.
 */
s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);

    if (intelligence > (record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
    {
        intelligence = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_intelligence = intelligence ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return intelligence;
}

/**
 * @brief Store the effective HIT, limited by type to 9999, and lower the HIT to it.
 * @param record Character record.
 * @param hit Effective HIT.
 * @return Stored effective HIT, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);
    record->encoded_effective_hit = hit ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);

    if (hit < character_hit(record))
    {
        set_character_hit(record, hit);
    }

    return hit;
}

/**
 * @brief Store the base HIT, limited by type to 9999.
 * @param record Character record.
 * @param hit Base HIT.
 * @return Stored base HIT, or zero for an invalid checksum.
 */
s32 lib_character_set_base_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);
    record->encoded_base_hit = hit ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return hit;
}

/**
 * @brief Store HIT, limited by type to 9999 and to the effective HIT.
 * @param record Character record.
 * @param hit HIT to store.
 * @return Stored HIT, or zero for an invalid checksum.
 */
s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);

    if (hit > (record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
    {
        hit = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_hit = hit ^ LIB_CHARACTER_XOR_WORD;
    record->hit_checksum = hit_checksum(record);
    return hit;
}

/**
 * @brief Store the effective agility, limited by type to 9999.
 *
 * It then compares the new value with the effective agility it just stored, so
 * the recursive step never runs.
 * @param record Character record.
 * @param agility Effective agility.
 * @return Stored effective agility, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);
    record->encoded_effective_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);

    if (agility < character_effective_agility(record))
    {
        set_effective_agility_again(record, agility);
    }

    return agility;
}

struct BattleChecksumState
{
    u8 pad00[0x70];
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    s16 unk7C;
    s16 unk7E;
    s16 unk80;
    u8 pad82[0x22];
    u32 checksumA4;
    u32 checksumA8;
    u32 checksumAC;
    u32 checksumB0;
};

struct BattleCheckedWordState
{
    u8 pad00[0x34];
    u32 unk34;
    u32 unk38;
    u32 unk3c;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4c;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5c;
    u32 unk60;
    u8 pad64[0x30];
    u32 unk94;
    u32 unk98;
    u32 unk9c;
    u32 unka0;
    u8 pada4[4];
    u32 unka8;
};

/**
 * @brief Read a character's effective agility.
 * @param object Character record.
 * @return The value, or zero when its checksum is wrong.
 */
s32 lib_character_get_effective_agility(const void* object)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)object;
    u32 check = state->unka8 ^ (state->unk54 ^ (state->unk4c + state->unk50));

    if (state->unk9c != check)
    {
        return 0;
    }

    return state->unk50 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_001EAF30(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Store the base agility, limited by type to 9999.
 * @param record Character record.
 * @param agility Base agility.
 * @return Stored base agility, or zero for an invalid checksum.
 */
s32 lib_character_set_base_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);
    record->encoded_base_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);
    return agility;
}

/**
 * @brief Store agility, limited by type to 9999 and to the effective agility.
 * @param record Character record.
 * @param agility Agility to store.
 * @return Stored agility, or zero for an invalid checksum.
 */
s32 lib_character_set_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);

    if (agility > (record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD))
    {
        agility = record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);
    return agility;
}

/**
 * @brief Store defense through its limit function.
 * @param record Character record.
 * @param defense Defense to store.
 * @return Stored defense, or zero for an invalid checksum.
 */
static inline s32 lower_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = lib_character_limit_defense(record, defense);

    if (defense > (record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
    {
        defense = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Store the effective defense, limited by type to 9999 or 99999, and lower the defense to it.
 * @param record Character record.
 * @param defense Effective defense.
 * @return Stored effective defense, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
    record->encoded_effective_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);

    if (defense < character_defense(record))
    {
        lower_defense(record, defense);
    }

    return defense;
}
#pragma pop

/**
 * @brief Limit defense by type to 9999 or 99999.
 * @param record Character record.
 * @param defense Defense to limit.
 * @return Limited defense.
 */
s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense)
{
    return limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
}

/**
 * @brief Store the base defense, limited by type to 9999 or 99999.
 * @param record Character record.
 * @param defense Base defense.
 * @return Stored base defense, or zero for an invalid checksum.
 */
s32 lib_character_set_base_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
    record->encoded_base_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

/**
 * @brief Store defense, limited by type to 9999 or 99999 and to the effective defense.
 * @param record Character record.
 * @param defense Defense to store.
 * @return Stored defense, or zero for an invalid checksum.
 */
s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);

    if (defense > (record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
    {
        defense = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_defense = defense ^ LIB_CHARACTER_XOR_WORD;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

/**
 * @brief Store the base attack, limited by type to 9999 or 99999.
 * @param record Character record.
 * @param attack Base attack.
 * @return Stored base attack, or zero for an invalid checksum.
 */
s32 lib_character_set_base_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);
    record->encoded_base_attack = attack ^ LIB_CHARACTER_XOR_WORD;
    record->attack_checksum = attack_checksum(record);
    return attack;
}

/**
 * @brief Store the effective attack, limited by type to 9999 or 99999, and lower the attack to it.
 * @param record Character record.
 * @param attack Effective attack.
 * @return Stored effective attack, or zero for an invalid checksum.
 */
s32 lib_character_set_effective_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);
    record->encoded_effective_attack = attack ^ LIB_CHARACTER_XOR_WORD;
    record->attack_checksum = attack_checksum(record);

    if (attack < character_attack(record))
    {
        set_character_attack(record, attack);
    }

    return attack;
}

/**
 * @brief Store attack, limited by type to 9999 or 99999 and to the effective attack.
 * @param record Character record.
 * @param attack Attack to store.
 * @return Stored attack, or zero for an invalid checksum.
 */
s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);

    if (attack > (record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
    {
        attack = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
    }

    record->encoded_attack = attack ^ LIB_CHARACTER_XOR_WORD;
    record->attack_checksum = attack_checksum(record);
    return attack;
}

/**
 * @brief Store the base fury, limited to 0 to 100 and kept in sixteenths.
 * @param record Character record.
 * @param base_fury New base fury.
 * @return The limited value.
 * TODO: My guess is that this is the base value, because it sits in front of the maximum and the current fury.
 */
float func_001EB9F0(Battle1E2330Object3* record, float base_fury)
{
    base_fury *= 16.0f;
    base_fury = ee_max(base_fury, 0.0f);
    base_fury = ee_min(base_fury, 1600.0f);
    base_fury *= 0.0625f;
    record->unk28 = 16.0f * base_fury;
    return base_fury;
}

/**
 * @brief Store the maximum fury and lower the current fury to it.
 * @param max_fury Displayed maximum fury.
 * @return Stored maximum fury.
 */
float LibCharacterRecord::lib_character_set_max_fury(float max_fury)
{
    max_fury = clamp_fury(max_fury);
    scaled_max_fury = 16.0f * max_fury;

    if (!(character_fury(this) <= max_fury))
    {
        set_character_fury(this, max_fury);
    }

    return max_fury;
}

/**
 * @brief Store fury, limited to zero through the maximum.
 * @param fury Displayed fury.
 * @return Stored fury.
 */
float LibCharacterRecord::lib_character_set_fury(float fury)
{
    return set_character_fury(this, fury);
}

/**
 * @brief Store the base MP, limited by type to 99999 or 99999999.
 * @param base_mp Base MP.
 * @return Stored base MP, or zero (setting the down flag) for an invalid checksum.
 */
s32 LibCharacterRecord::func_00406C60(s32 base_mp)
{
    if (mp_checksum != (checksum_salt ^ (encoded_mp ^ (encoded_base_mp + encoded_max_mp))))
    {
        add_character_flags(this, 1);
        return 0;
    }

    base_mp = limit_by_type(this, base_mp, 99999, 99999999);
    encoded_base_mp = base_mp ^ LIB_CHARACTER_XOR_WORD;
    mp_checksum = checksum_salt ^ (encoded_mp ^ (encoded_base_mp + encoded_max_mp));
    return base_mp;
}

/**
 * @brief Store the maximum MP, limited by type, and lower the MP to it.
 * @param max_mp Maximum MP.
 * @return Stored maximum MP, or zero (setting the down flag) for an invalid checksum.
 */
s32 LibCharacterRecord::lib_character_set_max_mp(s32 max_mp)
{
    if (mp_checksum != (checksum_salt ^ (encoded_mp ^ (encoded_base_mp + encoded_max_mp))))
    {
        add_character_flags(this, 1);
        return 0;
    }

    max_mp = limit_by_type(this, max_mp, 99999, 99999999);
    encoded_max_mp = max_mp ^ LIB_CHARACTER_XOR_WORD;
    mp_checksum = checksum_salt ^ (encoded_mp ^ (encoded_base_mp + encoded_max_mp));

    if (max_mp < character_mp(this))
    {
        lower_mp(this, max_mp);
    }

    return max_mp;
}

/**
 * @brief Keep only the given flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to keep.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_mask_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ LIB_CHARACTER_XOR_WORD) & bits) ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 func_001EC010(const LibCharacterRecord* record, s32 mp)
{
    return limit_by_type(record, mp, 99999, 99999999);
}

/**
 * @brief Set flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to set.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_add_flags(LibCharacterRecord* record, u32 bits)
{
    if (record->flags_experience_checksum != (((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt))
    {
        return 5;
    }

    u32 value = record->encoded_flags;
    record->encoded_flags = ((value ^ LIB_CHARACTER_XOR_WORD) | bits) ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ record->encoded_experience) ^ record->checksum_salt;
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store MP, limited by type and to the maximum MP, and update the down flag.
 *
 * Flag bit 0 is set when MP or HP is zero and cleared once both are above it.
 * @param record Character record.
 * @param mp MP to store.
 * @return Stored MP, or zero for an invalid checksum.
 */
s32 lib_character_set_mp(LibCharacterRecord* record, s32 mp)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    mp = limit_by_type(record, mp, 99999, 99999999);

    if (mp > decoded_max_mp(record))
    {
        mp = decoded_max_mp(record);
    }

    if (mp == 0)
    {
        add_character_flags(record, 1);
    }

    if (mp != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_mp = mp ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
    return mp;
}

/**
 * @brief Store the base HP, limited by type to 99999 or 99999999.
 * @param base_hp Base HP.
 * @return Stored base HP, or zero (setting the down flag) for an invalid checksum.
 */
s32 LibCharacterRecord::func_00407050(s32 base_hp)
{
    if (hp_checksum != (checksum_salt ^ (encoded_hp ^ (encoded_base_hp + encoded_max_hp))))
    {
        add_character_flags(this, 1);
        return 0;
    }

    base_hp = limit_by_type(this, base_hp, 99999, 99999999);

    if (base_hp < 0)
    {
        base_hp = 0;
    }

    encoded_base_hp = base_hp ^ LIB_CHARACTER_XOR_WORD;
    hp_checksum = checksum_salt ^ (encoded_hp ^ (encoded_base_hp + encoded_max_hp));
    return base_hp;
}

/**
 * @brief Store the maximum HP, limited by type and at least zero, and lower the HP to it.
 * @param max_hp Maximum HP.
 * @return Stored maximum HP, or zero (setting the down flag) for an invalid checksum.
 */
s32 LibCharacterRecord::lib_character_set_max_hp(s32 max_hp)
{
    if (hp_checksum != (checksum_salt ^ (encoded_hp ^ (encoded_base_hp + encoded_max_hp))))
    {
        add_character_flags(this, 1);
        return 0;
    }

    max_hp = limit_by_type(this, max_hp, 99999, 99999999);

    if (max_hp < 0)
    {
        max_hp = 0;
    }

    encoded_max_hp = max_hp ^ LIB_CHARACTER_XOR_WORD;
    hp_checksum = checksum_salt ^ (encoded_hp ^ (encoded_base_hp + encoded_max_hp));

    if (max_hp < character_hp(this))
    {
        lower_hp(this, max_hp);
    }

    return max_hp;
}

/**
 * @brief Limit HP to 99999, or to 99999999 for the characters with higher limits.
 * @param record Character record.
 * @return Limited HP.
 */
s32 limit_hp_by_type(const LibCharacterRecord* record, s32 mp)
{
    return limit_by_type(record, mp, 99999, 99999999);
}

/**
 * @brief Store HP, limited by type and to the maximum HP, and update the down flag.
 *
 * Flag bit 0 is set when HP or MP is zero and cleared once both are above it.
 * @param record Character record.
 * @param hp HP to store.
 * @return Stored HP, or zero for an invalid checksum.
 */
s32 lib_character_set_hp(LibCharacterRecord* record, s32 hp)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    hp = limit_by_type(record, hp, 99999, 99999999);

    if (hp > decoded_max_hp(record))
    {
        hp = decoded_max_hp(record);
    }

    if (hp == 0)
    {
        add_character_flags(record, 1);
    }

    if (hp != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_hp = hp ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
    return hp;
}

/**
 * @brief Store the experience, limited to zero through 999999999.
 * @param record Character record.
 * @param experience Experience to store.
 * @return Stored experience, or zero for an invalid checksum.
 */
s32 lib_character_set_experience(LibCharacterRecord* record, s32 experience)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 0;
    }

    experience = limit_value(experience, 0, 999999999);
    record->encoded_experience = experience ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = flags_experience_checksum(record);
    return experience;
}

/**
 * @brief Store the base level, limited to zero through 255.
 * @param record Character record.
 * @param level Base level.
 * @return Stored base level, or one for an invalid checksum.
 */
s32 lib_character_set_base_level(LibCharacterRecord* record, s32 level)
{
    if (record->level_checksum != (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        return 1;
    }

    level = limit_value(level, 0, 255);
    record->encoded_base_level = level ^ 0x7E93;
    record->level_checksum = level_checksum(record);
    return level;
}

/**
 * @brief Store the level, limited to zero through 255.
 * @param record Character record.
 * @param level Level to store.
 * @return Stored level, or one for an invalid checksum.
 */
s32 lib_character_set_level(LibCharacterRecord* record, s32 level)
{
    if (record->level_checksum != (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        return 1;
    }

    level = limit_value(level, 0, 255);
    record->encoded_level = level ^ 0x7E93;
    record->level_checksum = level_checksum(record);
    return level;
}

/**
 * @brief Store the flags after checking the checksum of flags and experience.
 * @param record Character record.
 * @param flags Flags to store.
 * @return Stored flags, or five for an invalid checksum.
 */
s32 lib_character_set_flags(LibCharacterRecord* record, s32 flags)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    record->encoded_flags = flags ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = flags_experience_checksum(record);
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Set which limits apply to a character's values.
 * @param record Character record.
 * @param limit_type New limit type.
 * @return The new limit type.
 */
s16 lib_character_set_stat_limit_type(void* record, s16 limit_type)
{
    s16* fields = (s16*)record;
    fields[1] = limit_type;
    return fields[1];
}

/**
 * @brief Set the character that a record belongs to.
 * @param record Character record.
 * @param character_id New character id.
 * @return The new id.
 */
s16 lib_character_set_character_id(void* record, s16 character_id)
{
    s16* fields = (s16*)record;
    fields[0] = character_id;
    return fields[0];
}

struct Battle1E5920Object8;
struct Battle1E5920Object9;
struct Battle1E5920Object10;
struct Battle1E5920Object
{
    u8 unk00[0x11722];
    u16 unk11722;
};

struct Battle1E5920Object10
{
    u8 unk00[0x1C];
    s32 unk1c[3];
    s32 unk28[1];
};

struct Battle1E5920Object11
{
    u8 unk00[0xC4];
};

struct Battle1E5920Object8
{
    Battle1E5920Object11 unk00[1];
};

struct Battle1E5920Object12
{
    u8 unk00[0x114];
};

struct Battle1E5920Object9
{
    Battle1E5920Object12 unk00[1];
};

/**
 * @brief Give the battle its own copies of the party's records and equipment, in blocks allocated in a random
 *        order.
 * @param self Battle setup.
 */
void copy_party_records(BattleSetup* self)
{
    s32 order[3];
    s32 copy_kinds[2];
    Battle1E5920Object8* records;
    Battle1E5920Object9* equipment;
    s32* member_order = order;
    s32 shuffle = 0;
    records = (Battle1E5920Object8*)g_battle->party_records;
    equipment = (Battle1E5920Object9*)g_battle->party_equipment;
    order[2] = 2;
    order[1] = 1;
    order[0] = 0;

    for (; shuffle < 30; shuffle++)
    {
        s32 other = func_0010D570(3);
        s32 swapped = order[0];
        order[0] = order[other];
        order[other] = swapped;
    }

    for (s32 member_index = 0; member_index < 3; member_index++)
    {
        s32 member = member_order[member_index];

        if ((resident_next_random_word() & 0xFFFF) >= 0x7FEE)
        {
            copy_kinds[0] = 0;
            copy_kinds[1] = 1;
        }
        else
        {
            copy_kinds[0] = 1;
            copy_kinds[1] = 0;
        }

        for (s32 copy_index = 0; copy_index < 2; copy_index++)
        {
            if (copy_kinds[copy_index] == 0)
            {
                ((Battle1E5920Object10*)self->app)->unk1c[member] = func_00100E70(0xC4, 2928, D_3DFA28);
                memcpy((void*)((Battle1E5920Object10*)self->app)->unk1c[member], &records->unk00[member], 0xC4);
            }
            else
            {
                ((Battle1E5920Object10*)self->app)->unk28[member] = func_00100E70(0x114, 2931, D_3DFA28);
                memcpy((void*)((Battle1E5920Object10*)self->app)->unk28[member], &equipment->unk00[member], 0x114);
            }
        }
    }
}

struct Battle1E5B90Object
{
    u8 unk00[0x520];
    float unk520;
    u8 unk524[0x1D];
    u8 has_played_escape_voice : 1;
    u8 is_defeat_handled : 1;
    u8 tracks_with_head : 1;
    u8 has_experience_bonus : 1;
    u8 has_aura : 1;
    u8 unk541_5 : 1;
    u8 overrides_knockback : 1;
    u8 overrides_hit_sound : 1;
    u8 unk542[0x1];
    u8 unk543_0 : 1;
    u8 overrides_silent_hit : 1;
    u8 silent_hit : 1;
    u8 skips_push_turn : 1;
    u8 has_attack_connected : 1;
    u8 is_countered : 1;
    u8 has_neck_joint : 1;
    u8 is_strengthened : 1;
    u8 unk544[0x19];
    u8 unk554;
    u8 unk555;
    u8 unk556;
    u8 unk557;
    u8 unk558[0x2];
    u8 unk55a;
    u8 unk55b;
    u8 unk55c[0x8];
    u8 unk564;
    u8 unk565;
    u8 unk566[0x1];
    u8 unk567;
    u8 unk568[0x1];
    u8 unk569;
    u8 unk56a;
    u8 unk56b;
    u8 unk56c[0x8];
    u8 unk574[4];
    u8 unk578[0x4];
    u8 unk57c;
    u8 unk57d[0x14];
    u16 unk592;
    u8 unk594[0x24];
    s32 unk5b8;
    u8 unk5bc[0xA8];
    float unk664;
    u8 unk668[0x28];
    float unk690;
    float unk694;
    float unk698;
    u8 unk69c[0x8];
    float unk6a4;
    float unk6a8;
    u8 unk6ac[0x40];
    float unk6f0;
    u8 unk6f4[0x6C];
    float unk760;
    u8 unk764[0x4];
    float unk768;
    u8 unk76c[0x414];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x150];
    s32 unkcc8;
    u8 unkccc[0x48];
    s32 unkd14;
    u8 unkd18[0x1E0];
    s32 unkef8[2];
    u8 unkf00[0x2];
    u8 unkf02[0x2];
    s32 unkf04;
    u8 unkf08[0x4];
    u8 unkf0c;
    u8 unkf0d;
    u8 unkf0e[0x2];
    u8 unkf10;
    u8 unkf11[0x2];
    u8 unkf13;
    u8 unkf14[0x2052];
    s16 unk2f66;
    s16 unk2f68;
    s16 unk2f6a;
    s16 unk2f6c;
    s16 unk2f6e;
    s16 unk2f70;
    s16 unk2f72;
    s16 unk2f74;
    u8 unk2f76[0x2];
    float unk2f78;
    s16 unk2f7c;
    s16 unk2f7e;
    s16 unk2f80;
};

struct Battle1E5B90Settings
{
    u8 unk00[0x25];
    u8 unk25[0x2];
    u8 unk27;
    u8 unk28[0x78];
    u16 unka0;
    u16 unka2;
};

u16 func_0046BB80(u16 value0, const void* object1, s32 value2);

/**
 * @brief Set a character's base critical rate if its checksum is right.
 * @param record Character record.
 * @param value New rate, kept between 0 and 255.
 */
static inline void raise_base_critical_rate(LibCharacterRecord* record, s32 value)
{
    if (record->critical_rate_checksum ==
        (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        value = limit_value(value, 0, 255);
        record->encoded_base_critical_rate = value ^ 0x7E93;
        record->critical_rate_checksum = critical_rate_checksum(record);
    }
}

/**
 * @brief Set a character's base intelligence if its checksum is right.
 * @param record Character record.
 * @param value New value, kept within the type's limit.
 */
static inline void raise_base_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit)));
    }
}

/**
 * @brief Set a character's base level if its checksum is right.
 * @param record Character record.
 * @param level New level, kept between 0 and 255.
 */
static inline void store_character_base_level(LibCharacterRecord* record, s32 level)
{
    if (record->level_checksum == (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        level = limit_value(level, 0, 255);
        record->encoded_base_level = level ^ 0x7E93;
        record->level_checksum = level_checksum(record);
    }
}

/**
 * @brief Set a character's level if its checksum is right.
 * @param record Character record.
 * @param level New level, kept between 0 and 255.
 */
static inline void store_character_level(LibCharacterRecord* record, s32 level)
{
    if (record->level_checksum == (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        level = limit_value(level, 0, 255);
        record->encoded_level = level ^ 0x7E93;
        record->level_checksum = level_checksum(record);
    }
}

/**
 * @brief Read the difficulty from the saved settings.
 * @param world Battle data.
 * @return The difficulty, or zero when the checksum is wrong.
 */
static inline u8 read_difficulty(const BattleState* world)
{
    const Battle1E5B90Settings* settings = (const Battle1E5B90Settings*)world->settings;

    if (settings->unka0 != (func_0046BB80(settings->unka2, settings->unk25, (s32)&settings->unka0 - (s32)settings->unk25) & 0xFFFF))
    {
        return 0;
    }

    return settings->unk27;
}

/**
 * @brief Read an actor's settings from its file: size, look limits and footsteps, and for an enemy also its levels,
 *        battle values, rewards and tactics.
 * @param self Battle setup; unused.
 * @param actor Actor.
 * @param source Settings from the actor's file.
 * @param is_enemy Zero for a party member, else an enemy.
 */
void read_actor_settings(void* self, Battle1E5B90Object* actor, const u8* source, s16 is_enemy)
{
    LibCharacterRecord* record = actor->unkb84;
    const u8* data = source;
    actor->has_aura = 1;
    actor->unk698 = *(const u16*)data;
    data += 2;
    actor->unk57c = *data++;

    if (*data != 0)
    {
        actor->has_neck_joint = 0;
    }
    else
    {
        actor->has_neck_joint = 1;
    }

    data++;
    float radius = 2.0f * *data;

    if (radius < 15.0f)
    {
        radius = 15.0f;
    }

    actor->unk520 = 9.0f + radius;
    data++;
    actor->unk554 = *data++;
    float yaw_angle = *data++;
    float pitch_angle = *data++;

    if (yaw_angle <= 0.0f && pitch_angle <= 0.0f)
    {
        actor->tracks_with_head = 0;
    }
    else
    {
        actor->unk690 = 1.5707964f - 0.017453292f * yaw_angle;
        actor->unk694 = 1.5707964f - 0.017453292f * pitch_angle;
        actor->tracks_with_head = 1;
    }

    actor->unk760 = 2.0f * *data++;
    float approach_time = *data;
    approach_time *= 8.0f;

    if (approach_time < 8.0f)
    {
        approach_time = 8.0f;
    }

    actor->unk6f0 = approach_time;
    data++;
    actor->unk592 = *(const u16*)data;
    data += 2;

    if (is_enemy == 0)
    {
        s32 character_id = record->character_id;
        actor->unk56a = D_3D8350[character_id];
        actor->unk569 = D_3D8350[character_id];
        actor->unk55b = character_id;
        return;
    }

    store_character_flags(record, 0);
    actor->unk5b8 = (u8) * (const s32*)data;
    data += 4;
    s32 setting;
    setting = *data;
    store_base_knockback_resistance(record, setting);
    raise_effective_knockback_resistance(record, setting);
    raise_knockback_resistance(record, setting);
    data++;
    setting = *data;
    raise_base_critical_rate(record, setting);
    raise_effective_critical_rate(record, setting);
    raise_critical_rate(record, setting);
    data++;
    actor->has_aura = *data++;
    actor->unkf0d = *data++;
    setting = *(const s32*)data;
    actor->unkd14 = setting ^ (actor->unkcc8 & 0xFD93E028);
    data += 4;
    setting = *(const s32*)data;
    set_character_experience(record, setting);
    data += 4;
    setting = *(const s32*)data;
    raise_base_hp(record, setting);
    raise_max_hp(record, setting);
    lower_hp(record, setting);
    data += 4;

    for (s32 index = 0; index < 2; index++)
    {
        s32 encoded_item = *(const s32*)data;
        actor->unkef8[index] = encoded_item ^ (actor->unkf04 ^ 0x5F42C3F5);
        data += 4;
    }

    setting = *(const s32*)data;
    raise_base_mp(record, setting);
    raise_max_mp(record, setting);
    lower_mp(record, setting);
    data += 4;
    setting = *data;
    store_base_knockback_power(record, setting);
    raise_effective_knockback_power(record, setting);
    raise_knockback_power(record, setting);
    data++;
    float value_rate = *data;
    store_character_unk28(record, value_rate);
    store_character_max_fury(record, value_rate);
    set_character_fury(record, value_rate);
    data++;
    setting = *(const u16*)data;
    raise_base_attack(record, setting);
    raise_effective_attack(record, setting);
    raise_attack(record, setting);
    data += 2;
    setting = *(const u16*)data;
    raise_base_defense(record, setting);
    raise_effective_defense(record, setting);
    raise_defense(record, setting);
    data += 2;
    setting = *(const u16*)data;
    raise_base_agility(record, setting);
    raise_effective_agility(record, setting);
    raise_agility(record, setting);
    data += 2;
    setting = *(const u16*)data;
    raise_base_hit(record, setting);
    raise_effective_hit(record, setting);
    raise_hit(record, setting);
    data += 2;
    setting = *(const u16*)data;
    raise_base_intelligence(record, setting);
    raise_effective_intelligence(record, setting);
    raise_intelligence(record, setting);
    data += 2;
    actor->unkf13 = *data++;
    actor->unkf0c = *data++;
    value_rate = *data / 128.0f;

    if (read_difficulty(g_battle) == 3)
    {
        value_rate *= 1.4f;
    }

    if (value_rate < 0.5f)
    {
        value_rate = 0.5f;
    }

    if (!(value_rate <= 1.5f))
    {
        value_rate = 1.5f;
    }

    actor->unk664 = value_rate;
    data++;
    actor->unk564 = *data++;
    actor->unk555 = *data++;
    actor->unk556 = *data++;

    for (s32 index = 0; index < 2; index++)
    {
        u8 encoded_item = *data;
        actor->unkf00[index] = encoded_item ^ (actor->unkf10 & 0x93);
        data++;
    }

    actor->unk55b = *data++;
    actor->unk565 = *data++;

    for (s32 index = 0; index < 4; index++)
    {
        actor->unk574[index] = *data++;
    }

    actor->unk6a4 = 2.0f * *data++;
    actor->unk557 = *data++;
    actor->unk567 = *data++;
    actor->unk6a8 = 2.0f * *data++;
    actor->unk569 = actor->unk56a = *data++;
    actor->unk56b = *data++;
    actor->unk55a = *data++;
    data++;
    setting = *(const u16*)data;
    store_character_base_level(record, setting);
    store_character_level(record, setting);
    data += 2;
    actor->unk2f78 = *(const u16*)data;
    data += 2;
    actor->unk2f68 = *data++;
    actor->unk2f6a = *data++;
    actor->unk2f66 = *data++;
    actor->unk2f6c = *data++;
    actor->unk2f6e = *data++;
    actor->unk2f70 = *data++;
    actor->unk2f74 = *data++;
    actor->unk2f72 = *data++;
    actor->unk2f7c = *data++;
    actor->unk2f7e = *data++;
    actor->unk2f80 = *data++;
    ((BattleEnemyActor*)actor)->apply_enemy_difficulty();

    s32 character_id = record->character_id;

    for (u32 index = 0; index < 58; index++)
    {
        if (character_id == D_3D8360[index])
        {
            actor->unk768 = 1.2f;
            break;
        }
    }
}

/**
 * @brief Decode intelligence after validating the HIT checksum.
 * @return Intelligence, or zero for an invalid checksum.
 */
s32 LibCharacterRecord::lib_character_get_intelligence() const
{
    u32 check = checksum_salt ^ (encoded_hit ^ (encoded_base_hit + encoded_effective_hit));

    if (hit_checksum != check)
    {
        return 0;
    }

    return encoded_intelligence ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit intelligence by type to 9999.
 * @param record Character record.
 * @param intelligence Intelligence to limit.
 * @return Limited intelligence.
 */
s32 lib_character_limit_intelligence(const LibCharacterRecord* record, s32 intelligence)
{
    return limit_by_type(record, intelligence, 9999, 9999);
}

/**
 * @brief Decode HIT after checking its checksum.
 * @param record Character record.
 * @return HIT, or zero for an invalid checksum.
 */
s32 lib_character_get_hit(const void* record)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)record;
    u32 checksum = state->unka8 ^ (state->unk60 ^ (state->unk58 + state->unk5c));

    if (state->unka0 != checksum)
    {
        return 0;
    }

    return state->unk60 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit HIT by type to 9999.
 * @param record Character record.
 * @param hit HIT to limit.
 * @return Limited HIT.
 */
s32 lib_character_limit_hit(const LibCharacterRecord* record, s32 hit)
{
    return limit_by_type(record, hit, 9999, 9999);
}

/**
 * @brief Decode defense after checking its checksum.
 * @param record Character record.
 * @return Defense, or zero for an invalid checksum.
 */
s32 lib_character_get_defense(const void* record)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)record;
    u32 checksum = state->unka8 ^ (state->unk48 ^ (state->unk40 + state->unk44));

    if (state->unk98 != checksum)
    {
        return 0;
    }

    return state->unk48 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode attack after checking its checksum.
 * @param record Character record.
 * @return Attack, or zero for an invalid checksum.
 */
s32 lib_character_get_attack(const void* record)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)record;
    u32 checksum = state->unka8 ^ (state->unk3c ^ (state->unk34 + state->unk38));

    if (state->unk94 != checksum)
    {
        return 0;
    }

    return state->unk3c ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit attack by type to 9999 or 99999.
 * @param record Character record.
 * @param attack Attack to limit.
 * @return Limited attack.
 */
s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack)
{
    return limit_by_type(record, attack, 9999, 99999);
}

/**
 * @brief Decode the knockback power after checking its checksum.
 * @param record Character record.
 * @return Knockback power, or zero for an invalid checksum.
 */
s32 lib_character_get_knockback_power(const void* record)
{
    const BattleChecksumState* state = (const BattleChecksumState*)record;

    if (state->checksumA4 != (state->checksumA8 ^ (state->unk74 ^ (state->unk70 + state->unk72))))
    {
        return 0;
    }

    return state->unk74 ^ 0x7E93;
}

/**
 * @brief Decode current MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current MP, or zero for an invalid checksum.
 */
u32 lib_character_get_mp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_mp;
    u32 salt = record->encoded_max_mp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_mp;
    u32 checksum = record->mp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode current HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current HP, or zero for an invalid checksum.
 */
u32 lib_character_get_hp(LibCharacterRecord* record)
{
    u32 first = record->encoded_base_hp;
    u32 salt = record->encoded_max_hp;
    u32 key = character_checksum_salt(record);
    u32 encoded = record->encoded_hp;
    u32 checksum = record->hp_checksum;

    if (checksum != ((first + salt) ^ encoded ^ key))
    {
        u32 flags = record->encoded_flags;
        s32 flag_salt = record->encoded_experience;

        if (record->flags_experience_checksum == ((flags + key) ^ flag_salt ^ key))
        {
            record->encoded_flags = ((flags ^ LIB_CHARACTER_XOR_WORD) | 1) ^ LIB_CHARACTER_XOR_WORD;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the critical rate after checking its checksum.
 * @param record Character record.
 * @return Critical rate, or zero for an invalid checksum.
 */
s32 lib_character_get_critical_rate(const void* record)
{
    const BattleChecksumState* state = (const BattleChecksumState*)record;

    if (state->checksumAC != (state->checksumA8 ^ (state->unk80 ^ (state->unk7C + state->unk7E))))
    {
        return 0;
    }

    return state->unk80 ^ 0x7E93;
}

/**
 * @brief Limit the critical rate to zero through 255.
 * @param rate Critical rate to limit.
 * @return Limited critical rate.
 */
s32 LibCharacterRecord::lib_character_limit_critical_rate(s32 rate) const
{
    return limit_value(rate, 0, 255);
}

/**
 * @brief Decode the knockback resistance after checking its checksum.
 * @param record Character record.
 * @return Knockback resistance, or zero for an invalid checksum.
 */
s32 lib_character_get_knockback_resistance(const void* record)
{
    const BattleChecksumState* state = (const BattleChecksumState*)record;

    if (state->checksumB0 != (state->checksumA8 ^ (state->unk7A ^ (state->unk76 + state->unk78))))
    {
        return 0;
    }

    return state->unk7A ^ 0x7E93;
}
