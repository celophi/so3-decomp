#ifndef SO3_OVERLAYS_1070_00_CHARACTER_CHEAT_H
#define SO3_OVERLAYS_1070_00_CHARACTER_CHEAT_H

#include "types.h"
#include "overlays/lib/character.h"
#include "overlays/lib/character_record.h"

/**
 * @brief Checksum a byte array.
 * @param object Unused receiver.
 * @param data Bytes to checksum.
 * @param count Number of bytes.
 * @return Checksum.
 */
u32 func_00213F40(void* object, const u8* data, s32 count);

s32 lib_equipment_set_stamina(LibCharacterEquipment* equipment, s32 stamina);

s32 func_002140E0(const LibCharacterEquipment* equipment);

s32 lib_equipment_set_luck(LibCharacterEquipment* equipment, s32 luck);

s32 func_00214200(const LibCharacterEquipment* equipment);

s32 lib_character_set_critical_rate(LibCharacterRecord* record, s32 rate);

s32 func_00214320(const LibCharacterRecord* record);

s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence);

s32 lib_character_get_intelligence(const LibCharacterRecord* record);

s32 func_002144E0(const LibCharacterRecord* record, s32 agility);

s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit);

s32 func_00214650(const LibCharacterRecord* record);

s32 func_00214690(const LibCharacterRecord* record, s32 agility);

s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense);

s32 func_00214AA0(const LibCharacterRecord* record);

s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense);

s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack);

s32 func_00214C70(const LibCharacterRecord* record);

s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack);

float func_00214DA0(const LibCharacterRecord* record);

s32 lib_character_set_mp(LibCharacterRecord* record, s32 mp);

u32 lib_character_get_mp(LibCharacterRecord* record);

s32 lib_character_limit_mp(const LibCharacterRecord* record, s32 mp);

u32 lib_character_mask_flags(LibCharacterRecord* record, u32 bits);

s32 lib_character_set_hp(LibCharacterRecord* record, s32 hp);

u32 lib_character_get_hp(LibCharacterRecord* record);

s32 lib_character_limit_hp(const LibCharacterRecord* record, s32 hp);

u32 lib_character_add_flags(LibCharacterRecord* record, u32 bits);

/**
 * @brief Replace the status flags when the checksum holds.
 * @param record Record to change.
 * @param flags New flags.
 */
static inline void replace_character_flags(LibCharacterRecord* record, u32 flags)
{
    if (record->flags_experience_checksum == (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        record->encoded_flags = flags ^ LIB_CHARACTER_XOR_WORD;
        record->flags_experience_checksum = flags_experience_checksum(record);
    }
}

/**
 * @brief Store the base level when the checksum holds.
 * @param record Record to change.
 * @param value Base level, limited first.
 */
static inline void cheat_base_level(LibCharacterRecord* record, s32 value)
{
    if (record->level_checksum == (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        value = record->lib_character_limit_level(value);
        record->encoded_base_level = value ^ 0x7E93;
        record->level_checksum = level_checksum(record);
    }
}

/**
 * @brief Store the level when the checksum holds.
 * @param record Record to change.
 * @param value Level, limited first.
 */
static inline void cheat_level(LibCharacterRecord* record, s32 value)
{
    if (record->level_checksum == (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        value = record->lib_character_limit_level(value);
        record->encoded_level = value ^ 0x7E93;
        record->level_checksum = level_checksum(record);
    }
}

/**
 * @brief Store the maximum HP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum HP, limited first.
 */
static inline void cheat_max_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = lib_character_limit_hp(record, value);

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
 * @brief Store the base HP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base HP, limited first.
 */
static inline void cheat_base_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = lib_character_limit_hp(record, value);

    if (value < 0)
    {
        value = 0;
    }

    record->encoded_base_hp = value ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the current HP, limited to the maximum, and update the down flag.
 * @param record Record to change.
 * @param value Current HP, limited first.
 */
static inline void cheat_hp(LibCharacterRecord* record, s32 value)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    value = lib_character_limit_hp(record, value);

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
 * @brief Store the maximum MP and lower the current one to it; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Maximum MP, limited first.
 */
static inline void cheat_max_mp(LibCharacterRecord* record, s32 value)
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
 * @brief Store the base MP; a failed checksum sets the down flag.
 * @param record Record to change.
 * @param value Base MP, limited first.
 */
static inline void cheat_base_mp(LibCharacterRecord* record, s32 value)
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
 * @brief Store the current MP, limited to the maximum, and update the down flag.
 * @param record Record to change.
 * @param value Current MP, limited first.
 */
static inline void cheat_mp(LibCharacterRecord* record, s32 value)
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
 * @brief Store the maximum fury and lower the current fury to it.
 * @param record Record to change.
 * @param fury Displayed maximum fury.
 */
static inline void cheat_max_fury(LibCharacterRecord* record, float fury)
{
    fury = record->func_00406AB0(fury);
    record->scaled_max_fury = 16.0f * fury;

    if (!(func_00214DA0(record) <= fury))
    {
        record->lib_character_set_fury(fury);
    }
}

/**
 * @brief Store the effective attack and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective attack, limited first.
 */
static inline void cheat_effective_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_effective_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);

        if (value < func_00214C70(record))
        {
            lib_character_set_attack(record, value);
        }
    }
}

/**
 * @brief Store the base attack when the checksum holds.
 * @param record Record to change.
 * @param value Base attack, limited first.
 */
static inline void cheat_base_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_base_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the current attack, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current attack, limited first.
 */
static inline void cheat_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);

        if (value > static_cast<s32>(record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = attack_checksum(record);
    }
}

/**
 * @brief Store the effective defense and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective defense, limited first.
 */
static inline void cheat_effective_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_effective_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);

        if (value < func_00214AA0(record))
        {
            lib_character_set_defense(record, value);
        }
    }
}

/**
 * @brief Store the base defense when the checksum holds.
 * @param record Record to change.
 * @param value Base defense, limited first.
 */
static inline void cheat_base_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_base_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = defense_checksum(record);
    }
}

/**
 * @brief Store the current defense, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current defense, limited first.
 */
static inline void cheat_defense(LibCharacterRecord* record, s32 value)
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
 * @brief Store the effective agility and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective agility, limited first.
 */
static inline void cheat_effective_agility(LibCharacterRecord* record, s32 value)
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
 * @brief Store the base agility when the checksum holds.
 * @param record Record to change.
 * @param value Base agility, limited first.
 */
static inline void cheat_base_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);
        record->encoded_base_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the current agility, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current agility, limited first.
 */
static inline void cheat_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);

        if (value > static_cast<s32>(record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = agility_checksum(record);
    }
}

/**
 * @brief Store the effective HIT and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective HIT, limited first.
 */
static inline void cheat_effective_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = func_00214690(record, value);
        record->encoded_effective_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < func_00214650(record))
        {
            lib_character_set_hit(record, value);
        }
    }
}

/**
 * @brief Store the base HIT when the checksum holds.
 * @param record Record to change.
 * @param value Base HIT, limited first.
 */
static inline void cheat_base_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = func_00214690(record, value);
        record->encoded_base_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the current HIT, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current HIT, limited first.
 */
static inline void cheat_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = func_00214690(record, value);

        if (value > static_cast<s32>(record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective intelligence and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective intelligence, limited first.
 */
static inline void cheat_effective_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = func_002144E0(record, value);
        record->encoded_effective_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);

        if (value < lib_character_get_intelligence(record))
        {
            lib_character_set_intelligence(record, value);
        }
    }
}

/**
 * @brief Store the base intelligence when the checksum holds.
 * @param record Record to change.
 * @param value Base intelligence, limited first.
 */
static inline void cheat_base_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = func_002144E0(record, value);
        record->encoded_base_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the current intelligence, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current intelligence, limited first.
 */
static inline void cheat_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = func_002144E0(record, value);

        if (value > static_cast<s32>(record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD))
        {
            value = record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
        }

        record->encoded_intelligence = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = hit_checksum(record);
    }
}

/**
 * @brief Store the effective critical rate and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective critical rate, limited first.
 */
static inline void cheat_effective_critical_rate(LibCharacterRecord* record, s32 value)
{
    if (record->critical_rate_checksum ==
        (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        value = record->lib_character_limit_critical_rate(value);
        record->encoded_effective_critical_rate = value ^ 0x7E93;
        record->critical_rate_checksum = critical_rate_checksum(record);

        if (value < func_00214320(record))
        {
            lib_character_set_critical_rate(record, value);
        }
    }
}

/**
 * @brief Store the base critical rate when the checksum holds.
 * @param record Record to change.
 * @param value Base critical rate, limited first.
 */
static inline void cheat_base_critical_rate(LibCharacterRecord* record, s32 value)
{
    if (record->critical_rate_checksum ==
        (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        value = record->lib_character_limit_critical_rate(value);
        record->encoded_base_critical_rate = value ^ 0x7E93;
        record->critical_rate_checksum = critical_rate_checksum(record);
    }
}

/**
 * @brief Store the current critical rate, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current critical rate, limited first.
 */
static inline void cheat_critical_rate(LibCharacterRecord* record, s32 value)
{
    if (record->critical_rate_checksum ==
        (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        value = record->lib_character_limit_critical_rate(value);

        if (value > static_cast<s32>(record->encoded_effective_critical_rate ^ 0x7E93))
        {
            value = record->encoded_effective_critical_rate ^ 0x7E93;
        }

        record->encoded_critical_rate = value ^ 0x7E93;
        record->critical_rate_checksum = critical_rate_checksum(record);
    }
}

/**
 * @brief Store the effective luck and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective luck, limited first.
 */
static inline void cheat_effective_luck(LibCharacterEquipment* record, s32 value)
{
    if (record->luck_checksum == (record->checksum_salt ^ (record->encoded_luck ^ (record->encoded_base_luck + record->encoded_effective_luck))))
    {
        value = record->lib_equipment_limit_luck(value);
        record->encoded_effective_luck = value ^ 0x7E93;
        record->luck_checksum = luck_checksum(record);

        if (value < func_00214200(record))
        {
            lib_equipment_set_luck(record, value);
        }
    }
}

/**
 * @brief Store the base luck when the checksum holds.
 * @param record Record to change.
 * @param value Base luck, limited first.
 */
static inline void cheat_base_luck(LibCharacterEquipment* record, s32 value)
{
    if (record->luck_checksum == (record->checksum_salt ^ (record->encoded_luck ^ (record->encoded_base_luck + record->encoded_effective_luck))))
    {
        value = record->lib_equipment_limit_luck(value);
        record->encoded_base_luck = value ^ 0x7E93;
        record->luck_checksum = luck_checksum(record);
    }
}

/**
 * @brief Store the current luck, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current luck, limited first.
 */
static inline void cheat_luck(LibCharacterEquipment* record, s32 value)
{
    if (record->luck_checksum == (record->checksum_salt ^ (record->encoded_luck ^ (record->encoded_base_luck + record->encoded_effective_luck))))
    {
        value = record->lib_equipment_limit_luck(value);

        if (value > static_cast<s32>(record->encoded_effective_luck ^ 0x7E93))
        {
            value = record->encoded_effective_luck ^ 0x7E93;
        }

        record->encoded_luck = value ^ 0x7E93;
        record->luck_checksum = luck_checksum(record);
    }
}

/**
 * @brief Store the effective stamina and lower the current one to it, when the checksum holds.
 * @param record Record to change.
 * @param value Effective stamina, limited first.
 */
static inline void cheat_effective_stamina(LibCharacterEquipment* record, s32 value)
{
    if (record->stamina_checksum == (record->checksum_salt ^ (record->encoded_stamina ^ (record->encoded_base_stamina + record->encoded_effective_stamina))))
    {
        value = record->lib_equipment_limit_stamina(value);
        record->encoded_effective_stamina = value ^ 0x7E93;

        if (func_002140E0(record) > (record->encoded_effective_stamina ^ 0x7E93))
        {
            lib_equipment_set_stamina(record, record->encoded_effective_stamina ^ 0x7E93);
        }

        record->stamina_checksum = stamina_checksum(record);
    }
}

/**
 * @brief Store the base stamina when the checksum holds.
 * @param record Record to change.
 * @param value Base stamina, limited first.
 */
static inline void cheat_base_stamina(LibCharacterEquipment* record, s32 value)
{
    if (record->stamina_checksum == (record->checksum_salt ^ (record->encoded_stamina ^ (record->encoded_base_stamina + record->encoded_effective_stamina))))
    {
        value = record->lib_equipment_limit_stamina(value);
        record->encoded_base_stamina = value ^ 0x7E93;
        record->stamina_checksum = stamina_checksum(record);
    }
}

/**
 * @brief Store the current stamina, limited to the effective one, when the checksum holds.
 * @param record Record to change.
 * @param value Current stamina, limited first.
 */
static inline void cheat_stamina(LibCharacterEquipment* record, s32 value)
{
    if (record->stamina_checksum == (record->checksum_salt ^ (record->encoded_stamina ^ (record->encoded_base_stamina + record->encoded_effective_stamina))))
    {
        value = record->lib_equipment_limit_stamina(value);

        if (value > static_cast<s32>(record->encoded_effective_stamina ^ 0x7E93))
        {
            value = record->encoded_effective_stamina ^ 0x7E93;
        }

        record->encoded_stamina = value ^ 0x7E93;
        record->stamina_checksum = stamina_checksum(record);
    }
}

/**
 * @brief Store the SP, limited to zero through 999, when the checksum holds.
 * @param equipment Equipment record.
 * @param value SP.
 */
static inline void cheat_sp(LibCharacterEquipment* equipment, s32 value)
{
    if (equipment->sp_cp_checksum == (equipment->checksum_salt ^ (equipment->encoded_sp ^ (equipment->encoded_cp + equipment->checksum_salt))))
    {
        value = limit_value(value, 0, 999);
        equipment->encoded_sp = value ^ 0x7E93;
        equipment->sp_cp_checksum = sp_cp_checksum(equipment);
    }
}

/**
 * @brief Store the CP, limited to zero through 15, when the checksum holds.
 * @param equipment Equipment record.
 * @param value CP.
 */
static inline void cheat_cp(LibCharacterEquipment* equipment, s32 value)
{
    if (equipment->sp_cp_checksum == (equipment->checksum_salt ^ (equipment->encoded_sp ^ (equipment->encoded_cp + equipment->checksum_salt))))
    {
        value = limit_value(value, 0, 15);
        equipment->encoded_cp = value ^ 0x7E93;
        equipment->sp_cp_checksum = sp_cp_checksum(equipment);
    }
}

/**
 * @brief Decode the SP when the checksum holds.
 * @param equipment Equipment record.
 * @return SP, or zero for an invalid checksum.
 */
static inline s32 equipment_sp(const LibCharacterEquipment* equipment)
{
    if (equipment->sp_cp_checksum != (equipment->checksum_salt ^ (equipment->encoded_sp ^ (equipment->encoded_cp + equipment->checksum_salt))))
    {
        return 0;
    }

    return equipment->encoded_sp ^ 0x7E93;
}

/**
 * @brief Decode the level when the checksum holds.
 * @param record Character record.
 * @return Level, or one for an invalid checksum.
 */
static inline s32 character_level(const LibCharacterRecord* record)
{
    if (record->level_checksum != (record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt))))
    {
        return 1;
    }

    return record->encoded_level ^ 0x7E93;
}

/**
 * @brief Decode the experience when the checksum holds.
 * @param record Character record.
 * @return Experience, or zero for an invalid checksum.
 */
static inline s32 character_experience(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 0;
    }

    return record->encoded_experience ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store a tactical skill state when the checksum holds; an index past the seven states is ignored.
 * @param equipment Equipment record.
 * @param index State index.
 * @param state State to store.
 */
static inline void cheat_tactical_state(LibCharacterEquipment* equipment, s32 index, s32 state)
{
    if (equipment->tactical_skill_states_checksum == func_00213F40(equipment, equipment->encoded_tactical_skill_states, 7))
    {
        if (index >= 7)
        {
            return;
        }

        equipment->encoded_tactical_skill_states[index] = state ^ 0x77;
        equipment->tactical_skill_states_checksum = func_00213F40(equipment, equipment->encoded_tactical_skill_states, 7);
    }
}

#endif
