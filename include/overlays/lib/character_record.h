#ifndef SO3_OVERLAYS_LIB_CHARACTER_RECORD_H
#define SO3_OVERLAYS_LIB_CHARACTER_RECORD_H

#include "types.h"
#include "clamp.h"
#include "overlays/lib/character.h"

/** XOR key of the encoded words in a character record. */
enum
{
    LIB_CHARACTER_XOR_WORD = 0x7DE3F7E3
};

/** Bits of a character's decoded status flags. */
enum CharacterStatusFlag
{
    CHARACTER_STATUS_DOWN = 0x1,
    CHARACTER_STATUS_PARALYSIS = 0x2,
    CHARACTER_STATUS_PETRIFICATION = 0x4,
    CHARACTER_STATUS_POISON = 0x8,
    CHARACTER_STATUS_CONFUSION = 0x10,
    CHARACTER_STATUS_FREEZE = 0x20,
    CHARACTER_STATUS_SILENCE = 0x40
};

/**
 * @brief Checksum the encoded battle skill indices.
 * @param indices Six encoded indices.
 * @return Checksum.
 */
static inline u32 battle_skill_indices_checksum(const u8* indices)
{
    u32 checksum = 0x8D3C43F9;
    s32 entry;

    for (entry = 0; entry < 6; entry++)
    {
        checksum ^= *indices++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Checksum an array of encoded halfwords.
 * @param data Encoded halfwords.
 * @param size Size of the array in bytes.
 * @return Checksum.
 */
static inline u32 halfwords_checksum(const s16* data, s32 size)
{
    u32 checksum = 0x8D3C43F9;
    s32 entry;

    size /= 2;

    for (entry = 0; entry < size; entry++)
    {
        checksum ^= *data++;
        checksum = checksum * 2 + 0x73;
    }

    return checksum;
}

/**
 * @brief Checksum the encoded tactical skill states.
 * @param states Seven encoded states.
 * @return Checksum.
 */
static inline u32 tactical_skill_states_checksum(const u8* states)
{
    u32 checksum = 0x8D3C43F9;
    s32 entry;

    for (entry = 0; entry < 7; entry++)
    {
        checksum ^= *states++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Checksum the encoded status skill levels.
 * @param levels Five encoded levels.
 * @return Checksum.
 */
static inline u32 status_skill_levels_checksum(const u8* levels)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 5; entry++)
    {
        checksum ^= *levels++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Checksum the encoded luck values.
 * @param equipment Character equipment record.
 * @return Checksum.
 */
static inline u32 luck_checksum(const LibCharacterEquipment* equipment)
{
    return equipment->checksum_salt ^ (equipment->encoded_luck ^ (equipment->encoded_base_luck + equipment->encoded_effective_luck));
}

/**
 * @brief Checksum the encoded stamina values.
 * @param equipment Character equipment record.
 * @return Checksum.
 */
static inline u32 stamina_checksum(const LibCharacterEquipment* equipment)
{
    return equipment->checksum_salt ^ (equipment->encoded_stamina ^ (equipment->encoded_base_stamina + equipment->encoded_effective_stamina));
}

/**
 * @brief Checksum the encoded SP and CP.
 * @param equipment Character equipment record.
 * @return Checksum.
 */
static inline u32 sp_cp_checksum(const LibCharacterEquipment* equipment)
{
    return equipment->checksum_salt ^ (equipment->encoded_sp ^ (equipment->encoded_cp + equipment->checksum_salt));
}

/**
 * @brief Read a battle skill's mastery when the mastery table passes its checksum.
 * @param equipment Character equipment record.
 * @param index Battle skill index.
 * @return Mastery, or zero for a failed checksum or an index outside the table.
 */
static inline s32 lib_equipment_battle_skill_mastery(LibCharacterEquipment* equipment, s32 index)
{
    if (equipment->battle_skill_mastery_checksum != halfwords_checksum(equipment->encoded_battle_skill_mastery, sizeof(equipment->encoded_battle_skill_mastery)))
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if ((u32)index >= 42)
    {
        return 0;
    }

    return equipment->encoded_battle_skill_mastery[index] ^ 0x7E93;
}

/**
 * @brief Read a symbology's mastery when the mastery table passes its checksum.
 * @param equipment Character equipment record.
 * @param index Symbology index.
 * @return Mastery, or zero for a failed checksum or an index outside the table.
 */
static inline s32 lib_equipment_symbology_mastery(LibCharacterEquipment* equipment, s32 index)
{
    if (equipment->symbology_mastery_checksum != halfwords_checksum(equipment->encoded_symbology_mastery, sizeof(equipment->encoded_symbology_mastery)))
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if ((u32)index >= 32)
    {
        return 0;
    }

    return equipment->encoded_symbology_mastery[index] ^ 0x7E93;
}

/**
 * @brief Checksum the encoded levels.
 * @param record Character record.
 * @return Checksum.
 */
static inline s32 level_checksum(const LibCharacterRecord* record)
{
    return record->checksum_salt ^ (record->encoded_level ^ (record->encoded_base_level + record->checksum_salt));
}

/**
 * @brief Read the character's ID.
 * @param record Character record.
 * @return One-based character ID.
 */
static inline s32 lib_character_id(const LibCharacterRecord* record)
{
    return record->character_id;
}

/**
 * @brief Read the character's level when the encoded levels pass their checksum.
 * @param record Character record.
 * @return Level, or one for a failed checksum.
 */
static inline s32 lib_character_level(const LibCharacterRecord* record)
{
    if (record->level_checksum != level_checksum(record))
    {
        return 1;
    }

    return record->encoded_level ^ 0x7E93;
}

/**
 * @brief Checksum the encoded flags and experience.
 * @param record Character record.
 * @return Checksum.
 */
static inline s32 flags_experience_checksum(const LibCharacterRecord* record)
{
    return record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt));
}

/**
 * @brief Checksum the encoded knockback resistance values.
 * @param record Character record.
 * @return Checksum.
 */
static inline s32 knockback_resistance_checksum(const LibCharacterRecord* record)
{
    return record->checksum_salt
         ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance));
}

/**
 * @brief Checksum the encoded knockback power values.
 * @param record Character record.
 * @return Checksum.
 */
static inline s32 knockback_power_checksum(const LibCharacterRecord* record)
{
    return record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power));
}

/**
 * @brief Checksum the encoded critical rates.
 * @param record Character record.
 * @return Checksum.
 */
static inline s32 critical_rate_checksum(const LibCharacterRecord* record)
{
    return record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate));
}

/**
 * @brief Checksum the encoded agility values.
 * @param record Character record.
 * @return Checksum.
 */
static inline s32 agility_checksum(const LibCharacterRecord* record)
{
    return record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));
}

/**
 * @brief Checksum the encoded HIT values; it also protects intelligence.
 * @param record Character record.
 * @return Checksum.
 */
static inline s32 hit_checksum(const LibCharacterRecord* record)
{
    return record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
}

/**
 * @brief Checksum the encoded defense values.
 * @param record Character record.
 * @return Checksum.
 */
static inline s32 defense_checksum(const LibCharacterRecord* record)
{
    return record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));
}

/**
 * @brief Checksum the encoded attack values.
 * @param record Character record.
 * @return Checksum.
 */
static inline s32 attack_checksum(const LibCharacterRecord* record)
{
    return record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));
}

/** Protected values are limited with this bias added. */
enum
{
    LIMIT_BIAS = 32113
};

/**
 * @brief Limit a value to a range.
 * @param value Value to limit.
 * @param low Lowest allowed value.
 * @param high Highest allowed value.
 * @return Limited value.
 */
static inline s32 limit_value(s32 value, s32 low, s32 high)
{
    value += LIMIT_BIAS;
    value = clamp(value, low + LIMIT_BIAS, high + LIMIT_BIAS);
    value -= LIMIT_BIAS;
    return value;
}

/**
 * @brief Store a battle skill mastery, limited to zero through 9999, after validating the mastery checksum.
 * @param equipment Character equipment record.
 * @param index Skill index, from zero through 41.
 * @param mastery Mastery to store.
 * @return Stored mastery, or -1 for an invalid checksum or index.
 */
static inline s32 store_battle_skill_mastery(LibCharacterEquipment* equipment, s32 index, s32 mastery)
{
    if (equipment->battle_skill_mastery_checksum != halfwords_checksum(equipment->encoded_battle_skill_mastery, sizeof(equipment->encoded_battle_skill_mastery)))
    {
        return -1;
    }

    if (index < 0)
    {
        return -1;
    }

    if ((u32)index >= 42)
    {
        return -1;
    }

    if (mastery < 0)
    {
        mastery = 0;
    }

    if (mastery > 9999)
    {
        mastery = 9999;
    }

    equipment->encoded_battle_skill_mastery[index] = mastery ^ 0x7E93;
    equipment->battle_skill_mastery_checksum = halfwords_checksum(equipment->encoded_battle_skill_mastery, sizeof(equipment->encoded_battle_skill_mastery));
    return mastery;
}

/**
 * @brief Store a symbology mastery, limited to -9999 through 9999, after validating the mastery checksum.
 * @param equipment Character equipment record.
 * @param index Symbology index, from zero through 31.
 * @param mastery Mastery to store.
 * @return Stored mastery, zero for an invalid checksum, or -1 for an invalid index.
 */
static inline s32 store_symbology_mastery(LibCharacterEquipment* equipment, s32 index, s32 mastery)
{
    if (equipment->symbology_mastery_checksum != halfwords_checksum(equipment->encoded_symbology_mastery, sizeof(equipment->encoded_symbology_mastery)))
    {
        return 0;
    }

    if (index < 0)
    {
        return -1;
    }

    if ((u32)index >= 32)
    {
        return -1;
    }

    // TODO: Written out rather than through limit_value: func_003F64A0's register colours need the shallower
    // inlining.
    mastery += LIMIT_BIAS;
    mastery = ee_movn(mastery, -9999 + LIMIT_BIAS, mastery < -9999 + LIMIT_BIAS);
    mastery = ee_movz(mastery, 9999 + LIMIT_BIAS, mastery <= 9999 + LIMIT_BIAS);
    mastery -= LIMIT_BIAS;
    equipment->encoded_symbology_mastery[index] = mastery ^ 0x7E93;
    equipment->symbology_mastery_checksum = halfwords_checksum(equipment->encoded_symbology_mastery, sizeof(equipment->encoded_symbology_mastery));
    return mastery;
}

/**
 * @brief Limit a stat to zero through the maximum for the record's limit type.
 * @param record Character record.
 * @param value Value to limit.
 * @param high0 Maximum for limit type zero.
 * @param high1 Maximum for limit type one.
 * @return Limited value, unchanged for other limit types.
 */
static inline s32 limit_by_type(const LibCharacterRecord* record, s32 value, s32 high0, s32 high1)
{
    value += LIMIT_BIAS;

    if (record->stat_limit_type == 0)
    {
        value = clamp(value, LIMIT_BIAS, high0 + LIMIT_BIAS);
    }

    if (record->stat_limit_type == 1)
    {
        value = clamp(value, LIMIT_BIAS, high1 + LIMIT_BIAS);
    }

    value -= LIMIT_BIAS;
    return value;
}

/**
 * @brief Limit a stat by type, only once it's past a threshold.
 *
 * The thresholds are compared with the biased value, so they let almost
 * everything through to the clamp.
 * @param record Character record.
 * @param value Value to limit.
 * @param threshold0 Threshold for limit type zero.
 * @param high0 Maximum for limit type zero.
 * @param threshold1 Threshold for limit type one.
 * @param high1 Maximum for limit type one.
 * @return Limited value.
 */
static inline s32 limit_by_type_above(const LibCharacterRecord* record, s32 value, s32 threshold0, s32 high0, s32 threshold1, s32 high1)
{
    value += LIMIT_BIAS;

    if (record->stat_limit_type == 0 && value > threshold0)
    {
        value = clamp(value, LIMIT_BIAS, high0 + LIMIT_BIAS);
    }

    if (record->stat_limit_type == 1 && value > threshold1)
    {
        value = clamp(value, LIMIT_BIAS, high1 + LIMIT_BIAS);
    }

    value -= LIMIT_BIAS;
    return value;
}

/**
 * @brief Decode luck after validating its checksum.
 * @param equipment Character equipment record.
 * @return Luck, or zero for an invalid checksum.
 */
static inline s32 equipment_luck(const LibCharacterEquipment* equipment)
{
    if (equipment->luck_checksum != (equipment->checksum_salt ^ (equipment->encoded_luck ^ (equipment->encoded_base_luck + equipment->encoded_effective_luck))))
    {
        return 0;
    }

    return equipment->encoded_luck ^ 0x7E93;
}

/**
 * @brief Store luck, limited to zero through 255 and the effective luck.
 * @param equipment Character equipment record.
 * @param luck Luck to store.
 * @return Stored luck, or zero for an invalid checksum.
 */
static inline s32 set_equipment_luck(LibCharacterEquipment* equipment, s32 luck)
{
    if (equipment->luck_checksum != (equipment->checksum_salt ^ (equipment->encoded_luck ^ (equipment->encoded_base_luck + equipment->encoded_effective_luck))))
    {
        return 0;
    }

    luck = limit_value(luck, 0, 255);

    if (luck > (equipment->encoded_effective_luck ^ 0x7E93))
    {
        luck = equipment->encoded_effective_luck ^ 0x7E93;
    }

    equipment->encoded_luck = luck ^ 0x7E93;
    equipment->luck_checksum = luck_checksum(equipment);
    return luck;
}

/**
 * @brief Decode stamina after validating its checksum.
 * @param equipment Character equipment record.
 * @return Stamina, or zero for an invalid checksum.
 */
static inline s32 equipment_stamina(const LibCharacterEquipment* equipment)
{
    if (equipment->stamina_checksum != (equipment->checksum_salt ^ (equipment->encoded_stamina ^ (equipment->encoded_base_stamina + equipment->encoded_effective_stamina))))
    {
        return 0;
    }

    return equipment->encoded_stamina ^ 0x7E93;
}

/**
 * @brief Store stamina, limited to zero through 9999 and the effective stamina.
 * @param equipment Character equipment record.
 * @param stamina Stamina to store.
 * @return Stored stamina, or zero for an invalid checksum.
 */
static inline s32 set_equipment_stamina(LibCharacterEquipment* equipment, s32 stamina)
{
    if (equipment->stamina_checksum != (equipment->checksum_salt ^ (equipment->encoded_stamina ^ (equipment->encoded_base_stamina + equipment->encoded_effective_stamina))))
    {
        return 0;
    }

    stamina = limit_value(stamina, 0, 9999);

    if (stamina > (equipment->encoded_effective_stamina ^ 0x7E93))
    {
        stamina = equipment->encoded_effective_stamina ^ 0x7E93;
    }

    equipment->encoded_stamina = stamina ^ 0x7E93;
    equipment->stamina_checksum = stamina_checksum(equipment);
    return stamina;
}

/**
 * @brief Decode the knockback resistance after validating its checksum.
 * @param record Character record.
 * @return Knockback resistance, or zero for an invalid checksum.
 */
static inline s32 character_knockback_resistance(const LibCharacterRecord* record)
{
    if (record->knockback_resistance_checksum != (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        return 0;
    }

    return record->encoded_knockback_resistance ^ 0x7E93;
}

/**
 * @brief Decode the knockback power after validating its checksum.
 * @param record Character record.
 * @return Knockback power, or zero for an invalid checksum.
 */
static inline s32 character_knockback_power(const LibCharacterRecord* record)
{
    if (record->knockback_power_checksum != (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        return 0;
    }

    return record->encoded_knockback_power ^ 0x7E93;
}

/**
 * @brief Decode the critical rate after validating its checksum.
 * @param record Character record.
 * @return Critical rate, or zero for an invalid checksum.
 */
static inline s32 character_critical_rate(const LibCharacterRecord* record)
{
    if (record->critical_rate_checksum != (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
    {
        return 0;
    }

    return record->encoded_critical_rate ^ 0x7E93;
}

/**
 * @brief Store the critical rate, limited to zero through 255 and the effective rate.
 * @param record Character record.
 * @param rate Critical rate to store.
 * @return Stored rate, or zero for an invalid checksum.
 */
static inline s32 set_character_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum != (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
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
 * @brief Decode HIT after validating its checksum.
 * @param record Character record.
 * @return HIT, or zero for an invalid checksum.
 */
static inline s32 character_hit(const LibCharacterRecord* record)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    return record->encoded_hit ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store HIT, limited by type to 9999 and to the effective HIT.
 * @param record Character record.
 * @param hit HIT to store.
 * @return Stored HIT, or zero for an invalid checksum.
 */
static inline s32 set_character_hit(LibCharacterRecord* record, s32 hit)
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
 * @brief Decode intelligence after validating the HIT checksum.
 * @param record Character record.
 * @return Intelligence, or zero for an invalid checksum.
 */
static inline s32 character_intelligence(const LibCharacterRecord* record)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    return record->encoded_intelligence ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store intelligence, limited by type to 9999 and to the effective intelligence.
 * @param record Character record.
 * @param intelligence Intelligence to store.
 * @return Stored intelligence, or zero for an invalid checksum.
 */
static inline s32 set_character_intelligence(LibCharacterRecord* record, s32 intelligence)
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
 * @brief Decode defense after validating its checksum.
 * @param record Character record.
 * @return Defense, or zero for an invalid checksum.
 */
static inline s32 character_defense(const LibCharacterRecord* record)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    return record->encoded_defense ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode attack after validating its checksum.
 * @param record Character record.
 * @return Attack, or zero for an invalid checksum.
 */
static inline s32 character_attack(const LibCharacterRecord* record)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    return record->encoded_attack ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store attack, limited by type to 9999 or 99999 and to the effective attack.
 * @param record Character record.
 * @param attack Attack to store.
 * @return Stored attack, or zero for an invalid checksum.
 */
static inline s32 set_character_attack(LibCharacterRecord* record, s32 attack)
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
 * @brief Set flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to set.
 */
static inline void add_character_flags(LibCharacterRecord* record, s32 bits)
{
    if (record->flags_experience_checksum == (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        record->encoded_flags = ((record->encoded_flags ^ LIB_CHARACTER_XOR_WORD) | bits) ^ LIB_CHARACTER_XOR_WORD;
        record->flags_experience_checksum = flags_experience_checksum(record);
    }
}

/**
 * @brief Decode the maximum HP after validating the HP checksum.
 * @param record Character record.
 * @return Maximum HP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 character_max_hp(LibCharacterRecord* record)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_max_hp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the maximum MP after validating the MP checksum.
 * @param record Character record.
 * @return Maximum MP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 character_max_mp(LibCharacterRecord* record)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_max_mp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Clear flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to clear.
 */
static inline void remove_character_flags(LibCharacterRecord* record, s32 bits)
{
    if (record->flags_experience_checksum == (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        record->encoded_flags = ((record->encoded_flags ^ LIB_CHARACTER_XOR_WORD) & ~bits) ^ LIB_CHARACTER_XOR_WORD;
        record->flags_experience_checksum = record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt));
    }
}

/**
 * @brief Limit a fury amount to zero through one hundred.
 * @param amount Displayed amount.
 * @return Limited amount.
 */
static inline float clamp_fury(float amount)
{
    amount *= 16.0f;
    amount = ee_max(amount, 0.0f);
    amount = ee_min(amount, 1600.0f);
    amount *= 0.0625f;
    return amount;
}

/**
 * @brief Decode the displayed fury.
 * @param record Character record.
 * @return Fury.
 */
static inline float character_fury(const LibCharacterRecord* record)
{
    return 0.0625f * record->scaled_fury;
}

/**
 * @brief Decode the displayed maximum fury.
 * @param record Character record.
 * @return Maximum fury.
 */
static inline float character_max_fury(LibCharacterRecord* record)
{
    return 0.0625f * record->scaled_max_fury;
}

/**
 * @brief Store fury, limited to zero through the maximum.
 * @param record Character record.
 * @param fury Displayed fury.
 * @return Stored fury.
 */
static inline float set_character_fury(LibCharacterRecord* record, float fury)
{
    fury = clamp_fury(fury);

    if (!(fury <= character_max_fury(record)))
    {
        fury = character_max_fury(record);
    }

    record->scaled_fury = 16.0f * fury;
    return fury;
}

/**
 * @brief Decode the maximum MP without checking it.
 * @param record Character record.
 * @return Maximum MP.
 */
static inline s32 decoded_max_mp(LibCharacterRecord* record)
{
    return record->encoded_max_mp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the maximum HP without checking it.
 * @param record Character record.
 * @return Maximum HP.
 */
static inline s32 decoded_max_hp(LibCharacterRecord* record)
{
    return record->encoded_max_hp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Read the record's checksum salt.
 * @param record Character record.
 * @return The salt.
 */
static inline u32 character_checksum_salt(const LibCharacterRecord* record)
{
    return record->checksum_salt;
}

/**
 * @brief Decode the effective agility after validating the agility checksum.
 * @param record Character record.
 * @return Effective agility, or zero for an invalid checksum.
 */
static inline s32 character_effective_agility(const LibCharacterRecord* record)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    return record->encoded_effective_agility ^ LIB_CHARACTER_XOR_WORD;
}

s32 lib_character_set_effective_agility(LibCharacterRecord* record, s32 agility);

s32 lib_character_limit_agility(const LibCharacterRecord* record, s32 agility);

// TODO: The target has this function inlined into itself once, with the
// nested limit, read and recursive call left out of line. This helper is a
// guess at that copy.

/**
 * @brief Store the effective agility through its limit function, then recurse.
 * @param record Character record.
 * @param agility Effective agility.
 * @return Stored effective agility, or zero for an invalid checksum.
 */
static inline s32 set_effective_agility_again(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = lib_character_limit_agility(record, agility);
    record->encoded_effective_agility = agility ^ LIB_CHARACTER_XOR_WORD;
    record->agility_checksum = agility_checksum(record);

    if (agility < lib_character_get_effective_agility(record))
    {
        lib_character_set_effective_agility(record, agility);
    }

    return agility;
}

// TODO: These repeat the bodies of the exported setters in text_003F90C0, which the character reset
// functions inline. Those exported setters only match written out in full, not as wrappers of these.

/**
 * @brief Store an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index, from zero through the slot limit.
 * @param item_id Item ID.
 * @return item_id, or zero for an invalid checksum or slot.
 */
static inline s32 set_equipment_item_id(LibCharacterEquipment* equipment, s32 slot, s32 item_id)
{
    if (equipment->equipment_checksum
        != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^ (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return 0;
    }

    if (slot < 0)
    {
        return 0;
    }

    if (slot > (equipment->encoded_slot_limit ^ 0x7E93))
    {
        return 0;
    }

    equipment->encoded_equipment_ids[slot] = (s16)item_id ^ 0x7E93;
    equipment->equipment_checksum =
        equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^ (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]));
    return item_id;
}

/**
 * @brief Read an equipped item after validating the equipment checksum.
 * @param equipment Character equipment record.
 * @param slot Slot index, from zero through the slot limit.
 * @return Item ID, or zero for an invalid checksum or slot.
 */
// The record isn't const here: with a const record the compiler swaps the operands of the index add.
static inline s16 equipment_item_id(LibCharacterEquipment* equipment, s32 slot)
{
    if (equipment->equipment_checksum
        != (equipment->checksum_salt ^ ((equipment->encoded_equipment_ids[1] + equipment->encoded_equipment_ids[2]) ^ (equipment->encoded_equipment_ids[3] + equipment->encoded_equipment_ids[0]))))
    {
        return 0;
    }

    if (slot < 0)
    {
        return 0;
    }

    if (slot > (equipment->encoded_slot_limit ^ 0x7E93))
    {
        return 0;
    }

    return equipment->encoded_equipment_ids[slot] ^ 0x7E93;
}

/**
 * @brief Read a battle skill slot's encoded index when the index table passes its checksum.
 * @param equipment Character equipment record.
 * @param index Slot, from zero through five.
 * @return Skill index plus one, or zero for an empty slot, a failed checksum or an index outside the table.
 */
static inline s32 battle_skill_index(LibCharacterEquipment* equipment, s32 index)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 6; entry++)
    {
        checksum ^= equipment->encoded_battle_skill_indices[entry];
        checksum = checksum * 2 + 0x31;
    }

    if (equipment->battle_skill_indices_checksum != checksum)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if ((u32)index >= 6)
    {
        return 0;
    }

    return equipment->encoded_battle_skill_indices[index] ^ 0x77;
}

/**
 * @brief Store the slot limit, limited to one through four.
 * @param equipment Character equipment record.
 * @param limit Slot limit.
 * @return Stored slot limit.
 */
static inline s32 set_equipment_slot_limit(LibCharacterEquipment* equipment, s32 limit)
{
    if (limit <= 0)
    {
        limit = 1;
    }

    if (limit > 4)
    {
        limit = 4;
    }

    equipment->encoded_slot_limit = limit ^ 0x7E93;
    return equipment->encoded_slot_limit ^ 0x7E93;
}

/**
 * @brief Store the base stamina, limited to zero through 9999.
 * @param equipment Character equipment record.
 * @param stamina Base stamina.
 * @return Stored base stamina, or zero for an invalid checksum.
 */
static inline s32 set_equipment_base_stamina(LibCharacterEquipment* equipment, s32 stamina)
{
    if (equipment->stamina_checksum != (equipment->checksum_salt ^ (equipment->encoded_stamina ^ (equipment->encoded_base_stamina + equipment->encoded_effective_stamina))))
    {
        return 0;
    }

    stamina = limit_value(stamina, 0, 9999);
    equipment->encoded_base_stamina = stamina ^ 0x7E93;
    equipment->stamina_checksum = stamina_checksum(equipment);
    return stamina;
}

/**
 * @brief Store the base luck, limited to zero through 255.
 * @param equipment Character equipment record.
 * @param luck Base luck.
 * @return Stored base luck, or zero for an invalid checksum.
 */
static inline s32 set_equipment_base_luck(LibCharacterEquipment* equipment, s32 luck)
{
    if (equipment->luck_checksum != (equipment->checksum_salt ^ (equipment->encoded_luck ^ (equipment->encoded_base_luck + equipment->encoded_effective_luck))))
    {
        return 0;
    }

    luck = limit_value(luck, 0, 255);
    equipment->encoded_base_luck = luck ^ 0x7E93;
    equipment->luck_checksum = luck_checksum(equipment);
    return luck;
}

/**
 * @brief Store the experience, limited to zero through 999999999.
 * @param record Character record.
 * @param experience Experience to store.
 * @return Stored experience, or zero for an invalid checksum.
 */
static inline s32 set_character_experience(LibCharacterRecord* record, s32 experience)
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
static inline s32 set_character_base_level(LibCharacterRecord* record, s32 level)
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
static inline s32 set_character_level(LibCharacterRecord* record, s32 level)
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
 * @brief Decode a tactical skill state after validating the state checksum.
 * @param equipment Character equipment record.
 * @param index State index.
 * @return State, or zero for an invalid checksum.
 */
static inline s32 tactical_skill_state(const LibCharacterEquipment* equipment, s32 index)
{
    if (equipment->tactical_skill_states_checksum != tactical_skill_states_checksum(equipment->encoded_tactical_skill_states))
    {
        return 0;
    }

    return (s8)equipment->encoded_tactical_skill_states[index] ^ 0x77;
}

/**
 * @brief Store a tactical skill state after validating the state checksum.
 * @param equipment Character equipment record.
 * @param index State index.
 * @param state State to store.
 */
static inline void set_tactical_skill_state(LibCharacterEquipment* equipment, s32 index, s32 state)
{
    if (equipment->tactical_skill_states_checksum == tactical_skill_states_checksum(equipment->encoded_tactical_skill_states))
    {
        equipment->encoded_tactical_skill_states[index] = state ^ 0x77;
        equipment->tactical_skill_states_checksum = tactical_skill_states_checksum(equipment->encoded_tactical_skill_states);
    }
}

/**
 * @brief Store a battle skill index, plus one, after validating the index checksum.
 * @param equipment Character equipment record.
 * @param index Entry index, from zero through five.
 * @param skill Battle skill index, below 42.
 */
static inline void set_battle_skill_index(LibCharacterEquipment* equipment, s32 index, s32 skill)
{
    if (equipment->battle_skill_indices_checksum != battle_skill_indices_checksum(equipment->encoded_battle_skill_indices))
    {
        return;
    }

    if (index < 0 || (u32)index >= 6)
    {
        return;
    }

    skill += LIMIT_BIAS;

    if (skill >= 42 + LIMIT_BIAS)
    {
        return;
    }

    skill -= LIMIT_BIAS;
    equipment->encoded_battle_skill_indices[index] = (skill + 1) ^ 0x77;
    equipment->battle_skill_indices_checksum = battle_skill_indices_checksum(equipment->encoded_battle_skill_indices);
}

/**
 * @brief Set flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to set.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_add_flags(LibCharacterRecord* record, u32 bits);

/**
 * @brief Keep only the given flag bits after validating the flags/experience checksum.
 * @param record Character record.
 * @param bits Bits to keep.
 * @return Updated flags, or five for an invalid checksum.
 */
u32 lib_character_mask_flags(LibCharacterRecord* record, u32 bits);

/**
 * @brief Limit HP by type to 99999 or 99999999.
 * @param record Character record.
 * @param hp HP to limit.
 * @return Limited HP.
 */
s32 lib_character_limit_hp(const LibCharacterRecord* record, s32 hp);

/**
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 lib_character_limit_mp(const LibCharacterRecord* record, s32 mp);

/**
 * @brief Decode current HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current HP, or zero for an invalid checksum.
 */
u32 lib_character_get_hp(LibCharacterRecord* record);

/**
 * @brief Decode current MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current MP, or zero for an invalid checksum.
 */
u32 lib_character_get_mp(LibCharacterRecord* record);

/**
 * @brief Store HP, limited by type and to the maximum HP, and update the down flag.
 *
 * Flag bit 0 is set when HP or MP is zero and cleared once both are above it.
 * @param record Character record.
 * @param hp HP to store.
 * @return Stored HP, or zero for an invalid checksum.
 */
s32 lib_character_set_hp(LibCharacterRecord* record, s32 hp);

/**
 * @brief Store MP, limited by type and to the maximum MP, and update the down flag.
 *
 * Flag bit 0 is set when MP or HP is zero and cleared once both are above it.
 * @param record Character record.
 * @param mp MP to store.
 * @return Stored MP, or zero for an invalid checksum.
 */
s32 lib_character_set_mp(LibCharacterRecord* record, s32 mp);

s32 lib_character_set_agility(LibCharacterRecord* record, s32 agility);

s32 lib_character_set_base_agility(LibCharacterRecord* record, s32 agility);

s32 lib_character_set_base_attack(LibCharacterRecord* record, s32 attack);

s32 lib_character_set_base_critical_rate(LibCharacterRecord* record, s32 rate);

s32 lib_character_set_base_defense(LibCharacterRecord* record, s32 defense);

s32 lib_character_set_base_hit(LibCharacterRecord* record, s32 hit);

s32 lib_character_set_base_intelligence(LibCharacterRecord* record, s32 intelligence);

s32 lib_character_set_base_knockback_power(LibCharacterRecord* record, s32 power);

s32 lib_character_set_base_knockback_resistance(LibCharacterRecord* record, s32 resistance);

s32 lib_character_set_base_level(LibCharacterRecord* record, s32 level);

s32 lib_character_set_effective_attack(LibCharacterRecord* record, s32 attack);

s32 lib_character_set_effective_critical_rate(LibCharacterRecord* record, s32 rate);

s32 lib_character_set_effective_defense(LibCharacterRecord* record, s32 defense);

s32 lib_character_set_effective_hit(LibCharacterRecord* record, s32 hit);

s32 lib_character_set_effective_intelligence(LibCharacterRecord* record, s32 intelligence);

s32 lib_character_set_effective_knockback_power(LibCharacterRecord* record, s32 power);

s32 lib_character_set_effective_knockback_resistance(LibCharacterRecord* record, s32 resistance);

s32 lib_character_set_experience(LibCharacterRecord* record, s32 experience);

s32 lib_character_set_level(LibCharacterRecord* record, s32 level);

/**
 * @brief Copy a character name.
 * @param name Name buffer.
 * @param text Name.
 */
static inline void copy_character_name(char* name, const char* text)
{
    const char* source = text;
    char* destination = name;

    while ((*destination++ = *source++))
    {
    }
}

/**
 * @brief Decode the base attack after validating its checksum.
 * @param record Character record.
 * @return Base attack, or zero for an invalid checksum.
 */
static inline s32 character_base_attack(const LibCharacterRecord* record)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    return record->encoded_base_attack ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the effective attack after validating its checksum.
 * @param record Character record.
 * @return Effective attack, or zero for an invalid checksum.
 */
static inline s32 character_effective_attack(const LibCharacterRecord* record)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    return record->encoded_effective_attack ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the base intelligence after validating its checksum.
 * @param record Character record.
 * @return Base intelligence, or zero for an invalid checksum.
 */
static inline s32 character_base_intelligence(const LibCharacterRecord* record)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    return record->encoded_base_intelligence ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the effective intelligence after validating its checksum.
 * @param record Character record.
 * @return Effective intelligence, or zero for an invalid checksum.
 */
static inline s32 character_effective_intelligence(const LibCharacterRecord* record)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    return record->encoded_effective_intelligence ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the base hit after validating its checksum.
 * @param record Character record.
 * @return Base hit, or zero for an invalid checksum.
 */
static inline s32 character_base_hit(const LibCharacterRecord* record)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    return record->encoded_base_hit ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the effective hit after validating its checksum.
 * @param record Character record.
 * @return Effective hit, or zero for an invalid checksum.
 */
static inline s32 character_effective_hit(const LibCharacterRecord* record)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    return record->encoded_effective_hit ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the base defense after validating its checksum.
 * @param record Character record.
 * @return Base defense, or zero for an invalid checksum.
 */
static inline s32 character_base_defense(const LibCharacterRecord* record)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    return record->encoded_base_defense ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the effective defense after validating its checksum.
 * @param record Character record.
 * @return Effective defense, or zero for an invalid checksum.
 */
static inline s32 character_effective_defense(const LibCharacterRecord* record)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    return record->encoded_effective_defense ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the base agility after validating its checksum.
 * @param record Character record.
 * @return Base agility, or zero for an invalid checksum.
 */
static inline s32 character_base_agility(const LibCharacterRecord* record)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    return record->encoded_base_agility ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode HP after validating its checksum.
 * @param record Character record.
 * @return HP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 character_hp(LibCharacterRecord* record)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_hp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode MP after validating its checksum.
 * @param record Character record.
 * @return MP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 character_mp(LibCharacterRecord* record)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_mp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store HP through the out-of-line limit and flag functions.
 * @param record Character record.
 * @param hp HP to store.
 * @return Stored HP, or zero for an invalid checksum.
 */
static inline s32 lower_hp(LibCharacterRecord* record, s32 hp)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return 0;
    }

    hp = lib_character_limit_hp(record, hp);

    if (hp > decoded_max_hp(record))
    {
        hp = decoded_max_hp(record);
    }

    if (hp == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (hp != 0 && (record->encoded_mp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_hp = hp ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
    return hp;
}

/**
 * @brief Store MP through the out-of-line limit and flag functions.
 * @param record Character record.
 * @param mp MP to store.
 * @return Stored MP, or zero for an invalid checksum.
 */
static inline s32 lower_mp(LibCharacterRecord* record, s32 mp)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return 0;
    }

    mp = lib_character_limit_mp(record, mp);

    if (mp > decoded_max_mp(record))
    {
        mp = decoded_max_mp(record);
    }

    if (mp == 0)
    {
        lib_character_add_flags(record, 1);
    }

    if (mp != 0 && (record->encoded_hp ^ LIB_CHARACTER_XOR_WORD) != 0)
    {
        lib_character_mask_flags(record, ~1);
    }

    record->encoded_mp = mp ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
    return mp;
}

/**
 * @brief Decode the base HP after validating the HP checksum.
 * @param record Character record.
 * @return Base HP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 character_base_hp(LibCharacterRecord* record)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_base_hp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the base MP after validating the MP checksum.
 * @param record Character record.
 * @return Base MP, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 character_base_mp(LibCharacterRecord* record)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_base_mp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Store the maximum HP through the out-of-line helpers, lowering the HP to it.
 * @param record Character record.
 * @param max_hp Maximum HP.
 */
static inline void raise_max_hp(LibCharacterRecord* record, s32 max_hp)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    max_hp = lib_character_limit_hp(record, max_hp);

    if (max_hp < 0)
    {
        max_hp = 0;
    }

    record->encoded_max_hp = max_hp ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));

    if (max_hp < (s32)lib_character_get_hp(record))
    {
        lib_character_set_hp(record, max_hp);
    }
}

/**
 * @brief Store the base HP through the out-of-line helpers.
 * @param record Character record.
 * @param base_hp Base HP.
 */
static inline void raise_base_hp(LibCharacterRecord* record, s32 base_hp)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    base_hp = lib_character_limit_hp(record, base_hp);

    if (base_hp < 0)
    {
        base_hp = 0;
    }

    record->encoded_base_hp = base_hp ^ LIB_CHARACTER_XOR_WORD;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
}

/**
 * @brief Store the maximum MP through the out-of-line helpers, lowering the MP to it.
 * @param record Character record.
 * @param max_mp Maximum MP.
 */
static inline void raise_max_mp(LibCharacterRecord* record, s32 max_mp)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    max_mp = lib_character_limit_mp(record, max_mp);
    record->encoded_max_mp = max_mp ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));

    if (max_mp < (s32)lib_character_get_mp(record))
    {
        lib_character_set_mp(record, max_mp);
    }
}

/**
 * @brief Store the base MP through the out-of-line helpers.
 * @param record Character record.
 * @param base_mp Base MP.
 */
static inline void raise_base_mp(LibCharacterRecord* record, s32 base_mp)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        lib_character_add_flags(record, 1);
        return;
    }

    base_mp = lib_character_limit_mp(record, base_mp);
    record->encoded_base_mp = base_mp ^ LIB_CHARACTER_XOR_WORD;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
}

/**
 * @brief Store the base attack, limited by type, after validating its checksum.
 * @param record Character record.
 * @param value Base attack.
 */
static inline void raise_base_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = limit_by_type(record, value, 9999, 99999);
        record->encoded_base_attack = value ^ LIB_CHARACTER_XOR_WORD;
        record->attack_checksum = (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack)));
    }
}

/**
 * @brief Store the base defense, limited by type, after validating its checksum.
 * @param record Character record.
 * @param value Base defense.
 */
static inline void raise_base_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = limit_by_type_above(record, value, 9999, 9999, 99999, 99999);
        record->encoded_base_defense = value ^ LIB_CHARACTER_XOR_WORD;
        record->defense_checksum = (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense)));
    }
}

/**
 * @brief Store the base agility, limited by type, after validating its checksum.
 * @param record Character record.
 * @param value Base agility.
 */
static inline void raise_base_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_agility = value ^ LIB_CHARACTER_XOR_WORD;
        record->agility_checksum = (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility)));
    }
}

/**
 * @brief Store the base hit, limited by type, after validating its checksum.
 * @param record Character record.
 * @param value Base hit.
 */
static inline void raise_base_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = limit_by_type(record, value, 9999, 9999);
        record->encoded_base_hit = value ^ LIB_CHARACTER_XOR_WORD;
        record->hit_checksum = (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit)));
    }
}

/**
 * @brief Store the base knockback power, limited to zero through 255, after validating its checksum.
 * @param record Character record.
 * @param power Base knockback power.
 */
static inline void store_base_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum == (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
    {
        power = limit_by_type(record, power, 255, 255);
        record->encoded_base_knockback_power = power ^ 0x7E93;
        record->knockback_power_checksum = (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power)));
    }
}

/**
 * @brief Store the base knockback resistance, limited to zero through 255, after validating its checksum.
 * @param record Character record.
 * @param resistance Base knockback resistance.
 */
static inline void store_base_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum == (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
    {
        resistance = limit_by_type(record, resistance, 255, 255);
        record->encoded_base_knockback_resistance = resistance ^ 0x7E93;
        record->knockback_resistance_checksum = (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance)));
    }
}

/**
 * @brief Store the anti-attack aura mask; it has no checksum.
 * @param equipment Character equipment record.
 * @param mask Aura mask.
 */
static inline void store_aura_mask(LibCharacterEquipment* equipment, s32 mask)
{
    equipment->encoded_anti_attack_aura_mask = (u8)mask ^ 0x77;
}

/**
 * @brief Store the character flags after validating the flags and experience checksum.
 * @param record Character record.
 * @param flags Flags.
 */
static inline void store_character_flags(LibCharacterRecord* record, s32 flags)
{
    if (record->flags_experience_checksum == (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        record->encoded_flags = flags ^ LIB_CHARACTER_XOR_WORD;
        record->flags_experience_checksum = flags_experience_checksum(record);
    }
}

/**
 * @brief Store the fury value at 0x28, limited like fury and scaled by 16.
 * @param record Character record.
 * @param value Value.
 */
static inline void store_character_unk28(LibCharacterRecord* record, float value)
{
    value = clamp_fury(value);
    record->unk28 = 16.0f * value;
}

/**
 * @brief Store the maximum fury, limited and scaled by 16, lowering the current fury to it.
 * @param record Character record.
 * @param max_fury Maximum fury.
 */
static inline void store_character_max_fury(LibCharacterRecord* record, float max_fury)
{
    max_fury = clamp_fury(max_fury);
    record->scaled_max_fury = 16.0f * max_fury;

    if (!(character_fury(record) <= max_fury))
    {
        set_character_fury(record, max_fury);
    }
}

#endif
