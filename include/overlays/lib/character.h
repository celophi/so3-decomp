#ifndef SO3_OVERLAYS_LIB_CHARACTER_H
#define SO3_OVERLAYS_LIB_CHARACTER_H

#include "types.h"
#include "main/item_category.h"
#include "main/main.h"
#include "include_asm.h"
#include "main/resident_data.h"
#include "main/entry_table.h"
#include "main/system.h"
#include "main/utility.h"
#include "main/input.h"
#include "sdk/main/libm_guess_0013F3E0.h"
#include "ee.h"
#include "sdk/main/libdma_0012B2C8.h"
#include "sdk/main/libc_guess_0013A4C0.h"
#include "sdk/main/libc_guess_0013C948.h"
#include "clamp.h"
#include "main/sound.h"
#include "main/sound_stream.h"
#include "main/stream_thread.h"
#include "sdk/main/libc_guess_00137290.h"
#include "sdk/main/libc_0013C6D0.h"
#include "sdk/main/libc_0013CA60.h"
#include "sdk/main/libkernl_00121940.h"

#ifdef __cplusplus
struct FieldRecord;
struct ItemCreationAllocationRecord;
struct ItemCreationCategoryDefinition;
struct LibFactorCounts;
struct LibProtectedStatEntry;
struct ResidentObject1B64F8;
#else
typedef struct FieldRecord FieldRecord;
typedef struct ItemCreationAllocationRecord ItemCreationAllocationRecord;
typedef struct ItemCreationCategoryDefinition ItemCreationCategoryDefinition;
typedef struct LibFactorCounts LibFactorCounts;
typedef struct LibProtectedStatEntry LibProtectedStatEntry;
typedef struct ResidentObject1B64F8 ResidentObject1B64F8;
#endif

#define LIB_CODE_LIST_ENTRY_COUNT 32

#define LIB_ALLOCATION_COUNT 3000
#define LIB_GAME_STATE_RECORD0C_COUNT 38
#define LIB_GAME_STATE_RECORD34_COUNT 12
#define LIB_GAME_STATE_TIMER_COUNT 32
#define LIB_GAME_STATE_BITSET_COUNT 11
#ifdef __cplusplus

#define LIB_COUNTED_FACTOR_COUNT 40
#endif
typedef ItemCreationCategoryDefinition LibCategoryDefinition;

/** Checksum-protected 0xC4-byte character statistics record. */
typedef struct LibCharacterRecord
{
    s16 character_id;
    s16 stat_limit_type;
    s16 encoded_level;
    s16 encoded_base_level;
    u32 encoded_flags;
    s32 encoded_experience;
    u32 encoded_base_hp;
    u32 encoded_max_hp;
    u32 encoded_hp;
    u32 encoded_base_mp;
    u32 encoded_max_mp;
    u32 encoded_mp;
    float unk28;
    float scaled_max_fury;
    float scaled_fury;
    s32 encoded_base_attack;
    s32 encoded_effective_attack;
    s32 encoded_attack;
    s32 encoded_base_defense;
    s32 encoded_effective_defense;
    s32 encoded_defense;
    s32 encoded_base_agility;
    s32 encoded_effective_agility;
    s32 encoded_agility;
    s32 encoded_base_hit;
    s32 encoded_effective_hit;
    s32 encoded_hit;
    s32 encoded_base_intelligence;
    s32 encoded_effective_intelligence;
    s32 encoded_intelligence;
    s16 encoded_base_knockback_power;
    s16 encoded_effective_knockback_power;
    s16 encoded_knockback_power;
    s16 encoded_base_knockback_resistance;
    s16 encoded_effective_knockback_resistance;
    s16 encoded_knockback_resistance;
    s16 encoded_base_critical_rate;
    s16 encoded_effective_critical_rate;
    s16 encoded_critical_rate;
    s32 level_checksum;
    u32 flags_experience_checksum;
    u32 hp_checksum;
    u32 mp_checksum;
    s32 attack_checksum;
    s32 defense_checksum;
    s32 agility_checksum;
    s32 hit_checksum;
    s32 knockback_power_checksum;
    u32 checksum_salt;
    s32 critical_rate_checksum;
    s32 knockback_resistance_checksum;
    s32 unkb4[3];
    s32 unkc0;
} LibCharacterRecord;

/** Checksum-protected 0x114-byte character equipment and skill record. */
typedef struct LibCharacterEquipment
{
    s16 encoded_base_luck;
    s16 encoded_effective_luck;
    s16 encoded_luck;
    s16 encoded_base_stamina;
    s16 encoded_effective_stamina;
    s16 encoded_stamina;
    s16 encoded_equipment_slot_count;
    s16 encoded_slot_limit;
    s16 encoded_equipment_ids[4];
    s16 encoded_sp;
    s16 encoded_cp;
    u8 unk1c[4];
    char character_name[24];
    u8 battle_strategy;
    u8 previous_battle_strategy;
    u8 unk3a;
    u8 encoded_anti_attack_aura_mask;
    u8 encoded_status_skill_levels[5];
    u8 encoded_battle_skill_indices[6];
    u8 encoded_tactical_skill_states[7];
    s16 encoded_symbology_mastery[32];
    s16 encoded_battle_skill_mastery[42];
    u8 elemental_damage_responses[4];
    u8 attack_element_mask;
    u8 character_resource_variant;
    u32 luck_checksum;
    u32 stamina_checksum;
    u32 equipment_checksum;
    u32 sp_cp_checksum;
    u32 symbology_mastery_checksum;
    u32 battle_skill_mastery_checksum;
    u32 tactical_skill_states_checksum;
    u32 battle_skill_indices_checksum;
    u32 status_skill_levels_checksum;
    u32 checksum_salt;
    u32 unk110;
} LibCharacterEquipment;

/** Two-byte entry of a LibCodeList; only its first byte is searched. */
typedef struct LibCodeListEntry
{
    u8 code;
    u8 unk01;
} LibCodeListEntry;

/** One of the ten 0x42-byte code lists at D_001B64CC. */
typedef struct LibCodeList
{
    LibCodeListEntry entries[LIB_CODE_LIST_ENTRY_COUNT];
    u8 unk40[2];
} LibCodeList;

/** One of the ten 0x56-byte code tables at D_001B64D0. */
typedef struct LibCodeTable
{
    LibCodeListEntry high_codes[26];
    LibCodeListEntry low_codes[16];
    u8 unk54[2];
} LibCodeTable;

/** Packed allocation view with the four-bit equipped owner spanning bytes C and D. */
typedef struct LibAllocationEquipmentView
{
    u8 unk00[12];
    u16 modification_number : 7;
    u16 equipped_owner : 4;
    u16 unk0d_high : 5;
    u16 checksum;
} LibAllocationEquipmentView;

/** Previous and next one-based allocation IDs in a resident category list. */
typedef struct LibInventoryAllocationLinks
{
    s16 previous;
    s16 next;
} LibInventoryAllocationLinks;

/** Twelve-byte game state record. */
typedef struct LibGameStateRecord0C
{
    u32 unk00;
    u16 unk04;
    u8 unk06;
    u8 unk07;
    u8 unk08;
    u8 unk09;
    u8 unk0a;
    u8 unk0b;
} LibGameStateRecord0C;

/** 0x34-byte game state record; only its setters are known. */
typedef struct LibGameStateRecord34
{
    u8 unk00[0x34];
} LibGameStateRecord34;

/** Six-byte game state entry that counts up once it has an item type. */
typedef struct LibGameStateTimer
{
    u16 item_type;
    u16 bitset_mask;
    u16 elapsed;
} LibGameStateTimer;

/** 0x60-byte game state bitset indexed by item type ID minus one. */
typedef struct LibGameStateBitset
{
    u16 count;
    u8 bits[0x5E];
} LibGameStateBitset;

/** Resident game state at D_001B64F8: allocation records, their category links and entries, and later records. */
typedef struct LibGameState
{
    LibAllocationEquipmentView allocations[LIB_ALLOCATION_COUNT];
    LibInventoryAllocationLinks links[LIB_ALLOCATION_COUNT];
    ItemCreationCategoryRecord item_types[ITEM_TYPE_COUNT];
    LibGameStateRecord0C unk10d88[LIB_GAME_STATE_RECORD0C_COUNT];
    LibGameStateRecord34 unk10f50[LIB_GAME_STATE_RECORD34_COUNT];
    LibGameStateTimer timers[LIB_GAME_STATE_TIMER_COUNT];
    LibGameStateBitset bitsets[LIB_GAME_STATE_BITSET_COUNT];
    u32 unk116a0;
    u32 unk116a4;
    s32 unk116a8;
    u32 unk116ac;
    s32 unk116b0;
    u8 unk116b4[0x6C];
    u16 timer_limit;
    u16 unk11722;
    u16 unk11724;
    u16 unk11726;
    u8 unk11728[2];
    u16 unk1172a;
    u8 unk1172c[2];
    u16 unk1172e;
    u8 unk11730[0x30];
    u8 unk11760[0x1C];
    u8 record0c_order[LIB_GAME_STATE_RECORD0C_COUNT];
    u8 unk117a2;
    u8 record0c_order_count;
    u8 unk117a4;
    u8 unk117a5;
    u8 unk117a6[0x1E];
} LibGameState;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Decode effective agility after validating the agility checksum.
 * @param record Character record.
 * @return Effective agility, or zero for an invalid checksum.
 */
s32 lib_character_get_effective_agility(const LibCharacterRecord* record);

/**
 * @brief Decode HIT after validating its checksum.
 * @param record Character record.
 * @return HIT, or zero for an invalid checksum.
 */
s32 func_003FF8F0(const LibCharacterRecord* record);

/**
 * @brief Decode defense after validating its checksum.
 * @param record Character record.
 * @return Defense, or zero for an invalid checksum.
 */
s32 func_003FFAC0(const LibCharacterRecord* record);

/**
 * @brief Decode attack after validating its checksum.
 * @param record Character record.
 * @return Attack, or zero for an invalid checksum.
 */
s32 func_003FFE50(const LibCharacterRecord* record);

/**
 * @brief Decode luck after validating its checksum.
 * @param equipment Character equipment record.
 * @return Luck, or zero for an invalid checksum.
 */
s32 func_003FEFA0(const LibCharacterEquipment* equipment);

/**
 * @brief Decode stamina after validating its checksum.
 * @param equipment Character equipment record.
 * @return Stamina, or zero for an invalid checksum.
 */
s32 func_003FF0C0(const LibCharacterEquipment* equipment);

/**
 * @brief Decode knockback resistance after validating its checksum.
 * @param record Character record.
 * @return Knockback resistance, or zero for an invalid checksum.
 */
s32 func_003FF210(const LibCharacterRecord* record);

/**
 * @brief Decode knockback power after validating its checksum.
 * @param record Character record.
 * @return Knockback power, or zero for an invalid checksum.
 */
s32 func_003FF3A0(const LibCharacterRecord* record);

/**
 * @brief Decode the critical rate after validating its checksum.
 * @param record Character record.
 * @return Critical rate, or zero for an invalid checksum.
 */
s32 func_003FF500(const LibCharacterRecord* record);

/**
 * @brief Read the selected pair of scaled byte values from the Lib table.
 * @param index Signed table row, defaulting to zero outside zero through nine.
 * @param component Pair within the row, defaulting to zero outside zero through two.
 * @param first Optional destination for the first value.
 * @param second Optional destination for the second value.
 */
void func_00408600(s32 index, s32 component, float* first, float* second);

/**
 * @brief Resolve a detail entry and return its selected values.
 * @param detail Opaque detail record.
 * @param code Signed record code, from one through ten.
 * @param index Signed entry index, from zero through thirty-one.
 * @param kind Optional destination for the entry kind.
 * @param value Optional destination for the entry value.
 * @param result_index Optional destination for the result index.
 * @param remainder Optional destination for the remaining value.
 * @param mode Full-word lookup mode.
 * @return Lookup result, or zero for invalid code or index.
 */
s32 func_408EA0(void* detail, s32 code, s32 index, s32* kind, s32* value, s32* result_index, s32* remainder, s32 mode);

/**
 * @brief Validate a nine-byte block against the checksum byte after it.
 * @param data Nine bytes followed by their checksum.
 * @param seed Value mixed into the sum.
 * @return One when the checksum matches, otherwise zero.
 */
s32 func_00408E20(u8* data, s32 seed);

/**
 * @brief Resolve a protected detail entry and return its selected values.
 * @param detail Detail record containing the encoded entry arrays.
 * @param code Signed record code, from one through ten.
 * @param index Signed entry index, from zero through forty-one.
 * @param kind Optional destination for the entry kind.
 * @param value Optional destination for the entry value.
 * @param result_index Optional destination for the result index.
 * @param remainder Optional destination for the remaining value.
 * @return Signed lookup result, or zero when the entry is unavailable.
 */
s32 func_00408850(void* detail, s32 code, s32 index, s32* kind, s32* value, s32* result_index, s32* remainder);

/**
 * @brief Store one of three value pairs.
 * @param object Receiver holding two arrays of three words.
 * @param index Pair index, ignored outside zero through two.
 * @param first Value for the first array.
 * @param second Value for the second array.
 */
void func_003F9860(void* object, s32 index, s32 first, s32 second);

/**
 * @brief Store the attack element mask.
 * @param equipment Character equipment record.
 * @param mask Element mask.
 */
void func_00404560(LibCharacterEquipment* equipment, u8 mask);

/**
 * @brief Store the encoded anti-attack aura mask.
 * @param equipment Character equipment record.
 * @param mask Aura mask.
 * @return mask.
 */
s32 func_00404CA0(LibCharacterEquipment* equipment, s32 mask);
#ifdef __cplusplus
}
#endif

#ifdef __cplusplus

extern "C" {
    void func_004076D0(LibCharacterRecord* record, LibCharacterEquipment* equipment, s32 id);
}

extern "C" LibCodeList* D_001B64CC;

extern "C" LibCodeTable* D_001B64D0;

/**
 * @brief Learn a symbology; codes 0x90 and 0x91 first learn each of their three table codes the character has no mastery of.
 * @param equipment Character equipment record.
 * @param id One-based code list ID.
 * @param code Symbology code.
 * @param level Level before learning; the new level is one more, at least one.
 */
extern "C" void func_0040A5C0(struct LibCharacterEquipment* equipment, s32 id, s32 code, s32 level);

/**
 * @brief Learn a symbology the character has no mastery of yet.
 * @param equipment Character equipment record.
 * @param id One-based code list ID.
 * @param code Symbology code.
 * @param level Level before learning; the new level is one more, at least one.
 * @return func_00409DA0's result, or -1 when the symbology already has mastery.
 */
extern "C" s32 func_0040A370(struct LibCharacterEquipment* equipment, s32 id, s32 code, s32 level);
#endif

#ifdef __cplusplus
extern "C" {
#endif

/** Resident category catalog. */
extern ItemCreationCategoryDefinition* D_001B64F0;

/**
 * @brief Read one of eight ten-bit packed values when the record checksum is valid.
 * @param record Packed item record to validate and read.
 * @param index Packed value index from zero through seven.
 * @return The packed value, or zero for an invalid checksum or index.
 */
u16 func_0040D930(const ItemCreationAllocationRecord* record, u32 index);

/**
 * @brief Calculate eight comparison values for a protected entry and detail.
 * @param code Selected entry code.
 * @param entry Protected entry record, updated when its encoded values are repaired.
 * @param detail Protected detail record.
 * @param first First output value.
 * @param second Second output value.
 * @param third Third output value.
 * @param fourth Fourth output value.
 * @param fifth Fifth output value.
 * @param sixth Sixth output value.
 * @param seventh Seventh output value.
 * @param eighth Eighth output value.
 * @return Nonzero when the comparison values are available.
 */
u8 func_004095C0(s32 code, FieldRecord* entry, void* detail, s32* first, s32* second, s32* third, s32* fourth, s32* fifth, s32* sixth, s32* seventh,
                 s32* eighth);

/**
 * @brief Check whether a code is one of the three codes at D_001B619C.
 * @param code Code to look for.
 * @return One when the code is listed, otherwise zero.
 */
s32 func_0040A970(s32 code);

/**
 * @brief Check whether a code is one of the three codes at D_001B6198.
 * @param code Code to look for.
 * @return One when the code is listed, otherwise zero.
 */
s32 func_0040A9B0(s32 code);

/**
 * @brief Run func_0040A9F0 for a code with flag 1, and again with flag 0 for codes 1 through 29 of code lists 2 and 9.
 * @param entry Protected entry record.
 * @param list_id One-based code list ID.
 * @param code Selected code.
 * @param first Passed through to func_0040A9F0.
 * @param second Passed through to func_0040A9F0.
 */
void func_0040A520(FieldRecord* entry, s32 list_id, s32 code, s32 first, s32 second);

/**
 * @brief Change a character's mastery of a code: a symbology (flag zero) or a battle skill. The mastery is set to the
 * amount, or moved away from zero by it.
 * @param equipment Character equipment record.
 * @param list_id One-based code list ID.
 * @param code Code.
 * @param flag Zero for a symbology, nonzero for a battle skill.
 * @param amount Amount to add, or the new mastery.
 * @param replace Nonzero to set the mastery to the amount.
 * @return The code's mastery index, or -1 when the list doesn't have the code.
 */
s32 func_0040A9F0(struct LibCharacterEquipment* equipment, s32 list_id, s32 code, s32 flag, s32 amount, s32 replace);

/**
 * @brief Find a code in one of the ten code tables at D_001B64D0.
 * @param id One-based code table ID.
 * @param code Code to look for: 129 through 154 in the high codes, 30 through 128 (or 1 through 29 for tables 2 and 9) in
 * the low codes.
 * @return The code's position, counting the 26 high codes first, or -1 when it isn't found.
 */
s32 func_0040AE00(s32 id, s32 code);

/**
 * @brief Find a code in one of the ten code lists at D_001B64CC.
 * @param id One-based code list ID.
 * @param code Code to look for.
 * @return Index of the code's entry in the list, or -1 for an invalid ID or a code that isn't listed.
 */
s32 func_0040AF10(s32 id, s32 code);

/** @brief Free the allocation func_0040AFA0 made. */
void func_0040AF80(void);

/**
 * @brief Check whether a factor has been counted, clearing the list first if its checksums are bad.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @return Whether the factor's count is positive.
 */
bool lib_factor_counted(LibFactorCounts* list, s32 factor);
#ifdef __cplusplus
}
#endif

extern "C" ResidentObject1B64F8* D_001B64F8;

extern "C" u8 D_001B64A8;

/** Each character's tactical skill levels: the level each of the seven skills comes at (0xFF for never), then a check byte. */
extern "C" u8* D_001B64D4;

extern "C" u8* D_001B64DC;

extern "C" u8* D_001B64C0;
extern "C" u8* D_001B64D8;

/** Mastery level steps of each battle skill: nine steps, then a check byte. */
extern "C" u8* D_001B64C8;

/** Mastery level steps of each symbology, laid out like D_001B64C8. */
extern "C" u8* D_001B64C4;

/** Per-character mastery level steps of the character-specific battle skills, laid out like D_001B64C8. */
extern "C" u8* D_00507C00[10];

/** Allocation func_0040AFA0 makes and func_0040AF80 frees. */
extern "C" void* D_001B64AC;

extern "C" LibProtectedStatEntry* D_001B64B8;
#ifdef __cplusplus
struct LibResourceRecordC4
{
    s16 kind;
    s16 unk02;
    u8 data[0xC0];

#ifdef __cplusplus
    /**
     * @brief Copy a record.
     * @param other Record to copy.
     * @return This record.
     */
    LibResourceRecordC4& operator=(const LibResourceRecordC4& other);
#endif
};
#endif

/** Thirty-two-byte item definition with packed stats, factors and inventory flags. */
struct ItemCreationCategoryDefinition
{
    u32 base_price : 24;
    u32 stamina : 8;
    u32 attack : 14;
    u32 hit : 14;
    u32 weapon_variant : 4;
    u32 agility : 14;
    u32 defense : 14;
    u32 category : 3;
    u32 unused : 1;
    u32 intelligence : 14;
    u32 equipment_mask : 10;
    u32 luck : 8;
#ifdef __cplusplus
    u32 sort_order : 10;
    u32 model_index : 10;
    u32 initial_factor : 10;
    u32 usage_flags : 2;
#else
    union
    {
        struct
        {
            u32 sort_order : 10;
            u32 model_index : 10;
            u32 initial_factor : 10;
            u32 usage_flags : 2;
        };
        u16 sort_key_bits;
    };
#endif
    u32 factor1 : 10;
    u32 factor2 : 10;
    u32 factor3 : 10;
    u32 unlimited_stock : 1;
    u32 unsellable : 1;
    u32 factor4 : 10;
    u32 factor5 : 10;
    u32 factor6 : 10;
    u32 synthesis_material : 1;
    u32 unk1b_high : 1;
    u32 final_factor : 10;
    u32 creation_difficulty : 7;
    u32 creation_skill_id : 3;
    u32 unk1c_high : 12;
};
#ifdef __cplusplus

/** Saved counts of the factors in the counted factor table, with checksums over the counts and the table. */
struct LibFactorCounts
{
    u16 checksum;
    s8 counts[LIB_COUNTED_FACTOR_COUNT];
    u16 table_checksum;
};
#endif

/** One 0x14-byte record of the checksummed table at D_001B64B8. */
struct LibProtectedStatEntry
{
    u16 unk00;
    u16 unk02;
    u16 unk04;
    u16 unk06;
    u16 unk08;
    u16 checksum;
    u16 unk0c;
    u16 unk0e;
    u8 unk10;
    u8 unk11;
    u8 unk12;
};

#endif
