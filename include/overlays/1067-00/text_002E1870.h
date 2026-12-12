#ifndef SO3_OVERLAYS_1067_00_TEXT_002E1870_H
#define SO3_OVERLAYS_1067_00_TEXT_002E1870_H

#include "types.h"
#include "overlays/lib/render_channels.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/disc_effects.h"
#include "overlays/lib/field_runtime.h"
#include "overlays/lib/game_state.h"
#include "overlays/lib/indicators.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/marker.h"
#include "overlays/lib/string_label.h"
#include "overlays/lib/text_widget.h"
#include "overlays/lib/moving_widget.h"
#include "overlays/lib/system_settings.h"
#include "overlays/1067-00/text_001DD3C0.h"
#include "overlays/lib/memory_card.h"

/** Partial receiver containing encoded values and their check words. */
typedef struct FieldCheckedWordsState1870
{
    u8 unk00[2];
    s16 unk02;
    u8 unk04[0x30];
    u32 unk34;
    u32 unk38;
    u32 unk3C;
    u32 unk40;
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
    u32 unk54;
    u32 unk58;
    u32 unk5C;
    u32 unk60;
    u8 unk64[8];
    u32 unk6C;
    u8 unk70[0x24];
    u32 unk94;
    u32 unk98;
    u32 unk9C;
    u32 unkA0;
    u8 unkA4[4];
    u32 unkA8;
} FieldCheckedWordsState1870;

#ifdef __cplusplus
class FieldClass15B9C0;

/** Listed field object that owns a FieldClass15B9C0, with vtable D_15B9A0 in main data. */
class FieldObject15B9A0 : public FieldListObject
{
public:
    /** @brief Reset the slots and state, and read the system settings entry. */
    FieldObject15B9A0();

    virtual ~FieldObject15B9A0();

    /**
     * @brief Report the list kind this object goes in.
     * @return Always 4.
     */
    virtual s32 get_default_list_kind();

    /** @brief Delete the owned object, destroy the child object and queue this object for release. */
    virtual void func_001DD7B0();

    virtual void update();

    LibMemoryCard* unk14;
    s16 unk18;
    s16 unk1a;
    char unk1c[0x40];
    u8 unk5C[2];
    s16 unk5E[2];
    u8 unk62;
    u8 unk63;
    s16 unk64;
    s16 unk66;
    u8 unk68;
    u8 unk69[3];
    s32 unk6c;
    s32 unk70;
    u8 unk74;
    u8 unk75[3];
    LibSystemSettings* unk78;
    u32 unk7c;
    s32 unk80;
    s32 unk84;
    FieldClass15B9C0* unk88;
    u8 unk8c;
    u8 unk8d[3];
    s32 unk90;
    s32 unk94;
    s32 unk98;
};
#endif

typedef struct FieldOuter14 FieldOuter14;

struct ItemCreationAllocationRecord;

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Read the catalog definition index from a valid allocation.
 * @param record Allocation record to read.
 * @return Definition index, or zero when the checksum differs.
 */
u16 func_002E1870(struct ItemCreationAllocationRecord* record);

/**
 * @brief Apply a usable item to a party member.
 * @param record Item to use.
 * @param character Party position.
 * @return -1 or 0 when it can't be used, 1 when it was used up, 2 when it was used and kept.
 */
s32 func_002E19D0(struct ItemCreationAllocationRecord* record, s32 character);

/**
 * @brief Read the entry count of the pointer list at 0x104C.
 * @param object List owner.
 * @return Entry count.
 */
u16 func_002EE9B0(const FieldClass15B9C0* object);

/**
 * @brief Store a nonnull pointer in the receiver.
 * @param object Receiver containing the pointer field at offset 0x1254.
 * @param value Pointer to store.
 * @return One if stored, or zero when value is null.
 */
s32 func_002EE9C0(FieldClass15B9C0* object, void* value);

/**
 * @brief Decode the value stored in unk60 after validating its check word.
 * @param object Encoded values and check words.
 * @return Decoded signed value, or zero if validation fails.
 */
s32 func_002E80A0(const FieldCheckedWordsState1870* object);

/**
 * @brief Decode the value stored in unk48 after validating its check word.
 * @param object Encoded values and check words.
 * @return Decoded signed value, or zero if validation fails.
 */
s32 func_002E8270(const FieldCheckedWordsState1870* object);

/**
 * @brief Decode the value stored in unk6C after validating its check word.
 * @param object Encoded values and check words.
 * @return Decoded signed value, or zero if validation fails.
 */
s32 func_002E8440(const FieldCheckedWordsState1870* object);

/**
 * @brief Decode the value stored in unk3C after validating its check word.
 * @param object Encoded values and check words.
 * @return Decoded signed value, or zero if validation fails.
 */
s32 func_002E8600(const FieldCheckedWordsState1870* object);

/**
 * @brief Select a halfword slot and clear the receiver's related state.
 * @param object Receiver containing the indexed state.
 * @param index Slot to select.
 */
void func_002ECFA0(FieldObject15B9A0* object, s16 index);

/**
 * @brief Report which of two attached status words equal two.
 * @param object Receiver with the nested status object.
 * @return Bit 0 for the first word and bit 1 for the second, or zero when inactive.
 */
u16 func_002ECFE0(const FieldOuter14* object);

/**
 * @brief Read the receiver's state byte.
 * @param object Receiver containing the state.
 * @return Value stored in unk68.
 */
u8 func_002ECF80(FieldObject15B9A0* object);

/**
 * @brief Read one of the receiver's two signed halfword values.
 * @param object Receiver containing the values.
 * @param index Element index; no bounds check is performed.
 * @return Selected signed halfword.
 */
s32 func_002ECF90(FieldObject15B9A0* object, s32 index);

/**
 * @brief Create the memory card object and the save data object, and set the directory name.
 * @param object Card access object.
 * @param mode 1 to also allocate the second data buffer.
 * @return 1 once set up, 0 when an allocation failed.
 */
u8 func_002EDB20(FieldObject15B9A0* object, u8 mode);

/**
 * @brief Read the receiver's byte at offset 0x121E.
 * @param object Receiver containing the byte.
 * @return Stored byte.
 */
u8 func_002EED90(const FieldClass15B9C0* object);

/**
 * @brief Store the halfword and byte state values.
 * @param object State receiver.
 * @param value Value to store in unk105e.
 * @param flag Value to store in unk1060.
 */
void func_002EEE20(FieldClass15B9C0* object, s16 value, u8 flag);

/**
 * @brief Store the selection limit without clamping it.
 * @param object State receiver.
 * @param value New selection limit.
 */
void func_002EF010(FieldClass15B9C0* object, s16 value);

/**
 * @brief Select an index within the stored inclusive limit.
 * @param object State receiver.
 * @param index Requested index.
 * @return One if selected, or zero if outside the range.
 */
s32 func_002EF030(FieldClass15B9C0* object, s16 index);

#ifdef __cplusplus
}
#endif

#endif
