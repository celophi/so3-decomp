#include "include_asm.h"
#include "overlays/3253-00/text_001E2B40.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"

struct BattleField70
{
    u8 pad[0x70];
    u32 unk70;
};

struct BattleFieldD68
{
    u8 pad[0xD68];
    u32 unkD68;
};

struct BattleHalfwordPair
{
    s16 unk0;
    s16 unk2;
};

struct BattleVectorSlot50
{
    u8 pad[0x20];
    unsigned __int128 slot;
    u8 pad30[0x20];
    u8 ready;
};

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
    u32 unk3C;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5C;
    u32 unk60;
    u8 pad64[0x30];
    u32 unk94;
    u32 unk98;
    u32 unk9C;
    u32 unkA0;
    u8 padA4[4];
    u32 unkA8;
};

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E2B40);

s32 func_001E2B80(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E2B90);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E2BC0);

void func_001E2C40(void* object)
{
}

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E2C50);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E2C70);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E2D10);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E2F80);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E3050);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E30E0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E3140);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E3190);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E3210);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E3280);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E4910);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E4C80);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E4E00);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E5B80);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E5C10);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E5C80);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E5CE0);

void func_001E5D40(BattleField70* object, u32 value)
{
    object->unk70 = value;
}

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E5D50);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E61A0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E6A30);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E6A70);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E6CC0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E6D10);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E6EC0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E6F10);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E72D0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E76E0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E7950);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E7E20);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E84B0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", __dt__15LibListReceiverFv);

void func_001E85A0(BattleVectorSlot50* object, const unsigned __int128* value)
{
    object->ready = 1;
    object->slot = *value;
}

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E85C0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E8800);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E88D0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E8A00);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E8BF0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E8DE0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E95B0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E96A0);

/**
 * @brief Store the base critical rate, limited to zero through 255.
 * @param record Character record.
 * @param rate Base critical rate.
 * @return Stored base rate, or zero for an invalid checksum.
 */
s32 lib_character_set_base_critical_rate(LibCharacterRecord* record, s32 rate)
{
    if (record->critical_rate_checksum != (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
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
    if (record->critical_rate_checksum != (record->checksum_salt ^ (record->encoded_critical_rate ^ (record->encoded_base_critical_rate + record->encoded_effective_critical_rate))))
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

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", lib_character_set_effective_knockback_resistance);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001E9FB0);

/**
 * @brief Store the base knockback resistance, limited by type to 255.
 * @param record Character record.
 * @param resistance Base knockback resistance.
 * @return Stored base resistance, or zero for an invalid checksum.
 */
s32 lib_character_set_base_knockback_resistance(LibCharacterRecord* record, s32 resistance)
{
    if (record->knockback_resistance_checksum != (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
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
    if (record->knockback_resistance_checksum != (record->checksum_salt ^ (record->encoded_knockback_resistance ^ (record->encoded_base_knockback_resistance + record->encoded_effective_knockback_resistance))))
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

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", lib_character_set_effective_knockback_power);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001EA370);

/**
 * @brief Store the base knockback power, limited by type to 255.
 * @param record Character record.
 * @param power Base knockback power.
 * @return Stored base power, or zero for an invalid checksum.
 */
s32 lib_character_set_base_knockback_power(LibCharacterRecord* record, s32 power)
{
    if (record->knockback_power_checksum != (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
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
    if (record->knockback_power_checksum != (record->checksum_salt ^ (record->encoded_knockback_power ^ (record->encoded_base_knockback_power + record->encoded_effective_knockback_power))))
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

s32 lib_character_get_effective_agility(const void* object)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)object;
    u32 check = state->unkA8 ^ (state->unk54 ^ (state->unk4C + state->unk50));

    if (state->unk9C != check)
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

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", lib_character_set_effective_defense);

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
 * @brief Store the value at offset 0x28, limited to zero through one hundred.
 * @param value Displayed value.
 * @return Stored value.
 */
float LibCharacterRecord::func_00406AB0(float value)
{
    value = clamp_fury(value);
    unk28 = 16.0f * value;
    return value;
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
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 func_001EC750(const LibCharacterRecord* record, s32 mp)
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
 * @brief Store the flags after validating the flags/experience checksum.
 * @param record Character record.
 * @param flags Flags to store.
 * @return Stored flags, or five for an invalid checksum.
 */
s32 func_001ECBE0(LibCharacterRecord* record, s32 flags)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    record->encoded_flags = flags ^ LIB_CHARACTER_XOR_WORD;
    record->flags_experience_checksum = flags_experience_checksum(record);
    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

s16 func_001ECC50(BattleHalfwordPair* object, s16 value)
{
    object->unk2 = value;
    return object->unk2;
}

s16 func_001ECC60(BattleHalfwordPair* object, s16 value)
{
    object->unk0 = value;
    return object->unk0;
}

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001ECC70);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001ECE60);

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
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_001EED80(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

s32 func_001EEDF0(const void* object)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)object;
    u32 check = state->unkA8 ^ (state->unk60 ^ (state->unk58 + state->unk5C));

    if (state->unkA0 != check)
    {
        return 0;
    }

    return state->unk60 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_001EEE30(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

s32 func_001EEEA0(const void* object)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)object;
    u32 check = state->unkA8 ^ (state->unk48 ^ (state->unk40 + state->unk44));

    if (state->unk98 != check)
    {
        return 0;
    }

    return state->unk48 ^ LIB_CHARACTER_XOR_WORD;
}

s32 func_001EEEE0(const void* object)
{
    const BattleCheckedWordState* state = (const BattleCheckedWordState*)object;
    u32 check = state->unkA8 ^ (state->unk3C ^ (state->unk34 + state->unk38));

    if (state->unk94 != check)
    {
        return 0;
    }

    return state->unk3C ^ LIB_CHARACTER_XOR_WORD;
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

/** Validate the checksum for the record fields beginning at 0x70. */
s32 func_001EEFA0(const void* object)
{
    const BattleChecksumState* state = static_cast<const BattleChecksumState*>(object);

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

/** Validate the checksum for the record fields beginning at 0x7C. */
s32 func_001EF120(const void* object)
{
    const BattleChecksumState* state = static_cast<const BattleChecksumState*>(object);

    if (state->checksumAC != (state->checksumA8 ^ (state->unk80 ^ (state->unk7C + state->unk7E))))
    {
        return 0;
    }

    return state->unk80 ^ 0x7E93;
}

/**
 * @brief Limit luck to zero through 255.
 * @param luck Luck to limit.
 * @return Limited luck.
 */
s32 LibCharacterEquipment::lib_equipment_limit_luck(s32 luck) const
{
    return limit_value(luck, 0, 255);
}

/** Validate the checksum for the record fields beginning at 0x76. */
s32 func_001EF190(const void* object)
{
    const BattleChecksumState* state = static_cast<const BattleChecksumState*>(object);

    if (state->checksumB0 != (state->checksumA8 ^ (state->unk7A ^ (state->unk76 + state->unk78))))
    {
        return 0;
    }

    return state->unk7A ^ 0x7E93;
}

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001EF1D0);

u32 func_001F02B0(const BattleFieldD68* object)
{
    return object->unkD68;
}

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001F02C0);

s32 func_001F07E0(void* object)
{
    return 0;
}

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001F07F0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001F0960);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001F10C0);

void func_001F13B0(void* object)
{
}

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001F13C0);

INCLUDE_ASM("build/overlays/3253-00/asm/nonmatchings/text_001E2B40", func_001F2390);
