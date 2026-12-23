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

#pragma push
#pragma optimization_level 4
/**
 * @brief Use a recovery item, which restores HP or MP or clears flags, on one character or the whole party.
 * @param records Party character records.
 * @param index Character the single-target items apply to.
 * @param item Item type.
 */
void use_recovery_item(LibCharacterRecord* records, s32 index, s32 item)
{
    switch (item)
    {
    case 527:
    case 528:
    case 529:
        restore_hp(&records[index], 10);
        break;
    case 1:
    case 33:
    case 530:
    case 531:
        restore_hp(&records[index], 30);
        break;
    case 2:
    case 34:
    case 532:
    case 533:
        restore_hp(&records[index], 50);
        break;
    case 3:
    case 35:
    case 534:
    case 535:
        restore_hp(&records[index], 70);
        break;
    case 4:
    case 36:
    case 536:
    case 537:
        restore_hp(&records[index], 90);
        break;
    case 5:
    case 37:
        restore_hp(&records[index], 100);
        break;
    case 689:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04)))
            {
                restore_hp(records, 30);
            }
        }

        break;
    case 690:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04)))
            {
                restore_hp(records, 60);
            }
        }

        break;
    case 691:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & (CHARACTER_STATUS_DOWN | CHARACTER_STATUS_04)))
            {
                restore_hp(records, 90);
            }
        }

        break;
    case 538:
    case 539:
    case 540:
        restore_mp(&records[index], 10);
        break;
    case 6:
    case 38:
    case 541:
    case 542:
        restore_mp(&records[index], 30);
        break;
    case 7:
    case 39:
    case 543:
    case 544:
        restore_mp(&records[index], 50);
        break;
    case 8:
    case 40:
    case 545:
    case 546:
        restore_mp(&records[index], 70);
        break;
    case 9:
    case 41:
    case 547:
    case 548:
        restore_mp(&records[index], 90);
        break;
    case 10:
    case 42:
        restore_mp(&records[index], 100);
        break;
    case 11:
    case 43:
    case 549:
    case 550:
        restore_hp(&records[index], 30);
        restore_mp(&records[index], 30);
        break;
    case 12:
    case 44:
    case 551:
    case 552:
        restore_hp(&records[index], 50);
        restore_mp(&records[index], 50);
        break;
    case 13:
    case 45:
    case 553:
    case 554:
        restore_hp(&records[index], 70);
        restore_mp(&records[index], 70);
        break;
    case 14:
    case 46:
    case 555:
    case 556:
        restore_hp(&records[index], 90);
        restore_mp(&records[index], 90);
        break;
    case 15:
    case 47:
        restore_hp(&records[index], 100);
        restore_mp(&records[index], 100);
        break;
    case 16:
    case 48:
        remove_character_flags(&records[index], CHARACTER_STATUS_POISON);
        break;
    case 17:
    case 49:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_POISON))
            {
                remove_character_flags(records, CHARACTER_STATUS_POISON);
            }
        }

        break;
    case 18:
    case 50:
        remove_character_flags(&records[index], CHARACTER_STATUS_02);
        break;
    case 19:
    case 51:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_02))
            {
                remove_character_flags(records, CHARACTER_STATUS_02);
            }
        }

        break;
    case 20:
    case 52:
        remove_character_flags(&records[index], CHARACTER_STATUS_04);
        break;
    case 21:
    case 53:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_04))
            {
                remove_character_flags(records, CHARACTER_STATUS_04);
            }
        }

        break;
    case 22:
    case 54:
        remove_character_flags(&records[index], CHARACTER_STATUS_20);
        break;
    case 23:
    case 55:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_20))
            {
                remove_character_flags(records, CHARACTER_STATUS_20);
            }
        }

        break;
    case 24:
    case 56:
        remove_character_flags(&records[index], CHARACTER_STATUS_40);
        break;
    case 25:
    case 57:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_40))
            {
                remove_character_flags(records, CHARACTER_STATUS_40);
            }
        }

        break;
    case 26:
    case 58:
        remove_character_flags(&records[index], CHARACTER_STATUS_DOWN);
        restore_hp(&records[index], 30);
        restore_mp(&records[index], 30);
        break;
    case 27:
    case 59:
        remove_character_flags(&records[index], CHARACTER_STATUS_DOWN);
        restore_hp(&records[index], 60);
        restore_mp(&records[index], 60);
        break;
    case 28:
    case 60:
        remove_character_flags(&records[index], CHARACTER_STATUS_DOWN);
        restore_hp(&records[index], 90);
        restore_mp(&records[index], 90);
        break;
    case 29:
    case 61:
        remove_character_flags(&records[index], CHARACTER_STATUS_DOWN);
        restore_hp(&records[index], 100);
        restore_mp(&records[index], 100);
        break;
    case 30:
    case 62:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_DOWN))
            {
                remove_character_flags(records, CHARACTER_STATUS_DOWN);
                restore_hp(records, 30);
                restore_mp(records, 30);
            }
        }

        break;
    case 31:
    case 63:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_DOWN))
            {
                remove_character_flags(records, CHARACTER_STATUS_DOWN);
                restore_hp(records, 50);
                restore_mp(records, 50);
            }
        }

        break;
    case 32:
    case 64:
        for (s32 i = 0; i < LIB_CHARACTER_RECORD_COUNT; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & CHARACTER_STATUS_DOWN))
            {
                remove_character_flags(records, CHARACTER_STATUS_DOWN);
                restore_hp(records, 70);
                restore_mp(records, 70);
            }
        }

        break;
    }
}
#pragma pop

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
