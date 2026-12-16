#ifndef SO3_OVERLAYS_1067_00_ITEM_USE_H
#define SO3_OVERLAYS_1067_00_ITEM_USE_H

#include "types.h"
#include "overlays/lib/character.h"

#ifdef __cplusplus
struct ItemCreationAllocationRecord;
#else
typedef struct ItemCreationAllocationRecord ItemCreationAllocationRecord;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Check whether a usable item would do anything.
 * @param allocation Item to use.
 * @param index Party position to use it on, or negative for none.
 * @return Whether any of its effects applies.
 */
bool func_002DDB50(struct ItemCreationAllocationRecord* allocation, s32 index);

/**
 * @brief Read the catalog definition index from a valid allocation.
 * @param record Allocation record to read.
 * @return Definition index, or zero when the checksum differs.
 */
u16 func_002E1870(struct ItemCreationAllocationRecord* record);

/**
 * @brief Checksum a byte array.
 * @param object Unused receiver.
 * @param data Bytes to checksum.
 * @param count Number of bytes.
 * @return Checksum.
 */
u32 func_002E18E0(void* object, const u8* data, s32 count);

/**
 * @brief Apply a usable item to a party member.
 * @param record Item to use.
 * @param character Party position.
 * @return -1 or 0 when it can't be used, 1 when it was used up, 2 when it was used and kept.
 */
s32 func_002E19D0(struct ItemCreationAllocationRecord* record, s32 character);

/**
 * @brief Decode HIT after validating the HIT checksum.
 * @param record Character record.
 * @return HIT, or zero for an invalid checksum.
 */
s32 func_002E80A0(const LibCharacterRecord* record);

/**
 * @brief Decode defense after validating the defense checksum.
 * @param record Character record.
 * @return Defense, or zero for an invalid checksum.
 */
s32 func_002E8270(const LibCharacterRecord* record);

/**
 * @brief Decode intelligence after validating the HIT checksum.
 * @param record Character record.
 * @return Intelligence, or zero for an invalid checksum.
 */
s32 func_002E8440(const LibCharacterRecord* record);

/**
 * @brief Decode attack after validating the attack checksum.
 * @param record Character record.
 * @return Attack, or zero for an invalid checksum.
 */
s32 func_002E8600(const LibCharacterRecord* record);
#ifdef __cplusplus
}
#endif

#endif
