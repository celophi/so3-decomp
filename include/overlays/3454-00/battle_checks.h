#ifndef SO3_OVERLAYS_3454_00_BATTLE_CHECKS_H
#define SO3_OVERLAYS_3454_00_BATTLE_CHECKS_H

#include "types.h"
#include "overlays/lib/grid_bitset.h"
#include "overlays/lib/character_record.h"

#define ABS(value) ((value) >= 0 ? (value) : -(value))

/**
 * @brief Check whether two pointers name the same object.
 * @param a First object.
 * @param b Second object.
 * @return Whether they are equal.
 */
static inline bool is_same_object(const void* a, const void* b)
{
    return a == b;
}

/**
 * @brief Check whether two pointers name different objects.
 * @param a First object.
 * @param b Second object.
 * @return Whether they differ.
 */
static inline bool is_other_object(const void* a, const void* b)
{
    return !(a == b);
}

/**
 * @brief Check whether a mask has bits that a set of flags lacks.
 * @param mask Bits to look for.
 * @param flags Flags already set.
 * @return Whether some bit of the mask is missing from the flags.
 */
static inline bool has_missing_bits(u8 mask, u8 flags)
{
    u8 merged = mask | flags;
    u8 missing = merged ^ flags;

    if (missing)
    {
        return true;
    }

    return false;
}

/**
 * @brief Decode a character's status flags after validating the flags/experience checksum.
 * @param record Character record.
 * @return Status flags; down and 0x4 for an invalid checksum.
 */
static inline s32 character_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != flags_experience_checksum(record))
    {
        return CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode a character's status flags like character_flags, with the checksum written out in the comparison.
 * @param record Character record.
 * @return Status flags; down and 0x4 for an invalid checksum.
 */
static inline s32 character_status_flags(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the agility after validating its checksum.
 * @param record Character record.
 * @return Agility, or zero for an invalid checksum.
 */
static inline s32 character_agility(const LibCharacterRecord* record)
{
    if (record->agility_checksum != (record->checksum_salt ^ (record->encoded_agility ^ (record->encoded_base_agility + record->encoded_effective_agility))))
    {
        return 0;
    }

    return record->encoded_agility ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Read a character's status flags, loading the stored checksum before anything else.
 *
 * Same as character_flags apart from the order of the loads.
 * @param record Character record.
 * @return Flags, or down with bit 2 for a failed checksum.
 */
static inline s32 read_character_flags(const LibCharacterRecord* record)
{
    u32 stored = record->flags_experience_checksum;

    if (stored != flags_experience_checksum(record))
    {
        return CHARACTER_STATUS_DOWN | CHARACTER_STATUS_PETRIFICATION;
    }

    return record->encoded_flags ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Turn a byte that counts sixteenths into a float.
 * @param value Number of sixteenths.
 * @return The value divided by 16.
 */
static inline float from_sixteenths(u8 value)
{
    return 0.0625f * value;
}

/**
 * @brief Check whether a slot of a pool is in use.
 * @param mask Slot mask of the pool.
 * @param index Slot to check.
 * @return Whether the slot's bit is set.
 */
static inline bool is_slot_used(const LibGridBitset* mask, u32 index)
{
    u32 word = index >> 6;
    u32 bit = index & 63;
    return (mask->bits[word] >> bit) & 1;
}

/**
 * @brief Compare two integers.
 * @param value Value to test.
 * @param expected Value to compare with.
 * @return Whether they are equal.
 */
static inline u8 is_equal(s32 value, s32 expected)
{
    return value == expected;
}

/**
 * @brief Compare two integers for a difference.
 * @param value Value to test.
 * @param other Value to compare with.
 * @return Whether they differ.
 */
static inline u8 is_different(s32 value, s32 other)
{
    return value != other;
}

/**
 * @brief Compare an integer with a limit.
 * @param value Value to test.
 * @param limit Limit.
 * @return Whether the value is below the limit.
 */
static inline u8 is_less(s32 value, s32 limit)
{
    return value < limit;
}

/**
 * @brief Give a slot of a pool back.
 * @param mask Slot mask of the pool.
 * @param index Slot whose bit is cleared.
 */
static inline void clear_slot_used(LibGridBitset* mask, u32 index)
{
    u32 bit = index & 63;
    mask->bits[index >> 6] &= ~((u64)1 << bit);
}

/**
 * @brief Decode a tactical skill state after validating the state checksum and the index.
 * @param equipment Character equipment record.
 * @param index State index.
 * @return State, or zero for an invalid checksum or index.
 */
static inline s32 read_tactical_skill_state(const LibCharacterEquipment* equipment, s32 index)
{
    u32 checksum = 0x8D3C43F9;

    for (s32 entry = 0; entry < 7; entry++)
    {
        checksum ^= equipment->encoded_tactical_skill_states[entry];
        checksum = checksum * 2 + 0x31;
    }

    if (equipment->tactical_skill_states_checksum != checksum)
    {
        return 0;
    }

    if (index < 0)
    {
        return 0;
    }

    if ((u32)index >= 7)
    {
        return 0;
    }

    return (s8)equipment->encoded_tactical_skill_states[index] ^ 0x77;
}

/**
 * @brief Set a field to the limit unless it is below it.
 * @param value Field to limit.
 * @param limit Limit to apply.
 * @see movz in the EE Core Instruction Set Manual; apply_enemy_difficulty limits its tactics values this way.
 */
static inline void cap_field(s16& value, s32 limit)
{
    asm __volatile__("movz %0, %1, %2" : "+r"(value) : "r"(limit), "r"(value < limit));
}

/**
 * @brief Set a field to the limit unless it is above it.
 * @param value Field to limit.
 * @param limit Limit to apply.
 * @see movz in the EE Core Instruction Set Manual; apply_enemy_difficulty limits its tactics values this way.
 */
static inline void raise_field(s16& value, s32 limit)
{
    asm __volatile__("movz %0, %1, %2" : "+r"(value) : "r"(limit), "r"(value > limit));
}

/**
 * @brief Set a field to the limit when it is below it.
 * @param value Field to limit.
 * @param limit Limit to apply.
 * @see movn in the EE Core Instruction Set Manual; apply_enemy_difficulty limits its tactics values this way.
 */
static inline void floor_field(s16& value, s32 limit)
{
    asm __volatile__("movn %0, %1, %2" : "+r"(value) : "r"(limit), "r"(value < limit));
}

/**
 * @brief Decode the current HP of a record the caller holds in a variable of its own, after validating the HP checksum.
 * @param record Variable holding the character record.
 * @return Decoded value, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 read_character_hp(LibCharacterRecord* const& record)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_hp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the maximum HP of a record the caller holds in a variable of its own, after validating the HP checksum.
 * @param record Variable holding the character record.
 * @return Decoded value, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 read_character_max_hp(LibCharacterRecord* const& record)
{
    if (record->hp_checksum != (record->checksum_salt ^ (record->encoded_hp ^ (record->encoded_base_hp + record->encoded_max_hp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_max_hp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the current MP of a record the caller holds in a variable of its own, after validating the MP checksum.
 * @param record Variable holding the character record.
 * @return Decoded value, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 read_character_mp(LibCharacterRecord* const& record)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_mp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Decode the maximum MP of a record the caller holds in a variable of its own, after validating the MP checksum.
 * @param record Variable holding the character record.
 * @return Decoded value, or zero (setting the down flag) for an invalid checksum.
 */
static inline s32 read_character_max_mp(LibCharacterRecord* const& record)
{
    if (record->mp_checksum != (record->checksum_salt ^ (record->encoded_mp ^ (record->encoded_base_mp + record->encoded_max_mp))))
    {
        add_character_flags(record, 1);
        return 0;
    }

    return record->encoded_max_mp ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Reset a byte index to zero once it reaches a limit, writing the field from the asm itself.
 * @param index Index, changed in place.
 * @param limit First index out of range.
 * @see movz in the EE Core Instruction Set Manual; update_shock_wave_vertices steps its corner index this way.
 */
static inline void wrap_index(u8& index, s32 limit)
{
    asm __volatile__("movz %0, %1, %2" : "+r"(index) : "r"(0), "r"(index < limit));
}

/**
 * @brief Check whether the game or a disc error has stopped the battle.
 * @param status Battle status.
 * @return True during such a pause.
 */
static inline bool is_paused(const BattleStatus* status)
{
    return (status->pause_flags & (BATTLE_PAUSE_GAME | BATTLE_PAUSE_DISC_ERROR)) != 0;
}

#endif
