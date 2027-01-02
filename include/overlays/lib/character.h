#ifndef SO3_OVERLAYS_LIB_CHARACTER_H
#define SO3_OVERLAYS_LIB_CHARACTER_H

#include "types.h"
#include "main/item_category.h"
#include "main/main.h"

struct ItemCreationAllocationRecord;
struct ItemCreationCategoryDefinition;
struct LibFactorCounts;

#define LIB_CODE_LIST_ENTRY_COUNT 32

#define LIB_ALLOCATION_COUNT 3000
// The older Field build (1070-00) knows two fewer inventors.
#ifdef SO3_FIELD_1070
#define LIB_INVENTOR_COUNT 36
#else
#define LIB_INVENTOR_COUNT 38
#endif
#define LIB_FIRST_PARTY_INVENTOR 29
#define LIB_WORKSHOP_COUNT 12
#define LIB_WORKSHOP_LINE_COUNT 3
#define LIB_LINE_INVENTOR_COUNT 3
#define LIB_DELIVERY_TIMER_COUNT 32
#define LIB_DYNAMIC_SHOP_COUNT 11

#define LIB_COUNTED_FACTOR_COUNT 40

// The older Field build (1070-00) keeps six resident character records.
#ifdef SO3_FIELD_1070
#define LIB_CHARACTER_RECORD_COUNT 6
#else
#define LIB_CHARACTER_RECORD_COUNT 8
#endif

struct LibCharacterEquipment;

/** Checksum-protected 0xC4-byte character statistics record. */
struct LibCharacterRecord
{
    /**
     * @brief Give Sophia's records their starting values: level 1, three equipment slots with the first three
     *        emptied, base stamina 15, base luck 135 and Sophia's name.
     * @param equipment Character equipment record.
     */
    void func_00457B20(LibCharacterEquipment* equipment);

    /**
     * @brief Give Fate's records their starting values: level 1, three equipment slots with the first three
     *        emptied, base stamina 15, base luck 120 and Fate's name.
     * @param equipment Character equipment record.
     */
    void func_00458110(LibCharacterEquipment* equipment);

    /**
     * @brief Decode knockback resistance after validating its checksum.
     * @return Knockback resistance, or zero for an invalid checksum.
     */
    s32 func_003FF210() const;

    /**
     * @brief Limit the knockback resistance by type to 255.
     * @param resistance Knockback resistance to limit.
     * @return Limited resistance.
     */
    s32 lib_character_limit_knockback_resistance(s32 resistance) const;

    /**
     * @brief Decode knockback power after validating its checksum.
     * @return Knockback power, or zero for an invalid checksum.
     */
    s32 func_003FF3A0() const;

    /**
     * @brief Limit the knockback power by type to 255.
     * @param power Knockback power to limit.
     * @return Limited power.
     */
    s32 lib_character_limit_knockback_power(s32 power) const;

    /**
     * @brief Decode the critical rate after validating its checksum.
     * @return Critical rate, or zero for an invalid checksum.
     */
    s32 func_003FF500() const;

    /**
     * @brief Limit the critical rate to zero through 255.
     * @param rate Critical rate to limit.
     * @return Limited rate.
     */
    s32 lib_character_limit_critical_rate(s32 rate) const;

    /**
     * @brief Limit the level to zero through 255.
     * @param level Level to limit.
     * @return Limited level.
     */
    s32 lib_character_limit_level(s32 level) const;

    /**
     * @brief Decode HIT after validating its checksum.
     * @return HIT, or zero for an invalid checksum.
     */
    s32 func_003FF8F0() const;

    /**
     * @brief Decode defense after validating its checksum.
     * @return Defense, or zero for an invalid checksum.
     */
    s32 func_003FFAC0() const;

    /**
     * @brief Decode intelligence after validating the HIT checksum.
     * @return Intelligence, or zero for an invalid checksum.
     */
    s32 lib_character_get_intelligence() const;

    /**
     * @brief Decode attack after validating its checksum.
     * @return Attack, or zero for an invalid checksum.
     */
    s32 func_003FFE50() const;

    /**
     * @brief Set up a character's base stats from the class table: level, critical rate, HP and MP, the attack through
     *        intelligence stats, stamina and luck, knockback, SP and CP; a table entry whose checksum doesn't match
     *        clears both records instead.
     * @param equipment The character's equipment record.
     */
    void func_00402B30(LibCharacterEquipment* equipment);

    /**
     * @brief Store the encoded base MP.
     * @param base_mp Base MP.
     * @return base_mp.
     */
    s32 lib_character_set_base_mp(s32 base_mp);

    /**
     * @brief Store the value at offset 0x28, limited to zero through one hundred.
     * @param value Displayed value.
     * @return Stored value.
     */
    float func_00406AB0(float value);

    /**
     * @brief Store the maximum fury and lower the current fury to it.
     * @param max_fury Displayed maximum fury.
     * @return Stored maximum fury.
     */
    float lib_character_set_max_fury(float max_fury);

    /**
     * @brief Store fury, limited to zero through the maximum.
     * @param fury Displayed fury.
     * @return Stored fury.
     */
    float lib_character_set_fury(float fury);

    /**
     * @brief Store the base MP, limited by type to 99999 or 99999999.
     * @param base_mp Base MP.
     * @return Stored base MP, or zero (setting the down flag) for an invalid checksum.
     */
    s32 func_00406C60(s32 base_mp);

    /**
     * @brief Store the maximum MP, limited by type, and lower the MP to it.
     * @param max_mp Maximum MP.
     * @return Stored maximum MP, or zero (setting the down flag) for an invalid checksum.
     */
    s32 lib_character_set_max_mp(s32 max_mp);

    /**
     * @brief Store the base HP, limited by type to 99999 or 99999999.
     * @param base_hp Base HP.
     * @return Stored base HP, or zero (setting the down flag) for an invalid checksum.
     */
    s32 func_00407050(s32 base_hp);

    /**
     * @brief Store the maximum HP, limited by type and at least zero, and lower the HP to it.
     * @param max_hp Maximum HP.
     * @return Stored maximum HP, or zero (setting the down flag) for an invalid checksum.
     */
    s32 lib_character_set_max_hp(s32 max_hp);

    /**
     * @brief Store the stat limit type.
     * @param type Limit type.
     * @return Stored limit type.
     */
    s16 func_004076B0(s16 type);

    /**
     * @brief Store the character ID.
     * @param id Character ID.
     * @return Stored character ID.
     */
    s16 func_004076C0(s16 id);

    /**
     * @brief Read one of a character's four table values after validating its checksum.
     * @param index One-based value index, limited to one through four.
     * @return Table value, or 16 without a record, for limit type one, or for an invalid checksum.
     */
    u8 func_00407FC0(s32 index) const;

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
};

/** Strategies of the characters that fight with weapons. */
enum BattleStrategy
{
    BATTLE_STRATEGY_FULL_ATTACK,
    BATTLE_STRATEGY_BALANCED,
    BATTLE_STRATEGY_CONSERVE_FURY,
    BATTLE_STRATEGY_FOCUS_ATTACK,
    BATTLE_STRATEGY_NO_SKILLS,
    BATTLE_STRATEGY_MANUAL
};

/** Strategies of Sophia and Adray, who fight with symbology. */
enum BattleSymbologyStrategy
{
    BATTLE_STRATEGY_BALANCED_SYMBOLOGY,
    BATTLE_STRATEGY_HEAL,
    BATTLE_STRATEGY_ATTACK_SYMBOLOGY,
    BATTLE_STRATEGY_SUPPORT,
    BATTLE_STRATEGY_NO_SYMBOLOGY
};

/** Checksum-protected 0x114-byte character equipment and skill record. */
struct LibCharacterEquipment
{
    /**
     * @brief Decode luck after validating its checksum.
     * @return Luck, or zero for an invalid checksum.
     */
    s32 func_003FEFA0() const;

    /**
     * @brief Limit luck to zero through 255.
     * @param luck Luck to limit.
     * @return Limited luck.
     */
    s32 lib_equipment_limit_luck(s32 luck) const;

    /**
     * @brief Decode stamina after validating its checksum.
     * @return Stamina, or zero for an invalid checksum.
     */
    s32 func_003FF0C0() const;

    /**
     * @brief Limit stamina to zero through 9999.
     * @param stamina Stamina to limit.
     * @return Limited stamina.
     */
    s32 lib_equipment_limit_stamina(s32 stamina) const;

    /**
     * @brief Store the attack element mask.
     * @param mask Element mask.
     */
    void func_00404560(u8 mask);

    /**
     * @brief Store one elemental damage response.
     * @param element Element index, ignored outside zero through three.
     * @param response Damage response.
     */
    void lib_equipment_set_elemental_response(s32 element, u8 response);

    /**
     * @brief Store a battle skill mastery, limited to 0 through 9999, after validating the mastery checksum.
     * @param index Skill index, from zero through 41.
     * @param mastery Mastery to store.
     * @return Stored mastery, or -1 for an invalid checksum or index.
     */
    s32 lib_equipment_set_battle_skill_mastery(s32 index, s32 mastery);

    /**
     * @brief Store a symbology mastery, limited to -9999 through 9999, after validating the mastery checksum.
     * @param index Symbology index, from zero through 31.
     * @param mastery Mastery to store.
     * @return Stored mastery, zero for an invalid checksum, or -1 for an invalid index.
     */
    s32 lib_equipment_set_symbology_mastery(s32 index, s32 mastery);

    /**
     * @brief Store the encoded anti-attack aura mask.
     * @param mask Aura mask.
     * @return mask.
     */
    s32 func_00404CA0(s32 mask);

    /**
     * @brief Store the byte at offset 0x3A.
     * @param value Byte value.
     * @return value.
     */
    s32 func_00404CC0(s32 value);

    /**
     * @brief Store the previous battle strategy.
     * @param strategy Battle strategy.
     * @return strategy.
     */
    s32 func_00404CD0(s32 strategy);

    /**
     * @brief Store the battle strategy.
     * @param strategy Battle strategy.
     * @return strategy.
     */
    s32 func_00404CE0(s32 strategy);

    /**
     * @brief Store an equipped item after validating the equipment checksum.
     * @param slot Slot index, from zero through the slot limit.
     * @param item_id Item ID.
     * @return item_id, or zero for an invalid checksum or slot.
     */
    s32 lib_equipment_set_equipment_id(s32 slot, s32 item_id);

    /**
     * @brief Store the slot limit, limited to one through four.
     * @param limit Slot limit.
     * @return Stored slot limit.
     */
    s32 lib_equipment_set_slot_limit(s32 limit);

    /**
     * @brief Store the equipment slot count, limited to one through four.
     * @param count Slot count.
     * @return Stored slot count.
     */
    s32 lib_equipment_set_slot_count(s32 count);

    /**
     * @brief Resolve a symbology entry and its mastery step. Parts of the combined codes 0x90 and 0x91 only count while
     *        the combined symbology is unlearned, or, in mode zero, while it's set in battle skill slot four or five.
     * @param code Code list ID, from one through ten.
     * @param index Entry index, from zero through thirty-one.
     * @param kind Optional destination for the entry's code.
     * @param value Optional destination for the mastery minus one.
     * @param result_index Optional destination for the mastery step, from one through ten.
     * @param remainder Optional destination for the amount left to the next step.
     * @param mode Nonzero to skip the battle skill slot check.
     * @return 1 or -1 by the sign of the mastery, or zero when the entry is unavailable.
     */
    s32 get_skill_mastery(s32 code, s32 index, s32* kind, s32* value, s32* result_index, s32* remainder, s32 mode);

    /**
     * @brief Point the fifth tactical skill state at one of the anti-attack auras the mask allows.
     *
     * A state already naming an allowed aura is kept. Otherwise the lowest allowed
     * aura is chosen, keeping the old state's sign, or the state is cleared when no
     * aura is allowed.
     */
    void func_00409A10();

    /**
     * @brief Change a character's symbology mastery; outside code lists 2 and 9, adding to it also unlocks the 0x90 and 0x91
     * battle skills for codes in their tables once the character has both masteries. In code lists 2 and 9 the battle skill
     * mastery changes too.
     * @param id One-based code list ID.
     * @param code Code.
     * @param amount Amount to add, or the new mastery.
     * @param replace Nonzero to set the mastery to the amount.
     * @return The changed mastery index (the battle skill's in code lists 2 and 9), or -1 when the list doesn't have the
     *         code.
     */
    s32 func_00409DA0(s32 id, s32 code, s32 amount, s32 replace);

    /**
     * @brief Change a character's mastery of a code: a symbology (flag zero) or a battle skill. The mastery is set to the
     * amount, or moved away from zero by it.
     * @param list_id One-based code list ID.
     * @param code Code.
     * @param flag Zero for a symbology, nonzero for a battle skill.
     * @param amount Amount to add, or the new mastery.
     * @param replace Nonzero to set the mastery to the amount.
     * @return The code's mastery index, or -1 when the list doesn't have the code.
     */
    s32 func_0040A9F0(s32 list_id, s32 code, s32 flag, s32 amount, s32 replace);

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
};

/** Two-byte entry of a LibCodeList; only its first byte is searched. */
struct LibCodeListEntry
{
    u8 code;
    u8 unk01;
};

/** One of the ten 0x42-byte code lists at D_001B64CC. */
struct LibCodeList
{
    LibCodeListEntry entries[LIB_CODE_LIST_ENTRY_COUNT];
    u8 unk40[2];
};

/** One of the ten 0x56-byte code tables at D_001B64D0. */
struct LibCodeTable
{
    LibCodeListEntry high_codes[26];
    LibCodeListEntry low_codes[16];
    u8 unk54[2];
};

/** Packed allocation view with the four-bit equipped owner spanning bytes C and D. */
struct LibAllocationEquipmentView
{
    u8 unk00[12];
    u16 modification_number : 7;
    u16 equipped_owner : 4;
    u16 unk0d_high : 5;
    u16 checksum;
};

/** Previous and next one-based allocation IDs in a resident category list. */
struct LibInventoryAllocationLinks
{
    s16 previous;
    s16 next;
};

/** Inventor contract states: LibInventorRecord::contract_status. */
enum LibInventorContract
{
    LIB_INVENTOR_NOT_MET = 0,
    LIB_INVENTOR_UNSIGNED = 1,
    LIB_INVENTOR_SIGNED = 2,
    LIB_INVENTOR_PARTY_MEMBER = 3
};

/** Inventor work states: LibInventorRecord::work_state. */
enum LibInventorWork
{
    LIB_INVENTOR_STANDBY = 0,
    LIB_INVENTOR_INVENTING_ALONE = 1,
    LIB_INVENTOR_IN_WORKSHOP = 2
};

/**
 * Inventor in the game state, one for each inventor ID. IDs below LIB_FIRST_PARTY_INVENTOR are the inventors met
 * around the world; the rest are the party characters.
 */
struct LibInventorRecord
{
    u32 points;
    u16 item_type;
    u8 id;
    u8 rank;
    u8 contract_status;
    u8 invents_alone;
    u8 work_state;
    u8 unk0b;
};

/** Development line of a workshop: the inventors working on it and their creation skill. */
struct LibWorkshopLine
{
    u8 inventors[LIB_LINE_INVENTOR_COUNT];
    u8 skill;
    u8 unk04[0xC];
};

/** Player workshop with its development lines and facilities. */
struct LibWorkshopRecord
{
    LibWorkshopLine lines[LIB_WORKSHOP_LINE_COUNT];
    u16 facility_mask;
    u8 id;
    u8 line_count;
};

/**
 * Newly invented item type on its way to the shops: it counts up until LibGameState::delivery_time, then the item type
 * is added to the dynamic shops in shop_mask.
 */
struct LibShopDeliveryTimer
{
    u16 item_type;
    u16 shop_mask;
    u16 elapsed;
};

/** Shop whose stock grows with inventions: one bit per item type ID minus one. */
struct LibDynamicShop
{
    u16 item_count;
    u8 item_flags[0x5E];
};

/**
 * Resident game state at g_game_state: allocation records and their item type lists, inventors, workshops and the
 * shops that inventions stock.
 */
struct LibGameState
{
    /**
     * @brief Finish the current invention round now: let the working inventors invent, rank the inventors and make the
     * next frame start a new round.
     */
    void finish_invention_round();

    /**
     * @brief Advance the game state by one frame: the invention round and ranking payout countdowns and every running
     * LibShopDeliveryTimer.
     * @return Nonzero when an invention or a finished timer changed the state this frame.
     */
    u8 advance_time();

    /**
     * @brief Let each inventor inventing on their own try to invent their item: on a talent roll a signed inventor's
     * cost comes out of the player's Fol, the item's creation difficulty is added to the inventor's points and the item
     * is either invented or has its shop stock raised.
     * @return One when an item was invented.
     */
    u8 run_inventions();

    /**
     * @brief Start a new invention round: pick 11 to 15 random inventors who have been met, invent on their own and are
     * on standby, give each a random item type from their g_inventor_recipes row and list them in working_inventors.
     */
    void start_invention_round();

    /**
     * @brief Start a shop delivery timer for a newly invented item type, finishing the most recently started timer
     * when none is free.
     * @param item_type One-based item type ID.
     */
    void start_shop_delivery(u16 item_type);

    /**
     * @brief Give an item type its inventor, set its flags and add a random amount to its shop stock.
     * @param item_type One-based item type ID.
     * @param inventor_id Inventor to record.
     * @param set_flag04 Nonzero to set flag 0x04 on the item type (a signed inventor invented it).
     * @param set_flag08 Nonzero to set flag 0x08 and count the item type in signed_inventions (flag 0x04 set) or
     *        unsigned_inventions.
     * @return One when the inventor was recorded; zero for an unlimited-stock item type or one that already has an inventor.
     */
#ifdef SO3_FIELD_1070
    s32 record_invention(u16 item_type, u8 inventor_id, u8 set_flag04);
#else
    s32 record_invention(u16 item_type, u8 inventor_id, u8 set_flag04, s32 set_flag08);
#endif

    /**
     * @brief Pay the player the g_inventor_ranking_rewards ranking reward of each ranked inventor who is signed or in the party.
     */
    void pay_ranking_rewards();

    /**
     * @brief Remove the first unequipped allocation of an item type through lib_remove_allocation.
     * @param item_type One-based item type ID.
     * @return lib_remove_allocation's result, or zero when the item type has no unequipped allocation.
     */
    s32 remove_unequipped_item(u16 item_type);

    /**
     * @brief Allocate a new item of a type, link it into its item type's list and update the counts.
     * @param item_type One-based item type ID.
     * @param modification_number Factor-change count passed to lib_allocation_initialize.
     * @param creator_id Creator recorded as the item type's first creator when it has none.
     * @param factors Eight factor codes, or null for catalog defaults.
     * @param new_item Mark the item as new in inventory lists.
     * @return One-based allocation ID, or zero for an invalid item type, a full pool or twenty items of the type.
     */
    s16 create_item(u16 item_type, u8 modification_number, u8 creator_id, const u16* factors, bool new_item);

    /**
     * @brief Recount an item type's inventory, equipped and battle-usable items and update its flags.
     * @param item_type One-based item type ID.
     */
    void recount_item_type(u16 item_type);

    LibAllocationEquipmentView allocations[LIB_ALLOCATION_COUNT];
    LibInventoryAllocationLinks links[LIB_ALLOCATION_COUNT];
    ItemCreationCategoryRecord item_types[ITEM_TYPE_COUNT];
    LibInventorRecord inventors[LIB_INVENTOR_COUNT];
    LibWorkshopRecord workshops[LIB_WORKSHOP_COUNT];
    LibShopDeliveryTimer timers[LIB_DELIVERY_TIMER_COUNT];
    LibDynamicShop dynamic_shops[LIB_DYNAMIC_SHOP_COUNT];
    u32 invention_interval;
    u32 invention_interval_range;
    s32 invention_countdown;
    u32 payout_interval;
    s32 payout_countdown;
    u8 unk116b4[0x6C];
    u16 delivery_time;
    u16 unsellable_count;
    u16 sellable_count;
    u16 signed_inventions;
    u8 unk11728[2];
    u16 unsigned_inventions;
    u8 unk1172c[2];
    u16 delivered_items;
    u8 unk11730[0x30];
    u8 working_inventors[LIB_FIRST_PARTY_INVENTOR - 1];
    u8 inventor_ranking[LIB_INVENTOR_COUNT];
    u8 working_inventor_count;
    u8 ranked_inventor_count;
    u8 state_changed;
    u8 invention_round_done;
    u8 unk117a6[0x1E];
};

/**
 * @brief Decode effective agility after validating the agility checksum.
 * @param record Character record.
 * @return Effective agility, or zero for an invalid checksum.
 */
s32 lib_character_get_effective_agility(const LibCharacterRecord* record);

/**
 * @brief Get where a party member stands in one of the ten party formations.
 * @param formation Formation, or the first one when it's out of range.
 * @param place Place of the member from 0 to 2, or the first one when it's out of range.
 * @param x Receives the distance from the left, unless null.
 * @param z Receives the distance from the front, unless null.
 */
void lib_get_formation_place(s32 formation, s32 place, float* x, float* z);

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
s32 lib_resolve_detail_entry(void* detail, s32 code, s32 index, s32* kind, s32* value, s32* result_index, s32* remainder);

/**
 * @brief Store one of three value pairs.
 * @param object Receiver holding two arrays of three words.
 * @param index Pair index, ignored outside zero through two.
 * @param first Value for the first array.
 * @param second Value for the second array.
 */
void func_003F9860(void* object, s32 index, s32 first, s32 second);

    void lib_init_character(LibCharacterRecord* record, LibCharacterEquipment* equipment, s32 id);

extern LibCodeList* D_001B64CC;

extern LibCodeTable* D_001B64D0;

/**
 * @brief Learn a symbology; codes 0x90 and 0x91 first learn each of their three table codes the character has no mastery of.
 * @param equipment Character equipment record.
 * @param id One-based code list ID.
 * @param code Symbology code.
 * @param level Level before learning; the new level is one more, at least one.
 */
void lib_learn_symbology(struct LibCharacterEquipment* equipment, s32 id, s32 code, s32 level);

/** @brief Set each party member's aura bits from story flags 0x1C6 through 0x1CB. */
void lib_update_party_auras();

/**
 * @brief Learn a symbology the character has no mastery of yet.
 * @param equipment Character equipment record.
 * @param id One-based code list ID.
 * @param code Symbology code.
 * @param level Level before learning; the new level is one more, at least one.
 * @return func_00409DA0's result, or -1 when the symbology already has mastery.
 */
s32 lib_learn_new_symbology(struct LibCharacterEquipment* equipment, s32 id, s32 code, s32 level);

/** Resident category catalog. */
extern ItemCreationCategoryDefinition* g_item_catalog;

/**
 * @brief Read one of eight ten-bit packed values when the record checksum is valid.
 * @param record Packed item record to validate and read.
 * @param index Packed value index from zero through seven.
 * @return The packed value, or zero for an invalid checksum or index.
 */
u16 lib_allocation_factor(const ItemCreationAllocationRecord* record, u32 index);

/**
 * @brief Return the data of a spell, with its power for a character.
 *
 * A record whose checksum fails gives a much smaller power and a long cast time.
 *
 * @param spell Spell; see BattleSpell.
 * @param mode 1 in battle, 0 for the weaker use in the menu.
 * @param level Level of the spell, limited to one through ten.
 * @param record Character that casts it, or null.
 * @param power Receives the HP damage or the healing, or null.
 * @param shape Receives 0 for one target, 1 for a whole side and another number for the area around the character, or null.
 * @param side Receives 0 if it is for the own side and another number if it is for the enemies, or null.
 * @param elements Receives the element flags, or null.
 * @param range Receives the range, or null.
 * @param cast_time Receives the time it takes to cast, or null.
 * @param mp_damage Receives the MP damage, or null.
 * @return 1 when the spell can be used in this mode, otherwise 0.
 */
s32 lib_get_spell_power(s32 spell, s32 mode, s32 level, const LibCharacterRecord* record, s32* power, s32* shape, s32* side, u32* elements, float* range,
                        s32* cast_time, s32* mp_damage);

/**
 * @brief Return the costs of an ability, which depend on whether it is used as a minor or a major attack.
 *
 * A record whose checksum fails gives random costs.
 *
 * @param ability Ability, 1 through 154.
 * @param record Character whose maximum HP and MP the major costs depend on, or null.
 * @param detail Nonzero to get random HP and MP costs too when the checksum fails.
 * @param minor_mp_cost Receives the MP cost of the minor attack, or null.
 * @param minor_hp_cost Receives the HP cost of the minor attack, or null.
 * @param cp_cost Receives the CP that equipping it takes, or null.
 * @param minor_fury_cost Receives the fury cost of the minor attack, or null.
 * @param major_damage_scale Receives the damage of the major attack times 1024, less one, or null.
 * @param major_fury_cost Receives the fury cost of the major attack, or null.
 * @param major_mp_cost Receives the MP cost of the major attack, or null.
 * @param major_hp_cost Receives the HP cost of the major attack, or null.
 * @return Whether the ability exists.
 */
bool lib_get_ability_costs(s32 ability, LibCharacterRecord* record, void* detail, s32* minor_mp_cost, s32* minor_hp_cost, s32* cp_cost,
                           s32* minor_fury_cost, s32* major_damage_scale, s32* major_fury_cost, s32* major_mp_cost, s32* major_hp_cost);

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
 * @param equipment Character equipment record.
 * @param list_id One-based code list ID.
 * @param code Selected code.
 * @param first Passed through to func_0040A9F0.
 * @param second Passed through to func_0040A9F0.
 */
void func_0040A520(LibCharacterEquipment* equipment, s32 list_id, s32 code, s32 first, s32 second);

/**
 * @brief Find an ability in the list of battle skills a character can have.
 * @param character_id Character number.
 * @param ability Ability; Sophia's and Adray's lists hold spells too.
 * @return Place in the list, where the 26 support skills come first, or -1 if the character can't have it.
 */
s32 lib_find_battle_skill(s32 character_id, s32 ability);

/**
 * @brief Find a spell in the list of symbology a character can learn.
 * @param character_id Character number.
 * @param spell Spell.
 * @return Place in the list, or -1 if the character can't learn it.
 */
s32 lib_find_symbology(s32 character_id, s32 spell);

/** @brief Free the allocation lib_load_game_tables made. */
void lib_free_game_tables(void);

/**
 * @brief Check whether a factor has been counted, clearing the list first if its checksums are bad.
 * @param list Factor count list.
 * @param factor Factor ID.
 * @return Whether the factor's count is positive.
 */
bool lib_factor_counted(LibFactorCounts* list, s32 factor);

extern u8 D_001B64A8;

/** Each character's tactical skill levels: the level each of the seven skills comes at (0xFF for never), then a check byte. */
extern u8* D_001B64D4;

extern u8* D_001B64DC;

extern u8* D_001B64C0;
extern u8* D_001B64D8;

/** Mastery level steps of each battle skill: nine steps, then a check byte. */
extern u8* D_001B64C8;

/** Mastery level steps of each symbology, laid out like D_001B64C8. */
extern u8* D_001B64C4;

/** Per-character mastery level steps of the character-specific battle skills, laid out like D_001B64C8. */
extern u8* D_00507C00[10];

/** Allocation lib_load_game_tables makes and lib_free_game_tables frees. */
extern void* D_001B64AC;
struct LibResourceRecord114;

struct LibResourceRecordC4
{
    s16 kind;
    s16 unk02;
    u8 data[0xC0];

    /**
     * @brief Copy a record.
     * @param other Record to copy.
     * @return This record.
     */
    LibResourceRecordC4& operator=(const LibResourceRecordC4& other);

    /**
     * @brief Clear a character's record pair, run the kind's setup and store the kind.
     * @param input Input record.
     * @param kind Record kind; 1 and 2 have setups.
     */
    void func_00458700(LibResourceRecord114* input, s32 kind);
};

/** Thirty-two-byte item definition with packed stats, factors and inventory flags. */
struct ItemCreationCategoryDefinition
{
#ifdef SO3_FIELD_1070
    // TODO: the older Field build (1070-00) packs its definitions differently. equipment_mask, unlimited_stock,
    // sort_order, model_index, category, unused, creation_difficulty, unsellable, synthesis_material and the eight
    // factors are placed from its code; the rest are guesses.
    u32 equipment_mask : 8;
    u32 base_price : 24;
    u32 unlimited_stock : 1;
    u32 sort_order : 10;
#ifdef SO3_BATTLE_3253
    u32 unk05_3 : 17;
    u32 weapon_variant : 4;
#else
    u32 unk05_3 : 7;
    u32 attack : 14;
#endif
    u32 model_index : 10;
    u32 category : 3;
    u32 unk09_5 : 1;
#ifdef SO3_BATTLE_3253
    u32 unk09_6 : 4;
#else
    u32 weapon_variant : 4;
#endif
    u32 defense : 14;
    u32 agility : 14;
    u32 unk0d_6 : 8;
    u32 initial_factor : 10;
    u32 creation_skill_id : 3;
    u32 unk10_3 : 1;
    u32 factor1 : 10;
    u32 intelligence : 14;
    u32 usage_flags : 2;
    u32 unk13_6 : 1;
    u32 unused : 1;
    u32 creation_difficulty : 7;
    u32 luck : 8;
    u32 stamina : 8;
    u32 unk16_7 : 9;
    u32 unk18_0 : 2;
    u32 factor2 : 10;
    u32 factor3 : 10;
    u32 factor4 : 10;
    u32 unsellable : 1;
    u32 factor5 : 10;
    u32 factor6 : 10;
    u32 final_factor : 10;
    u32 synthesis_material : 1;
#else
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
    u32 sort_order : 10;
    u32 model_index : 10;
    u32 initial_factor : 10;
    u32 usage_flags : 2;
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
#endif
};

/** Saved counts of the factors in the counted factor table, with checksums over the counts and the table. */
struct LibFactorCounts
{
    /**
     * @brief Add up a byte range for a factor count list's checksums, each byte plus three times its index.
     * @param data Bytes to add up.
     * @param size Byte count.
     * @return Sum.
     */
    u16 lib_factor_checksum(const u8* data, s32 size);

    /**
     * @brief Check both of a factor count list's checksums.
     * @return Whether the counts and the factor table both match their checksums.
     */
    bool lib_factor_counts_valid();

    /**
     * @brief Lower a factor's count by one.
     * @param factor Factor ID.
     */
    void lib_factor_count_lower(s32 factor);

    /**
     * @brief Raise a factor's count by one.
     * @param factor Factor ID.
     */
    void lib_factor_count_raise(s32 factor);

    /**
     * @brief Look up a factor's count.
     * @param factor Factor ID.
     * @return Count, or zero for a factor that isn't counted.
     */
    s32 lib_factor_count(s32 factor);

    /**
     * @brief Set a factor's count and refresh the counts' checksum.
     * @param factor Factor ID.
     * @param count New count.
     * @return Whether the factor is counted.
     */
    bool lib_factor_count_set(s32 factor, s32 count);

    /**
     * @brief Clear every count and rewrite both checksums.
     */
    void lib_factor_counts_reset();

    u16 checksum;
    s8 counts[LIB_COUNTED_FACTOR_COUNT];
    u16 table_checksum;
};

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

/**
 * @brief Recalculate a character's effective stats from the base stats, the equipped items and their factors,
 *        the status skills and the battle skills, then scale HP and MP and restore the current values.
 * @param record Character record.
 * @param equipment Character equipment record.
 * @param candidate Item allocation to count in place of one equipped item, or null.
 * @param candidate_slot Equipment slot the candidate replaces.
 * @return One, or zero when either record is null.
 */
s32 lib_character_recalculate_stats(LibCharacterRecord* record, LibCharacterEquipment* equipment,
                                    ItemCreationAllocationRecord* candidate, s32 candidate_slot);

#endif
