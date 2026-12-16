#ifndef SO3_OVERLAYS_1067_00_HIT_EFFECTS_H
#define SO3_OVERLAYS_1067_00_HIT_EFFECTS_H

#include "types.h"

#ifdef __cplusplus
struct FieldFlags1C;
struct FieldNameEntry;
struct FieldNameGroup;
struct FieldNameOwner;
#else
typedef struct FieldFlags1C FieldFlags1C;
typedef struct FieldNameEntry FieldNameEntry;
typedef struct FieldNameGroup FieldNameGroup;
typedef struct FieldNameOwner FieldNameOwner;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Set flag bits in the word at offset 0x1C.
 * @param object Receiver to update.
 * @param flags Bits to set.
 */
void func_002CB5B0(FieldFlags1C* object, u32 flags);

/**
 * @brief Find a record whose name matches the receiver's name.
 * @param object Receiver containing the name to find.
 * @param group_ptr Pointer to the record group.
 * @return Matching record, or null if none matches.
 */
FieldNameEntry* func_002CB9D0(FieldNameOwner* object, FieldNameGroup** group_ptr);
#ifdef __cplusplus
}
#endif

#endif
