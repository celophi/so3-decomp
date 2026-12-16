#ifndef SO3_OVERLAYS_1067_00_TEXT_002CABC0_H
#define SO3_OVERLAYS_1067_00_TEXT_002CABC0_H

#include "types.h"
#include "overlays/1067-00/text_002C04E0.h"
#include "overlays/lib/screen_transitions.h"

#ifdef __cplusplus
/** Completion receiver that only records that it was called, with vtable D_15AD20 in main data. */
class FieldClass15AD20 : public FieldClass1DD400
{
public:
    /**
     * @brief Record the completion.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    u8 done : 1;
    u8 unk04_1_7 : 7;
};

/**
 * @brief Field list object with a completion receiver member, with vtable D_15ACF0 in main data.
 *
 * Its FieldClass1DD400 base at offset 0x14 receives the stop request, and the
 * FieldClass15AD20 member at 0x18 is handed to the work it starts.
 */
class FieldClass15ACF0 : public FieldListObject, public FieldClass1DD400
{
public:
    /**
     * @brief Set up a battle start: reset the field's effects, pick the battle resources and fade the field music.
     * @param position Unused.
     * @param id Battle id.
     * @param formation Enemy formation.
     * @param level Battle level.
     * @param flags Battle flags; bit 9 keeps the field music playing.
     */
    FieldClass15ACF0(const LibVector4* position, s32 id, u8 formation, s32 level, u32 flags);

    virtual ~FieldClass15ACF0();

    /**
     * @brief Report this object's default list kind.
     * @return Always 9.
     */
    virtual s32 get_default_list_kind();

    /** @brief Detach the object and add it to the resident release queue. */
    virtual void func_001DD7B0();

    virtual void update();

    /**
     * @brief Request a stop by setting flag bit one.
     * @param arg Unused.
     */
    virtual void func_001DDB30(void* arg);

    FieldClass15AD20 receiver;
    LibClass172120* transition;
    s32 id;
    s32 level;
    u32 flags;
    s32 step;
    void* resource_buffer;
    u8 formation;
    u8 unk39_0 : 1;
    bool stop_requested : 1;
    bool resources_missing : 1;
    bool buffers_created : 1;
    u8 unk39_4_7 : 4;
};
#endif

/** Partial receiver with state bits at 0x4B5-0x4B6 and a mask at 0x4C0. */
typedef struct FieldStateCB100
{
    u8 unk00[0x4B5];
    u8 unk4b5_0 : 1;
    u8 unk4b5_1 : 1;
    u8 unk4b5_2 : 1;
    u8 unk4b5_3 : 1;
    u8 unk4b5_4 : 1;
    u8 unk4b5_5 : 1;
    u8 unk4b5_6 : 1;
    u8 unk4b5_7 : 1;
    u8 unk4b6_0 : 1;
    u8 unk4b6_1 : 1;
    u8 unk4b6_2 : 1;
    u8 unk4b6_3_7 : 5;
    u8 unk4b7[9];
    u32 mask;
} FieldStateCB100;

struct FieldNameEntry;
struct FieldNameGroup;
struct FieldNameOwner;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Create and register the field's singleton effect objects that don't exist yet.
 * @return Always one.
 */
s32 func_002CAE30(void);

/**
 * @brief Set flag bits in the word at offset 0x1C.
 * @param object Receiver to update.
 * @param flags Bits to set.
 */
void func_002CB5B0(FieldFlags1C* object, u32 flags);

/**
 * @brief Apply selected state-bit updates and remember the mask.
 * @param object Receiver to update.
 * @param mask Bits selecting which state fields to update.
 */
void func_002CB100(FieldStateCB100* object, u32 mask);

/**
 * @brief Find a record whose name matches the receiver's name.
 * @param object Receiver containing the name to find.
 * @param group_ptr Pointer to the record group.
 * @return Matching record, or null if none matches.
 */
FieldNameEntry* func_002CB9D0(FieldNameOwner* object, FieldNameGroup** group_ptr);

/**
 * @brief Sum the two resource sizes rounded up to 2,048-byte boundaries.
 * @return Combined aligned size.
 */
u32 func_002CBAE0();

#ifdef __cplusplus
}
#endif

#endif
