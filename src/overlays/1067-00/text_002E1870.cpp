#include "include_asm.h"
#include "clamp.h"
#include "overlays/1067-00/text_002E1870.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/text_002CD390.h"
#include "overlays/1067-00/text_002F1B20.h"
#include "overlays/1067-00/text_002DBC50.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/1067-00/text_0021FB80.h"
#include "overlays/lib/sound_effects.h"
#include "overlays/lib/character_record.h"
#include "overlays/lib/battle_setup.h"
#include "overlays/lib/system_settings.h"
#include "main/utility.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/release_queue.h"
#include "main/resident_data.h"
#include "main/input.h"
#include "overlays/1067-00/field_duration.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "sdk/main/libc_0013C6D0.h"

extern "C" {

extern const char D_30ED00[];
extern u8 D_30ED80[];
extern const char D_31B118[];
extern char D_30ED40[];
extern const char D_31B588[];
extern const char D_30EDC0[];
extern const char D_31B590[];
extern const char D_31B598[];
extern const char D_30EF70[][36];
extern const s32 D_30EEC0[4][4];
extern const float D_30EF00[3][4];
extern const float D_30EF30[3][4];
extern const float D_30EF60[4];
extern const char D_30EE40[];

/**
 * @brief Convert ASCII text in place to full-width Shift-JIS.
 * @param object Unused receiver.
 * @param text Text to convert.
 * @return Zero when the work buffer cannot be allocated.
 */
s32 func_002EDFD0(FieldClass15B9C0* object, char* text);

/**
 * @brief Write the save data that follows the header.
 * @param object Field object to save.
 * @param data Save data buffer.
 * @return Byte count written.
 */
s32 func_002F11F0(FieldClass15B9C0* object, u8* data);

s32 func_004339F0();

/**
 * @brief Record a slot's result and pick the slot to use next.
 * @param object Card access object.
 * @param index Slot that reported.
 * @param value Slot result.
 */
void func_002ED8D0(FieldObject15B9A0* object, s32 index, s16 value);

/**
 * @brief Get an entry of the object's pointer list.
 * @param object List owner.
 * @param index Zero-based entry index.
 * @return The entry, or null when the index is negative or past the count.
 */
void* func_002EEDA0(FieldClass15B9C0* object, s16 index);

/**
 * @brief Set up a one-file request that reads a listed save's 0x80-byte header.
 * @param object Field object.
 * @param index Index of the save in the directory list at unkF7C.
 * @return 1 once set up, 0 when the index is out of range.
 */
u8 func_002EEE90(FieldClass15B9C0* object, s16 index);

/**
 * @brief Check a save header's signature and CRC.
 * @param object Save state (unused).
 * @param record Header to check.
 * @return Whether both hold.
 */
bool func_002F0D90(FieldClass15B9C0* object, FieldClass15B9C0Record* record);

/**
 * @brief Validate the loaded header and its data's CRC, then decode the data.
 * @param object Save state.
 * @return Whether the decoder consumed the whole buffer.
 */
u8 func_002EF070(FieldClass15B9C0* object);

/**
 * @brief Append a value to the object's pointer list at 0x104C.
 * @param object List owner.
 * @param value Value to append.
 */
void func_002EEE00(FieldClass15B9C0* object, void* value);

extern u8 func_002F2470(FieldClass15B9C0* object, u8 mode);


/** Partial attached state with two status words. */
typedef struct FieldAttached148
{
    u8 pad[0x48];
    u32 value48;
    u8 pad4C[0xFC];
    u32 value148;
} FieldAttached148;

/** Partial active holder of the attached state. */
typedef struct FieldInner20
{
    u8 pad[0x14];
    FieldAttached148* attached;
    u8 pad18[8];
    u8 active20;
} FieldInner20;

struct FieldOuter14
{
    u8 pad[0x14];
    FieldInner20* inner;
};

/**
 * @brief Read the catalog definition index from a valid allocation.
 * @param record Allocation record to read.
 * @return Definition index, or zero when the checksum differs.
 */
u16 func_002E1870(ItemCreationAllocationRecord* record)
{
    return record->definition_index();
}

// Rolling checksum; loop scheduling remains unresolved.
/**
 * @brief Checksum a byte array.
 * @param object Unused receiver.
 * @param data Bytes to checksum.
 * @param count Number of bytes.
 * @return Checksum.
 */
extern "C" u32 func_002E18E0(void* object, const u8* data, s32 count)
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

// Large dispatcher; needs callback and runtime-record interfaces.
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

    return record->encoded_flags ^ 0x7DE3F7E3;
}

extern "C" u32 func_002E88F0(LibCharacterRecord* record);

extern "C" u32 func_002E8BC0(LibCharacterRecord* record);

extern "C" u32 func_002E8D00(LibCharacterRecord* record);

extern "C" u32 func_002E8DA0(LibCharacterRecord* record);

extern "C" void func_002E8EE0(LibCharacterRecord* records, s32 index, s32 item);

extern "C" s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit);

extern "C" s32 lib_character_limit_hit(const LibCharacterRecord* record, s32 hit);

extern "C" s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense);

extern "C" s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense);

extern "C" s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence);

extern "C" s32 lib_character_limit_intelligence(const LibCharacterRecord* record, s32 intelligence);

extern "C" s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack);

extern "C" s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack);

/**
 * @brief Give back a percentage of the maximum HP.
 * @param record Character record.
 * @param percent Percentage of the maximum.
 */
static inline void restore_hp(LibCharacterRecord* record, s32 percent)
{
    lower_hp(record, lib_character_get_hp(record) + (s32)func_002E8DA0(record) * percent / 100);
}

/**
 * @brief Give back a percentage of the maximum MP.
 * @param record Character record.
 * @param percent Percentage of the maximum.
 */
static inline void restore_mp(LibCharacterRecord* record, s32 percent)
{
    lower_mp(record, lib_character_get_mp(record) + (s32)func_002E8BC0(record) * percent / 100);
}

extern "C" u16 func_0040D930(const ItemCreationAllocationRecord* record, u32 index);

/**
 * @brief Store the effective attack through the out-of-line limit, lowering the attack to it.
 * @param record Character record.
 * @param value Effective attack.
 */
static inline void change_effective_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_effective_attack = value ^ 0x7DE3F7E3;
        record->attack_checksum = record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));

        if (value < func_002E8600(record))
        {
            lib_character_set_attack(record, value);
        }
    }
}

/**
 * @brief Store the base attack through the out-of-line limit.
 * @param record Character record.
 * @param value Base attack.
 */
static inline void change_base_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);
        record->encoded_base_attack = value ^ 0x7DE3F7E3;
        record->attack_checksum = record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));
    }
}

/**
 * @brief Store the attack through the out-of-line limit, up to the effective attack.
 * @param record Character record.
 * @param value Attack.
 */
static inline void change_attack(LibCharacterRecord* record, s32 value)
{
    if (record->attack_checksum == (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        value = lib_character_limit_attack(record, value);

        if (value > (record->encoded_effective_attack ^ 0x7DE3F7E3))
        {
            value = record->encoded_effective_attack ^ 0x7DE3F7E3;
        }

        record->encoded_attack = value ^ 0x7DE3F7E3;
        record->attack_checksum = record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));
    }
}

/**
 * @brief Store the effective intelligence through the out-of-line limit, lowering the intelligence to it.
 * @param record Character record.
 * @param value Effective intelligence.
 */
static inline void change_effective_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);
        record->encoded_effective_intelligence = value ^ 0x7DE3F7E3;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));

        if (value < func_002E8440(record))
        {
            lib_character_set_intelligence(record, value);
        }
    }
}

/**
 * @brief Store the base intelligence through the out-of-line limit.
 * @param record Character record.
 * @param value Base intelligence.
 */
static inline void change_base_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);
        record->encoded_base_intelligence = value ^ 0x7DE3F7E3;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
    }
}

/**
 * @brief Store the intelligence through the out-of-line limit, up to the effective intelligence.
 * @param record Character record.
 * @param value Intelligence.
 */
static inline void change_intelligence(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_intelligence(record, value);

        if (value > (record->encoded_effective_intelligence ^ 0x7DE3F7E3))
        {
            value = record->encoded_effective_intelligence ^ 0x7DE3F7E3;
        }

        record->encoded_intelligence = value ^ 0x7DE3F7E3;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
    }
}

/**
 * @brief Store the effective defense through the out-of-line limit, lowering the defense to it.
 * @param record Character record.
 * @param value Effective defense.
 */
static inline void change_effective_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_effective_defense = value ^ 0x7DE3F7E3;
        record->defense_checksum = record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));

        if (value < func_002E8270(record))
        {
            lib_character_set_defense(record, value);
        }
    }
}

/**
 * @brief Store the base defense through the out-of-line limit.
 * @param record Character record.
 * @param value Base defense.
 */
static inline void change_base_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);
        record->encoded_base_defense = value ^ 0x7DE3F7E3;
        record->defense_checksum = record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));
    }
}

/**
 * @brief Store the defense through the out-of-line limit, up to the effective defense.
 * @param record Character record.
 * @param value Defense.
 */
static inline void change_defense(LibCharacterRecord* record, s32 value)
{
    if (record->defense_checksum == (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        value = lib_character_limit_defense(record, value);

        if (value > (record->encoded_effective_defense ^ 0x7DE3F7E3))
        {
            value = record->encoded_effective_defense ^ 0x7DE3F7E3;
        }

        record->encoded_defense = value ^ 0x7DE3F7E3;
        record->defense_checksum = record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));
    }
}

/**
 * @brief Store the effective HIT through the out-of-line limit, lowering the HIT to it.
 * @param record Character record.
 * @param value Effective HIT.
 */
static inline void change_effective_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);
        record->encoded_effective_hit = value ^ 0x7DE3F7E3;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));

        if (value < func_002E80A0(record))
        {
            lib_character_set_hit(record, value);
        }
    }
}

/**
 * @brief Store the base HIT through the out-of-line limit.
 * @param record Character record.
 * @param value Base HIT.
 */
static inline void change_base_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);
        record->encoded_base_hit = value ^ 0x7DE3F7E3;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
    }
}

/**
 * @brief Store the HIT through the out-of-line limit, up to the effective HIT.
 * @param record Character record.
 * @param value HIT.
 */
static inline void change_hit(LibCharacterRecord* record, s32 value)
{
    if (record->hit_checksum == (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        value = lib_character_limit_hit(record, value);

        if (value > (record->encoded_effective_hit ^ 0x7DE3F7E3))
        {
            value = record->encoded_effective_hit ^ 0x7DE3F7E3;
        }

        record->encoded_hit = value ^ 0x7DE3F7E3;
        record->hit_checksum = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));
    }
}

/**
 * @brief Store the effective agility through the out-of-line limit, lowering the agility to it.
 * @param record Character record.
 * @param value Effective agility.
 */
static inline void change_effective_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);
        record->encoded_effective_agility = value ^ 0x7DE3F7E3;
        record->agility_checksum = record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));

        if (value < lib_character_get_effective_agility(record))
        {
            lib_character_set_effective_agility(record, value);
        }
    }
}

/**
 * @brief Store the base agility through the out-of-line limit.
 * @param record Character record.
 * @param value Base agility.
 */
static inline void change_base_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);
        record->encoded_base_agility = value ^ 0x7DE3F7E3;
        record->agility_checksum = record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));
    }
}

/**
 * @brief Decode the agility after validating the agility checksum.
 * @param record Character record.
 * @return Agility, or zero for an invalid checksum.
 */
static inline s32 character_agility(const LibCharacterRecord* record)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    return record->encoded_agility ^ 0x7DE3F7E3;
}

/**
 * @brief Store the agility through the out-of-line limit, up to the effective agility.
 * @param record Character record.
 * @param value Agility.
 */
static inline void change_agility(LibCharacterRecord* record, s32 value)
{
    if (record->agility_checksum == (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        value = lib_character_limit_agility(record, value);

        if (value > (record->encoded_effective_agility ^ 0x7DE3F7E3))
        {
            value = record->encoded_effective_agility ^ 0x7DE3F7E3;
        }

        record->encoded_agility = value ^ 0x7DE3F7E3;
        record->agility_checksum = record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));
    }
}

/**
 * @brief Read a counter from the system settings.
 * @param settings System settings.
 * @return Decoded counter, or zero when the checksum is invalid.
 */
static inline s32 checked_counter(LibSystemSettings* settings)
{
    if (settings->checksum != (u16)lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->unk30 ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Find the system settings.
 * @return System settings.
 */
static inline LibSystemSettings* find_settings()
{
    return (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), 1);
}

/**
 * @brief Find the event flags and variables.
 * @return Flags and variables.
 */
static inline FieldRuntimeValues* find_values()
{
    return (FieldRuntimeValues*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
}

/**
 * @brief Store an event flag.
 * @param index Flag number.
 * @param value Flag value.
 */
static inline void set_event_flag(s32 index, bool value)
{
    FieldRuntimeValues* values = find_values();
    values->unk04[index / 8] = (values->unk04[index / 8] & ~(1 << (index % 8))) | ((value != 0) << (index % 8));
}

/**
 * @brief Store a tactical skill state after validating the state checksum.
 * @param equipment Character equipment record.
 * @param index State index.
 * @param state State to store.
 */
static inline void store_tactical_state(LibCharacterEquipment* equipment, s32 index, s32 state)
{
    if (equipment->tactical_skill_states_checksum == func_002E18E0(equipment, equipment->encoded_tactical_skill_states, 7))
    {
        *(s8*)&equipment->encoded_tactical_skill_states[index] = state ^ 0x77;
        equipment->tactical_skill_states_checksum = func_002E18E0(equipment, equipment->encoded_tactical_skill_states, 7);
    }
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4

/**
 * @brief Apply a usable item to a party member.
 * @param record Item to use.
 * @param character Party position.
 * @return -1 or 0 when it can't be used, 1 when it was used up, 2 when it was used and kept.
 */
s32 func_002E19D0(ItemCreationAllocationRecord* record, s32 character)
{
    if (record == 0)
    {
        return -1;
    }

    if (func_002DDB50(record, character) == 0)
    {
        return 0;
    }

    ResidentEntryTable* table = resident_get_entry_table(resident_get_system());
    LibCharacterRecord* records = (LibCharacterRecord*)resident_find_entry(table, 2);
    LibCharacterEquipment* equipment = (LibCharacterEquipment*)resident_find_entry(table, 3);

    if (character >= 0 && (records[character].stat_limit_type != 0 || records[character].character_id == 0))
    {
        return -1;
    }

    u32 chance = 0;

    for (s32 slot = 0; slot < 8; slot++)
    {
        s32 effect = func_0040D930(record, slot);

        if (effect != 0)
        {
            func_002E8EE0(records, character, effect);

            switch (effect)
            {
            case 0x129:
                restore_hp(&records[character], 90);

                if (resident_next_random_word() % 10 == 0)
                {
                    raise_base_hp(&records[character], func_002E8D00(&records[character]) - 1);
                }

                break;
            case 0x12A:
                restore_hp(&records[character], 80);

                if (resident_next_random_word() % 20 == 0)
                {
                    raise_base_hp(&records[character], func_002E8D00(&records[character]) - 1);
                }

                break;
            case 0x12B:
                restore_hp(&records[character], 70);

                if (resident_next_random_word() % 50 == 0)
                {
                    raise_base_hp(&records[character], func_002E8D00(&records[character]) - 1);
                }

                break;
            case 0x12C:
                restore_hp(&records[character], 70);
                restore_mp(&records[character], 70);

                if (resident_next_random_word() % 10 == 0)
                {
                    raise_base_hp(&records[character], func_002E8D00(&records[character]) - 5);
                }

                break;
            case 0x12D:
                restore_hp(&records[character], 60);
                restore_mp(&records[character], 60);

                if (resident_next_random_word() % 20 == 0)
                {
                    raise_base_hp(&records[character], func_002E8D00(&records[character]) - 5);
                }

                break;
            case 0x12E:
                restore_hp(&records[character], 50);
                restore_mp(&records[character], 50);

                if (resident_next_random_word() % 50 == 0)
                {
                    raise_base_hp(&records[character], func_002E8D00(&records[character]) - 5);
                }

                break;
            case 0x12F:
                if (resident_next_random_word() & 1)
                {
                    restore_hp(&records[character], 100);
                }
                else
                {
                    add_character_flags(&records[character], 1);
                    lower_hp(&records[character], 0);
                }

                break;
            case 0x143:
                lower_mp(&records[character], lib_character_get_mp(&records[character]) - (s32)func_002E8BC0(&records[character]) * 90 / 100);
                break;
            case 0x14A:
                raise_max_hp(&records[character], func_002E8DA0(&records[character]) + (s32)func_002E8D00(&records[character]) * 10 / 100);
                raise_base_hp(&records[character], (s32)func_002E8D00(&records[character]) * 110 / 100);
                break;
            case 0x14B:
                raise_max_mp(&records[character], func_002E8BC0(&records[character]) + (s32)func_002E88F0(&records[character]) * 10 / 100);
                raise_base_mp(&records[character], (s32)func_002E88F0(&records[character]) * 110 / 100);
                break;
            case 0x14C:
                change_effective_attack(&records[character], character_effective_attack(&records[character]) + 2);
                change_base_attack(&records[character], character_base_attack(&records[character]) + 2);
                change_attack(&records[character], character_attack(&records[character]) + 2);
                break;
            case 0x14D:
                change_effective_intelligence(&records[character], character_effective_intelligence(&records[character]) + 2);
                change_base_intelligence(&records[character], character_base_intelligence(&records[character]) + 2);
                change_intelligence(&records[character], character_intelligence(&records[character]) + 2);
                break;
            case 0x14E:
                change_effective_defense(&records[character], character_effective_defense(&records[character]) + 2);
                change_base_defense(&records[character], character_base_defense(&records[character]) + 2);
                change_defense(&records[character], character_defense(&records[character]) + 2);
                break;
            case 0x14F:
                change_effective_hit(&records[character], character_effective_hit(&records[character]) + 2);
                change_base_hit(&records[character], character_base_hit(&records[character]) + 2);
                change_hit(&records[character], character_hit(&records[character]) + 2);
                break;
            case 0x150:
                change_effective_agility(&records[character], character_effective_agility(&records[character]) + 2);
                change_base_agility(&records[character], character_base_agility(&records[character]) + 2);
                change_agility(&records[character], character_agility(&records[character]) + 2);
                break;
            case 0x151:
                raise_max_hp(&records[character], func_002E8DA0(&records[character]) + (s32)func_002E8D00(&records[character]) * 15 / 100);
                raise_base_hp(&records[character], func_002E8D00(&records[character]) + (s32)func_002E8D00(&records[character]) * 15 / 100);
                break;
            case 0x152:
                raise_max_mp(&records[character], func_002E8BC0(&records[character]) + (s32)func_002E88F0(&records[character]) * 15 / 100);
                raise_base_mp(&records[character], func_002E88F0(&records[character]) + (s32)func_002E88F0(&records[character]) * 15 / 100);
                break;
            case 0x153:
                change_effective_attack(&records[character], character_effective_attack(&records[character]) + 4);
                change_base_attack(&records[character], character_base_attack(&records[character]) + 4);
                change_attack(&records[character], character_attack(&records[character]) + 4);
                break;
            case 0x154:
                change_effective_intelligence(&records[character], character_effective_intelligence(&records[character]) + 4);
                change_base_intelligence(&records[character], character_base_intelligence(&records[character]) + 4);
                change_intelligence(&records[character], character_intelligence(&records[character]) + 4);
                break;
            case 0x155:
                change_effective_defense(&records[character], character_effective_defense(&records[character]) + 4);
                change_base_defense(&records[character], character_base_defense(&records[character]) + 4);
                change_defense(&records[character], character_defense(&records[character]) + 4);
                break;
            case 0x156:
                change_effective_hit(&records[character], character_effective_hit(&records[character]) + 4);
                change_base_hit(&records[character], character_base_hit(&records[character]) + 4);
                change_hit(&records[character], character_hit(&records[character]) + 4);
                break;
            case 0x157:
                change_effective_agility(&records[character], character_effective_agility(&records[character]) + 4);
                change_base_agility(&records[character], character_base_agility(&records[character]) + 4);
                change_agility(&records[character], character_agility(&records[character]) + 4);
                break;
            case 0x160:
                add_character_flags(&records[character], 8);
                break;
            case 0x161:
                add_character_flags(&records[character], 2);
                break;
            case 0x162:
                add_character_flags(&records[character], 4);
                break;
            case 0x164:
                add_character_flags(&records[character], 1);
                lower_hp(&records[character], 0);
                break;
            case 0x166:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) - 100);
                break;
            case 0x167:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) - 500);
                break;
            case 0x168:
                lower_mp(&records[character], lib_character_get_mp(&records[character]) - 10);
                break;
            case 0x169:
                lower_mp(&records[character], lib_character_get_mp(&records[character]) - 50);
                break;
            case 0x1B0:
            case 0x296:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) + 20);
                break;
            case 0x1B1:
            case 0x297:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) + 50);
                break;
            case 0x1B2:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) + 100);
                break;
            case 0x1B3:
                lower_hp(&records[character], lib_character_get_hp(&records[character]) + 500);
                break;
            case 0xE7:
                find_values()->unk188[11] = 1800;
                break;
            case 0xE8:
                find_values()->unk188[12] = 1800;
                break;
            case 0xE9:
                find_values()->unk188[13] = 1800;
                break;
            case 0x107:
                find_values()->unk188[14] = 180;
                static_cast<FieldClass152350*>(g_field_context_ref->context->unk18)->unk638 = 1800.0f;
                break;
            case 0x108:
                find_values()->unk188[14] = 360;
                static_cast<FieldClass152350*>(g_field_context_ref->context->unk18)->unk638 = 3600.0f;
                break;
            case 0x109:
                find_values()->unk188[14] = 720;
                static_cast<FieldClass152350*>(g_field_context_ref->context->unk18)->unk638 = 7200.0f;
                break;
            case 0x16C:
                chance += 1;
                break;
            case 0x29E:
                chance += 5;
                break;
            case 0x16D:
                chance += 10;
                break;
            case 0x29F:
                chance += 20;
                break;
            case 0x2A0:
                chance += 30;
                break;
            case 0x16E:
                chance += 50;
                break;
            case 0x116:
            {
                s32 current = checked_counter(find_settings());
                find_values()->unk188[141] = current;

                for (s32 i = 0; i < 8; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & 5))
                    {
                        restore_hp(records, 30);
                    }
                }

                return 2;
            }
            case 0x117:
            {
                s32 current = checked_counter(find_settings());
                find_values()->unk188[142] = current;

                for (s32 i = 0; i < 8; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & 5))
                    {
                        restore_hp(records, 50);
                    }
                }

                return 2;
            }
            case 0x118:
            {
                s32 current = checked_counter(find_settings());
                find_values()->unk188[143] = current;

                for (s32 i = 0; i < 8; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & 5))
                    {
                        restore_hp(records, 70);
                    }
                }

                return 2;
            }
            case 0x119:
            {
                s32 current = checked_counter(find_settings());
                find_values()->unk188[144] = current;

                for (s32 i = 0; i < 8; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & 5))
                    {
                        restore_mp(records, 30);
                    }
                }

                return 2;
            }
            case 0x11A:
            {
                s32 current = checked_counter(find_settings());
                find_values()->unk188[145] = current;

                for (s32 i = 0; i < 8; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & 5))
                    {
                        restore_mp(records, 50);
                    }
                }

                return 2;
            }
            case 0x11B:
            {
                s32 current = checked_counter(find_settings());
                find_values()->unk188[146] = current;

                for (s32 i = 0; i < 8; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & 5))
                    {
                        restore_mp(records, 70);
                    }
                }

                return 2;
            }
            case 0x11C:
            {
                s32 current = checked_counter(find_settings());
                find_values()->unk188[147] = current;

                for (s32 i = 0; i < 8; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 1))
                    {
                        remove_character_flags(records, 1);
                        restore_hp(records, 10);
                        restore_mp(records, 10);
                    }
                }

                return 2;
            }
            case 0x11D:
            {
                s32 current = checked_counter(find_settings());
                find_values()->unk188[148] = current;

                for (s32 i = 0; i < 8; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 1))
                    {
                        remove_character_flags(records, 1);
                        restore_hp(records, 30);
                        restore_mp(records, 30);
                    }
                }

                return 2;
            }
            case 0x11E:
            {
                s32 current = checked_counter(find_settings());
                find_values()->unk188[149] = current;

                for (s32 i = 0; i < 8; i++, records++)
                {
                    if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 1))
                    {
                        remove_character_flags(records, 1);
                        restore_hp(records, 60);
                        restore_mp(records, 60);
                    }
                }

                return 2;
            }
            case 0x10A:
                set_event_flag(1001, true);
                break;
            case 0x10B:
                set_event_flag(1002, true);
                break;
            case 0x10C:
                set_event_flag(1003, true);
                break;
            case 0x1D6:
                store_tactical_state(&equipment[character], 3, -1);
                break;
            case 0x1D7:
                store_tactical_state(&equipment[character], 5, -1);
                break;
            case 0x1D8:
                store_tactical_state(&equipment[character], 6, -1);
                break;
            case 0x1CC:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x88, 1);
                break;
            case 0x1CD:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x89, 1);
                break;
            case 0x1CE:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x8D, 1);
                break;
            case 0x1CF:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x8E, 1);
                break;
            case 0x1D0:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x90, 1);
                break;
            case 0x1D1:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x91, 1);
                break;
            case 0x1D2:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x94, 1);
                break;
            case 0x1D3:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x95, 1);
                break;
            case 0x1D4:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x98, 1);
                break;
            case 0x1D5:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x9A, 1);
                break;
            case 0x1D9:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x25, 1);
                break;
            case 0x1DA:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x27, 1);
                break;
            case 0x1DB:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x63, 1);
                break;
            case 0x1DC:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x69, 1);
                break;
            case 0x1DD:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x52, 1);
                break;
            case 0x1DE:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x53, 1);
                break;
            case 0x1E0:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x3D, 1);
                break;
            case 0x1E1:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x47, 1);
                break;
            case 0x1E2:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x48, 1);
                break;
            case 0x1E3:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x31, 1);
                break;
            case 0x1E4:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x32, 1);
                break;
            case 0x1E5:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x5C, 1);
                break;
            case 0x1E6:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x5E, 1);
                break;
            case 0x2A1:
                func_0040A370(&equipment[character], records[character].character_id, 0x7, 1);
                break;
            case 0x2A2:
                func_0040A370(&equipment[character], records[character].character_id, 0xF, 1);
                break;
            case 0x2A3:
                func_0040A370(&equipment[character], records[character].character_id, 0x10, 1);
                break;
            case 0x17E:
                func_0040A370(&equipment[character], records[character].character_id, 0x11, 1);
                break;
            case 0x135:
            {
                LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(table, 1);
                s32 id = records[character].character_id;

                for (s32 i = 0; i < 10; i++)
                {
                    if (i + 1 != id)
                    {
                        func_004577A0(settings, id, i + 1, func_00457980(settings, id, i + 1) - 1);
                    }
                }

                break;
            }
            case 0x1DF:
                if (records[character].character_id == 4)
                {
                    func_0040A5C0(&equipment[character], records[character].character_id, 0x3C, 1);
                }

                if (records[character].character_id == 10)
                {
                    func_0040A5C0(&equipment[character], records[character].character_id, 0x7D, 1);
                }

                break;
            case 0x1B9:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x7B, 1);
                break;
            case 0x1BA:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x6F, 1);
                break;
            case 0x1BB:
                func_0040A5C0(&equipment[character], records[character].character_id, 0x6B, 1);
                break;
            }
        }
    }

    if (chance != 0 && chance < resident_next_random_word() % 100)
    {
        return 2;
    }

    return 1;
}

#pragma pop

/**
 * @brief Store the effective agility, limited by type to 9999.
 *
 * It then compares the new value with the effective agility it just stored, so
 * the recursive step never runs.
 * @param record Character record.
 * @param agility Effective agility.
 * @return Stored effective agility, or zero for an invalid checksum.
 */
extern "C" s32 lib_character_set_effective_agility(LibCharacterRecord* record, s32 agility)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    agility = limit_by_type(record, agility, 9999, 9999);
    record->encoded_effective_agility = agility ^ 0x7DE3F7E3;
    record->agility_checksum = agility_checksum(record);

    if (agility < character_effective_agility(record))
    {
        set_effective_agility_again(record, agility);
    }

    return agility;
}

/**
 * @brief Decode effective agility after validating the agility checksum.
 * @param record Character record.
 * @return Effective agility, or zero for an invalid checksum.
 */
s32 lib_character_get_effective_agility(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility));

    if (record->agility_checksum != check)
    {
        return 0;
    }

    return record->encoded_effective_agility ^ 0x7DE3F7E3;
}

/**
 * @brief Limit agility by type to 9999.
 * @param record Character record.
 * @param agility Agility to limit.
 * @return Limited agility.
 */
extern "C" s32 lib_character_limit_agility(const LibCharacterRecord* record, s32 agility)
{
    return limit_by_type(record, agility, 9999, 9999);
}

/**
 * @brief Store HIT, limited by type to 9999 and to the effective HIT.
 * @param record Character record.
 * @param hit HIT to store.
 * @return Stored HIT, or zero for an invalid checksum.
 */
extern "C" s32 lib_character_set_hit(LibCharacterRecord* record, s32 hit)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    hit = limit_by_type(record, hit, 9999, 9999);

    if (hit > (record->encoded_effective_hit ^ 0x7DE3F7E3))
    {
        hit = record->encoded_effective_hit ^ 0x7DE3F7E3;
    }

    record->encoded_hit = hit ^ 0x7DE3F7E3;
    record->hit_checksum = hit_checksum(record);
    return hit;
}

/**
 * @brief Decode HIT after validating the HIT checksum.
 * @param record Character record.
 * @return HIT, or zero for an invalid checksum.
 */
s32 func_002E80A0(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));

    if (record->hit_checksum != check)
    {
        return 0;
    }

    return record->encoded_hit ^ 0x7DE3F7E3;
}

/**
 * @brief Limit HIT by type to 9999.
 * @param record Character record.
 * @param hit HIT to limit.
 * @return Limited HIT.
 */
extern "C" s32 lib_character_limit_hit(const LibCharacterRecord* record, s32 hit)
{
    return limit_by_type(record, hit, 9999, 9999);
}

/**
 * @brief Store defense, limited by type to 9999 or 99999 and to the effective defense.
 * @param record Character record.
 * @param defense Defense to store.
 * @return Stored defense, or zero for an invalid checksum.
 */
extern "C" s32 lib_character_set_defense(LibCharacterRecord* record, s32 defense)
{
    if (record->defense_checksum != (record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense))))
    {
        return 0;
    }

    defense = limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);

    if (defense > (record->encoded_effective_defense ^ 0x7DE3F7E3))
    {
        defense = record->encoded_effective_defense ^ 0x7DE3F7E3;
    }

    record->encoded_defense = defense ^ 0x7DE3F7E3;
    record->defense_checksum = defense_checksum(record);
    return defense;
}

/**
 * @brief Decode defense after validating the defense checksum.
 * @param record Character record.
 * @return Defense, or zero for an invalid checksum.
 */
s32 func_002E8270(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_defense ^ (record->encoded_base_defense + record->encoded_effective_defense));

    if (record->defense_checksum != check)
    {
        return 0;
    }

    return record->encoded_defense ^ 0x7DE3F7E3;
}

/**
 * @brief Limit defense by type to 9999 or 99999.
 * @param record Character record.
 * @param defense Defense to limit.
 * @return Limited defense.
 */
extern "C" s32 lib_character_limit_defense(const LibCharacterRecord* record, s32 defense)
{
    return limit_by_type_above(record, defense, 9999, 9999, 99999, 99999);
}

/**
 * @brief Store intelligence, limited by type to 9999 and to the effective intelligence.
 * @param record Character record.
 * @param intelligence Intelligence to store.
 * @return Stored intelligence, or zero for an invalid checksum.
 */
extern "C" s32 lib_character_set_intelligence(LibCharacterRecord* record, s32 intelligence)
{
    if (record->hit_checksum != (record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit))))
    {
        return 0;
    }

    intelligence = limit_by_type(record, intelligence, 9999, 9999);

    if (intelligence > (record->encoded_effective_intelligence ^ 0x7DE3F7E3))
    {
        intelligence = record->encoded_effective_intelligence ^ 0x7DE3F7E3;
    }

    record->encoded_intelligence = intelligence ^ 0x7DE3F7E3;
    record->hit_checksum = hit_checksum(record);
    return intelligence;
}

/**
 * @brief Decode intelligence after validating the HIT checksum.
 * @param record Character record.
 * @return Intelligence, or zero for an invalid checksum.
 */
s32 func_002E8440(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_hit ^ (record->encoded_base_hit + record->encoded_effective_hit));

    if (record->hit_checksum != check)
    {
        return 0;
    }

    return record->encoded_intelligence ^ 0x7DE3F7E3;
}

/**
 * @brief Limit intelligence by type to 9999.
 * @param record Character record.
 * @param intelligence Intelligence to limit.
 * @return Limited intelligence.
 */
extern "C" s32 lib_character_limit_intelligence(const LibCharacterRecord* record, s32 intelligence)
{
    return limit_by_type(record, intelligence, 9999, 9999);
}

/**
 * @brief Store attack, limited by type to 9999 or 99999 and to the effective attack.
 * @param record Character record.
 * @param attack Attack to store.
 * @return Stored attack, or zero for an invalid checksum.
 */
extern "C" s32 lib_character_set_attack(LibCharacterRecord* record, s32 attack)
{
    if (record->attack_checksum != (record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack))))
    {
        return 0;
    }

    attack = limit_by_type(record, attack, 9999, 99999);

    if (attack > (record->encoded_effective_attack ^ 0x7DE3F7E3))
    {
        attack = record->encoded_effective_attack ^ 0x7DE3F7E3;
    }

    record->encoded_attack = attack ^ 0x7DE3F7E3;
    record->attack_checksum = attack_checksum(record);
    return attack;
}

/**
 * @brief Decode attack after validating the attack checksum.
 * @param record Character record.
 * @return Attack, or zero for an invalid checksum.
 */
s32 func_002E8600(const LibCharacterRecord* record)
{
    u32 check = record->checksum_salt ^ (record->encoded_attack ^ (record->encoded_base_attack + record->encoded_effective_attack));

    if (record->attack_checksum != check)
    {
        return 0;
    }

    return record->encoded_attack ^ 0x7DE3F7E3;
}

/**
 * @brief Limit attack by type to 9999 or 99999.
 * @param record Character record.
 * @param attack Attack to limit.
 * @return Limited attack.
 */
extern "C" s32 lib_character_limit_attack(const LibCharacterRecord* record, s32 attack)
{
    return limit_by_type(record, attack, 9999, 99999);
}

/**
 * @brief Store MP, limited by type and to the maximum MP, and update the down flag.
 *
 * Flag bit 0 is set when MP or HP is zero and cleared once both are above it.
 * @param record Character record.
 * @param mp MP to store.
 * @return Stored MP, or zero for an invalid checksum.
 */
extern "C" s32 lib_character_set_mp(LibCharacterRecord* record, s32 mp)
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

    if (mp != 0 && (record->encoded_hp ^ 0x7DE3F7E3) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_mp = mp ^ 0x7DE3F7E3;
    record->mp_checksum = record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp));
    return mp;
}

// Checked-value getter; failure-path register allocation remains unresolved.
/**
 * @brief Decode base MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Base MP, or zero for an invalid checksum.
 */
extern "C" u32 func_002E88F0(LibCharacterRecord* record)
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
            record->encoded_flags = ((flags ^ 0x7DE3F7E3) | 1) ^ 0x7DE3F7E3;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return first ^ 0x7DE3F7E3;
}

/**
 * @brief Store HP, limited by type and to the maximum HP, and update the down flag.
 *
 * Flag bit 0 is set when HP or MP is zero and cleared once both are above it.
 * @param record Character record.
 * @param hp HP to store.
 * @return Stored HP, or zero for an invalid checksum.
 */
extern "C" s32 lib_character_set_hp(LibCharacterRecord* record, s32 hp)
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

    if (hp != 0 && (record->encoded_mp ^ 0x7DE3F7E3) != 0)
    {
        remove_character_flags(record, 1);
    }

    record->encoded_hp = hp ^ 0x7DE3F7E3;
    record->hp_checksum = record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp));
    return hp;
}

/**
 * @brief Decode maximum MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Maximum MP, or zero for an invalid checksum.
 */
extern "C" u32 func_002E8BC0(LibCharacterRecord* record)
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
            record->encoded_flags = ((flags ^ 0x7DE3F7E3) | 1) ^ 0x7DE3F7E3;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return salt ^ 0x7DE3F7E3;
}

/**
 * @brief Decode current MP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current MP, or zero for an invalid checksum.
 */
extern "C" u32 lib_character_get_mp(LibCharacterRecord* record)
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
            record->encoded_flags = ((flags ^ 0x7DE3F7E3) | 1) ^ 0x7DE3F7E3;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ 0x7DE3F7E3;
}

/**
 * @brief Decode base HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Base HP, or zero for an invalid checksum.
 */
extern "C" u32 func_002E8D00(LibCharacterRecord* record)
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
            record->encoded_flags = ((flags ^ 0x7DE3F7E3) | 1) ^ 0x7DE3F7E3;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return first ^ 0x7DE3F7E3;
}

/**
 * @brief Decode maximum HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Maximum HP, or zero for an invalid checksum.
 */
extern "C" u32 func_002E8DA0(LibCharacterRecord* record)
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
            record->encoded_flags = ((flags ^ 0x7DE3F7E3) | 1) ^ 0x7DE3F7E3;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return salt ^ 0x7DE3F7E3;
}

/**
 * @brief Decode current HP, flagging the record when its checksum fails.
 * @param record Character record.
 * @return Current HP, or zero for an invalid checksum.
 */
extern "C" u32 lib_character_get_hp(LibCharacterRecord* record)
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
            record->encoded_flags = ((flags ^ 0x7DE3F7E3) | 1) ^ 0x7DE3F7E3;
            s32 current_salt = record->encoded_experience;
            record->flags_experience_checksum = ((record->encoded_flags + record->checksum_salt) ^ current_salt) ^ record->checksum_salt;
        }

        return 0;
    }

    return encoded ^ 0x7DE3F7E3;
}

// TODO: Only matches at optimization level 4; I don't know what the rest of the file does differently.
#pragma push
#pragma optimization_level 4
/**
 * @brief Use a recovery item, which restores HP or MP or clears flags, on one character or the whole party.
 * @param records Party character records.
 * @param index Character the single-target items apply to.
 * @param item Item type.
 */
extern "C" void func_002E8EE0(LibCharacterRecord* records, s32 index, s32 item)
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
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & 5))
            {
                restore_hp(records, 30);
            }
        }

        break;
    case 690:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & 5))
            {
                restore_hp(records, 60);
            }
        }

        break;
    case 691:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && !(character_flags(records) & 5))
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
        remove_character_flags(&records[index], 8);
        break;
    case 17:
    case 49:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 8))
            {
                remove_character_flags(records, 8);
            }
        }

        break;
    case 18:
    case 50:
        remove_character_flags(&records[index], 2);
        break;
    case 19:
    case 51:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 2))
            {
                remove_character_flags(records, 2);
            }
        }

        break;
    case 20:
    case 52:
        remove_character_flags(&records[index], 4);
        break;
    case 21:
    case 53:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 4))
            {
                remove_character_flags(records, 4);
            }
        }

        break;
    case 22:
    case 54:
        remove_character_flags(&records[index], 0x20);
        break;
    case 23:
    case 55:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 0x20))
            {
                remove_character_flags(records, 0x20);
            }
        }

        break;
    case 24:
    case 56:
        remove_character_flags(&records[index], 0x40);
        break;
    case 25:
    case 57:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 0x40))
            {
                remove_character_flags(records, 0x40);
            }
        }

        break;
    case 26:
    case 58:
        remove_character_flags(&records[index], 1);
        restore_hp(&records[index], 30);
        restore_mp(&records[index], 30);
        break;
    case 27:
    case 59:
        remove_character_flags(&records[index], 1);
        restore_hp(&records[index], 60);
        restore_mp(&records[index], 60);
        break;
    case 28:
    case 60:
        remove_character_flags(&records[index], 1);
        restore_hp(&records[index], 90);
        restore_mp(&records[index], 90);
        break;
    case 29:
    case 61:
        remove_character_flags(&records[index], 1);
        restore_hp(&records[index], 100);
        restore_mp(&records[index], 100);
        break;
    case 30:
    case 62:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 1))
            {
                remove_character_flags(records, 1);
                restore_hp(records, 30);
                restore_mp(records, 30);
            }
        }

        break;
    case 31:
    case 63:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 1))
            {
                remove_character_flags(records, 1);
                restore_hp(records, 50);
                restore_mp(records, 50);
            }
        }

        break;
    case 32:
    case 64:
        for (s32 i = 0; i < 8; i++, records++)
        {
            if (records->stat_limit_type == 0 && records->character_id != 0 && (character_flags(records) & 1))
            {
                remove_character_flags(records, 1);
                restore_hp(records, 70);
                restore_mp(records, 70);
            }
        }

        break;
    }
}
#pragma pop

/**
 * @brief Report the list kind this object goes in.
 * @return Always 4.
 */
s32 FieldObject15B9A0::get_default_list_kind()
{
    return 4;
}

/**
 * @brief Read the receiver's state byte.
 * @param object Receiver containing the state.
 * @return Value stored in unk68.
 */
u8 func_002ECF80(FieldObject15B9A0* object)
{
    return object->unk68;
}

/**
 * @brief Read one of the receiver's two signed halfword values.
 * @param object Receiver containing the values.
 * @param index Element index; no bounds check is performed.
 * @return Selected signed halfword.
 */
s32 func_002ECF90(FieldObject15B9A0* object, s32 index)
{
    return object->unk5E[index];
}

/**
 * @brief Select a halfword slot and clear the receiver's related state.
 * @param object Receiver containing the indexed state.
 * @param index Slot to select.
 */
void func_002ECFA0(FieldObject15B9A0* object, s16 index)
{
    object->unk64 = index;
    object->unk5E[object->unk64] = -1;
    object->unk5C[object->unk64] = 0;
    object->unk80 = 0;
    object->unk84 = 0;
    object->unk68 = 0;
}

/**
 * @brief Report which of two attached status words equal two.
 * @param object Receiver with the nested status object.
 * @return Bit 0 for the first word and bit 1 for the second, or zero when inactive.
 */
u16 func_002ECFE0(const FieldOuter14* object)
{
    FieldAttached148* attached;
    u16 flags;

    if (!object->inner->active20)
    {
        return 0;
    }

    attached = object->inner->attached;
    flags = 0;

    if (attached->value48 == 2)
    {
        flags |= 1;
    }

    if (attached->value148 == 2)
    {
        flags |= 2;
    }

    return flags;
}

/**
 * @brief Advance the load: run the load step, start the card transfer, then wait for its result.
 * @param object Load object.
 * @return -1 when the load step fails, 1 once the result arrived, otherwise 0 or the transfer's start result.
 */
s32 func_002ED040(FieldObject15B9A0* object)
{
    s32 result = 0;

    switch (object->unk70)
    {
    case 0:
        if (!object->unk88->unk1009)
        {
            result = func_002EFFF0(object->unk88);
        }

        if (!result)
        {
            return -1;
        }

        result = object->unk14->start_transfer(object->unk64, func_002EF000(object->unk88));

        if (result == 0)
        {
            object->unk70++;
        }

        break;
    case 1:
        if (object->unk14->get_result(object->unk64, &object->unk98))
        {
            object->unk70++;
            result = 1;
        }

        break;
    case 2:
        break;
    }

    return result;
}

/**
 * @brief Advance the save: pack the data, start the card write, then wait for its result.
 * @param object Save object.
 * @return -1 when packing fails, otherwise the write's start or result code.
 */
s32 func_002ED130(FieldObject15B9A0* object)
{
    s32 result = 0;

    switch (object->unk70)
    {
    case 0:
        if (!object->unk88->unk1008)
        {
            object->unk14->func_00432710(2);
            object->unk88->unk1244 = 0;
            result = func_002F1B60(object->unk88);
        }

        if (!result)
        {
            return -1;
        }

        result = object->unk14->func_004324D0(object->unk64, func_002EF000(object->unk88));

        if (result == 0)
        {
            object->unk70++;
        }

        break;
    case 1:
        result = object->unk14->get_result(object->unk64, &object->unk98);

        if (result && result == 1)
        {
            object->unk70++;
            object->unk14->func_00432710(0x202);
        }

        break;
    }

    return result;
}

/** @brief Run the card load state machine: probe the card, read every save header, then load the chosen save. */
void FieldObject15B9A0::update()
{
    if (unk14 && unk14->ready && unk64 != -1)
    {
        s32 card_state = unk1a;

        if (unk68 != 1)
        {
            s32 previous = card_state;
            card_state = unk14->slots[unk64].card_state;

            if (card_state != (s16)previous)
            {
                unk1a = card_state;
                unk18 = 1;
            }
        }

        s32 result = 0;

        switch ((u16)unk18)
        {
        case 0:
            break;

        case 1:
            if (card_state != 2)
            {
                func_002ED8D0(this, unk64, -10);
                break;
            }

            if (!unk14->slots[unk64].formatted)
            {
                func_002ED8D0(this, unk64, -2);
                break;
            }

            if (unk14->probe_file(unk64, unk1c, 0, 50, unk88->unkF7C) != -1)
            {
                unk18 = 2;
            }

            break;

        case 2:
        {
            s32 status = unk14->get_result(unk64, &result);

            if (status == 0 || status != 1)
            {
                break;
            }

            if (result == 0)
            {
                func_002ED8D0(this, unk64, -12);
                break;
            }

            if (result > 0)
            {
                if (!unk62)
                {
                    func_002ED8D0(this, unk64, 1);
                    break;
                }

                unk84 = result;
                unk80 = 0;
                unk8c = 0;
                func_002EF010(unk88, unk84);
                func_002F2890(unk88);

                if (func_002EEE90(unk88, unk80) == 0)
                {
                    func_002ED8D0(this, unk64, -1);
                    break;
                }

                if (unk14->start_transfer(unk64, func_002EF000(unk88)) == 0)
                {
                    unk18 = 3;
                    break;
                }

                func_002ED8D0(this, unk64, -1);
                break;
            }

            func_002ED8D0(this, unk64, -1);
            break;
        }

        case 3:
            if (unk14->get_result(unk64, &result) == 0)
            {
                return;
            }

            if (result == 0)
            {
                FieldClass15B9C0Record* header = new (0) FieldClass15B9C0Record;
                memset_guess(header, 0, sizeof(*header));
                memcpy_guess(header, unk88->unkF88[0].data, sizeof(*header));
                func_002EEE00(unk88, header);

                if (unk7c == header->unk58)
                {
                    unk8c = 1;
                    unk90 = header->unk34;
                    unk94 = unk80;
                }

                unk80++;

                if (unk80 < unk84)
                {
                    if (func_002EEE90(unk88, unk80) == 0)
                    {
                        func_002ED8D0(this, unk64, -1);
                        return;
                    }

                    if (unk14->start_transfer(unk64, func_002EF000(unk88)) == 0)
                    {
                        unk18 = 3;
                    }
                    else
                    {
                        func_002ED8D0(this, unk64, -1);
                        return;
                    }

                    return;
                }

                if (unk80 == unk84)
                {
                    if (unk8c)
                    {
                        if (func_002F0D90(unk88, (FieldClass15B9C0Record*)func_002EEDA0(unk88, unk94)) != 0)
                        {
                            func_002EF030(unk88, unk94);
                            unk88->unk1009 = 0;
                            unk70 = 0;
                            unk18 = 5;
                            return;
                        }

                        func_002ED8D0(this, unk64, -8);
                        return;
                    }

                    func_002ED8D0(this, unk64, -7);
                    return;
                }

                break;
            }

            if (result == -4)
            {
                FieldClass15B9C0Record* header = new (0) FieldClass15B9C0Record;
                memset_guess(header, 0, sizeof(*header));
                func_002EEE00(unk88, header);
                unk80++;

                if (unk80 < unk84)
                {
                    if (func_002EEE90(unk88, unk80) == 0)
                    {
                        func_002ED8D0(this, unk64, -1);
                        return;
                    }

                    if (unk14->start_transfer(unk64, func_002EF000(unk88)) == 0)
                    {
                        unk18 = 3;
                    }
                    else
                    {
                        func_002ED8D0(this, unk64, -1);
                        return;
                    }

                    return;
                }

                if (unk80 == unk84)
                {
                    if (unk8c)
                    {
                        if (func_002F0D90(unk88, (FieldClass15B9C0Record*)func_002EEDA0(unk88, unk94)) != 0)
                        {
                            func_002EF030(unk88, unk94);
                            unk88->unk1009 = 0;
                            unk70 = 0;
                            unk18 = 5;
                            return;
                        }

                        func_002ED8D0(this, unk64, -8);
                        return;
                    }

                    func_002ED8D0(this, unk64, -7);
                    return;
                }

                func_002ED8D0(this, unk64, -1);
                return;
            }

            func_002ED8D0(this, unk64, -1);
            return;

        case 4:
            if (!func_002ED130(this))
            {
                break;
            }

            if (unk98 >= 0)
            {
                func_002ED8D0(this, unk64, 1);
                break;
            }

            func_002ED8D0(this, unk64, -1);
            break;

        case 5:
            if (!func_002ED040(this))
            {
                break;
            }

            if (unk98 >= 0)
            {
                if (func_002EF070(unk88) != 0)
                {
                    unk88->unk1008 = 0;
                    unk88->unk124c = 1;
                    func_002EEE20(unk88, unk90, 0);
                    unk70 = 0;
                    unk18 = 4;
                    unk66 = unk64;
                    break;
                }

                func_002ED8D0(this, unk64, -1);
                break;
            }

            func_002ED8D0(this, unk64, -1);
            return;
        }
    }
}

/**
 * @brief Pick the slot to use after a slot reported its result, or start another round of checks.
 * @param object Card access object.
 * @param index Slot that reported.
 */
static inline void check_slot_results(FieldObject15B9A0* object, s32 index)
{
    if (index == 1)
    {
        if (object->unk5E[1] < 0)
        {
            object->unk64 = 0;
            object->unk1a = -1;
        }
        else
        {
            object->unk68 = 1;
            object->unk18 = 0;
            return;
        }
    }

    if (index == 0)
    {
        if (object->unk5E[0] < 0)
        {
            object->unk64 = 1;
            object->unk1a = -1;
        }
        else
        {
            object->unk68 = 1;
            object->unk18 = 0;
            return;
        }
    }

    if (object->unk6c < 2)
    {
        if (object->unk5E[0] < 0 && object->unk5E[1] < 0 && object->unk5C[0] == 1 && object->unk5C[1] == 1)
        {
            object->unk5E[0] = -1;
            object->unk5C[0] = 0;
            object->unk5E[1] = -1;
            object->unk5C[1] = 0;
            object->unk64 = 0;
            object->unk1a = -1;
            object->unk6c++;
        }
    }
    else if (object->unk5C[0] && object->unk5C[1])
    {
        object->unk68 = 1;
        object->unk18 = 0;
    }
}

/**
 * @brief Record a slot's result and pick the slot to use next.
 * @param object Card access object.
 * @param index Slot that reported.
 * @param value Slot result.
 */
void func_002ED8D0(FieldObject15B9A0* object, s32 index, s16 value)
{
    object->unk5E[index] = value;
    object->unk5C[index] = 1;

    if (!object->unk62)
    {
        check_slot_results(object, index);
    }
    else if (!object->unk74)
    {
        check_slot_results(object, index);
    }
    else
    {
        object->unk18 = 0;
        object->unk68 = 1;
    }
}

/**
 * @brief Create the memory card object and the save data object, and set the directory name.
 * @param object Card access object.
 * @param mode 1 to also allocate the second data buffer.
 * @return 1 once set up, 0 when an allocation failed.
 */
u8 func_002EDB20(FieldObject15B9A0* object, u8 mode)
{
    object->unk14 = new (0) LibMemoryCard;

    if (!object->unk14)
    {
        return 0;
    }

    object->unk14->init(g_update_list);
    object->unk14->open_slot(0, 0, 0);
    object->unk14->open_slot(1, 1, 0);
    object->unk88 = new (0) FieldClass15B9C0;

    if (!object->unk88)
    {
        return 0;
    }

    u8 second = 0;

    if (mode == 1)
    {
        second = 1;
    }

    s32 ok = func_002F2470(object->unk88, second);

    if (!ok)
    {
        return 0;
    }

    object->unk18 = 0;
    object->unk62 = mode;

    for (s32 i = 0; i < 0x40; i++)
    {
        object->unk1c[i] = 0;
    }

    strcpy_guess(object->unk1c, D_30ED00);
    strcat(object->unk1c, D_31B118);
    object->unk64 = 0;
    return 1;
}

/** @brief Delete the owned object, destroy the child object and queue this object for release. */
void FieldObject15B9A0::func_001DD7B0()
{
    if (unk88)
    {
        if (unk88)
        {
            delete unk88;
            unk88 = 0;
        }
    }

    if (unk14)
    {
        lib_object_detach_owner(unk14);
        unk14->destroy();
    }

    resident_enqueue_object(g_resident_release_queues, this);
}

FieldObject15B9A0::~FieldObject15B9A0()
{
}

/** @brief Reset the slots and state, and read the system settings entry. */
FieldObject15B9A0::FieldObject15B9A0()
{
    unk14 = 0;
    unk18 = 0;
    unk64 = 0;
    unk1a = -1;
    memset_guess(unk1c, 0, sizeof(unk1c));
    unk62 = 0;
    unk64 = -1;
    unk5E[0] = -1;
    unk5C[0] = 0;
    unk5E[1] = -1;
    unk5C[1] = 0;
    unk68 = 0;
    unk6c = 0;
    unk80 = 0;
    unk84 = 0;
    unk70 = -1;
    unk74 = 0;
    unk78 = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), LIB_ENTRY_SYSTEM_SETTINGS);
    unk7c = unk78->unk188;
    unk80 = 0;
    unk8c = 0;
    unk98 = -1;
    unk90 = -1;
    unk94 = -1;
    unk66 = -1;
}

/**
 * @brief Add an entry to the object's list, replacing the last entry with the same key at 0x34.
 * @param object List owner.
 * @param entry Entry to add.
 */
void func_002EDEC0(FieldClass15B9C0* object, FieldClass15B9C0Entry* entry)
{
    s32 found = -1;
    u16 count = object->unk104c.count;

    for (s32 i = 0; i < count; i++)
    {
        FieldClass15B9C0Entry* other = *(FieldClass15B9C0Entry**)func_002F3250(&object->unk104c, i);

        if (other && other->unk34 == entry->unk34)
        {
            found = i;
        }
    }

    if (found != -1)
    {
        FieldClass15B9C0Entry* replaced = *(FieldClass15B9C0Entry**)func_002F3250(&object->unk104c, found);

        if (replaced)
        {
            delete replaced;
        }

        func_002F3130(&object->unk104c, found);
    }

    func_002F30A0(&object->unk104c, entry);
}

/** Partial owner of a 128-byte work buffer. */
struct FieldBufferOwner180
{
    u8 unk00[0x180];
    u8* buffer;
};

/**
 * @brief Clear the owner's 128-byte work buffer.
 * @param object Buffer owner.
 */
extern "C" void func_002EDFA0(FieldBufferOwner180* object)
{
    memset_guess(object->buffer, 0, 0x80);
}

extern const char D_31B120[];
extern const char D_31B128[];
extern const char D_31B130[];
extern const char D_31B138[];
extern const char D_31B140[];
extern const char D_31B148[];
extern const char D_31B150[];
extern const char D_31B158[];
extern const char D_31B160[];
extern const char D_31B168[];
extern const char D_31B170[];
extern const char D_31B178[];
extern const char D_31B180[];
extern const char D_31B188[];
extern const char D_31B190[];
extern const char D_31B198[];
extern const char D_31B1A0[];
extern const char D_31B1A8[];
extern const char D_31B1B0[];
extern const char D_31B1B8[];
extern const char D_31B1C0[];
extern const char D_31B1C8[];
extern const char D_31B1D0[];
extern const char D_31B1D8[];
extern const char D_31B1E0[];
extern const char D_31B1E8[];
extern const char D_31B1F0[];
extern const char D_31B1F8[];
extern const char D_31B200[];
extern const char D_31B208[];
extern const char D_31B210[];
extern const char D_31B218[];
extern const char D_31B220[];
extern const char D_31B228[];
extern const char D_31B230[];
extern const char D_31B238[];
extern const char D_31B240[];
extern const char D_31B248[];
extern const char D_31B250[];
extern const char D_31B258[];
extern const char D_31B260[];
extern const char D_31B268[];
extern const char D_31B270[];
extern const char D_31B278[];
extern const char D_31B280[];
extern const char D_31B288[];
extern const char D_31B290[];
extern const char D_31B298[];
extern const char D_31B2A0[];
extern const char D_31B2A8[];
extern const char D_31B2B0[];
extern const char D_31B2B8[];
extern const char D_31B2C0[];
extern const char D_31B2C8[];
extern const char D_31B2D0[];
extern const char D_31B2D8[];
extern const char D_31B2E0[];
extern const char D_31B2E8[];
extern const char D_31B2F0[];
extern const char D_31B2F8[];
extern const char D_31B300[];
extern const char D_31B308[];
extern const char D_31B310[];
extern const char D_31B318[];
extern const char D_31B320[];
extern const char D_31B328[];
extern const char D_31B330[];
extern const char D_31B338[];
extern const char D_31B340[];
extern const char D_31B348[];
extern const char D_31B350[];
extern const char D_31B358[];
extern const char D_31B360[];
extern const char D_31B368[];
extern const char D_31B370[];
extern const char D_31B378[];
extern const char D_31B380[];
extern const char D_31B388[];
extern const char D_31B390[];
extern const char D_31B398[];
extern const char D_31B3A0[];
extern const char D_31B3A8[];
extern const char D_31B3B0[];
extern const char D_31B3B8[];
extern const char D_31B3C0[];
extern const char D_31B3C8[];
extern const char D_31B3D0[];
extern const char D_31B3D8[];
extern const char D_31B3E0[];
extern const char D_31B3E8[];
extern const char D_31B3F0[];
extern const char D_31B3F8[];
extern const char D_31B400[];
extern const char D_31B408[];

/**
 * @brief Convert ASCII text in place to full-width Shift-JIS.
 * @param object Unused receiver.
 * @param text Text to convert.
 * @return Zero when the work buffer cannot be allocated.
 */
s32 func_002EDFD0(FieldClass15B9C0* object, char* text)
{
    char* write;
    char* read;
    char* converted = new (0) char[strlen(text) * 2 + 1];

    if (!converted)
    {
        return 0;
    }

    memset_guess(converted, 0, strlen(text) * 2 + 1);
    read = text;
    write = converted;

    while (*read)
    {
        switch (*read)
        {
        case ' ':
            strcpy_guess(write, D_31B120);
            write += 2;
            break;
        case '!':
            strcpy_guess(write, D_31B128);
            write += 2;
            break;
        case '"':
            strcpy_guess(write, D_31B130);
            write += 2;
            break;
        case '#':
            strcpy_guess(write, D_31B138);
            write += 2;
            break;
        case '$':
            strcpy_guess(write, D_31B140);
            write += 2;
            break;
        case '%':
            strcpy_guess(write, D_31B148);
            write += 2;
            break;
        case '&':
            strcpy_guess(write, D_31B150);
            write += 2;
            break;
        case '\'':
            strcpy_guess(write, D_31B158);
            write += 2;
            break;
        case '(':
            strcpy_guess(write, D_31B160);
            write += 2;
            break;
        case ')':
            strcpy_guess(write, D_31B168);
            write += 2;
            break;
        case '*':
            strcpy_guess(write, D_31B170);
            write += 2;
            break;
        case '+':
            strcpy_guess(write, D_31B178);
            write += 2;
            break;
        case ',':
            strcpy_guess(write, D_31B180);
            write += 2;
            break;
        case '-':
            strcpy_guess(write, D_31B188);
            write += 2;
            break;
        case '.':
            strcpy_guess(write, D_31B190);
            write += 2;
            break;
        case '/':
            strcpy_guess(write, D_31B198);
            write += 2;
            break;
        case '0':
            strcpy_guess(write, D_31B1A0);
            write += 2;
            break;
        case '1':
            strcpy_guess(write, D_31B1A8);
            write += 2;
            break;
        case '2':
            strcpy_guess(write, D_31B1B0);
            write += 2;
            break;
        case '3':
            strcpy_guess(write, D_31B1B8);
            write += 2;
            break;
        case '4':
            strcpy_guess(write, D_31B1C0);
            write += 2;
            break;
        case '5':
            strcpy_guess(write, D_31B1C8);
            write += 2;
            break;
        case '6':
            strcpy_guess(write, D_31B1D0);
            write += 2;
            break;
        case '7':
            strcpy_guess(write, D_31B1D8);
            write += 2;
            break;
        case '8':
            strcpy_guess(write, D_31B1E0);
            write += 2;
            break;
        case '9':
            strcpy_guess(write, D_31B1E8);
            write += 2;
            break;
        case ':':
            strcpy_guess(write, D_31B1F0);
            write += 2;
            break;
        case ';':
            strcpy_guess(write, D_31B1F8);
            write += 2;
            break;
        case '<':
            strcpy_guess(write, D_31B200);
            write += 2;
            break;
        case '=':
            strcpy_guess(write, D_31B208);
            write += 2;
            break;
        case '>':
            strcpy_guess(write, D_31B210);
            write += 2;
            break;
        case '?':
            strcpy_guess(write, D_31B218);
            write += 2;
            break;
        case '@':
            strcpy_guess(write, D_31B220);
            write += 2;
            break;
        case 'A':
            strcpy_guess(write, D_31B228);
            write += 2;
            break;
        case 'B':
            strcpy_guess(write, D_31B230);
            write += 2;
            break;
        case 'C':
            strcpy_guess(write, D_31B238);
            write += 2;
            break;
        case 'D':
            strcpy_guess(write, D_31B240);
            write += 2;
            break;
        case 'E':
            strcpy_guess(write, D_31B248);
            write += 2;
            break;
        case 'F':
            strcpy_guess(write, D_31B250);
            write += 2;
            break;
        case 'G':
            strcpy_guess(write, D_31B258);
            write += 2;
            break;
        case 'H':
            strcpy_guess(write, D_31B260);
            write += 2;
            break;
        case 'I':
            strcpy_guess(write, D_31B268);
            write += 2;
            break;
        case 'J':
            strcpy_guess(write, D_31B270);
            write += 2;
            break;
        case 'K':
            strcpy_guess(write, D_31B278);
            write += 2;
            break;
        case 'L':
            strcpy_guess(write, D_31B280);
            write += 2;
            break;
        case 'M':
            strcpy_guess(write, D_31B288);
            write += 2;
            break;
        case 'N':
            strcpy_guess(write, D_31B290);
            write += 2;
            break;
        case 'O':
            strcpy_guess(write, D_31B298);
            write += 2;
            break;
        case 'P':
            strcpy_guess(write, D_31B2A0);
            write += 2;
            break;
        case 'Q':
            strcpy_guess(write, D_31B2A8);
            write += 2;
            break;
        case 'R':
            strcpy_guess(write, D_31B2B0);
            write += 2;
            break;
        case 'S':
            strcpy_guess(write, D_31B2B8);
            write += 2;
            break;
        case 'T':
            strcpy_guess(write, D_31B2C0);
            write += 2;
            break;
        case 'U':
            strcpy_guess(write, D_31B2C8);
            write += 2;
            break;
        case 'V':
            strcpy_guess(write, D_31B2D0);
            write += 2;
            break;
        case 'W':
            strcpy_guess(write, D_31B2D8);
            write += 2;
            break;
        case 'X':
            strcpy_guess(write, D_31B2E0);
            write += 2;
            break;
        case 'Y':
            strcpy_guess(write, D_31B2E8);
            write += 2;
            break;
        case 'Z':
            strcpy_guess(write, D_31B2F0);
            write += 2;
            break;
        case '[':
            strcpy_guess(write, D_31B2F8);
            write += 2;
            break;
        case '\\':
            strcpy_guess(write, D_31B300);
            write += 2;
            break;
        case ']':
            strcpy_guess(write, D_31B308);
            write += 2;
            break;
        case '^':
            strcpy_guess(write, D_31B310);
            write += 2;
            break;
        case '_':
            strcpy_guess(write, D_31B318);
            write += 2;
            break;
        case '`':
            strcpy_guess(write, D_31B320);
            write += 2;
            break;
        case 'a':
            strcpy_guess(write, D_31B328);
            write += 2;
            break;
        case 'b':
            strcpy_guess(write, D_31B330);
            write += 2;
            break;
        case 'c':
            strcpy_guess(write, D_31B338);
            write += 2;
            break;
        case 'd':
            strcpy_guess(write, D_31B340);
            write += 2;
            break;
        case 'e':
            strcpy_guess(write, D_31B348);
            write += 2;
            break;
        case 'f':
            strcpy_guess(write, D_31B350);
            write += 2;
            break;
        case 'g':
            strcpy_guess(write, D_31B358);
            write += 2;
            break;
        case 'h':
            strcpy_guess(write, D_31B360);
            write += 2;
            break;
        case 'i':
            strcpy_guess(write, D_31B368);
            write += 2;
            break;
        case 'j':
            strcpy_guess(write, D_31B370);
            write += 2;
            break;
        case 'k':
            strcpy_guess(write, D_31B378);
            write += 2;
            break;
        case 'l':
            strcpy_guess(write, D_31B380);
            write += 2;
            break;
        case 'm':
            strcpy_guess(write, D_31B388);
            write += 2;
            break;
        case 'n':
            strcpy_guess(write, D_31B390);
            write += 2;
            break;
        case 'o':
            strcpy_guess(write, D_31B398);
            write += 2;
            break;
        case 'p':
            strcpy_guess(write, D_31B3A0);
            write += 2;
            break;
        case 'q':
            strcpy_guess(write, D_31B3A8);
            write += 2;
            break;
        case 'r':
            strcpy_guess(write, D_31B3B0);
            write += 2;
            break;
        case 's':
            strcpy_guess(write, D_31B3B8);
            write += 2;
            break;
        case 't':
            strcpy_guess(write, D_31B3C0);
            write += 2;
            break;
        case 'u':
            strcpy_guess(write, D_31B3C8);
            write += 2;
            break;
        case 'v':
            strcpy_guess(write, D_31B3D0);
            write += 2;
            break;
        case 'w':
            strcpy_guess(write, D_31B3D8);
            write += 2;
            break;
        case 'x':
            strcpy_guess(write, D_31B3E0);
            write += 2;
            break;
        case 'y':
            strcpy_guess(write, D_31B3E8);
            write += 2;
            break;
        case 'z':
            strcpy_guess(write, D_31B3F0);
            write += 2;
            break;
        case '{':
            strcpy_guess(write, D_31B3F8);
            write += 2;
            break;
        case '|':
            strcpy_guess(write, D_31B400);
            write += 2;
            break;
        case '}':
            strcpy_guess(write, D_31B408);
            write += 2;
            break;
        default:
            *write++ = *read;
            *write = 0;
            break;
        }

        read++;
    }

    strcpy_guess(text, converted);

    if (converted)
    {
        delete[] converted;
    }

    return 1;
}

/**
 * @brief Return the receiver's unsigned halfword at offset 0x1050.
 * @param object Receiver containing the halfword.
 * @return Stored halfword.
 */
u16 func_002EE9B0(const FieldClass15B9C0* object)
{
    return object->unk104c.count;
}

/**
 * @brief Store a nonnull pointer in the receiver.
 * @param object Receiver containing the pointer field at offset 0x1254.
 * @param value Pointer to store.
 * @return One if stored, or zero when value is null.
 */
s32 func_002EE9C0(FieldClass15B9C0* object, void* value)
{
    if (value == 0)
    {
        return 0;
    }

    object->unk1254 = value;
    return 1;
}

/**
 * @brief Set or clear one trophy flag.
 * @param flags Trophy flags.
 * @param index Flag index.
 * @param enabled Nonzero to set the flag, zero to clear it.
 */
static inline void set_trophy_flag(LibTrophyFlags* flags, u32 index, s32 enabled)
{
    u32 byte_index = index / 8;
    u32 bit_index = index % 8;
    u8 mask;

    if (enabled)
    {
        mask = 1ULL << bit_index;
        flags->flags.bytes[byte_index] |= mask;
    }
    else
    {
        mask = ~(1ULL << bit_index);
        flags->flags.bytes[byte_index] &= mask;
    }
}

/**
 * @brief Copy the trophy flags read from the card into the system settings.
 * @param object Field object holding the loaded trophy data at unk1220.
 */
void func_002EE9E0(FieldClass15B9C0* object)
{
    if (object->unk1220)
    {
        u8* source = object->unk1220 + 0x4B4;
        LibTrophyFlags* flags = &object->unk280->trophy_flags;
        u8 bits[0x26];

        memset_guess(bits, 0, sizeof(bits));
        memcpy_guess(bits, source, sizeof(bits));

        for (s32 i = 0; i < 300; i++)
        {
            set_trophy_flag(flags, i, bits[i / 8] & (1 << (i % 8)));
        }

        flags->trophy_key = *(s32*)object->unk1220;
        memcpy_guess(&flags->checksum_seed, source + sizeof(bits), 8);
        object->unk280->unk25_bit6 = 1;
        object->unk280->unk18D = 1;
    }
}

// TODO: with conditional rebuilding on, the checksum test folds to xor/sltiu; the game branches to both returns.
#pragma push
#pragma opt_rebuildconditionals off
/**
 * @brief Check whether the trophy data read from the card holds a valid trophy checksum.
 * @param object Field object holding the loaded trophy data at unk1220.
 * @return One when the loaded flags pass their checksum, otherwise zero.
 */
s32 func_002EEB30(FieldClass15B9C0* object)
{
    if (*(s32*)object->unk1220 == 0)
    {
        return 0;
    }

    u8* source = object->unk1220 + 0x4B4;
    u8 bits[0x26];

    memset_guess(bits, 0, sizeof(bits));
    memcpy_guess(bits, source, sizeof(bits));

    LibTrophyFlags* flags = &object->unk1224;

    for (s32 i = 0; i < 300; i++)
    {
        set_trophy_flag(flags, i, bits[i / 8] & (1 << (i % 8)));
    }

    object->unk1224.trophy_key = *(s32*)object->unk1220;
    memcpy_guess(&object->unk1224.checksum_seed, source + sizeof(bits), 8);

    u32 seed = object->unk1224.checksum_seed;
    u32 checksum;
    lib_trophy_flags_checksum(&object->unk1224, &seed, &checksum);

    if (object->unk1224.checksum == checksum)
    {
        return 1;
    }

    return 0;
}
#pragma pop

/**
 * @brief Set the trophy file name and set up a one-file request for the 0x4E2-byte trophy buffer.
 * @param object Field object.
 * @return 1 once set up, 0 when the buffer can't be allocated.
 */
u8 func_002EEC90(FieldClass15B9C0* object)
{
    field_save_set_name(object, D_30ED40, D_31B588);

    if (object->unk1220 == 0)
    {
        object->unk1220 = new (0) u8[0x4E2];

        if (object->unk1220 == 0)
        {
            return 0;
        }
    }

    memset_guess(object->unk1220, 0, 0x4E2);
    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = object->unk1220;
    object->unkF88[0].size = 0x4E2;
    object->unkF88[0].offset = 0;
    object->unkFF8.directory = object->unk100b;
    object->unkFF8.file_count = 1;
    object->unkFF8.unk08 = 0;
    object->unkFF8.files = object->unkF88;
    object->unk121e = 1;
    return 1;
}

/**
 * @brief Read the receiver's byte at offset 0x121E.
 * @param object Receiver containing the byte.
 * @return Stored byte.
 */
u8 func_002EED90(const FieldClass15B9C0* object)
{
    return object->unk121e;
}

/**
 * @brief Get an entry of the object's pointer list.
 * @param object List owner.
 * @param index Zero-based entry index.
 * @return The entry, or null when the index is negative or past the count.
 */
void* func_002EEDA0(FieldClass15B9C0* object, s16 index)
{
    s32 count = object->unk104c.count;

    if (index < 0 || index > count)
    {
        return 0;
    }

    return *(void**)func_002F3250(&object->unk104c, index);
}

/**
 * @brief Append a value to the object's pointer list at 0x104C.
 * @param object List owner.
 * @param value Value to append.
 */
void func_002EEE00(FieldClass15B9C0* object, void* value)
{
    func_002F30A0(&object->unk104c, value);
}

/**
 * @brief Store the halfword and byte state values.
 * @param object State receiver.
 * @param value Value to store in unk105e.
 * @param flag Value to store in unk1060.
 */
void func_002EEE20(FieldClass15B9C0* object, s16 value, u8 flag)
{
    object->unk105e = value;
    object->unk1060 = flag;
}

/**
 * @brief Get a character's name from the field runtime's name table.
 * @param index One-based character slot.
 * @return Stored name, one 24-byte record in resource section four.
 */
char* FieldClass15B9C0::get_character_name(s32 index)
{
    ResidentSystem* system;
    FieldRuntimeSections* sections;
    u8* base;
    system = resident_get_system();
    sections = (FieldRuntimeSections*)resident_get_entry_table(system);
    base = (u8*)resident_find_entry(sections, 4);
    return (char*)(base + 0xC6B0 + (index - 1) * 24);
}

/**
 * @brief Set up a one-file request that reads a listed save's 0x80-byte header.
 * @param object Field object.
 * @param index Index of the save in the directory list at unkF7C.
 * @return 1 once set up, 0 when the index is out of range.
 */
u8 func_002EEE90(FieldClass15B9C0* object, s16 index)
{
    if (index < 0 || index > object->unk105a)
    {
        return 0;
    }

    memset_guess(object->unk100b, 0, sizeof(object->unk100b));
    field_save_set_name(object, (const char*)(object->unkF7C + index * 0x40 + 0x20), 0);
    field_save_clear_files(object);
    memset_guess(object->unk180, 0, sizeof(FieldClass15B9C0Record));
    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = object->unk180;
    object->unkF88[0].size = sizeof(FieldClass15B9C0Record);
    object->unkF88[0].offset = 0;
    object->unkFF8.directory = object->unk100b;
    object->unkFF8.file_count = 1;
    object->unkFF8.unk08 = 0;
    object->unkFF8.files = object->unkF88;
    object->unk1210 = 1;
    return 1;
}

/**
 * @brief Get the object's memory card request.
 * @param object Field object.
 * @return Address of the request.
 */
LibCardFileRequest* func_002EF000(FieldClass15B9C0* object)
{
    return &object->unkFF8;
}

/**
 * @brief Store the selection limit without clamping it.
 * @param object State receiver.
 * @param value New selection limit.
 */
void func_002EF010(FieldClass15B9C0* object, s16 value)
{
    if (value > 50)
    {
        object->unk105a = 50;
    }

    object->unk105a = value;
}

/**
 * @brief Select an index within the stored inclusive limit.
 * @param object State receiver.
 * @param index Requested index.
 * @return One if selected, or zero if outside the range.
 */
s32 func_002EF030(FieldClass15B9C0* object, s16 index)
{
    if (index < 0 || index > object->unk105a)
    {
        return 0;
    }

    object->unk1058 = index;
    return 1;
}


/**
 * @brief Compare the first bytes of two strings.
 * @param a First string, or null.
 * @param b Second string, or null.
 * @param size Byte count.
 * @return Zero when the bytes match; size when either string is null, size + 1 on a mismatch.
 */
static inline s32 header_compare(const char* a, const char* b, s32 size)
{
    if (a == 0 || b == 0)
    {
        return size;
    }

    for (s32 i = 0; i < size; i++)
    {
        if (a[i] != b[i])
        {
            return size + 1;
        }
    }

    return 0;
}

/**
 * @brief Check a header's signature and CRC; the CRC is cleared while it is computed and stays cleared when it fails.
 * @param header Save header.
 * @return Whether both hold.
 */
static inline bool header_valid(FieldClass15B9C0Record* header)
{
    bool ok = false;

    if (header_compare((const char*)D_30ED80, (const char*)header, strlen((const char*)D_30ED80)) == 0)
    {
        u32 crc = header->header_crc;

        if (header->unk4c == 0x65)
        {
            header->unk4c = 0;
        }

        header->header_crc = 0;

        if (crc == save_crc32((u8*)header, sizeof(*header)))
        {
            header->header_crc = crc;
            ok = true;
            header->unk4c = 0x65;
        }
        else
        {
            header->header_crc = 0;
        }
    }

    return ok;
}

/**
 * @brief Validate the loaded header and its data's CRC, then decode the data.
 * @param object Save state.
 * @return Whether the decoder consumed the whole buffer.
 */
u8 func_002EF070(FieldClass15B9C0* object)
{
    if (header_valid(&object->unk100) == 0)
    {
        return 0;
    }

    u32 crc = object->unk100.data_crc;
    u32 actual = save_crc32(object->unk2b8, object->unk100.data_size);

    if (actual != crc)
    {
        return 0;
    }

    object->unk120c = object->unk100.unk50;
    s32 size = func_002F0750(object, object->unk2b8, object->unk2a4, 0);
    return size == object->unk2a4;
}

/**
 * @brief Validate the loaded header and the second buffer's CRC, then decode it; the buffer is freed on failure.
 * @param object Save state.
 * @param mode Unused.
 * @return One when the data decoded completely, zero otherwise.
 */
u8 func_002EF2B0(FieldClass15B9C0* object, s32 mode)
{
    if (header_valid(&object->unk100) == 0)
    {
        return 0;
    }

    u32 crc = object->unk100.data_crc;
    u32 actual = save_crc32(object->unk2b0, object->unk100.data_size);

    if (actual != crc)
    {
        if (object->unk2b0)
        {
            delete[] object->unk2b0;
            object->unk2b0 = 0;
        }

        return 0;
    }

    object->unk120c = object->unk100.unk50;

    s32 size = func_002F0750(object, object->unk2b0, object->unk2a4, 0);

    if (size != object->unk2a4)
    {
        if (object->unk2b0)
        {
            delete[] object->unk2b0;
            object->unk2b0 = 0;
        }

        return 0;
    }

    return 1;
}

/**
 * @brief Validate the kept header copy and mark it valid (0x65 at 0x4C) when it passes.
 * @param object Save state.
 * @return One when the header is valid, zero otherwise.
 */
u8 func_002EF520(FieldClass15B9C0* object)
{
    if (header_valid(object->unk180) == 0)
    {
        return 0;
    }

    object->unk180->unk4c = 0x65;
    return 1;
}

/** Resident entry 6 as the save code sees it: the loader buffer, its commands and the saved positions. */
struct FieldSaveEntry6
{
    /** @brief Clear the commands and positions, and reset the loader buffer. */
    void reset()
    {
        memset_guess(commands, 0, sizeof(commands));
        memset_guess(positions, 0, sizeof(positions));
        position_count = 0;
        command_count = 0;
        unk17e4 = 0;
        buffer.func_003F5AC0();
    }

    /**
     * @brief Append a position while there is room.
     * @param position Position to append.
     */
    void add_position(const FieldVec4A& position)
    {
        if (position_count < 0x100)
        {
            positions[position_count] = position;
            position_count++;
        }
    }

    u32 unk00;
    LibClass3F5B80 buffer;
    u32 unk798;
    u8 commands[0x40];
    u8 unk7dc[4];
    FieldVec4A positions[0x100];
    s16 position_count;
    u8 command_count;
    u8 state;
    u8 unk17e4;
    u8 unk17e5[0xB];
};

/** The saved field block as the loader reads it back: where the player stood. */
struct FieldSaveWorld
{
    u8 unk0000[0xC7A4];
    s32 unkC7A4;
    float unkC7A8;
    u8 unkC7AC[4];
    float position[3];
    float unkC7BC;
    u8 unkC7C0[0x1320];
};

/** Partial menu runtime shared through D_001B643C. */
struct FieldSaveMenuRuntime
{
    u8 unk00[0xC];
    struct FieldSaveMenu* menu;
};

/** Partial menu the loader checks before restoring the colour unlock level. */
struct FieldSaveMenu
{
    /**
     * @brief Report whether the menu is busy.
     * @return Whether offset 0x2D is set.
     */
    bool busy() const
    {
        return unk2d;
    }

    u8 unk00[0x2D];
    u8 unk2d;
};

extern "C" FieldSaveMenuRuntime* D_001B643C;

extern "C" void func_4587C0(LibSystemSettings* settings);

/**
 * @brief Seal a record: encode its fields, then give it a new key and checksum. A record already sealed is kept, and
 * one with any other mark is cleared.
 * @param record Record to seal.
 */
static inline void reseal_record(LibSealedRecord* record)
{
    s32 i;

    if (record->sealed == 0)
    {
        record->sealed = LIB_RECORD_SEALED;
        record->unk00 ^= LIB_RECORD_XOR_BYTE;
        record->unk02 ^= LIB_RECORD_XOR_HALFWORD;
        record->unk04 ^= LIB_RECORD_XOR_WORD;
        record->unk08 ^= LIB_RECORD_XOR_WORD;
        record->unk0C ^= LIB_RECORD_XOR_WORD;
        record->unk10 ^= LIB_RECORD_XOR_WORD;
        record->unk14 ^= LIB_RECORD_XOR_WORD;
        record->unk18 ^= LIB_RECORD_XOR_WORD;
        record->unk1C ^= LIB_RECORD_XOR_WORD;
        record->unk20 ^= LIB_RECORD_XOR_WORD;
        record->unk24 ^= LIB_RECORD_XOR_WORD;
        record->unk28 ^= LIB_RECORD_XOR_WORD;
        record->unk2C ^= LIB_RECORD_XOR_WORD;
        record->unk30 ^= LIB_RECORD_XOR_WORD;
        record->unk34 ^= LIB_RECORD_XOR_WORD;
        record->unk38 ^= LIB_RECORD_XOR_WORD;
        record->unk3C ^= LIB_RECORD_XOR_WORD;
        record->unk40 ^= LIB_RECORD_XOR_WORD;
        record->unk44 ^= LIB_RECORD_XOR_WORD;
        record->unk48 ^= LIB_RECORD_XOR_WORD;
        record->unk4C ^= LIB_RECORD_XOR_WORD;
        record->unk50 ^= LIB_RECORD_XOR_WORD;
        record->unk54 ^= LIB_RECORD_XOR_WORD;
        record->unk58 ^= LIB_RECORD_XOR_WORD;

        for (i = 0; i < LIB_RECORD_ENCODED_TAIL_SIZE; i++)
        {
            record->encoded_tail[i] ^= LIB_RECORD_XOR_BYTE;
        }

        record->key = resident_next_random_word();
        record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
    }
    else if (record->sealed != LIB_RECORD_SEALED)
    {
        memset_guess(record, 0, sizeof(LibSealedRecord));
    }
}

/**
 * @brief Read the colour unlock level when the settings' extra block passes its checksum.
 * @param settings System settings.
 * @return The level, or zero when the checksum fails.
 */
static inline u8 checked_color_unlock_level(LibSystemSettings* settings)
{
    u8* start = &settings->extra_checksum_start;

    if (settings->extra_checksum != lib_compute_checksum(settings->extra_key, start, (u8*)&settings->extra_checksum - start))
    {
        return 0;
    }

    return settings->color_unlock_level;
}

/**
 * @brief Read the play time when the settings block passes its checksum.
 * @param settings System settings.
 * @return Play time in seconds, or zero when the checksum fails.
 */
static inline u32 checked_seconds(LibSystemSettings* settings)
{
    u16 checksum = settings->checksum;

    if (checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->unk2C ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Reset resident entry 6 and add back the positions saved with it.
 * @param object Save state.
 */
static inline void restore_positions(FieldClass15B9C0* object)
{
    ((FieldSaveEntry6*)object->unk290)->reset();
    FieldSaveEntry6* saved = (FieldSaveEntry6*)object->unk2b0;
    u8 count = saved->position_count;

    for (s32 i = 0; i < count; i++)
    {
        ((FieldSaveEntry6*)object->unk290)->add_position(saved->positions[i]);
    }
}

/**
 * @brief Load the decoded save data: the sealed record alone when only that was saved, otherwise the system settings,
 * character records, party data, resident entries and loader positions, keeping the higher colour unlock level.
 * @param object Save state.
 * @return One when the data was loaded, zero when it failed to decode.
 */
u8 func_002EF6B0(FieldClass15B9C0* object)
{
    s32 i;
    LibSealedRecord* record;
    LibSystemSettings* settings;
    s32 size;
    u8* start;
    u8 level;
    s32 record_offset;
    s32 j;
    s32 party_offset;

    if (func_002EF2B0(object, 0) == 0)
    {
        return 0;
    }

    u8* data = object->unk2b0;

    if (object->unk124d)
    {
        object->unk2b0 += 0xD4;
        record = &object->unk280->sealed_record;
        memcpy_guess(record, object->unk2b0, sizeof(LibSealedRecord));
        reseal_record(record);
        u16 checksum = record->checksum;
        s32 length = (u8*)&record->checksum - (u8*)record;

        if (checksum == lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, length))
        {
            record->unk00 = 0 ^ LIB_RECORD_XOR_BYTE;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, length);
        }
    }
    else
    {
        level = checked_color_unlock_level(object->unk280);
        memcpy_guess(object->unk280, data, 0x1A8);
        record = &object->unk280->sealed_record;
        reseal_record(record);
        resident_input_set_seconds(g_input_system, checked_seconds((LibSystemSettings*)data));
        object->unk2b0 += 0x1A8;

        for (i = 0, record_offset = 0; i < 8; i++, record_offset += 0xC4)
        {
            memcpy_guess((u8*)object->unk284 + record_offset, object->unk2b0, 0xC4);
            object->unk2b0 += 0xC4;
        }

        for (j = 0, party_offset = 0; j < 8; j++, party_offset += 0x114)
        {
            memcpy_guess((u8*)object->unk288 + party_offset, object->unk2b0, 0x114);
            object->unk2b0 += 0x114;
        }

        FieldSaveWorld* world = (FieldSaveWorld*)object->unk2b0;
        memcpy_guess((void*)object->unk28c, world, sizeof(FieldSaveWorld));
        object->unk2b0 += sizeof(FieldSaveWorld);
        object->unk1070 = object->unk100.unk40;
        float* position = world->position;
        object->unk1080.x = position[0];
        object->unk1080.y = position[1];
        object->unk1080.z = position[2];
        object->unk1080.w = 1.0f;
        object->unk1090 = world->unkC7A8;
        object->unk1094 = world->unkC7BC;
        object->unk1098 = world->unkC7A4;
        restore_positions(object);

        object->unk2b0 += 0x17F0;
        memcpy_guess((void*)object->unk294, object->unk2b0, 0x5C);
        object->unk2b0 += 0x5C;
        memcpy_guess(object->unk298, object->unk2b0, 0x117C4);
        object->unk2b0 += 0x117C4;
        memcpy_guess((void*)object->unk29c, object->unk2b0, 0xA0);
        object->unk2b0 += 0xA0;

        if (D_001B643C->menu && D_001B643C->menu->busy() == false && !((u8*)object->unk1254)[0x50])
        {
            if (checked_color_unlock_level(object->unk280) < level && !(0 > level || level >= 4))
            {
                settings = object->unk280;
                start = &settings->extra_checksum_start;
                size = (u8*)&settings->extra_checksum - start;

                if (settings->extra_checksum == lib_compute_checksum(settings->extra_key, start, size))
                {
                    settings->color_unlock_level = level;
                    settings->extra_key = resident_next_random_word();
                    settings->extra_checksum = lib_compute_checksum(settings->extra_key, start, size);
                }
            }
        }
    }

    object->unk280->unk188 = object->unk100.unk58;
    func_4587C0(object->unk280);
    return 1;
}

/**
 * @brief Load step run before a card transfer: name the selected slot and request its header and data files.
 * @param object Field object.
 * @return Nonzero when the transfer can start.
 */
u8 func_002EFFF0(FieldClass15B9C0* object)
{
    if (object->unk1058 < 0 || object->unk1058 > 48)
    {
        return 0;
    }

    FieldClass15B9C0Entry* entry = *(FieldClass15B9C0Entry**)func_002F3250(&object->unk104c, object->unk1058);

    if (entry == 0)
    {
        return 0;
    }

    object->unk1248 = entry->data_size;
    memset_guess(object->unk100b, 0, sizeof(object->unk100b));
    field_save_set_name(object, (const char*)(object->unkF7C + object->unk1058 * 0x40 + 0x20), 0);
    memset_guess(&object->unk100, 0, sizeof(object->unk100));
    memset_guess(object->unkF84, 0, 0x3C4);
    memset_guess(object->unk2b0, 0, object->unk2a4);

    if (object->unk124c)
    {
        memset_guess(object->unk2b4, 0, object->unk2a4);
        object->unk2b8 = object->unk2b4;
    }

    object->unkF88[0].name = object->unk100b;
    object->unkF88[0].data = &object->unk100;
    object->unkF88[0].size = sizeof(object->unk100);
    object->unkF88[0].offset = 0;
    object->unkF88[1].name = object->unk100b;

    if (object->unk124c)
    {
        object->unkF88[1].data = object->unk2b8;
    }
    else
    {
        object->unkF88[1].data = object->unk2b0;
    }

    object->unkF88[1].size = object->unk1248;
    object->unkF88[1].offset = sizeof(object->unk100);
    object->unkFF8.directory = object->unk100b;
    object->unkFF8.file_count = 2;
    object->unkFF8.unk08 = 0;
    object->unkFF8.files = object->unkF88;
    object->unk1009 = 1;
    return 1;
}

/**
 * @brief Regenerate the 55 words of a subtractive random table.
 * @param random Random state.
 */
static inline void refresh_random_table(FieldRandomTable* random)
{
    for (s32 i = 1; i <= 24; i++)
    {
        random->table[i] -= random->table[i + 31];
    }

    for (s32 i = 25; i <= 55; i++)
    {
        random->table[i] -= random->table[i - 24];
    }
}

/**
 * @brief Seed the object's subtractive random sequence used to scramble the save data.
 * @param object Field object.
 * @param seed Seed.
 */
void func_002F0190(FieldClass15B9C0* object, u32 seed)
{
    object->unk1128.table[55] = seed;
    u32 value = 1;

    for (s32 i = 1; i <= 54; i++)
    {
        s32 index = (21 * i) % 55;
        object->unk1128.table[index] = value;
        value = seed - value;
        seed = object->unk1128.table[index];
    }

    refresh_random_table(&object->unk1128);
    refresh_random_table(&object->unk1128);
    refresh_random_table(&object->unk1128);
    object->unk1128.index = 55;
}

/**
 * @brief Advance the object's subtractive random sequence and return its next word.
 * @param random Random state.
 * @return Next word.
 */
static inline u32 next_random_word(FieldRandomTable* random)
{
    if (++random->index > 55)
    {
        refresh_random_table(random);
        random->index = 1;
    }

    return random->table[random->index];
}

/**
 * @brief Fold a random word into the byte the save data is scrambled with.
 * @param random Random state.
 * @return Scramble byte.
 */
static inline u8 next_scramble_byte(FieldRandomTable* random)
{
    u32 word = next_random_word(random);
    return word ^ (word >> 8) ^ (word >> 16) ^ (word << 24) ^ 0xAA;
}

/**
 * @brief Encode or decode the save data: zero runs are packed as (0, 0, length - 2) and every byte is scrambled
 * with the seeded random sequence. Data that would not shrink is kept unpacked.
 * @param object Field object to save.
 * @param data Save data buffer, rewritten in place.
 * @param length Buffer size.
 * @param encode One to encode with a new seed, zero to decode with the stored one.
 * @return Resulting byte count, or -1 when the work buffer cannot be allocated.
 */
s32 func_002F0750(FieldClass15B9C0* object, u8* data, u32 length, u8 encode)
{
    func_004339F0();

    if (encode == 1)
    {
        object->unk120c = resident_next_random_word();
        func_002F0190(object, object->unk120c);
    }
    else
    {
        func_002F0190(object, object->unk120c);
    }

    u8* buffer = new (0) u8[object->unk2a4];

    if (buffer == 0)
    {
        return -1;
    }

    memset_guess(buffer, 0, object->unk2a4);
    s32 count = 0;
    s32 size = length;

    if (encode)
    {
        bool packed = true;
        s32 zeros = 0;

        for (s32 i = 0; i < size; i++)
        {
            if (data[i] == 0)
            {
                zeros++;

                if (zeros >= 0x101)
                {
                    buffer[count] = 0;
                    buffer[count + 1] = 0;
                    buffer[count + 2] = zeros - 2;
                    count += 3;
                    zeros = 0;
                }
            }
            else
            {
                if (zeros >= 2)
                {
                    buffer[count] = 0;
                    buffer[count + 1] = 0;
                    buffer[count + 2] = zeros - 2;
                    count += 3;
                    zeros = 0;
                }
                else if (zeros == 1)
                {
                    zeros = 0;
                    buffer[count] = 0;
                    count++;
                }

                buffer[count] = data[i];
                count++;
            }

            if (count >= size - 8)
            {
                memcpy_guess(buffer, data, size);
                packed = false;
                count = size;
                break;
            }
        }

        if (packed == true)
        {
            if (zeros >= 2)
            {
                buffer[count++] = 0;
                buffer[count++] = 0;
                buffer[count++] = zeros - 2;
            }
            else if (zeros == 1)
            {
                buffer[count] = 0;
                count++;
            }
        }

        for (s32 i = 0; i < size; i++)
        {
            u8 mask = next_scramble_byte(&object->unk1128);
            data[i] = mask ^ buffer[i];
        }

        object->unk80.unk7c = packed;
    }
    else
    {
        bool packed = object->unk100.unk7c != 0;

        for (s32 i = 0; i < size; i++)
        {
            u8 mask = next_scramble_byte(&object->unk1128);
            buffer[i] = mask ^ data[i];
        }

        if (packed)
        {
            s32 i = 0;

            do
            {
                if (buffer[i] == 0 && buffer[i + 1] == 0)
                {
                    s32 length = buffer[i + 2] + 2;
                    i += 3;

                    for (s32 j = 0; j < length; j++)
                    {
                        data[count++] = 0;

                        if (count >= size)
                        {
                            break;
                        }
                    }
                }
                else
                {
                    data[count] = buffer[i];
                    i++;
                    count++;
                }
            } while (count < size);
        }
        else
        {
            memcpy_guess(data, buffer, size);
        }

        count = size;
    }

    if (buffer)
    {
        delete[] buffer;
    }

    return count;
}

/**
 * @brief Check a save header's signature and CRC.
 * @param object Save state (unused).
 * @param record Header to check.
 * @return Whether both hold.
 */
bool func_002F0D90(FieldClass15B9C0* object, FieldClass15B9C0Record* record)
{
    return header_valid(record);
}

/**
 * @brief Fill the icon.sys buffer: header, title with the slot number, play time and area name, lights and icons.
 * @param object Field object to save.
 * @return One.
 */
s32 func_002F0EF0(FieldClass15B9C0* object)
{
    memset_guess(object->unkF80, 0, sizeof(LibIconSys));
    object->unkF80->magic[0] = 'P';
    object->unkF80->magic[1] = 'S';
    object->unkF80->magic[2] = '2';
    object->unkF80->magic[3] = 'D';
    char title[sizeof(object->unkF80->title)];
    char text[sizeof(object->unkF80->title)];
    memset_guess(title, 0, sizeof(title));
    memset_guess(text, 0, sizeof(text));
    strcpy_guess(title, D_30EDC0);
    memset_guess(text, 0, sizeof(text));
    sprintf_guess(text, D_31B590, object->unk105e);
    func_002EDFD0(object, text);
    strcat(title, text);
    memset_guess(text, 0, sizeof(text));
    FieldDuration duration;
    u32 seconds = resident_input_get_seconds(g_input_system);
    duration.set_seconds(seconds);
    LibSystemSettings* settings = object->unk280;
    u16 checksum = settings->checksum;
    s32 size = (u8*)&settings->checksum - &settings->checksum_start;

    if (checksum == lib_compute_checksum(settings->key, &settings->checksum_start, size))
    {
        settings->unk2C = seconds ^ LIB_RECORD_XOR_WORD;
        settings->key = resident_next_random_word();
        settings->checksum = lib_compute_checksum(settings->key, &settings->checksum_start, size);
    }

    s16 hours = duration.hour_digit(0);
    s16 minutes = duration.minute_digit(0);
    sprintf_guess(text, D_31B598, hours, minutes);
    func_002EDFD0(object, text);
    strcat(title, text);
    strcat(title, D_30EF70[(s16)g_field_context_ref->context->unk08->unkb8]);
    strcpy_guess(object->unkF80->title, title);
    object->unkF80->title_line_offset = 0x1E;
    object->unkF80->background_alpha = 0x40;
    memcpy_guess(object->unkF80->background_colors, D_30EEC0, sizeof(object->unkF80->background_colors));
    memcpy_guess(object->unkF80->light_directions, D_30EF00, sizeof(object->unkF80->light_directions));
    memcpy_guess(object->unkF80->light_colors, D_30EF30, sizeof(object->unkF80->light_colors));
    memcpy_guess(object->unkF80->ambient_color, D_30EF60, sizeof(object->unkF80->ambient_color));
    memcpy_guess(object->unkF80->list_icon, D_30EE40, strlen(D_30EE40));
    memcpy_guess(object->unkF80->copy_icon, D_30EE40, strlen(D_30EE40));
    memcpy_guess(object->unkF80->delete_icon, D_30EE40, strlen(D_30EE40));
    return 1;
}

/** Resident entry 4 as the save code sees it: only the flag it sets for the 0x321 area. */
struct FieldSaveEntry4
{
    u8 unk00[0x8E];

    /**
     * @brief Test flag bits.
     * @param mask Bits to test.
     * @return Whether any is set.
     */
    bool test_flags(u8 mask) const
    {
        if (flags & mask)
        {
            return true;
        }

        return false;
    }

    u8 flags;
};

/**
 * @brief Get resident entry 4.
 * @return Entry 4.
 */
static inline FieldSaveEntry4* save_entry4()
{
    return (FieldSaveEntry4*)resident_find_entry(resident_get_entry_table(resident_get_system()), 4);
}

/**
 * @brief Read the sealed record's halfword when the record passes its checksum.
 * @param record Sealed record.
 * @return Decoded halfword, or zero when the checksum fails.
 */
static inline u16 save_sealed_halfword(LibSealedRecord* record)
{
    if (record->checksum != lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
    {
        return 0;
    }

    return record->unk02 ^ LIB_RECORD_XOR_HALFWORD;
}

/**
 * @brief Read the settings' play time when its block passes its checksum.
 * @param settings System settings.
 * @return Play time in seconds, or zero when the checksum fails.
 */
static inline u32 save_settings_seconds(LibSystemSettings* settings)
{
    if (settings->checksum != lib_compute_checksum(settings->key, &settings->checksum_start, (u8*)&settings->checksum - &settings->checksum_start))
    {
        return 0;
    }

    return settings->unk2C ^ LIB_RECORD_XOR_WORD;
}

/**
 * @brief Reset resident entry 6 and add back the positions saved with it.
 * @param object Save state.
 */
static inline void restore_saved_positions(FieldClass15B9C0* object)
{
    ((FieldSaveEntry6*)object->unk290)->reset();
    FieldSaveEntry6* saved = (FieldSaveEntry6*)object->unk2b8;
    u8 count = saved->position_count;

    for (s32 i = 0; i < count; i++)
    {
        ((FieldSaveEntry6*)object->unk290)->add_position(saved->positions[i]);
    }
}

/**
 * @brief Write the save data that follows the header: the system settings, character records, party data, the
 * resident entries and the loader positions. When saving over a loaded game, the loaded settings and entries come
 * back first.
 * @param object Field object to save.
 * @param data Save data buffer.
 * @return Byte count written, or -1 when the work buffer cannot be allocated.
 */
s32 func_002F11F0(FieldClass15B9C0* object, u8* data)
{
    u16 sealed;
    u8* cursor;
    LibSealedRecord* record;
    u8* buffer;
    LibSystemSettings* settings;
    LibSystemSettings* current;
    u32 seconds;
    s32 size;

    if ((u16)g_field_context_ref->context->unk08->unkb8 == 0x321 && !save_entry4()->test_flags(8))
    {
        // TODO: Only matches with the cursor reused here; find the real local.
        cursor = (u8*)save_entry4();
        ((FieldSaveEntry4*)cursor)->flags = (((FieldSaveEntry4*)cursor)->flags & ~8) | 8;
    }

    void* block = new (0) u8[object->unk2a4];
    buffer = static_cast<u8*>(block);

    if (!buffer)
    {
        return -1;
    }

    memset_guess(block, 0, object->unk2a4);
    cursor = data;

    if (object->unk124c && object->unk2b8)
    {
        sealed = save_sealed_halfword(&object->unk280->sealed_record);
        LibSystemSettings* loaded = (LibSystemSettings*)object->unk2b8;
        memcpy_guess(object->unk280, loaded, 0x1A8);
        resident_input_set_seconds(g_input_system, save_settings_seconds(loaded));
        object->unk2b8 += 0x1A8;

        for (s32 i = 0; i < 8; i++)
        {
            memcpy_guess(&object->unk284[i], object->unk2b8, 0xC4);
            object->unk2b8 += 0xC4;
        }

        for (s32 i = 0; i < 8; i++)
        {
            memcpy_guess((u8*)object->unk288 + i * 0x114, object->unk2b8, 0x114);
            object->unk2b8 += 0x114;
        }

        memcpy_guess((void*)object->unk28c, object->unk2b8, 0xDAE0);
        object->unk2b8 += 0xDAE0;
        restore_saved_positions(object);
        object->unk2b8 += 0x17F0;
        memcpy_guess((void*)object->unk294, object->unk2b8, 0x5C);
        object->unk2b8 += 0x5C;
        memcpy_guess(object->unk298, object->unk2b8, 0x117C4);
        object->unk2b8 += 0x117C4;
        memcpy_guess((void*)object->unk29c, object->unk2b8, 0xA0);
        object->unk2b8 += 0xA0;
    }

    if (!object->unk2a0)
    {
        object->unk2a0 = 0x1A8;
    }

    if (object->unk124c)
    {
        settings = object->unk280;

        if (settings->sealed_record.checksum == lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record,
                                                                     (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record))
        {
            settings->sealed_record.unk00 = 1 ^ LIB_RECORD_XOR_BYTE;
            settings->sealed_record.key = resident_next_random_word();
            settings->sealed_record.checksum = lib_compute_checksum(settings->sealed_record.key * LIB_RECORD_CHECKSUM_KEY_FACTOR, &settings->sealed_record,
                                                                    (u8*)&settings->sealed_record.checksum - (u8*)&settings->sealed_record);
        }

        record = &object->unk280->sealed_record;

        if (record->checksum == lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record))
        {
            record->unk02 = sealed ^ LIB_RECORD_XOR_HALFWORD;
            record->key = resident_next_random_word();
            record->checksum = lib_compute_checksum(record->key * LIB_RECORD_CHECKSUM_KEY_FACTOR, record, (u8*)&record->checksum - (u8*)record);
        }
    }

    seconds = resident_input_get_seconds(g_input_system);
    current = object->unk280;
    u16 checksum = current->checksum;
    size = (u8*)&current->checksum - &current->checksum_start;

    if (checksum == lib_compute_checksum(current->key, &current->checksum_start, size))
    {
        current->unk2C = seconds ^ LIB_RECORD_XOR_WORD;
        current->key = resident_next_random_word();
        current->checksum = lib_compute_checksum(current->key, &current->checksum_start, size);
    }

    memcpy_guess(cursor, object->unk280, object->unk2a0);
    cursor += object->unk2a0;

    for (s32 i = 0; i < 8; i++)
    {
        memcpy_guess(cursor, &object->unk284[i], 0xC4);
        cursor += 0xC4;
    }

    for (s32 i = 0; i < 8; i++)
    {
        memcpy_guess(cursor, (u8*)object->unk288 + i * 0x114, 0x114);
        cursor += 0x114;
    }

    memcpy_guess(cursor, (void*)object->unk28c, 0xDAE0);
    cursor += 0xDAE0;
    memcpy_guess(cursor, (void*)object->unk290, 0x17F0);
    cursor += 0x17F0;
    memcpy_guess(cursor, (void*)object->unk294, 0x5C);
    cursor += 0x5C;
    memcpy_guess(cursor, object->unk298, 0x117C4);
    cursor += 0x117C4;
    memcpy_guess(cursor, (void*)object->unk29c, 0xA0);
    cursor += 0xA0;
    s32 written = cursor - data;

    if (buffer)
    {
        delete[] buffer;
    }

    return written;
}

/**
 * @brief Fill the save header (signature, leader name, seed, slot, play time, party codes and file CRCs) and write
 * the save data after it.
 * @param object Field object to save.
 * @param data Save data buffer.
 * @return Byte count written.
 */
s32 func_002F17F0(FieldClass15B9C0* object, u8* data)
{
    FieldDuration duration;
    duration.load_play_time();
    strcpy_guess(object->unk80.signature, (const char*)D_30ED80);
    strcpy_guess(object->unk80.name, object->get_character_name(1));
    object->unk80.header_crc = 0;
    object->unk80.data_crc = 0;
    object->unk80.unk30 = 0;
    u32 seed;
    u8 code;

    do
    {
        seed = resident_next_random_word();
    } while (seed == 0);

    object->unk280->unk188 = seed;
    object->unk80.unk58 = seed;
    object->unk80.unk34 = object->unk105e;
    object->unk1064 = object->unk80.unk34;
    object->unk80.unk38 = duration.get_seconds();
    object->unk80.unk3c = object->unk1068;

    if (!object->unk124c)
    {
        object->unk80.unk40 = g_field_context_ref->context->unk08->unkb8;

        for (s32 i = 0; i < 8; i++)
        {
            LibCharacterRecord* record = &object->unk284[i];
            s32 id = record->character_id;

            if (record->stat_limit_type == 0 && id != 0)
            {
                code = id;
            }
            else
            {
                code = 0;
            }

            if (code > 0 && (character_flags(record) & 5))
            {
                code += 0x10;
            }

            object->unk80.unk60[i] = code;
        }
    }
    else
    {
        object->unk80.unk40 = object->unk100.unk40;
        object->unk80.unk38 = object->unk100.unk38;
        memcpy_guess(object->unk80.name, object->unk100.name, sizeof(object->unk80.name));

        for (s32 i = 0; i < 8; i++)
        {
            object->unk80.unk60[i] = object->unk100.unk60[i];
        }
    }

    object->unk80.header_size = sizeof(object->unk80);
    u8* cursor = data;
    s32 size = func_002F11F0(object, cursor);
    object->unk80.unk30 = size;
    cursor += size;
    s32 written = cursor - data;

    if (!object->unk124c)
    {
        object->unk80.unk44 = save_crc32((u8*)object->unkF84, 0x3C4);
        object->unk80.unk48 = save_crc32((u8*)object->unk1120, object->unk1124);
    }

    return written;
}
}
