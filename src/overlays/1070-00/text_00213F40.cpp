#include "include_asm.h"
#include "clamp.h"
#include "overlays/1070-00/text_00202FB0.h"
#include "overlays/1070-00/text_00213F40.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/character.h"
#include "overlays/1067-00/resource_loader_list.h"
#include "overlays/1067-00/grid_effect.h"
#include "overlays/1067-00/map_shapes.h"
#include "overlays/1067-00/shadow_object.h"
#include "overlays/1067-00/target_shapes.h"
#include "overlays/lib/heap_probe.h"

extern void* __vt__16FieldClass16AB70;
extern u8 D_16CF78[];
extern u8 D_16D0B0[];
extern u8 D_16D0A0[];

void func_43AC40(void* object);

void func_459DB0(void* object);

void func_459960(void* object);

void func_4781A0(void* object);

void func_0027D300(void* object, u32 value, u8 old_flags);

extern void* D_001B6620;
extern u8 D_17B8A0[];

void func_121E80(void* owner, void* object);

/** Partial callback interface with a virtual method at offset 0x54. */
class FieldCallbackDispatch54
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void slot34();

    virtual void slot38();

    virtual void slot3c();

    virtual void slot40();

    virtual void slot44();

    virtual void slot48();

    virtual void slot4c();

    virtual void slot50();

    virtual void callback();
};

/** Partial callback interface with a method at vtable offset 0x10. */
class FieldCallbackDispatch10
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void callback();
};

/** Partial callback interface with a three-output method at offset 0x34. */
class FieldCallbackOutputs34
{
public:
    virtual void slot08();

    virtual void slot0c();

    virtual void slot10();

    virtual void slot14();

    virtual void slot18();

    virtual void slot1c();

    virtual void slot20();

    virtual void slot24();

    virtual void slot28();

    virtual void slot2c();

    virtual void slot30();

    virtual void callback(float value, u32* first, u32* second, u32* third);
};

/** Partial receiver with a float at 0x78 and a word at 0x0C. */
struct FieldFloatWordState78
{
    u8 unk00[0x0C];
    u32 unk0c;
    u8 unk10[0x68];
    float unk78;
};

/** Partial receiver initialized by func_00215CC0. */
struct FieldInitializedState3C
{
    void* vtable;
    u8 unk04[0x38];
    u8 unk3c;
};

typedef struct PackedModePair
{
    u8 lowMode : 4;
    u8 highMode : 4;
    u8 hasModeFour : 1;
    u8 unk01_1_7 : 7;
} PackedModePair;

typedef struct PackedModesOwner
{
    u8 unk00[0x2A];
    PackedModePair at2a;
} PackedModesOwner;

/**
 * @brief Checksum a byte array.
 * @param object Unused receiver.
 * @param data Bytes to checksum.
 * @param count Number of bytes.
 * @return Checksum.
 */
u32 func_00213F40(void* object, const u8* data, s32 count)
{
    u32 checksum = 0x8D3C43F9;
    s32 i;

    for (i = 0; i < count; i++)
    {
        checksum ^= *data++;
        checksum = checksum * 2 + 0x31;
    }

    return checksum;
}

/**
 * @brief Store stamina, limited to zero through 9999 and the effective stamina.
 * @param equipment Character equipment record.
 * @param stamina Stamina to store.
 * @return Stored stamina, or zero for an invalid checksum.
 */
s32 lib_equipment_set_stamina(LibCharacterEquipment* equipment, s32 stamina)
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

s32 func_002140E0(const FieldCheckedState00* object)
{
    s32 check = object->unk10c ^ (object->unk0a ^ (object->unk06 + object->unk08));

    if (object->unkec != check)
    {
        return 0;
    }

    return object->unk0a ^ 0x7E93;
}

s32 lib_equipment_limit_stamina(FieldCheckedState00* object, s32 value)
{
    value += 32113;
    value = clamp(value, 32113, 42112);
    value -= 32113;
    return value;
}

/**
 * @brief Store luck, limited to zero through 255 and the effective luck.
 * @param equipment Character equipment record.
 * @param luck Luck to store.
 * @return Stored luck, or zero for an invalid checksum.
 */
s32 lib_equipment_set_luck(LibCharacterEquipment* equipment, s32 luck)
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

s32 func_00214200(const FieldCheckedState00* object)
{
    s32 check = object->unk10c ^ (object->unk04 ^ (object->unk00 + object->unk02));

    if (object->unke8 != check)
    {
        return 0;
    }

    return object->unk04 ^ 0x7E93;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00214240);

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

s32 func_00214320(const FieldCheckedState7C* object)
{
    s32 check = object->unka8 ^ (object->unk80 ^ (object->unk7c + object->unk7e));

    if (object->unkac != check)
    {
        return 0;
    }

    return object->unk80 ^ 0x7E93;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00214360);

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

s32 lib_character_get_intelligence(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk60 ^ (object->unk58 + object->unk5c));

    if (object->unka0 != check)
    {
        return 0;
    }

    return object->unk6c ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_002144E0(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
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

s32 func_00214650(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk60 ^ (object->unk58 + object->unk5c));

    if (object->unka0 != check)
    {
        return 0;
    }

    return object->unk60 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_00214690(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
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

s32 lib_character_get_effective_agility(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk54 ^ (object->unk4c + object->unk50));

    if (object->unk9c != check)
    {
        return 0;
    }

    return object->unk50 ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
s32 func_00214910(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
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

s32 func_00214AA0(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk48 ^ (object->unk40 + object->unk44));

    if (object->unk98 != check)
    {
        return 0;
    }

    return object->unk48 ^ LIB_CHARACTER_XOR_WORD;
}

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

s32 func_00214C70(const FieldCheckedState7C* object)
{
    u32 check = object->unka8 ^ (object->unk3c ^ (object->unk34 + object->unk38));

    if (object->unk94 != check)
    {
        return 0;
    }

    return object->unk3c ^ LIB_CHARACTER_XOR_WORD;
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
 * @brief Store fury, limited to zero through the maximum.
 * @param fury Displayed fury.
 * @return Stored fury.
 */
float LibCharacterRecord::lib_character_set_fury(float fury)
{
    return set_character_fury(this, fury);
}

float func_00214DA0(const FieldFloatState30* object)
{
    return 0.0625f * object->unk30;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00214DC0);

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
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 func_002150D0(const LibCharacterRecord* record, s32 mp)
{
    return limit_by_type(record, mp, 99999, 99999999);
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
 * @brief Limit MP by type to 99999 or 99999999.
 * @param record Character record.
 * @param mp MP to limit.
 * @return Limited MP.
 */
s32 func_002154A0(const LibCharacterRecord* record, s32 mp)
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002155A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002155D0);

void func_002156B0(void* object)
{
    func_43AC40((u8*)object + 0x20);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002156D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002157E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00215840);

/** Initialize the receiver's table pointer and state byte after its helper. */
void* func_00215CC0(void* object)
{
    FieldInitializedState3C* state = (FieldInitializedState3C*)object;
    func_4781A0(object);
    state->vtable = D_17B8A0;
    state->unk3c = 13;
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00215D00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00215DE0);

void func_00215EB0(void* object)
{
}

s32 func_00215EC0(void* object)
{
    return 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00215ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00215EE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00215EF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00215F00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00215F10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00215F20);

s32 func_00215FE0(void* object)
{
    return 3;
}

void func_00215FF0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216020);

void func_00216090(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002160A0);

void func_00216100(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216110);

void func_00216180(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216190);

void func_002161F0(FieldFlagAt1C* object)
{
    object->unk1c_0 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002162A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002162B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002166F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216820);

void func_00216870(void* object)
{
}

void func_00216880(void* object)
{
}

s32 func_00216890(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002168A0);

s32 func_00216910(void* object)
{
    return 300;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216920);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002169B0);

void func_00216A20(void* object)
{
    func_459DB0((u8*)object + 0x5A4);
    func_459960(object);
}

void func_00216A50(FieldFlagMirrorAt20* object)
{
    object->unk20_2 = 0;
    object->unk20_0 = object->unk20_1;
}

void FieldEffect::clear_cells()
{
    if (particle_grid != 0)
    {
        particle_grid->get_live_cells()->clear();
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216B90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216BD0);

s32 func_00216C30(void* object)
{
    return -1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216C40);

void func_00216CA0(void* object)
{
}

void func_00216CB0(void* object)
{
}

void* func_00216CC0(void* receiver)
{
    *(void**)receiver = &__vt__16FieldClass16AB70;
    *(void**)receiver = D_16CF78;
    *(void**)receiver = D_16D0B0;
    *(void**)receiver = D_16D0A0;
    return receiver;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216D00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216D70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216DF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", __dt__24FieldTransformAttachmentFv);

void func_00216F00(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/** @brief Update both matrices from the attached transform. */
void FieldTransformAttachment::update()
{
    if (!shape_transform)
    {
        return;
    }

    LibTransform* transform = static_cast<LibTransform*>(animated_transform);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value parent = *lib_get_parent_matrix(transform);
    LibMatrix44Value local;
    vu0_start_microprogram_2d0_vf1_vf4(&previous_matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&local);
    motion_matrix.set(parent);
    motion_matrix = lib_multiply_matrices(motion_matrix, local);
    previous_matrix.set(parent);
}

/**
 * @brief Test a shape descriptor while its record range is inactive.
 * @param other Other descriptor passed to the shape test.
 * @return Low byte of the shape-test result.
 */
s32 FieldShapeNode::test_node(FieldShapeDescriptor* other)
{
    FieldShapeRecord* records = shape_data->records;
    FieldShapeRecord* record = &records[record_index];

    for (;;)
    {
        record->info.every_third_frame = 0;

        if (record->info.is_last)
        {
            break;
        }

        ++record;
    }

    s32 result = shapes_touch(descriptor, other) & 0xFF;
    record = &records[record_index];

    for (;;)
    {
        record->info.every_third_frame = 1;

        if (record->info.is_last)
        {
            break;
        }

        ++record;
    }

    return result;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00217190);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002171F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00217350);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002175E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002178A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", __dt__15FieldShapeEntryFv);

s32 func_002179B0(const FieldKeyList18* object, s32 key)
{
    const FieldKeyNode6E* node = &object->sentinel;

    for (;;)
    {
        node = node->next;

        if (&object->sentinel == node)
        {
            break;
        }

        if (node->key6e == (u16)key)
        {
            return 1;
        }
    }

    return 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00217A00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00217AE0);

void* func_00217CC0(void* object)
{
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00217CD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00217E80);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00217FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218150);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002186E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218880);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218910);

void func_00218AE0(FieldWordTriplet14* object, u32 value18, u32 value14, u32 value1c)
{
    object->unk14 = value14;
    object->unk18 = value18;
    object->unk1c = value1c;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218AF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218D30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218DB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218EC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218F30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218FC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219050);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002190E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219140);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219200);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002192A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219340);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002193E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219550);

struct FieldFlagAt69F
{
    u8 pad00[0x69F];
    u8 unk69f_0 : 1;
    u8 unk69f_1 : 1;
    u8 unk69f_2 : 1;
    u8 unk69f_3 : 5;
};

/**
 * @brief Set bit 2 at receiver offset 0x69F, then pass the old byte to the helper.
 * @param object Receiver whose flag byte is updated.
 * @param value Second value forwarded to the helper.
 */
void func_00219560(FieldFlagAt69F* object, u32 value)
{
    u8 old_flags = *(u8*)((u8*)object + 0x69F);
    object->unk69f_2 = 1;
    func_0027D300(object, value, old_flags);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", __dt__15FieldEnemyActorFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219630);

void func_00219670(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219680);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002196E0);

struct FieldVectorState19810
{
    u8 pad00[0x20];
    unsigned __int128 value20;
    u8 pad30[0x620];
    unsigned __int128 value650;
    u8 pad660[0x20];
    float value680;
    u8 pad684[4];
    float value688;
    float value68C;
};

struct FieldFloatState50
{
    u8 pad00[0x50];
    float value50;
};

void func_00219810(void* object, float x, float y, float z)
{
    FieldVectorState19810* state = (FieldVectorState19810*)object;
    state->value650 = state->value20;
    state->value680 = x;
    state->value688 = y;
    state->value68C = z;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219830);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219940);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A2D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A3D0);

void* func_0021A460(void* object)
{
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A590);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A630);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A6B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A760);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A7F0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", __dt__23FieldResourceLoaderListFv);

/**
 * @brief Invoke the receiver's callback at vtable offset 0x54.
 * @param object Receiver with the callback dispatch table at offset zero.
 */
void func_0021A930(void* object)
{
    ((FieldCallbackDispatch54*)object)->callback();
}

s32 func_0021A960(void* object)
{
    return 12;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", release_buffer__20FieldResourceRequestFv);

/**
 * @brief Poll every registered loader with the selected load kind to release its buffers.
 * @param owner Resource-loader list to traverse.
 * @param load_kind Load kind's low byte, or -1 to include every loader.
 */
void func_0021A9D0(FieldResourceLoaderList* owner, s16 load_kind)
{
    FieldResourceLoadTask* loader = reinterpret_cast<FieldResourceLoadTask*>(&owner->sentinel);

    for (;;)
    {
        loader = static_cast<FieldResourceLoadTask*>(loader->next);

        if (static_cast<void*>(&owner->sentinel) == loader)
        {
            break;
        }

        if (load_kind == -1 || static_cast<u8>(load_kind) == loader->get_load_kind())
        {
            loader->poll_request_release();
        }
    }
}

/**
 * @brief Request removal of registered loaders with the selected load kind.
 * @param load_kind Load kind's low byte, or -1 to include every loader.
 */
void FieldResourceLoaderList::request_loader_removal(s16 load_kind)
{
    FieldResourceLoadTask* loader;

    for (FieldResourceLoadTask* next = reinterpret_cast<FieldResourceLoadTask*>(sentinel.next);;)
    {
        loader = next;

        if (!next || static_cast<void*>(&sentinel) == next)
        {
            break;
        }

        // Removal can detach this node, so keep the following link first.
        next = static_cast<FieldResourceLoadTask*>(next->next);

        if (load_kind == -1 || static_cast<u8>(load_kind) == loader->get_load_kind())
        {
            loader->request_removal();
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021AB20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021AC50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021AD90);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021ADA0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021ADB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021AE40);

/**
 * @brief Return the word predicate when the float is nonpositive, otherwise one.
 * @param object Receiver with the word at 0x0C and float at 0x78.
 * @return The selected zero-or-one result.
 */
s32 func_0021AF10(const void* receiver)
{
    const FieldFloatWordState78* object = (const FieldFloatWordState78*)receiver;

    if (object->unk78 > 0.0f)
    {
        return 1;
    }

    return object->unk0c != 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021AF40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021AFD0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021B060);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021B130);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021B180);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021B290);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021B490);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021B940);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021BBB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021BC00);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021BFC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021C200);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021C310);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021C7B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021CA40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021CB60);

void func_0021CBD0(void* object)
{
    FieldByteFlags34* state = (FieldByteFlags34*)object;
    state->unk34_0 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021CBF0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021CCC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021CDA0);

/**
 * @brief Detach the receiver, then process it with the shared owner.
 * @param object Receiver passed to both helpers.
 */
void func_0021CDB0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021CDE0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021CEC0);

void FieldWireframeShape::transform_vertices()
{
    if (!vertices || !world_vertices || !transform)
    {
        return;
    }

    if (!group && !shape_owner)
    {
        return;
    }

    vertices_ready = 1;

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    const void* matrix = transform->get_transform_matrix();

    for (s32 index = 0; index < vertex_count; index++)
    {
        lib_transform_vector(matrix, &vertices[index], &world_vertices[index]);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021D3A0);

void* func_0021D710(void* object)
{
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021D720);

void FieldWireframeShape::setup_shape(FieldShapeDescriptor* owner, FieldShapeRecord* record, u32 color, s32 flag)
{
    enlarged = flag;
    shape_owner = owner;
    this->record = record;
    this->color = color;
    transform = shape_owner->transform;
    FieldVec4B size = *(const FieldVec4B*)record;

    if (enlarged)
    {
        size *= 1.05f;
    }

    switch (record->info.shape_type)
    {
    case 0:
    {
        FieldVec4B low(size);
        FieldVec4B high(size);
        low *= -1.0f;
        build_box(&low, &high);
        break;
    }
    case 1:
        if (enlarged)
        {
            FieldVec4B low(FieldVec4A(size.x, size.x, size.x, 1.0f));
            FieldVec4B high(low);
            low *= -1.0f;
            build_box(&low, &high);
        }
        else
        {
            build_round_shape(size.x);
        }

        break;
    }

    for (s32 i = 0; i < vertex_count; i++)
    {
        vertices[i] += this->record->centre;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", __dt__19FieldWireframeShapeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", __ct__19FieldWireframeShapeFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021E020);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", update__17FieldWireframeSetFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021E300);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021E580);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", __dt__17FieldWireframeSetFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021E750);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021E880);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021E9C0);

FieldTraversalRecord* func_0021EC30(FieldTraversalRecord* record)
{
    return record + 1;
}

s32 func_0021EC40(const FieldTraversalRecord* record)
{
    return (record->unk0a & 0x20) != 0;
}

FieldTraversalRecord* func_0021EC50(const FieldTraversalRecord* record)
{
    return record->children;
}

s16 func_0021EC60(const FieldTraversalRecord* record)
{
    return record->unk0e;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021EC70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021EE10);

/**
 * @brief Detach the receiver, then process it through the shared owner.
 * @param object Receiver to detach and process.
 */
void func_0021EEE0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

void func_0021EF10(FieldValueOwner34* object, s32 value)
{
    FieldValueState100* target = object->unk34;

    if (target != 0)
    {
        target->unk100 = value;
        target->unk40 = 1;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021EF30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002207D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00220870);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00220900);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00220A70);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221110);

s32 func_00221620(void* object)
{
    return 3;
}

/**
 * @brief Detach the receiver, then process it through the shared owner.
 * @param object Receiver to detach and process.
 */
void func_00221630(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

s32 func_00221660(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221A30);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221AC0);

/**
 * @brief Detach the receiver, then process it through the shared owner.
 * @param object Receiver to detach and process.
 */
void func_00221C30(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221C60);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221D10);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221DB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221ED0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221F60);

s32 func_00221FB0(void* object)
{
    return 4;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", __dt__18FieldObjectManagerFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222090);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222100);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222200);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222250);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222350);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002224D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222540);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222670);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222880);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002228F0);

/** Partial receiver containing the source and destination vectors. */
struct FieldVectorInitState
{
    u8 unk00[0x20];
    unsigned __int128 unk20;
    u8 unk30[0x140];
    unsigned __int128 unk170;
    u8 unk180[0x10];
    unsigned __int128 unk190;
};

/** Vector view used to initialize the destination with an identity vector. */
union FieldVectorConstant
{
    unsigned __int128 raw;
    float components[4];
};

/**
 * @brief Copy the source vector and initialize the destination vector.
 * @param object Receiver containing vectors at offsets 0x20, 0x170, and 0x190.
 */
void func_00222D20(void* object)
{
    FieldVectorInitState* state = (FieldVectorInitState*)object;
    state->unk170 = state->unk20;
    FieldVectorConstant identity;
    identity.components[0] = 0.0f;
    identity.components[1] = 0.0f;
    identity.components[2] = 0.0f;
    identity.components[3] = 1.0f;
    state->unk190 = identity.raw;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222D50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222DC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002234A0);

void func_00223580(void* unused, void* object)
{
    func_4D7EB0(object);
    ((FieldCallbackDispatch10*)object)->callback();
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002235C0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223620);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223690);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223700);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002237D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223820);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223890);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223950);

void func_002239B0(void* object)
{
}

void func_002239C0(void* object)
{
    if (object != 0)
    {
        ((FieldUnaryCallback*)object)->callback(1);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002239F0);

s32 func_00223A40(void* object)
{
    return 0;
}

s32 func_00223A50(void* object)
{
    return 0;
}

s32 func_00223A60(void* object)
{
    return 0;
}

s32 func_00223A70(void* object)
{
    return 0;
}

void func_00223A80(void* object)
{
}

void func_00223A90(void* object)
{
}

void func_00223AA0(void* object)
{
    *(u32*)((u8*)object + 0x4C) = 0;
    func_00223D70(object);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223AC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223B20);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", replace_key__18LibFloatCurveTrackFifPCvPCvPCv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223BE0);

/**
 * @brief Call the receiver's output callback with zero and one local word.
 * @param object Receiver with the output callback at vtable offset 0x34.
 */
void func_00223C40(void* object)
{
    u32 result = 0;
    ((FieldCallbackOutputs34*)object)->callback(0.0f, &result, &result, &result);
}

void func_00223C80(const void* object, float* value)
{
    const FieldFloatState50* state = (const FieldFloatState50*)object;
    *value = state->value50;
}

/** Record with an observed float at offset 4 and a 16-byte stride. */
struct FieldFloatRecord4
{
    u32 unk00;
    float value04;
    u32 unk08;
    u32 unk0c;
};

/** Receiver prefix with a record pointer at +4 and signed index at +0x20. */
struct FieldIndexedFloatState
{
    u8 pad00[4];
    const FieldFloatRecord4* records;
    u8 pad08[0x18];
    s16 index;
};

/**
 * @brief Store the indexed record's float relative to the first record.
 * @param object Receiver containing the record pointer and signed index.
 * @param result Destination for the difference when the record pointer exists.
 */
void func_00223C90(const FieldIndexedFloatState* object, float* result)
{
    const FieldFloatRecord4* records = object->records;

    if (records != 0)
    {
        *result = records[object->index - 1].value04 - records[0].value04;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223CC0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", reset_state__22LibFloatCurveTrackBaseFv);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223E00);

/** Set the low packed mode at 0x2A and record whether either mode equals four. */
void func_00223ED0(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at2a.lowMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}

/** Set the high packed mode at 0x2A and record whether either mode equals four. */
void func_00223F30(void* object, u8 mode)
{
    PackedModesOwner* receiver = static_cast<PackedModesOwner*>(object);
    receiver->at2a.highMode = mode;
    receiver->at2a.hasModeFour = receiver->at2a.lowMode == 4 || receiver->at2a.highMode == 4;
}
