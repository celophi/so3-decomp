#ifndef SO3_OVERLAYS_3454_00_CHARACTER_STATS_H
#define SO3_OVERLAYS_3454_00_CHARACTER_STATS_H

#include "overlays/lib/character_record.h"

s32 lib_character_get_knockback_resistance(const void* record);

s32 lib_character_get_critical_rate(const void* record);

s32 lib_character_get_knockback_power(const void* record);

s32 lib_character_get_attack(const void* record);

s32 lib_character_get_defense(const void* record);

s32 lib_character_limit_hit(const LibCharacterRecord* record, s32 value);

s32 lib_character_get_hit(const void* record);

s32 lib_character_limit_intelligence(const LibCharacterRecord* record, s32 value);

s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 value);

s32 lib_character_set_attack(LibCharacterRecord* record, s32 value);

s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 value);

s32 lib_character_set_defense(LibCharacterRecord* record, s32 value);

s32 lib_character_set_hit(LibCharacterRecord* record, s32 value);

s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 value);

s32 lib_character_set_critical_rate(LibCharacterRecord* record, s32 value);

s32 lib_character_set_knockback_power(LibCharacterRecord* record, s32 value);

s32 lib_character_set_knockback_resistance(LibCharacterRecord* record, s32 value);

/**
 * @brief Store the effective knockback resistance, and lower the knockback resistance when it is above that.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_effective_knockback_resistance(LibCharacterRecord* record, s32 value)
{
    if (record->knockback_resistance_checksum == (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        value = record->lib_character_limit_knockback_resistance(value);
        record->encoded_effective_knockback_resistance = value ^ 0x7E93;
        record->knockback_resistance_checksum = (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance)));

        if (value < lib_character_get_knockback_resistance(record))
        {
            lib_character_set_knockback_resistance(record, value);
        }
    }
}

/**
 * @brief Store the knockback resistance, no higher than the effective knockback resistance.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_knockback_resistance(LibCharacterRecord* record, s32 value)
{
    if (record->knockback_resistance_checksum == (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        value = record->lib_character_limit_knockback_resistance(value);

        if (value > (record->encoded_effective_knockback_resistance ^ 0x7E93))
        {
            value = record->encoded_effective_knockback_resistance ^ 0x7E93;
        }

        record->encoded_knockback_resistance = value ^ 0x7E93;
        record->knockback_resistance_checksum = (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance)));
    }
}

/**
 * @brief Store the effective critical rate, and lower the critical rate when it is above that.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_effective_critical_rate(LibCharacterRecord* record, s32 value)
{
    if (record->critical_rate_checksum == (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        value = record->lib_character_limit_critical_rate(value);
        record->encoded_effective_critical_rate = value ^ 0x7E93;
        record->critical_rate_checksum = (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate)));

        if (value < lib_character_get_critical_rate(record))
        {
            lib_character_set_critical_rate(record, value);
        }
    }
}

/**
 * @brief Store the critical rate, no higher than the effective critical rate.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_critical_rate(LibCharacterRecord* record, s32 value)
{
    if (record->critical_rate_checksum == (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        value = limit_value(value, 0, 255);

        if (value > (record->encoded_effective_critical_rate ^ 0x7E93))
        {
            value = record->encoded_effective_critical_rate ^ 0x7E93;
        }

        record->encoded_critical_rate = value ^ 0x7E93;
        record->critical_rate_checksum = (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate)));
    }
}

/**
 * @brief Store the effective knockback power, and lower the knockback power when it is above that.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_effective_knockback_power(LibCharacterRecord* record, s32 value)
{
    if (record->knockback_power_checksum == (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        value = record->lib_character_limit_knockback_power(value);
        record->encoded_effective_knockback_power = value ^ 0x7E93;
        record->knockback_power_checksum = (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power)));

        if (value < lib_character_get_knockback_power(record))
        {
            lib_character_set_knockback_power(record, value);
        }
    }
}

/**
 * @brief Store the knockback power, no higher than the effective knockback power.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_knockback_power(LibCharacterRecord* record, s32 value)
{
    if (record->knockback_power_checksum == (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        value = record->lib_character_limit_knockback_power(value);

        if (value > (record->encoded_effective_knockback_power ^ 0x7E93))
        {
            value = record->encoded_effective_knockback_power ^ 0x7E93;
        }

        record->encoded_knockback_power = value ^ 0x7E93;
        record->knockback_power_checksum = (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power)));
    }
}

/**
 * @brief Store the effective attack, and lower the attack when it is above that.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_effective_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_effective_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack)));

        if (value < lib_character_get_attack(record))
        {
            lib_character_set_attack(record, value);
        }
    }
}

/**
 * @brief Store the attack, no higher than the effective attack.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);

        if (value > (record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack)));
    }
}

/**
 * @brief Store the effective defense, and lower the defense when it is above that.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_effective_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_effective_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense)));

        if (value < lib_character_get_defense(record))
        {
            lib_character_set_defense(record, value);
        }
    }
}

/**
 * @brief Store the defense, no higher than the effective defense.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);

        if (value > (record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense)));
    }
}

/**
 * @brief Store the effective agility, and lower the agility when it is above that.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_effective_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);
        record->encoded_effective_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility)));

        if (value < lib_character_get_effective_agility(record))
        {
            lib_character_set_effective_agility(record, value);
        }
    }
}

/**
 * @brief Store the agility, no higher than the effective agility.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > (record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility)));
    }
}

/**
 * @brief Store the effective HIT, and lower the HIT when it is above that.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_effective_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);
        record->encoded_effective_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit)));

        if (value < lib_character_get_hit(record))
        {
            lib_character_set_hit(record, value);
        }
    }
}

/**
 * @brief Store the HIT, no higher than the effective HIT.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > (record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit)));
    }
}

/**
 * @brief Store the effective intelligence, and lower the intelligence when it is above that.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_effective_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);
        record->encoded_effective_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit)));

        if (value < record->lib_character_get_intelligence())
        {
            lib_character_set_intelligence(record, value);
        }
    }
}

/**
 * @brief Store the intelligence, no higher than the effective intelligence.
 * @param record Character record.
 * @param value New value.
 */
static inline void raise_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > (record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit)));
    }
}

#endif
