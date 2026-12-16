#ifndef SO3_OVERLAYS_1067_00_DEVELOPMENT_LINE_TARGET_H
#define SO3_OVERLAYS_1067_00_DEVELOPMENT_LINE_TARGET_H

#include "types.h"

#ifdef __cplusplus
struct ItemCreationAllocationRecord;
#else
typedef struct ItemCreationAllocationRecord ItemCreationAllocationRecord;
#endif

/** Partial target with an unsigned byte state. */
typedef struct FieldByteState0A
{
    u32 unk00;
    u8 unk04[2];
    u8 inventor_id;
    u8 unk07[3];
    u8 unk0a;
} FieldByteState0A;

/** A 32-byte record containing a state target. */
typedef struct FieldStateTargetEntry
{
    FieldByteState0A* target;
    const u16* recipes;
    s32 unk08;
    s32 unk0c;
    s32 unk10;
    s32 unk14;
    u32 unk18;
    u8 unk1c;
    u8 unk1d;
    u8 unk1e;
    u8 unk1f;
} FieldStateTargetEntry;

/** Partial receiver containing three target entries and their populated count. */
typedef struct FieldStateTargets
{
    FieldStateTargetEntry entries[3];
    s32 unk60;
    u32 unk64;
    u32 unk68;
    u32 unk6c;
    u32 unk70;
    s32 unk74;
    s32 unk78;
    s32 unk7c;
    u8 unk80[3];
    u8 unk83;
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
} FieldStateTargets;
#ifdef __cplusplus

/** Common data prefix preceding the target callback table at offset 0x8C. */
struct ItemCreationTargetPrefix : public FieldStateTargets
{
    u8 unk88[4];
};

/** @brief Partial callback interface for a development-line target. */
class ItemCreationClass184EF0 : public ItemCreationTargetPrefix
{
public:
    /**
     * @brief Run the target status callback.
     * @return Callback status.
     */
    virtual s32 func_slot08();

    /** @brief Run the target update callback. */
    virtual void func_slot0c();

    /** @brief Run the additional target callback. */
    virtual void func_slot10();
};

/** Item type drawn for a new-item development target and the target entry that proposed it. */
struct FieldClass15BB30Pick
{
    u16 item_type;
    u8 entry;
    u8 unk03;
};

/** Partial category-one target selected by native MAIN15BB30. */
class FieldClass15BB30 : public ItemCreationClass184EF0
{
public:
    /**
     * @brief Advance this development target.
     * @return Zero or one.
     */
    virtual s32 func_slot08();

    /** @brief Apply the target result and clear active inventor flags. */
    virtual void func_slot0c();

    /** @brief Clear the target's active inventor flags. */
    virtual void func_slot10();

    FieldClass15BB30Pick unk90[200];
    s32 unk3b0;
    s32 unk3b4;
    s32 unk3b8;
    s32 unk3bc;
    s32 unk3c0;
    s32 unk3c4;
    u16 unk3c8;
};

/** Development target with an allocation index at offset 0x94. */
class FieldClass15BB50 : public ItemCreationClass184EF0
{
public:
    /**
     * @brief Advance this development target.
     * @return Target status from zero through two.
     */
    virtual s32 func_slot08();

    /** @brief Apply the target result and clear active inventor flags. */
    virtual void func_slot0c();

    /** @brief Clear the target's active inventor flags. */
    virtual void func_slot10();

    ItemCreationAllocationRecord* unk90;
    s16 unk94;
    u16 unk96[8];
    u8 unka6[2];
    s32 unka8;
    u8 unkac[4];
    s32 unkb0;
    s32 unkb4;
};

/** Partial eight-byte step record of FieldClass15BB70. */
struct FieldClass15BB70Step
{
    u32 unk00;
    u16 unk04;
    u8 unk06[2];
};

/** Development target with an allocation index at offset 0xE0. */
class FieldClass15BB70 : public ItemCreationClass184EF0
{
public:
    /**
     * @brief Advance this development target.
     * @return Target status from zero through two.
     */
    virtual s32 func_slot08();

    /** @brief Apply the target result and clear active inventor flags. */
    virtual void func_slot0c();

    /** @brief Clear the target's active inventor flags. */
    virtual void func_slot10();

    ItemCreationAllocationRecord* unk90;
    s16 unk94;
    u8 unk96[2];
    FieldClass15BB70Step unk98[8];
    s32 unkd8;
    ItemCreationAllocationRecord* unkdc;
    s16 unke0;
    u8 unke2[8];
    u8 unkea[2];
    s32 unkec;
    u16 unkf0[8];
    s32 unk100;
    s32 unk104;
};
#endif

#endif
