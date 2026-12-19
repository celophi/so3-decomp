#ifndef SO3_OVERLAYS_1067_00_DEVELOPMENT_LINE_TARGET_H
#define SO3_OVERLAYS_1067_00_DEVELOPMENT_LINE_TARGET_H

#include "types.h"

struct ItemCreationAllocationRecord;

/** Partial resident inventor record. */
typedef struct FieldInventorRecord
{
    u32 unk00;
    u8 unk04[2];
    u8 inventor_id;
    u8 unk07[3];
    u8 work_state;
} FieldInventorRecord;

/** One inventor taking part in a line's development, with the values read from the inventor tables. */
typedef struct FieldLineInventor
{
    FieldInventorRecord* inventor;
    const u16* recipes;
    s32 talent;
    s32 unk0c;
    s32 cost_percent;
    s32 unk14;
    u32 difficulty_share;
    u8 column;
    u8 recipe_count;
    u8 pick_count;
    u8 state;
} FieldLineInventor;

/** Development on one workshop line: up to three inventors, their summed values and the Fol cost. */
typedef struct FieldLineTargets
{
    /**
     * @brief Release the new-item target's inventors.
     */
    void release_new_item_target();

    /**
     * @brief Give every inventor still taking part the step's result, crediting each one's difficulty share on success.
     * @param succeeded Whether the step succeeded.
     */
    void finish_targets(bool succeeded);

    /**
     * @brief When a roll below 200 beats the inventors' average unk6c, take one to a fifth of that average off the
     * talent.
     */
    void reduce_remaining_amounts();

    /**
     * @brief Clear every inventor's work state, then run the game state update.
     */
    void clear_and_update();

    /**
     * @brief Set every inventor's work state to working.
     */
    void set_inventors_working();

    /**
     * @brief Store the development's value and derive its Fol cost from it: the inventors' cost percentage plus a
     * random 95 to 105 percent.
     * @param value Value to store.
     */
    void set_value_and_cost(u32 value);

    /**
     * @brief Total the talents and other values of the inventors still taking part; owning the skill's item adds 20
     * talent.
     */
    void total_amounts();

    /**
     * @brief Release the refinement target's inventors.
     */
    void release_refinement_target();

    /**
     * @brief Release the upgrade target's inventors.
     */
    void release_upgrade_target();

    FieldLineInventor entries[3];
    s32 step_count;
    u32 base_talent;
    u32 talent;
    u32 unk6c;
    u32 value;
    s32 cost_percent;
    s32 cost;
    s32 unk7c;
    u8 inventor_ids[3];
    u8 kind;
    u8 workshop;
    u8 line;
    u8 skill;
    u8 inventor_count;
} FieldLineTargets;

/** Line development data and status bytes that the development targets' vtable pointer follows. */
struct ItemCreationTargetPrefix : public FieldLineTargets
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

    u8 status[4];
};

/** Development target of one workshop line, with vtable D_184EF0 in main data. */
class FieldDevelopmentTarget : public ItemCreationTargetPrefix
{
public:
    /**
     * @brief Run the target status callback.
     * @return Callback status.
     */
    virtual s32 advance();

    /** @brief Run the target update callback. */
    virtual void finish();

    /** @brief Run the additional target callback. */
    virtual void stop();
};

/** Item type drawn for a new-item development target and the target entry that proposed it. */
struct FieldNewItemPick
{
    u16 item_type;
    u8 entry;
    u8 unk03;
};

/** Development target that invents a new item, with vtable D_15BB30 in main data. */
class FieldNewItemTarget : public FieldDevelopmentTarget
{
public:
    /**
     * @brief Advance this development target.
     * @return Zero or one.
     */
    virtual s32 advance();

    /** @brief Apply the target result and clear active inventor flags. */
    virtual void finish();

    /** @brief Clear the target's active inventor flags. */
    virtual void stop();

    /**
     * @brief Create the target's finished items, then release the targets.
     */
    void finish_items();

    /**
     * @brief Advance the category-one development target by one step.
     * @return One when the step produced an item, otherwise zero.
     */
    s32 advance_step();

    FieldNewItemPick picks[200];
    s32 made_count;
    s32 pick_count;
    s32 chosen_pick;
    s32 difficulty;
    s32 base_difficulty;
    s32 lead_entry;
    u16 item_type;
};

/** Development target that changes an existing item's factors, with vtable D_15BB50 in main data. */
class FieldRefinementTarget : public FieldDevelopmentTarget
{
public:
    /**
     * @brief Advance this development target.
     * @return Target status from zero through two.
     */
    virtual s32 advance();

    /** @brief Apply the target result and clear active inventor flags. */
    virtual void finish();

    /** @brief Clear the target's active inventor flags. */
    virtual void stop();

    /**
     * @brief Apply the refinement target's factor changes to its allocation, then release the targets.
     */
    void apply_factor_changes();

    /**
     * @brief Advance the refinement development target by one step.
     * @return Zero when nothing changed, one for a factor change, two once every planned change is done.
     */
    s32 advance_step();

    ItemCreationAllocationRecord* item;
    s16 item_id;
    u16 factors[8];
    u8 unka6[2];
    s32 factor_count;
    u8 change_slots[4];
    s32 change_count;
    s32 changes_done;
};

/** Partial eight-byte step record of FieldUpgradeTarget. */
struct FieldUpgradeStep
{
    u32 price;
    u16 factor;
    u8 unk06[2];
};

/** Development target that adds a material's factors to a base item, with vtable D_15BB70 in main data. */
class FieldUpgradeTarget : public FieldDevelopmentTarget
{
public:
    /**
     * @brief Advance this development target.
     * @return Target status from zero through two.
     */
    virtual s32 advance();

    /** @brief Apply the target result and clear active inventor flags. */
    virtual void finish();

    /** @brief Clear the target's active inventor flags. */
    virtual void stop();

    /**
     * @brief Apply the upgrade target's factors to its allocation, consume its material, then release the targets.
     */
    void apply_upgrade();

    /**
     * @brief Advance the upgrade development target by one step.
     * @return One for a completed step, two once every step or factor slot is used.
     */
    s32 advance_step();

    ItemCreationAllocationRecord* material;
    s16 material_id;
    u8 unk96[2];
    FieldUpgradeStep steps[8];
    s32 upgrade_step_count;
    ItemCreationAllocationRecord* base;
    s16 base_id;
    u8 empty_slots[8];
    u8 unkea[2];
    s32 empty_count;
    u16 factors[8];
    s32 steps_done;
    s32 factors_added;
};

#endif
