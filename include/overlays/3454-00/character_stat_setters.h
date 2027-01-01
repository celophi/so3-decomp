#ifndef SO3_OVERLAY_3454_CHARACTER_STAT_SETTERS_H
#define SO3_OVERLAY_3454_CHARACTER_STAT_SETTERS_H

#include "types.h"
#include "overlays/lib/character_record.h"

/**
 * @brief Store the base HP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base HP, limited first.
 */
static inline void set_base_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = limit_hp_by_type(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_base_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the maximum HP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum HP, limited first.
 */
static inline void set_max_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = limit_hp_by_type(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_max_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));

    if (value < static_cast<s32>(lib_character_get_hp(record)))
    {
        lib_character_set_hp(record, value);
    }
}

/**
 * @brief Store the current HP, limited to the maximum, and update the down flag; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Current HP, limited first.
 */
static inline void set_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = limit_hp_by_type(record, value);

    if (value > decoded_max_hp(record))
    {
        value = decoded_max_hp(record);
    }

    if (value == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (value != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the base MP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base MP, limited first.
 */
static inline void set_base_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = lib_character_limit_mp(record, value);
    record->encoded_base_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
}

/**
 * @brief Store the maximum MP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum MP, limited first.
 */
static inline void set_max_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = lib_character_limit_mp(record, value);
    record->encoded_max_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));

    if (value < static_cast<s32>(lib_character_get_mp(record)))
    {
        lib_character_set_mp(record, value);
    }
}

/**
 * @brief Store the current MP, limited to the maximum, and update the down flag; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Current MP, limited first.
 */
static inline void set_mp(LibCharacterRecord* record, s32 value)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = lib_character_limit_mp(record, value);

    if (value > decoded_max_mp(record))
    {
        value = decoded_max_mp(record);
    }

    if (value == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (value != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_mp = value ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
}

/**
 * @brief Store the base attack, when the checksum holds.
 * @param record Record to change.
 * @param value Base attack, limited first.
 */
static inline void set_base_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);
        record->encoded_base_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the effective attack and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective attack, limited first.
 */
static inline void set_effective_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_effective_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);

        if (value < lib_character_get_attack(record))
        {
            lib_character_set_attack(record, value);
        }
    }
}

/**
 * @brief Store the current attack, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current attack, limited first.
 */
static inline void set_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);

        if (value > static_cast<s32>(record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the base defense, when the checksum holds.
 * @param record Record to change.
 * @param value Base defense, limited first.
 */
static inline void set_base_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = limit_by_type_above(record, value, 9999, 9999, 99999, 99999);
        record->encoded_base_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);
    }
}

/**
 * @brief Store the effective defense and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective defense, limited first.
 */
static inline void set_effective_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_effective_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);

        if (value < lib_character_get_defense(record))
        {
            lib_character_set_defense(record, value);
        }
    }
}

/**
 * @brief Store the current defense, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current defense, limited first.
 */
static inline void set_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);

        if (value > static_cast<s32>(record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);
    }
}

/**
 * @brief Store the base HIT, when the checksum holds.
 * @param record Record to change.
 * @param value Base HIT, limited first.
 */
static inline void set_base_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective HIT and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective HIT, limited first.
 */
static inline void set_effective_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);
        record->encoded_effective_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < lib_character_get_hit(record))
        {
            lib_character_set_hit(record, value);
        }
    }
}

/**
 * @brief Store the current HIT, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current HIT, limited first.
 */
static inline void set_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the base agility, when the checksum holds.
 * @param record Record to change.
 * @param value Base agility, limited first.
 */
static inline void set_base_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the effective agility and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective agility, limited first.
 */
static inline void set_effective_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);
        record->encoded_effective_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);

        if (value < lib_character_get_effective_agility(record))
        {
            lib_character_set_effective_agility(record, value);
        }
    }
}

/**
 * @brief Store the current agility, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current agility, limited first.
 */
static inline void set_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the base intelligence, when the checksum holds.
 * @param record Record to change.
 * @param value Base intelligence, limited first.
 */
static inline void set_base_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective intelligence and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective intelligence, limited first.
 */
static inline void set_effective_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);
        record->encoded_effective_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < record->lib_character_get_intelligence())
        {
            lib_character_set_intelligence(record, value);
        }
    }
}

/**
 * @brief Store the current intelligence, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current intelligence, limited first.
 */
static inline void set_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);

        if (value > static_cast<s32>(record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

#endif
