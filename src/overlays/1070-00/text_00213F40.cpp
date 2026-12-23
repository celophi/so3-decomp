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
#include "overlays/lib/animation.h"
#include "overlays/lib/model.h"
#include "vu0.h"
#include "main/resident_data.h"
#include "overlays/1067-00/height_map_object.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "overlays/lib/vector_inlines.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/matrix.h"
#include "overlays/lib/matrix_vu0.h"
#include "overlays/1067-00/animation_entries.h"
#include "overlays/1067-00/field_loader.h"
#include "overlays/1067-00/rigid_body.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_transition.h"
#include "overlays/1067-00/idle_command_list.h"
#include "overlays/1067-00/transform_list.h"
#include "main/decode.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/text_widget.h"
#include "overlays/1067-00/field_frame.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "main/sound.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/enemy_actor.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_delta.h"
#include "overlays/1067-00/character_actor.h"
#include "overlays/1067-00/field_change.h"
#include "overlays/lib/grid_emitter.h"
#include "overlays/lib/renderer.h"
#include "overlays/1067-00/field_camera.h"
#include "overlays/1067-00/camera_motion.h"
#include "overlays/1067-00/follow_camera.h"
#include "overlays/1067-00/script_field_commands.h"
#include "overlays/1067-00/timed_command_list.h"
#include "overlays/1067-00/object_lists.h"
#include "overlays/1067-00/battle_resource_preloader.h"
#include "overlays/1067-00/shape_channel.h"
#include "sdk/main/libkernl_00121940.h"
#include "sdk/main/libc_guess_00137290.h"
#include "overlays/lib/tracks.h"
#include "overlays/lib/quaternion_track.h"
#include "overlays/1067-00/particle_effects.h"
#include "overlays/1067-00/context_resource_loader.h"
#include "overlays/1067-00/script_field_commands_inlines.h"
#include "overlays/1067-00/path_motion.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/lib/battle_setup.h"
#include "main/sound_set.h"
#include "overlays/1067-00/resource_requests.h"
#include "overlays/1067-00/buffer_slots.h"
#include "main/utility.h"
#include "overlays/1067-00/menu_manager.h"
#include "overlays/1067-00/menu_runtime.h"
#include "overlays/1067-00/resource_channel.h"

extern void* __vt__7LibLink;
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", __dt__16FieldScriptSoundFv);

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

/** @brief Destroy the field node and its secondary list. */
FieldControllerList::~FieldControllerList()
{
}

s32 func_00215FE0(void* object)
{
    return 3;
}

void func_00215FF0(void* object)
{
    func_4D7EB0(object);
    func_121E80(D_001B6620, object);
}

/** View of FieldControllerList as the controller ring its update pass walks. */
struct FieldControllerRing
{
    u8 unk00[0x14];
    FieldListLinks head;
};


/**
 * @brief Call set_attached_flag on every controller in a list, reading each controller's link before the call.
 * @param controllers The context's controller list.
 */
void field_controllers_set_attached_flag(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = list->head.next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldController*>(current)->set_attached_flag();
    }
}

void func_00216090(void* object)
{
}

/**
 * @brief Call clear_attached_flag on every controller in a list.
 * @param controllers The context's controller list.
 */
void field_controllers_clear_attached_flag(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldController*>(node)->clear_attached_flag();
    }
}

void func_00216100(void* object)
{
}

/**
 * @brief Call release_resources on every controller in a list, reading each controller's link before the call.
 * @param controllers The context's controller list.
 */
void field_controllers_release_resources(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = list->head.next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!current || &list->head == current)
        {
            break;
        }

        node = node->next;
        static_cast<FieldController*>(current)->release_resources();
    }
}

void func_00216180(void* object)
{
}

/**
 * @brief Call clear_state_bit on every controller in a list.
 * @param controllers The context's controller list.
 */
void field_controllers_clear_state_bit(void* controllers)
{
    FieldControllerRing* list = static_cast<FieldControllerRing*>(controllers);
    FieldListLinks* node = &list->head;

    for (;;)
    {
        node = node->next;

        if (&list->head == node)
        {
            break;
        }

        static_cast<FieldController*>(node)->clear_state_bit();
    }
}

void func_002161F0(FieldFlagAt1C* object)
{
    object->unk1c_0 = 0;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216210);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002162B0);

/**
 * @brief Evaluate the cubic curve using its neighboring stored points.
 * @param position Input position.
 * @return Curve value, or zero when fewer than two points are stored.
 */
float FieldComponentCurve::evaluate(float position)
{
    s32 count = this->count;

    if (count < 2)
    {
        return 0.0f;
    }

    s32 lower = 0;
    s32 upper = count - 1;

    while (lower < upper)
    {
        s32 middle = (s32)((float)(lower + upper) / 2.0f);

        if (points[middle].x < position)
        {
            lower = middle + 1;
        }
        else
        {
            upper = middle;
        }
    }

    if (lower > 0)
    {
        lower--;
    }

    FieldVec4B* point = &points[lower];
    float delta = position - point->x;
    float width = point[1].x - point->x;
    return point->y + delta * ((point[1].y - point->y) / width - width * (2.0f * point->z + point[1].z) +
                              delta * (3.0f * point->z + delta * (point[1].z - point->z) / width));
}

#pragma push
#pragma optimization_level 4
/**
 * @brief Append a component pair to the preallocated curve array.
 * @param first First component.
 * @param second Second component.
 * @return Index of the appended point.
 */
s32 FieldComponentCurve::add_point(float first, float second)
{
    points[count] = FieldVec4A(first, second, 0.0f, 1.0f);
    count++;
    return count - 1;
}
#pragma pop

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

void FieldEffect::release()
{
    lib_object_detach_owner(this);

    if (!released)
    {
        release_model_and_grid();
        resident_enqueue_object(g_resident_release_queues, this);
        released = 1;
    }
}

s32 func_00216910(void* object)
{
    return 300;
}

void FieldEffect::release_model_and_grid()
{
    if (image_model != 0)
    {
        lib_image_model_release(image_model);

        if (image_model != 0)
        {
            image_model->destroy();
            image_model = 0;
        }
    }

    if (particle_grid != 0 && particle_grid->borrowed == 0)
    {
        delete particle_grid;
        particle_grid = 0;
    }
}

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

void FieldEffect::set_hidden(s32 hidden)
{
    if (image_model != 0)
    {
        if (hidden)
        {
            image_model->draw_flags |= LIB_DRAW_HIDDEN;
        }
        else
        {
            image_model->draw_flags = image_model->draw_flags & ~LIB_DRAW_HIDDEN;
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216BD0);

s32 func_00216C30(void* object)
{
    return -1;
}

/** @brief Destroy the object. */
FieldParticleEffect::~FieldParticleEffect()
{
}

void func_00216CA0(void* object)
{
}

void func_00216CB0(void* object)
{
}

void* func_00216CC0(void* receiver)
{
    *(void**)receiver = &__vt__7LibLink;
    *(void**)receiver = D_16CF78;
    *(void**)receiver = D_16D0B0;
    *(void**)receiver = D_16D0A0;
    return receiver;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00216D00);

FieldGridSubElement::~FieldGridSubElement()
{
}

FieldGridBitset::~FieldGridBitset()
{
    if (!borrowed)
    {
        delete[] bits;
    }
}

/** @brief Clear the optional owner's attachment and destroy the inherited node. */
FieldTransformAttachment::~FieldTransformAttachment()
{
    if (entry)
    {
        entry->attachment = 0;
    }
}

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

#pragma push
#pragma inline_depth(5)
#pragma opt_rotateloops off
/**
 * @brief Bind shape data and find the water grid among the model's children (object kind 7).
 * @param shape Descriptor associated with the node.
 * @param data Shape data supplying the records.
 * @param index Starting record index.
 */
void FieldWaterShapeNode::bind_shape_data(FieldShapeDescriptor* shape, FieldShapeHeader* data, s32 index)
{
    shape_data = data;
    descriptor = shape;
    record_index = index;
    LibTransformOwner* transform = shape->transform;

    if (transform->type_id == 0x100)
    {
        LibModel* model = static_cast<LibModel*>(transform);
        LibListSentinel* end = &model->children.sentinel;
        LibListSentinel* node = model->children.sentinel.next;

        while (end != node)
        {
            if (static_cast<LibListObject*>(node)->object_kind == 7)
            {
                water_grid = static_cast<LibWaterGrid*>(node);
                return;
            }

            node = node->next;
        }
    }
}
#pragma pop

/**
 * @brief Squared length of a vector's xyz part.
 * @param vector Vector to measure.
 * @return The squared length.
 */
static inline float field_length_squared_xyz(const FieldVec4A& vector)
{
    FieldVec4A length_squared;
    vu0_length_squared_xyz(&vector, &length_squared);
    return length_squared.x;
}

/**
 * @brief Dot product of two vectors' xyz parts.
 * @param left First vector.
 * @param right Second vector.
 * @return The dot product.
 */
static inline float field_dot_xyz(const FieldVec4A& left, const FieldVec4A& right)
{
    FieldVec4A dot;
    vu0_dot_xyz(&dot, &left, &right);
    return dot.x;
}

/**
 * @brief Mirror a point in the node's plane.
 * @param point Point to mirror.
 * @return The mirrored point, with w = 1.
 */
FieldVec4B FieldPlaneShapeNode::mirror_point(const FieldVec4A& point) const
{
    FieldVec4B result;
    float distance = plane.w + field_dot_xyz(point, plane);
    bool front;

    if (distance > 0.0f)
    {
        front = true;
    }
    else
    {
        front = false;
    }

    distance = ee_abs(distance);
    float scale = field_length_squared_xyz(plane);

    if (front)
    {
        result.x = point.x + 2.0f * (distance * -plane.x / scale);
        result.y = point.y + 2.0f * (distance * -plane.y / scale);
        result.z = point.z + 2.0f * (distance * -plane.z / scale);
    }
    else
    {
        result.x = point.x + 2.0f * (distance * plane.x / scale);
        result.y = point.y + 2.0f * (distance * plane.y / scale);
        result.z = point.z + 2.0f * (distance * plane.z / scale);
    }

    result.w = 1.0f;
    return result;
}

/** Kinds of map shape descriptor (FieldShapeDescriptor::unk0b). */
enum
{
    SHAPE_KIND_FIRST_CAMERA = 0x40,
    SHAPE_KIND_CAMERA_END = 0x7F,
    SHAPE_KIND_MIRROR_FLOOR = 0x80,
    SHAPE_KIND_MIRROR = 0x81
};

/**
 * @brief Test whether a point stands on or inside a shape node's cylinder.
 *
 * Nodes of kind SHAPE_KIND_MIRROR_FLOOR are floors: a point within the record's radius and between the bottom and ten units above the
 * top is snapped onto the top. Other nodes test the full height, and are skipped while their parent has
 * LIB_DRAW_CULLED set, unless the parent is the current object's.
 * @param query Point to test; w is set to 1 for a floor hit, 2 for a body hit, otherwise 0.
 * @return The node's transform for a floor hit, its parent for a body hit, otherwise null.
 */
LibTransformOwner* FieldShapeNode::is_point_in_cylinder(FieldVec4B* query)
{
    query->w = 0.0f;
    LibTransformOwner* transform = descriptor->transform;

    if (transform != 0 && descriptor->record_index != -1)
    {
        if (!transform->matrix_ready)
        {
            transform->update_transform_matrix();
        }

        LibMatrix44Value matrix(*transform->get_transform_matrix());
        FieldShapeRecord* record = &shape_data->records[record_index];
        FieldVec4B center(record->centre);
        center.w = 1.0f;
        lib_transform_vector(&matrix, &center, &center);

        if (descriptor->kind == SHAPE_KIND_MIRROR_FLOOR)
        {
            float top = center.y + record->half_y;

            if (query->y <= 10.0f + top && !(query->y <= center.y - record->half_y))
            {
                center -= *query;

                if (ee_sqrt_in_place(center.x * center.x + center.z * center.z) < record->half_x)
                {
                    query->w = 1.0f;
                    query->y = top;
                    return transform;
                }
            }
        }
        else
        {
            void* active = g_field_context_ref->context->loader->current_object->transform;
            LibTransform* parent = static_cast<LibTransform*>(descriptor->transform)->parent_transform;

            if (parent != 0 && parent != active && (parent->draw_flags & LIB_DRAW_CULLED))
            {
                return 0;
            }

            // TODO: The game copies the centre and the record's extents here and never reads the copies; I think
            // whatever used them was compiled out.
            FieldVec4B point = center;
            FieldVec4B extents = *reinterpret_cast<FieldVec4B*>(record);

            if (query->y >= center.y - record->half_y && query->y <= center.y + record->half_y)
            {
                center -= *query;

                if (ee_sqrt_in_place(center.x * center.x + center.z * center.z) < record->half_x)
                {
                    query->w = 2.0f;
                    return parent;
                }
            }
        }
    }

    return 0;
}

/**
 * @brief Multiply a matrix by a column vector.
 * @param matrix Source matrix.
 * @param value Source vector.
 * @return Transformed vector.
 */
static inline FieldVec4A transform_vector(const LibMatrix44Value& matrix, const FieldVec4A& value)
{
    return lib_multiply_matrix_vector(matrix, value);
}

/**
 * @brief Bind the descriptor and compute its plane and mirror matrix.
 * @param shape Associated shape descriptor.
 * @param data Shape data supplying the record.
 * @param index Record index.
 */
void FieldPlaneShapeNode::bind_shape_data(FieldShapeDescriptor* shape, FieldShapeHeader* data, s32 index)
{
    shape_data = data;
    descriptor = shape;
    record_index = index;
    LibTransform* transform = static_cast<LibTransform*>(shape->transform);

    if (!transform->matrix_ready)
    {
        transform->update_transform_matrix();
    }

    LibMatrix44Value matrix(*transform->get_transform_matrix());
    matrix.m[2][3] = 0.0f;
    matrix.m[1][3] = 0.0f;
    matrix.m[0][3] = 0.0f;
    FieldVec4A normal = transform_vector(matrix, FieldVec4A(0.0f, -1.0f, 0.0f, 1.0f));
    plane = normal;
    FieldVec4A translation;
    translation.x = transform->base_transform.m[0][3];
    translation.y = transform->base_transform.m[1][3];
    translation.z = transform->base_transform.m[2][3];
    translation.w = 1.0f;
    plane.w = translation.x * -plane.x + translation.y * -plane.y + translation.z * -plane.z;
    FieldVec4B quaternion;
    lib_quaternion_from_direction_xz((float*)&quaternion, (const LibVector4*)&normal, 0.0f);
    matrix = lib_quaternion_to_matrix(quaternion);
    LibMatrix44Value reflection;
    memset(&reflection, 0, sizeof(reflection));
    reflection.m[0][0] = 1.0f;
    reflection.m[1][1] = 1.0f;
    reflection.m[2][2] = -1.0f;
    reflection.m[3][3] = 1.0f;
    LibMatrix44Value inverse;
    LibMatrix44Value* mirror = &reflection;
    vu0_start_microprogram_2d0_vf1_vf4(&matrix);
    vu0_wait_microprogram();
    vu0_store_vf1_vf4(&inverse);
    vu0_multiply_matrix_output_first(&inverse, mirror, &inverse);
    vu0_multiply_matrix_output_first(&mirror_matrix, &matrix, &inverse);
}

/**
 * @brief Copy the entry's name and bind its matching transform.
 * @param entry Shape entry to update.
 * @param name Source of the 17-byte name buffer.
 * @return Matching transform, or null.
 */
LibTransformOwner* bind_entry_transform(FieldShapeEntry* entry, const char* name)
{
    memcpy(entry->transform_name, name, sizeof(entry->transform_name));
    LibTransformOwner* transform =
        (LibTransformOwner*)lib_find_named_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), entry->transform_name);
    entry->shape.transform = transform;
    return transform;
}

/** @brief Detach the optional attachment and destroy the inherited list node. */
FieldShapeEntry::~FieldShapeEntry()
{
    if (attachment)
    {
        lib_object_detach_owner(attachment);
        attachment->release();
        attachment = 0;
    }
}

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

extern const char g_camera_name_format[];

/**
 * @brief Find a named camera for a shape node passing the query test.
 * @param object Shape resource and list owner.
 * @param query Position supplied to the shape predicate.
 * @return Camera entry handle, or null when no matching name is found.
 */
void* find_camera_entry(FieldMapShapeChannel* object, FieldVec4A* query)
{
    FieldObject* root = g_field_context_ref->context->loader->current_object;

    if (!root)
    {
        return 0;
    }

    if (!root->scene)
    {
        return 0;
    }

    FieldShapeResource* first = object->get_shape();
    FieldShapeResource* second = object->get_shape();
    set_shape_test_records(first, second);
    LibListNode* node = (LibListNode*)&object->camera_zone_nodes;

    for (;;)
    {
        node = node->next;

        if (!node || (LibListNode*)&object->camera_zone_nodes == node)
        {
            break;
        }

        FieldShapeNode* shape = (FieldShapeNode*)node;
        FieldShapeRecord* records = shape->shape_data->records;
        s32 index = shape->descriptor->record_index;

        for (;;)
        {
            FieldShapeRecord& record = records[index];
            record.info.every_third_frame = 0;

            if (record.info.is_last)
            {
                break;
            }

            ++index;
        }

        u8 found = shape_hits_point(shape->descriptor, reinterpret_cast<const LibVector4*>(query));
        FieldShapeRecord* restore_records = shape->shape_data->records;
        s32 restore_index = shape->descriptor->record_index;

        for (;;)
        {
            FieldShapeRecord& record = restore_records[restore_index];
            record.info.every_third_frame = 1;

            if (record.info.is_last)
            {
                break;
            }

            ++restore_index;
        }

        void* result;

        if (!found)
        {
            result = 0;
        }
        else
        {
            char name[32];
            sprintf(name, g_camera_name_format, (u8)(shape->descriptor->kind - (SHAPE_KIND_FIRST_CAMERA - 1)));
            result = lib_find_camera_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), name);
        }

        if (result)
        {
            return result;
        }
    }

    return 0;
}

void* func_00217CC0(void* object)
{
    return object;
}

/**
 * @brief Test transform attachments against another shape resource.
 * @param object Attachment list and resource owner.
 * @param other Resource supplying the other shape descriptor.
 * @param point Point transformed in place when an attachment passes the test.
 * @return One when a test passes, otherwise zero.
 */
u8 test_transform_attachments(FieldMapShapeChannel* object, FieldShapeResource* other,
    FieldVec4A* point)
{
    set_shape_test_records(object->get_shape(), other);
    FieldShapeAttributeResource resource;
    LibListNode* node = (LibListNode*)&object->attachments;
    FieldShapeResource storage;
    bool prepared = false;

    for (;;)
    {
        node = node->next;

        if (node == 0 || (LibListNode*)&object->attachments == node)
        {
            break;
        }

        FieldTransformAttachment* attachment = (FieldTransformAttachment*)node;
        FieldShapeEntry* entry = attachment->entry;

        if (entry)
        {
            if (!prepared)
            {
                resource.tag = LIB_SHAPE_ATTRIBUTE_MAGIC;
                bind_shape_resource(&storage, &resource);
                prepared = true;
            }

            resource.data.prefix.records = &entry->record;
            g_shape_test_records = ((FieldShapeHeader*)storage.data)->records;
        }
        else
        {
            g_shape_test_records = ((FieldShapeHeader*)object->get_shape()->data)->records;
        }

        u8 passed = shapes_touch(attachment->descriptor,
            (FieldShapeDescriptor*)((FieldShapeAttributes*)other->data + 1));

        if (!passed)
        {
            continue;
        }

        lib_transform_vector(&attachment->motion_matrix, point, point);
        return 1;
    }

    return 0;
}

/**
 * @brief Test the shape entries using a temporary borrowed attribute resource.
 * @param query Input passed to the Lib shape predicate.
 * @return One when a shape passes the predicate, otherwise zero.
 */
s32 FieldMapShapeChannel::test_with_borrowed_attributes(void* query)
{
    if (node_count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = LIB_SHAPE_ATTRIBUTE_MAGIC;
        FieldShapeResource storage;
        bind_shape_resource(&storage, &resource);
        FieldShapeEntry* node = reinterpret_cast<FieldShapeEntry*>(&this->FieldUpdateList::sentinel);

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (node == 0 || reinterpret_cast<FieldShapeEntry*>(&this->FieldUpdateList::sentinel) == node)
            {
                break;
            }

            resource.data.prefix.records = &node->record;
            g_shape_test_records = ((FieldShapeHeader*)storage.data)->records;
            u8 result = shape_hits_ray(&node->shape, static_cast<const LibVector4*>(query));

            if (!result)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

/**
 * @brief Test the main shape and attached shapes against a vector pair.
 * @param query Two contiguous vectors passed to the Lib shape predicate.
 * @return One when a shape passes the predicate, otherwise zero.
 */
s32 FieldShapeChannel::test_vectors(FieldVec4B* query)
{
    if (data == 0)
    {
        return 0;
    }

    u8 initial_result = collision_hits_segment(get_shape(), query, &query[1]);

    if (initial_result)
    {
        return 1;
    }

    FieldMapShapeChannel* list = static_cast<FieldMapShapeChannel*>(this);

    if (list->node_count)
    {
        FieldShapeAttributeResource resource;
        resource.tag = LIB_SHAPE_ATTRIBUTE_MAGIC;
        FieldShapeResource storage;
        bind_shape_resource(&storage, &resource);
        FieldShapeEntry* node = reinterpret_cast<FieldShapeEntry*>(&list->FieldUpdateList::sentinel);

        for (;;)
        {
            node = static_cast<FieldShapeEntry*>(node->next);

            if (node == 0 || reinterpret_cast<FieldShapeEntry*>(&list->FieldUpdateList::sentinel) == node)
            {
                break;
            }

            resource.data.prefix.records = &node->record;
            set_shape_test_records(&storage, &storage);
            u8 result = shape_hits_segment(&node->shape, reinterpret_cast<const LibVector4*>(query),
                                      reinterpret_cast<const LibVector4*>(&query[1]));

            if (!result)
            {
                continue;
            }

            return 1;
        }
    }

    return 0;
}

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

/**
 * @brief Create the mirror, camera zone and kind-1 nodes, and the attachments for animated descriptors.
 * @param context Optional context supplying the animation manager.
 */
void FieldMapShapeChannel::create_shape_nodes_with_animation(FieldMapAnimationList* context)
{
    if (this->FieldShapeResource::data)
    {
        create_shape_nodes((FieldShapeDescriptor*)((FieldShapeAttributes*)this->FieldShapeResource::data + 1));
        create_range_nodes((FieldShapeDescriptor*)((FieldShapeAttributes*)this->FieldShapeResource::data + 1));
        create_water_nodes(this, (FieldShapeDescriptor*)((FieldShapeAttributes*)this->FieldShapeResource::data + 1));

        if (context)
        {
            add_animated_attachments(this, context->animation, (FieldShapeDescriptor*)((FieldShapeAttributes*)this->FieldShapeResource::data + 1));
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00218DB0);

/**
 * @brief Refresh the named transforms of the receiver's attached shape entries.
 */
void FieldMapShapeChannel::refresh_named_transforms()
{
    FieldShapeEntry* node = reinterpret_cast<FieldShapeEntry*>(&this->FieldUpdateList::sentinel);

    for (;;)
    {
        node = static_cast<FieldShapeEntry*>(node->next);

        if (reinterpret_cast<FieldShapeEntry*>(&this->FieldUpdateList::sentinel) == node)
        {
            break;
        }

        memcpy(node->transform_name, node->transform_name, 0x11);
        node->shape.transform =
            (LibTransformOwner*)lib_find_named_entry(static_cast<LibEntryManager*>(g_field_context_ref->context->loader->current_object->scene), node->transform_name);
    }
}

/**
 * @brief Transfer every node from the source list into the shape resource's inherited list.
 * @param source List supplying the nodes.
 */
void FieldMapShapeChannel::move_source_nodes(LibUpdateList* source)
{
    FieldListLinks* current;
    FieldListLinks* node = ((FieldListLinks*)source)->next;

    for (;;)
    {
        current = node;

        if (!node || (FieldListLinks*)source == node)
        {
            break;
        }

        node = node->next;
        lib_object_detach_owner(current);
        append_node(current, -1);
    }
}

/**
 * @brief Transfer every node from the shape resource's inherited list into another list.
 * @param object Shape resource supplying the nodes.
 * @param destination List receiving the nodes.
 */
void move_shape_entries(FieldMapShapeChannel* object, LibUpdateList* destination)
{
    FieldListLinks* current;
    FieldListLinks* node = (reinterpret_cast<FieldListLinks*>(&object->FieldUpdateList::sentinel))->next;

    for (;;)
    {
        current = node;

        if (!node || reinterpret_cast<FieldListLinks*>(&object->FieldUpdateList::sentinel) == node)
        {
            break;
        }

        node = node->next;
        lib_object_detach_owner(current);
        destination->append_node(current, -1);
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219050);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", delete_shape_node__20FieldMapShapeChannelFP15FieldListObject);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219140);

/** @brief Destroy the camera zone node and its inherited list state. */
FieldCameraZoneNode::~FieldCameraZoneNode()
{
}

/** @brief Destroy the specialized node and its inherited list state. */
FieldWaterShapeNode::~FieldWaterShapeNode()
{
}

/** @brief Destroy the mirror node and its inherited list state. */
FieldPlaneShapeNode::~FieldPlaneShapeNode()
{
}

/** @brief Destroy all shape lists and the inherited resource storage. */
FieldMapShapeChannel::~FieldMapShapeChannel()
{
    release_nodes();
    attachments.release_nodes();
    mirror_nodes.release_nodes();
    camera_zone_nodes.release_nodes();
    water_nodes.release_nodes();
}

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

/** @brief Release the patrol points, then destroy the enemy. */
FieldEnemyActor::~FieldEnemyActor()
{
    flee_points.release_nodes();
}

void FieldCharacterActor::set_position(const FieldVec4A* value)
{
    FieldAnimatedActor::set_position(value);
    home_position = *value;
}

void func_00219670(void* object)
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00219680);

/** Point an enemy can flee to, with vtable D_153080 in main data. */
class FieldPatrolPoint : public FieldListObject
{
public:
    /**
     * @brief Allocate the object's storage through the Lib heap.
     * @param size Allocation size.
     * @return Allocated storage or null.
     */
    static void* operator new(u32 size);

    /**
     * @brief Release the object's storage through the Lib heap.
     * @param object Storage to release.
     */
    static void operator delete(void* object);

    /** @brief Destroy the object. */
    virtual ~FieldPatrolPoint();

    u8 unk14[0xC];
    FieldVec4A point;
};


/**
 * @brief Set the enemy's flee range and timing and replace the points it flees to.
 * @param actor Enemy to set up.
 * @param sight_range Distance from the player within which the enemy flees.
 * @param chase_interval Ticks between looks at the player.
 * @param chase_speed Flee speed.
 * @param count Number of points.
 * @param points Points as three integer words each.
 */
void set_flee_points(FieldEnemyActor* actor, float sight_range, float chase_interval, float chase_speed, s32 count,
                    const u32* points)
{
    actor->flee_points.release_nodes();
    actor->sight_range = sight_range;
    actor->chase_interval = chase_interval;
    actor->chase_speed = chase_speed;

    for (s32 i = 0; i < count; i++)
    {
        FieldPatrolPoint* node = new FieldPatrolPoint;
        node->point.x = (s32)points[0];
        node->point.y = (s32)points[1];
        node->point.z = (s32)points[2];
        points += 3;
        actor->flee_points.append_node(node, LibUpdateList::DEFAULT_NODE_KIND);
    }
}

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

/**
 * @brief Update the actor, then while it can act: write its pending key and level back to its script record
 * once, and mark its animation.
 */
void FieldEnemyActor::update()
{
    FieldCharacterActor::update();

    if (update_unless_paused() && scene != 0 && !motions_pending)
    {
        if (record_write_pending && battle_set)
        {
            record_write_pending = 0;

            u32* record = const_cast<u32*>(g_field_context_ref->context->script->find_next_record(touch_script, 0x38));

            if (record != 0)
            {
                record[1] = (record[1] & 0xFFFF0000) | (u16)battle_group;
                record[2] = (record[2] & 0xFFFFFF) | (battle_kind << 24);
            }
        }

        if (motion_list != 0)
        {
            motion_list->flags |= 0x200;
        }
    }
}

FieldPatrolPoint::~FieldPatrolPoint()
{
}

void* func_0021A460(void* object)
{
    return object;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A470);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A590);

/** @brief Free the resource copy, then destroy the inherited storage. */
FieldBlobShapeChannel::~FieldBlobShapeChannel()
{
    if (blob_copy)
    {
        ::operator delete(blob_copy);
        blob_copy = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_0021A6B0);

/** Header of a shape resource blob; size is the whole blob in bytes. */
struct FieldShapeBlobHeader
{
    u32 unk00;
    u32 size;
};


/**
 * @brief Copy another channel's resource blob into new aligned storage and bind it.
 * @param other Source channel.
 */
void FieldBlobShapeChannel::copy_channel(FieldShapeChannel* other)
{
    u8* data = static_cast<FieldBlobShapeChannel*>(other)->source_blob;

    source_blob = data;

    FieldShapeBlobHeader* blob = reinterpret_cast<FieldShapeBlobHeader*>(RESIDENT_ALIGN_RESOURCE(data));

    blob_copy = static_cast<u8*>(lib_memalign(RESIDENT_RESOURCE_ALIGNMENT, blob->size));

    if (blob_copy)
    {
        memcpy(reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)), blob, blob->size);
        bind_shape_resource(this, reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)));
    }
}

/**
 * @brief Copy a resource blob into new aligned storage and bind it to the channel.
 * @param data Resource blob, aligned up to 0x80 bytes before use.
 * @return The bind result, or zero when the storage cannot be allocated.
 */
s32 FieldBlobShapeChannel::bind_blob(u8* data)
{
    source_blob = data;

    FieldShapeBlobHeader* blob = reinterpret_cast<FieldShapeBlobHeader*>(RESIDENT_ALIGN_RESOURCE(data));

    blob_copy = static_cast<u8*>(lib_memalign(RESIDENT_RESOURCE_ALIGNMENT, blob->size));

    if (!blob_copy)
    {
        return 0;
    }

    memcpy(reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)), blob, blob->size);
    return bind_shape_resource(this, reinterpret_cast<void*>(RESIDENT_ALIGN_RESOURCE(blob_copy)));
}

/** @brief Destroy the Lib list owner and detach the inherited field node. */
FieldResourceLoaderList::~FieldResourceLoaderList()
{
}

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

/**
 * @brief Free the buffer when this request owns it.
 * @return One if the buffer was freed, otherwise zero.
 */
s32 FieldResourceRequest::release_buffer()
{
    if (buffer_base && release_when_done)
    {
        delete reinterpret_cast<u8*>(buffer_base);
        buffer_base = 0;
        return 1;
    }

    return 0;
}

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

/**
 * @brief Remove every command with a code from a command list and release it.
 * @param code Command code to remove.
 */
void FieldListLinks::remove_commands_with_code(u32 code)
{
    FieldListLinks* current;
    FieldListLinks* node = next;

    for (;;)
    {
        current = node;

        if (null_node(node) || this == node)
        {
            break;
        }

        node = node->next;

        if (code == static_cast<FieldCommandNode*>(current)->code)
        {
            lib_object_detach_owner(current);
            static_cast<FieldCommandNode*>(current)->release();
        }
    }
}

/** @brief Wait out the delay, then run the queued commands in order, removing each one that finishes. */
void FieldCommandList::update_nodes()
{
    FieldListLinks* list = list_head();
    FieldListLinks* current;
    FieldListLinks* node = list->next;

    for (;;)
    {
        if (delay > 0.0f)
        {
            delay -= g_frame_ticks;
            break;
        }

        current = node;

        if (!node || list == node)
        {
            break;
        }

        node = node->next;

        if (static_cast<FieldCommandNode*>(current)->execute())
        {
            lib_object_detach_owner(current);
            static_cast<FieldCommandNode*>(current)->release();
        }
    }
}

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

/** @brief Destroy the command list. */
FieldCommandList::~FieldCommandList()
{
    release_nodes();
}

/** @brief Clear the field context's pointer to this object, then destroy it. */
FieldBattleResourcePreloader::~FieldBattleResourcePreloader()
{
    ResidentContext* context = g_field_context_ref->context;

    if (this == context->battle_preloader)
    {
        context->battle_preloader = 0;
    }
}

/**
 * @brief Reset request slots, counts, and the completion callback.
 * Existing buffer addresses are cleared without freeing their storage.
 */
void FieldResourceLoader::reset_requests()
{
    s32 i;

    if (requests)
    {
        for (i = 0; i < request_capacity; i++)
        {
            FieldResourceRequest* record = &requests[i];
            record->file_key = -1;
            record->buffer_base = 0;
            record->request_address = 0;
            record->is_loaded = 0;
            record->release_when_done = 1;
            record->borrows_buffer = 0;
            record->is_unaligned = 0;
            record->slot_index = 0;
            record->kind = 0;
        }
    }

    completion_callback = 0;
    unk2f = 0;
    request_count = 0;
    current_request = 0;
}

/** @brief Forget the finished reads of the requests that have no buffer any more. */
void FieldBattleResourcePreloader::forget_unbuffered_reads()
{
    s32 index;

    for (index = 0; index < BATTLE_PRELOAD_REQUEST_COUNT; index++)
    {
        if (requests[index].buffer_base == 0)
        {
            requests[index].read_complete = 0;
        }
    }
}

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", create_action_prompt__Fi);

/**
 * @brief Append one line segment between two vertices to a packet.
 *
 * Both vertices go through VU0 microprogram 0. Nothing is drawn when both
 * land off the same side of the viewport.
 * @param packet Packet to append to.
 * @param from First vertex.
 * @param to Second vertex.
 * @param color Packed colour, alpha in the top byte.
 */
void FieldWireframeShape::append_segment(ResidentPacket* packet, const FieldVec4B* from, const FieldVec4B* to, u32 color)
{
    LibVector4 start;
    LibVector4 end;
    s32 bounds[4];
    vu0_start_microprogram_vf5(from);
    u64* cursor = reinterpret_cast<u64*>(resident_packet_reserve(packet, 3));

    if (!cursor)
    {
        return;
    }

    vu0_wait_microprogram();
    vu0_read_vf6(&start);
    vu0_start_microprogram_vf5(to);
    LibDisplay* display = g_display;
    bounds[0] = GS_COORDINATE_CENTRE - display->display_area.width / 2;
    bounds[1] = GS_COORDINATE_CENTRE - display->display_area.height / 2;
    bounds[2] = GS_COORDINATE_CENTRE + display->display_area.width / 2;
    bounds[3] = GS_COORDINATE_CENTRE + display->display_area.height / 2;
    vu0_wait_microprogram();
    vu0_read_vf6(&end);

    if (start.x < bounds[0] && end.x < bounds[0])
    {
        return;
    }

    if (start.x > bounds[2] && end.x > bounds[2])
    {
        return;
    }

    if (start.y < bounds[1] && end.y < bounds[1])
    {
        return;
    }

    if (start.y > bounds[3] && end.y > bounds[3])
    {
        return;
    }

    if (start.x < 0.0f)
    {
        start.x = 0.0f;
    }

    if (end.x > 4098.0f)
    {
        end.x = 4098.0f;
    }

    if (start.y < 0.0f)
    {
        start.y = 0.0f;
    }

    if (end.y > 4098.0f)
    {
        end.y = 4098.0f;
    }

    *cursor++ = GIF_TAG_NREG(4) | GIF_TAG_FLG_REGLIST | GIF_TAG_EOP | 1;
    GsGifTag* tag = reinterpret_cast<GsGifTag*>(cursor - 1);
    tag->registers = 0;
    tag->fields.register0 = GIF_REGISTER_RGBAQ;
    tag->fields.register1 = GIF_REGISTER_XYZ2;
    tag->fields.register2 = GIF_REGISTER_XYZ2;
    tag->fields.register3 = GIF_REGISTER_NOP;
    cursor++;
    *reinterpret_cast<u32*>(cursor) = color;
    cursor++;
    *cursor++ = (s64)(s32)(16.0f * start.x) | ((s64)(s32)(16.0f * start.y) << 16) | ((s64)(s32)start.z << 32);
    *cursor++ = (s64)(s32)(16.0f * end.x) | ((s64)(s32)(16.0f * end.y) << 16) | ((s64)(s32)end.z << 32);
    cursor++;
    resident_packet_align_cursor(packet, reinterpret_cast<u8*>(cursor));
}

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

/** @brief Delete the vertex and edge arrays. */
FieldWireframeShape::~FieldWireframeShape()
{
    if (world_vertices)
    {
        delete[] world_vertices;
        world_vertices = 0;
    }

    if (edges)
    {
        delete[] edges;
        edges = 0;
    }

    if (vertices)
    {
        delete[] vertices;
        vertices = 0;
    }
}

/** @brief Start with no owner, record or vertices, and the shape visible. */
FieldWireframeShape::FieldWireframeShape()
{
    vertices_ready = 0;
    visible = 1;
    enlarged = 0;
    vertices = 0;
    world_vertices = 0;
    edges = 0;
    vertex_count = 0;
    edge_count = 0;
    shape_owner = 0;
    record = 0;
    transform = 0;
    group = 0;
    opacity = 0;
}

/**
 * @brief Test whether a distance is within a supplied radius.
 * @param distance Measured distance.
 * @param radius Maximum distance.
 * @return Whether the distance is at most the radius.
 */
static inline bool field_within_radius(float distance, float radius)
{
    if (distance <= radius)
    {
        return true;
    }

    return false;
}

/**
 * @brief Measure the vector's xyz length.
 * @param v Displacement vector.
 * @return Length of the xyz components.
 */
static inline float field_length(const FieldVec4B& v)
{
    FieldVec4A out;
    vu0_length_xyz(&out, &v);
    return out.x;
}

/**
 * @brief Subtract the center's xyz components from the point, preserving the point's w.
 * @param point Point to measure from.
 * @param center Center to subtract.
 * @return Displacement vector.
 */
static inline FieldVec4B field_difference(const FieldVec4A& point, const FieldVec4A& center)
{
    FieldVec4B result(point);
    result.x -= center.x;
    result.y -= center.y;
    result.z -= center.z;
    return result;
}

/**
 * @brief Test whether a circular-list walk has reached its head.
 * @param head List head.
 * @param node Current node.
 * @return Whether the node is the head.
 */
static inline bool field_is_list_head(const void* head, const void* node)
{
    if (head == node)
    {
        return true;
    }

    return false;
}

/** @brief Cull the shown shapes against the cull sphere and transform the visible ones. */
void FieldWireframeSet::transform_shapes()
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&shapes.sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || field_is_list_head(&shapes.sentinel, node))
        {
            break;
        }

        FieldWireframeShape* item = static_cast<FieldWireframeShape*>(node);

        switch (item->group)
        {
        case 0:
        {
            if (!show_group0)
            {
                continue;
            }

            if (item->record->info.every_third_frame && frame_count % 3 != 0)
            {
                continue;
            }

            if (cull_enabled)
            {
                FieldShapeDescriptor* owner = item->shape_owner;
                const void* matrix = owner->transform->get_transform_matrix();
                FieldVec4A point(owner->bounding_sphere);
                float radius = point.w;
                point.w = 1.0f;
                lib_transform_vector(matrix, &point, &point);

                if (!field_within_radius(field_length(field_difference(point, cull_sphere)), cull_sphere.w + radius))
                {
                    item->visible = 0;
                    continue;
                }

                item->visible = 1;
            }

            break;
        }
        case 1:
            if (!show_group1)
            {
                continue;
            }

            break;
        case 2:
            if (!show_group2)
            {
                continue;
            }

            break;
        }

        if (item->visible)
        {
            item->transform_vertices();
        }
    }
}

/** @brief Count a frame, then transform the shapes while bound to an owner and visible. */
void FieldWireframeSet::update()
{
    frame_count++;

    if (root_shape == 0 || !visible)
    {
        return;
    }

    transform_shapes();
}

/**
 * @brief Fade in each visible, transformed shape of a shown group and append its line segments.
 * @param packet Packet to append to.
 */
void FieldWireframeSet::draw_shapes(ResidentPacket* packet)
{
    FieldListLinks* node = reinterpret_cast<FieldListLinks*>(&shapes.sentinel);

    for (;;)
    {
        node = node->next;

        if (!node || reinterpret_cast<FieldListLinks*>(&shapes.sentinel) == node)
        {
            break;
        }

        FieldWireframeShape* item = static_cast<FieldWireframeShape*>(node);

        if (!item->visible)
        {
            continue;
        }

        switch (item->group)
        {
        case 0:
            if (!show_group0)
            {
                continue;
            }

            if (item->record->info.every_third_frame && frame_count % 3 != 0)
            {
                continue;
            }

            break;
        case 1:
            if (!show_group1)
            {
                continue;
            }

            break;
        case 2:
            if (!show_group2)
            {
                continue;
            }

            break;
        }

        if (!item->vertices_ready || g_field_context_ref->context->state_flags.menu_active)
        {
            continue;
        }

        if (item->opacity < 1.0f)
        {
            item->opacity += g_frame_ticks / 15.0f;
        }

        u32 color = (item->color & 0xFFFFFF) | ((u32)(128.0f * item->opacity) << 24);

        for (s32 i = 0; i < item->edge_count; i++)
        {
            item->append_segment(packet, &item->world_vertices[item->edges[i].from], &item->world_vertices[item->edges[i].to], color);
        }
    }
}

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

/**
 * @brief Reset the target's color and marks unless there is none, and forget it.
 * @param action Action holding the target.
 */
static inline void drop_target(FieldActionPrompt* action)
{
    if (action->target)
    {
        FieldVec4A scale(1.0f, 1.0f, 1.0f, 1.0f);
        action->target->set_models_color_factor(&scale);
        action->target->fading = 0;
        action->target->blinking = 0;
        action->target = 0;
    }
}

/**
 * @brief Drop the target, release the action and block the player's action button once.
 * @param action Action to finish.
 */
static inline void finish_action(FieldActionPrompt* action)
{
    drop_target(action);
    lib_object_detach_owner(action);
    action->release();
    g_field_context_ref->context->player->skip_next_action = 1;
}

/** @brief Drop the target, release the prompt and make the player skip its next action. */
void FieldActionPrompt::reset_target()
{
    finish_action(this);
}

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

/**
 * @brief Detach and queue the object once, request detachment of its container, and clear the current instance.
 */
void FieldActionPrompt::release()
{
    if (!released)
    {
        lib_object_detach_owner(this);
        resident_enqueue_object(g_resident_release_queues, this);

        if (container)
        {
            static_cast<LibCallbackTransform&>(*container).destroy();
            container = 0;
        }

        released = 1;
        g_action_prompt = 0;
    }
}

/**
 * @brief Test whether the actor has started to disappear.
 * @param actor Actor to test.
 * @return Nonzero once either state bit is set.
 */
static inline u8 is_disappearing(const FieldNamedActor* actor)
{
    return actor->breaking | actor->broken;
}

/**
 * @brief Stop marking an actor, resetting its color unless it has started to disappear.
 * @param actor Marked actor.
 */
static inline void unmark_actor(FieldNamedActor* actor)
{
    if (!is_disappearing(actor))
    {
        actor->set_models_color_factor(&FieldVec4A(1.0f, 1.0f, 1.0f, 1.0f));
        actor->fading = 0;
    }

    actor->blinking = 0;
}

/** @brief Release the text resource slot and the target outline, and unmark the target. */
FieldActionPrompt::~FieldActionPrompt()
{
    if (text_slot != -1)
    {
        lib_release_resource_slot(g_field_runtime, text_slot);
    }

    if (target_outline)
    {
        target_outline->release();
        target_outline = 0;
    }

    FieldNamedActor* target = this->target;

    if (target)
    {
        unmark_actor(target);
    }

    g_field_context_ref->context->item_panel->action_prompt = 0;
}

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

FieldReturnTransition::~FieldReturnTransition()
{
}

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

/** @brief Have the quad controller put a footprint under every flagged actor on the ground. */
void FieldFootprintController::update()
{
    if (!quads)
    {
        return;
    }

    FieldListLinks* head = g_field_context_ref->context->object_manager->list_head();
    FieldListLinks* current = head;

    while (true)
    {
        current = current->next;

        if (head == current)
        {
            break;
        }

        FieldActor* object = static_cast<FieldActor*>(current);

        // TODO: the game tests (!unk78) & 8, which is never set; I think it meant !(unk78 & 8).
        if (!object->type_flags & FIELD_TYPE_CHARACTER)
        {
            continue;
        }

        if (!(object->tint_flags & 1))
        {
            continue;
        }

        if (object->has_actor_flags(ACTOR_FLAG_FLYING))
        {
            continue;
        }

        quads->add_footprint(object, 0.0f);
    }
}

/** @brief Destroy the object. */
FieldFootprintController::~FieldFootprintController()
{
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221DB0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00221ED0);

s32 func_00221FB0(void* object)
{
    return 4;
}

FieldObjectManager::~FieldObjectManager()
{
    lib_object_detach_owner(&root_transform);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222090);

/**
 * @brief Pass the renderable entries of each listed character's scene to the g_renderer manager.
 *
 * Inactive characters and characters without a scene are skipped. At most 32
 * entries are collected per character.
 */
void FieldListLinks::submit_character_entries()
{
    void* entries[32];
    FieldListLinks* link = this;

    for (;;)
    {
        link = link->next;

        if (!link || this == link)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(link);

        if ((object->type_flags & FIELD_TYPE_CHARACTER) && object->is_active())
        {
            LibEntryManager* table = (LibEntryManager*)object->scene;

            if (table)
            {
                s32 count = 0;
                void* entry = lib_find_renderable_entry(table, 0);

                while (entry && count < 32)
                {
                    entries[count++] = entry;
                    entry = lib_find_next_renderable_entry(table, entry);
                }

                if (count > 0)
                {
                    lib_renderer_cull_objects(g_renderer, count, entries);
                }
            }
        }
    }
}

/** @brief Clear the tint flags of every listed actor. */
void FieldObjectManager::clear_actor_tint_flags()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->type_flags & FIELD_TYPE_ACTOR)
        {
            static_cast<FieldActor*>(object)->tint_flags = 0;
        }
    }
}

/**
 * @brief Put each listed object back in its initial state.
 *
 * Rigid bodies return to their initial pose, type-0x20000 objects are
 * detached and released, and enemies without a parent go back to their
 * spawn position. Afterwards the shared camera image, if any, is destroyed
 * and its user count cleared.
 */
void FieldListLinks::reset_object_states()
{
    FieldObject* current;
    FieldListLinks* node = next;

    for (;;)
    {
        current = static_cast<FieldObject*>(node);

        if (!node || this == node)
        {
            break;
        }

        node = node->next;

        if (current->type_flags & FIELD_TYPE_RIGID_BODY)
        {
            static_cast<FieldRigidBody*>(current)->reset_to_initial_pose(1);
        }
        else if (current->type_flags & FIELD_TYPE_ITEM_DROP)
        {
            lib_object_detach_owner(current);
            current->release();
        }
        else if (current->type_flags & FIELD_TYPE_ENEMY)
        {
            FieldEnemyActor* actor = static_cast<FieldEnemyActor*>(current);

            if (!actor->has_parent())
            {
                actor->set_position(reinterpret_cast<const FieldVec4A*>(&actor->spawn_position));
            }
        }
    }

    FieldSharedCameraImage* holder = g_shared_camera_image;

    if (holder)
    {
        holder->release_held_object();
        holder->users = 0;
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222350);

/**
 * @brief Call field_object_reload_resource for each listed actor.
 * @param arg Unused interface argument.
 */
void FieldObjectManager::on_notify(void* arg)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->type_flags & FIELD_TYPE_ACTOR)
        {
            field_object_reload_resource(object);
        }
    }
}

/**
 * @brief Test the listed shaped objects other than self with collision_hits_segment.
 *
 * Named actor bases without type bit 0x200, inactive actors, actors without
 * collision and actors without a shape channel are skipped.
 * @param self Object to skip; nothing is tested while it is invincible.
 * @param arg0 First argument passed to collision_hits_segment.
 * @param arg1 Second argument passed to collision_hits_segment.
 * @return 1 when a test succeeds, otherwise 0.
 */
s32 FieldListLinks::test_listed_shapes(FieldActor* self, void* arg0, void* arg1)
{
    if (self->has_actor_flags(ACTOR_FLAG_INVINCIBLE))
    {
        return 0;
    }

    FieldListLinks* link = this;
    FieldListLinks* skip = self;

    for (;;)
    {
        link = link->next;

        if (!link || this == link)
        {
            break;
        }

        if (link == skip)
        {
            continue;
        }

        FieldObject* object = static_cast<FieldObject*>(link);
        u32 flags = object->type_flags;

        if (!(flags & FIELD_TYPE_SHAPED))
        {
            continue;
        }

        if ((flags & FIELD_TYPE_NAMED_ACTOR_BASE) && !(flags & 0x200))
        {
            continue;
        }

        FieldActor* body = static_cast<FieldActor*>(object);

        if (!body->is_active())
        {
            continue;
        }

        if (body->has_actor_flags(ACTOR_FLAG_NO_COLLISION))
        {
            continue;
        }

        FieldShapeChannel* shape = body->shape_channel;

        if (shape && collision_hits_segment(shape->get_shape(), arg0, arg1))
        {
            return 1;
        }
    }

    return 0;
}

/**
 * @brief Find the first listed shaped object whose shape overlaps the target's shape (collisions_touch).
 *
 * The target itself, named actor bases without type bit 0x200, players still
 * repelling, inactive actors, actors without collision and actors without a
 * shape channel are skipped. When the target is an enemy that ignores player
 * contact, players are skipped; enemies are skipped when they ignore player
 * contact themselves or the target is a player still repelling.
 * @param target In: object whose shape is tested; nothing is tested while it is invincible. Out: the object found.
 * @return True when an object is found; it is also stored in last_match.
 */
bool FieldObjectManager::find_overlapping_object(FieldActor** target)
{
    if ((*target)->has_actor_flags(ACTOR_FLAG_INVINCIBLE))
    {
        return false;
    }

    bool active = false;

    if (((*target)->type_flags & FIELD_TYPE_PLAYER) && static_cast<FieldPlayerActor*>(*target)->repel_time > 0.0f)
    {
        active = true;
    }

    FieldListLinks* link = list_head();
    FieldShapeChannel* own = (*target)->shape_channel;

    for (;;)
    {
        link = link->next;

        if (!link || list_head() == link)
        {
            break;
        }

        if (link == *target)
        {
            continue;
        }

        FieldObject* object = static_cast<FieldObject*>(link);
        u32 flags = object->type_flags;

        if (!(flags & FIELD_TYPE_SHAPED))
        {
            continue;
        }

        if ((flags & FIELD_TYPE_NAMED_ACTOR_BASE) && !(flags & 0x200))
        {
            continue;
        }

        if ((flags & FIELD_TYPE_PLAYER) && static_cast<FieldPlayerActor*>(object)->repel_time > 0.0f)
        {
            continue;
        }

        FieldActor* body = static_cast<FieldActor*>(object);

        if (!body->is_active())
        {
            continue;
        }

        if (body->has_actor_flags(ACTOR_FLAG_NO_COLLISION))
        {
            continue;
        }

        if (((*target)->type_flags & FIELD_TYPE_ENEMY) && static_cast<FieldEnemyActor*>(*target)->ignores_player_contact && (body->type_flags & FIELD_TYPE_PLAYER))
        {
            continue;
        }

        if ((body->type_flags & FIELD_TYPE_ENEMY) && (static_cast<FieldEnemyActor*>(body)->ignores_player_contact || active))
        {
            continue;
        }

        FieldShapeChannel* shape = body->shape_channel;

        if (shape && collisions_touch(shape->get_shape(), own->get_shape()))
        {
            last_match = body;
            *target = body;
            return true;
        }
    }

    return false;
}

/**
 * @brief Find a listed object, not a copy, that has a resource's scene loaded.
 * @param key Resource key.
 * @return The first matching object, or null if none matches.
 */
FieldObject* FieldObjectManager::find_loaded_object_by_resource(s32 key)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (!object->is_copy && key == object->resource_key && object->scene != 0)
        {
            return object;
        }
    }

    return 0;
}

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

/**
 * @brief Turn fog on or off in the scene of every listed object that has one.
 * @param flag Nonzero for fog.
 */
void FieldObjectManager::set_scene_fog(s32 flag)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->scene)
        {
            lib_scene_set_fog((LibEntryManager*)object->scene, flag != 0, 0);
        }
    }
}

/**
 * @brief Queue listed objects for release on the field context's rings.
 * @param only_keyed Nonzero to skip objects whose id is zero.
 */
void FieldObjectManager::queue_object_releases(s32 only_keyed)
{
    FieldListLinks* node = list_head()->next;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!node || list_head() == node)
        {
            break;
        }

        node = node->next;

        if (!only_keyed || static_cast<FieldObject*>(current)->object_id)
        {
            field_release_queue_push(g_field_context_ref->context->release_rings, current);
        }
    }
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00222E40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223330);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_002234A0);

void func_00223580(void* unused, void* object)
{
    func_4D7EB0(object);
    ((FieldCallbackDispatch10*)object)->callback();
}

/**
 * @brief Find a listed object by id among the types in a mask.
 * @param key Object id.
 * @param mask Type flags; the object must have at least one of them.
 * @return The first matching object, or null if none matches.
 */
FieldObject* FieldObjectManager::find_object_by_id(s32 key, u32 mask)
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if ((mask & object->type_flags) && key == object->object_id)
        {
            return object;
        }
    }

    return 0;
}

/** @brief Create the shadow of every listed character. */
void FieldObjectManager::create_character_shadows()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->type_flags & FIELD_TYPE_CHARACTER)
        {
            field_character_create_shadow(object);
        }
    }
}

/** @brief Release the shadow of every listed character. */
void FieldObjectManager::release_character_shadows()
{
    FieldListLinks* node = list_head();

    for (;;)
    {
        node = node->next;

        if (!node || list_head() == node)
        {
            break;
        }

        FieldObject* object = static_cast<FieldObject*>(node);

        if (object->type_flags & FIELD_TYPE_CHARACTER)
        {
            field_character_release_shadow(object);
        }
    }
}

/**
 * @brief Release listed objects, optionally preserving the focus object and clearing its track.
 * @param preserve_focus Nonzero to clear the focus object's track instead of releasing the object.
 */
void FieldListLinks::release_objects(s32 preserve_focus)
{
    FieldListLinks* node = next;
    FieldActor* focus = g_field_context_ref->context->player;

    for (;;)
    {
        FieldListLinks* current = node;

        if (!node || this == node)
        {
            break;
        }

        node = node->next;

        if (!preserve_focus || focus != current)
        {
            lib_object_detach_owner(current);
            static_cast<FieldListObject*>(current)->release();
        }
        else if (focus->motion_track)
        {
            focus->motion_track->clear();
        }
    }
}

/** @brief Clear the listed nodes and release both owned tracks. */
void FieldActorMotionTrack::clear()
{
    FieldMotionTrack::clear();

    if (speed_track)
    {
        speed_track->release_track();
        speed_track = 0;
    }
}

/** @brief Destroy the keyframe object. */
FieldPooledHermiteTrack::~FieldPooledHermiteTrack()
{
}

/** @brief Build the bases, flag the list object and register the transform with the update list. */
FieldObjectManager::FieldObjectManager() : last_match(0)
{
    list_flags |= 4;
    g_update_list->append_node(&root_transform, -1);
}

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

void FieldHermiteTrack::add_key(const float* x, const float* y, const float* z, float key)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    add_tangent_key(x, y, z, key);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_00213F40", func_00223B20);

s32 FieldHermiteTrack::set_key(s32 index, float key, const float* x, const float* y, const float* z)
{
    float y_value;
    float z_value;
    z_value = (z == 0) ? 0.0f : *z;
    z = &z_value;
    y_value = (y == 0) ? 0.0f : *y;
    y = &y_value;
    return set_tangent_key(index, key, x, y, z);
}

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

void FieldHermiteTrackBase::reset()
{
    keys = 0;
    before_mode = 1;
    after_mode = 1;
    key_capacity = 0;
    key_count = 0;
    search_index = -1;
    cycle_count = 0;
    segment_lower = -1;
    segment_upper = -1;
    extends_segment = 0;
    external_keys = 0;
}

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
