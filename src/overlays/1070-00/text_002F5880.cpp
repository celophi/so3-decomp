#include "include_asm.h"
#include "overlays/1070-00/text_002F5880.h"
#include "overlays/1067-00/item_use.h"
#include "main/resident_data.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/player_actor.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/item_allocation.h"

struct FieldClampState
{
    u8 unk00[0xcb];
    u8 unkcb;
    u8 unkcc[0x340];
    s32 unk40c;
    s32 unk410;
    s32 unk414;
    s32 unk418;
    u8 unk41c[2];
    u8 unk41e;
    u8 unk41f[3];
    s8 unk422;
    u8 unk423[0xa1];
    s32 unk4c4;
};

void func_002F5880(FieldResetState18* object)
{
    object->unk20 = 0;
    object->unk24 = -1;
    object->unk18 = 0;
    object->unk26 = -1;
    object->unk28 = -1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_002F58A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_002F59E0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_002F9A60);

/**
 * @brief Decode base MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Base MP, or zero for an invalid checksum.
 */
u32 decode_base_mp(LibCharacterRecord* record)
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

    return first ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode maximum MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Maximum MP, or zero for an invalid checksum.
 */
u32 decode_max_mp(LibCharacterRecord* record)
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

    return salt ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode base HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Base HP, or zero for an invalid checksum.
 */
u32 decode_base_hp(LibCharacterRecord* record)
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

    return first ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode maximum HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Maximum HP, or zero for an invalid checksum.
 */
u32 decode_max_hp(LibCharacterRecord* record)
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

    return salt ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Give back a percentage of the maximum MP.
 * @param record Character record.
 * @param percent Percentage of the maximum.
 */
static inline void restore_mp(LibCharacterRecord* record, s32 percent)
{
    lower_mp(record, lib_character_get_mp(record) + (s32)decode_max_mp(record) * percent / 100);
}

/**
 * @brief Decode a character's flags after validating the flags/experience checksum.
 * @param record Character record.
 * @return Flags, or five for an invalid checksum.
 */
static inline u32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 5;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Give back a percentage of the maximum HP.
 * @param record Character record.
 * @param percent Percentage of the maximum.
 */
static inline void restore_hp(LibCharacterRecord* record, s32 percent)
{
    lower_hp(record, lib_character_get_hp(record) + (s32)decode_max_hp(record) * percent / 100);
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", use_recovery_item__FP18LibCharacterRecordii);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_00303F50);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_003040D0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_003041A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_00304220);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_00304370);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_003049B0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_00304B40);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_00305410);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_003054A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_003055A0);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_003055F0);

void func_00305650(FieldStatus44* object, float first, float second)
{
    object->unk20 = first;
    object->unk24 = second;
    object->unk44 = 1;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_00305670);

void func_003056F0(FieldStatus44* object, u32 unused, u8 value)
{
    object->unk45 = value;
}

float func_00305700(void)
{
    return 0.0f;
}

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_00305710);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_00305790);

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/text_002F5880", func_003057A0);

void func_00305830(FieldClampState* object, u16 value)
{
    s32 span = 7;
    s32 offset = value - 7;
    s32 limit = object->unk40c;

    if (offset < 0)
    {
        span += offset;
        offset = 0;
    }
    else if (offset > limit)
    {
        span += offset - limit;
        offset = limit;
    }

    object->unk410 = offset;
    object->unk41e = span;
    object->unk4c4 = 1;
    object->unkcb = 1;
    object->unk418 = -1;
    object->unk414 = -1;
    object->unk422 = -1;
}
