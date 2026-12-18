#ifndef SO3_OVERLAYS_1067_00_DEVELOPMENT_LINE_TARGET_H
#define SO3_OVERLAYS_1067_00_DEVELOPMENT_LINE_TARGET_H

#include "types.h"

struct ItemCreationAllocationRecord;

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
    /**
     * @brief Forward the object to func_002FB840.
     */
    void func_002FAE00();

    /**
     * @brief Finish every target that is not in state three, crediting each target's amount on success.
     * @param succeeded Whether the step succeeded.
     */
    void finish_targets(bool succeeded);

    /**
     * @brief Randomly reduce the targets' remaining amount at 0x68 by up to a fifth of the per-target amount at 0x6C.
     */
    void reduce_remaining_amounts();

    /**
     * @brief Clear every populated target's byte at 0xA, then run the game state update.
     */
    void clear_and_update();

    /**
     * @brief Set every populated target state to two.
     */
    void func_002FB8A0();

    /**
     * @brief Store the receiver's value at 0x70 and derive its Fol cost from it with a random markup.
     * @param value Value to store.
     */
    void set_value_and_cost(u32 value);

    /**
     * @brief Total the active targets' amounts and store them in the receiver's totals.
     */
    void total_amounts();

    /**
     * @brief Forward the object to func_002FB840.
     */
    void func_002FBFC0();

    /**
     * @brief Forward the object to func_002FB840.
     */
    void func_002FC9D0();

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

/** Common data prefix preceding the target callback table at offset 0x8C. */
struct ItemCreationTargetPrefix : public FieldStateTargets
{
    /**
     * @brief Pay the receiver's Fol cost when the saved Fol covers it, otherwise flag the shortage.
     * @return True when the cost was paid.
     */
    bool pay_cost();

    /**
     * @brief Reset the targets and set them up for a workshop line and up to three inventors.
     * @param kind Development kind.
     * @param workshop One-based workshop ID from one through twelve.
     * @param line Line index from zero through two.
     * @param first First inventor ID, or zero.
     * @param second Second inventor ID, or zero.
     * @param third Third inventor ID, or zero.
     * @param skill One-based creation skill from one through nine, or zero.
     * @return One on success, or zero for an invalid argument.
     */
    u8 setup_workshop(u8 kind, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill);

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
struct FieldNewItemPick
{
    u16 item_type;
    u8 entry;
    u8 unk03;
};

/** Partial category-one target selected by native MAIN15BB30. */
class FieldNewItemTarget : public ItemCreationClass184EF0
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

    /**
     * @brief Create the target's finished items, then release the targets.
     */
    void finish_items();

    /**
     * @brief Advance the category-one development target by one step.
     * @return One when the step produced an item, otherwise zero.
     */
    s32 advance_step();

    FieldNewItemPick unk90[200];
    s32 unk3b0;
    s32 unk3b4;
    s32 unk3b8;
    s32 unk3bc;
    s32 unk3c0;
    s32 unk3c4;
    u16 unk3c8;
};

/** Development target with an allocation index at offset 0x94. */
class FieldRefinementTarget : public ItemCreationClass184EF0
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

    /**
     * @brief Apply the refinement target's factor changes to its allocation, then release the targets.
     */
    void apply_factor_changes();

    /**
     * @brief Advance the refinement development target by one step.
     * @return Zero when nothing changed, one for a factor change, two once every planned change is done.
     */
    s32 advance_step();

    ItemCreationAllocationRecord* unk90;
    s16 unk94;
    u16 unk96[8];
    u8 unka6[2];
    s32 unka8;
    u8 unkac[4];
    s32 unkb0;
    s32 unkb4;
};

/** Partial eight-byte step record of FieldUpgradeTarget. */
struct FieldUpgradeStep
{
    u32 unk00;
    u16 unk04;
    u8 unk06[2];
};

/** Development target with an allocation index at offset 0xE0. */
class FieldUpgradeTarget : public ItemCreationClass184EF0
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

    /**
     * @brief Apply the upgrade target's factors to its allocation, consume its material, then release the targets.
     */
    void apply_upgrade();

    /**
     * @brief Advance the upgrade development target by one step.
     * @return One for a completed step, two once every step or factor slot is used.
     */
    s32 advance_step();

    ItemCreationAllocationRecord* unk90;
    s16 unk94;
    u8 unk96[2];
    FieldUpgradeStep unk98[8];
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
