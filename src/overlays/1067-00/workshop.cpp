#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/workshop.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/shop.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"

enum
{
    WORKSHOP_INVENTOR_COUNT = 38,
    WORKSHOP_FIRST_PARTY_INVENTOR = 29,
    WORKSHOP_LINE_INVENTORS = 3,
    WORKSHOP_RECIPE_SLOTS = 200,
    WORKSHOP_FACTOR_SLOTS = 8,
    WORKSHOP_REFINEMENT_CHANGES = 20,
    WORKSHOP_COUNT = 12,
    WORKSHOP_SKILL_COUNT = 9
};

// Resident library ABI spellings used by the Field overlay.
extern ResidentObject1B64F8* g_game_state;

extern const u16 g_creation_skill_items[];

void func_40C690(ResidentObject1B64F8* inventory);

extern const LibRecord504AA0 D_504AA0[];

extern const s16 g_factor_refinements[][WORKSHOP_REFINEMENT_CHANGES];

extern const u8 g_refinement_chances[WORKSHOP_REFINEMENT_CHANGES];

void func_40D1E0(ResidentObject1B64F8* inventory, ItemCreationAllocationRecord* record);

void func_40D260(ResidentObject1B64F8* inventory, ItemCreationAllocationRecord* record);

void func_40D2E0(ItemCreationAllocationRecord* record, u16 item_code, u8 modification_number, const u16* factors, bool new_item,
                            bool suppress_allocation_id);

extern const u16 g_upgrade_factors[];

extern const u16 D_501EE0[][200];

extern const u16 g_party_inventor_recipes[][7][200];

/** Resident view of the 38 inventor records that follow the item types. */
struct TransactionInventors
{
    u8 unk00[0x10D88];
    FieldInventorRecord inventors[WORKSHOP_INVENTOR_COUNT];
};

/** Six-byte NPC inventor record with its talent and one-based creation skill. */
struct TransactionInventorTalent
{
    u8 unk00;
    u8 unk01;
    u8 talent;
    u8 skill;
    s8 cost_percent;
    s8 unk05;
};

/** Thirteen-byte party inventor record with its eight creation-skill talents. */
struct TransactionPartyTalents
{
    u8 talents[8];
    u8 unk08;
    u8 unk09;
    u8 unk0a;
    s8 cost_percent;
    s8 unk0c;
};

extern const TransactionInventorTalent D_501DA0[];

extern const TransactionPartyTalents D_501E50[];

/**
 * @brief Test whether an inventor is still taking part in the line.
 * @param entry Line inventor.
 * @return One unless the inventor dropped out.
 */
static inline u8 target_entry_active(const FieldLineInventor* entry)
{
    return entry->state != WORKSHOP_INVENTOR_DROPPED;
}

/**
 * @brief Add to an inventor's amount, keeping it at most 99999999.
 * @param amount Amount to add.
 * @param target Inventor to credit.
 */
static inline void add_target_amount(u32 amount, FieldInventorRecord* target)
{
    amount += target->unk00;
    target->unk00 = amount < 100000000 ? amount : 99999999;
}

/**
 * @brief Test whether an inventor is a party member.
 * @param inventor_id Inventor ID.
 * @return One for party-member inventor IDs, otherwise zero.
 */
static inline u8 is_party_inventor(u8 inventor_id)
{
    return inventor_id >= WORKSHOP_FIRST_PARTY_INVENTOR;
}

/**
 * @brief Find a party member's creation talents.
 * @param index Party-member index within the table.
 * @return Talent record at that index.
 */
static inline const TransactionPartyTalents* party_talent_record(s32 index)
{
    return &D_501E50[index];
}

/**
 * @brief Find an NPC inventor's talent record.
 * @param index Inventor ID minus one.
 * @return Record at that index.
 */
static inline const TransactionInventorTalent* inventor_talent_record(s32 index)
{
    return &D_501DA0[index];
}

/**
 * @brief Read an inventor's byte at 0x1 (NPC table) or 0x9 (party table).
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline u8 inventor_unk01(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_talent_record(inventor_id - WORKSHOP_FIRST_PARTY_INVENTOR)->unk09;
    }

    return inventor_talent_record(inventor_id - 1)->unk01;
}

/**
 * @brief Read the percentage an inventor adds to a development's Fol cost.
 * @param inventor_id Inventor ID.
 * @return Signed percentage.
 */
static inline s32 inventor_cost_percent(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_talent_record(inventor_id - WORKSHOP_FIRST_PARTY_INVENTOR)->cost_percent;
    }

    return inventor_talent_record(inventor_id - 1)->cost_percent;
}

/**
 * @brief Read an inventor's signed byte at 0x5 (NPC table) or 0xC (party table).
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline s32 inventor_unk05(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_talent_record(inventor_id - WORKSHOP_FIRST_PARTY_INVENTOR)->unk0c;
    }

    return inventor_talent_record(inventor_id - 1)->unk05;
}

/**
 * @brief Test an optional inventor ID: zero or one through thirty-eight.
 * @param inventor_id Inventor ID, or zero.
 * @return One when the ID is valid.
 */
static inline u8 valid_inventor_id(u8 inventor_id)
{
    return inventor_id >= 1 && inventor_id < WORKSHOP_INVENTOR_COUNT + 1;
}

/**
 * @brief Test an optional one-based creation skill: one through nine.
 * @param skill Creation skill.
 * @return One when the skill is valid.
 */
static inline u8 valid_skill(u8 skill)
{
    return skill >= 1 && skill <= WORKSHOP_SKILL_COUNT;
}

/**
 * @brief Find a resident inventor record by its one-based ID.
 * @param inventory Resident item inventory.
 * @param inventor_id One-based inventor ID.
 * @return Inventor record.
 */
static inline FieldInventorRecord* inventor_record(ResidentObject1B64F8* inventory, u8 inventor_id)
{
    return &reinterpret_cast<TransactionInventors*>(inventory)->inventors[inventor_id - 1];
}

/**
 * @brief Split a development difficulty between two or three inventors.
 * @param difficulty Creation difficulty, replaced with the lead inventor's part.
 * @param count Number of inventors sharing the work.
 * @return Part for each helping inventor; only meaningful for a count of two or three.
 */
static inline s32 split_share(s32& difficulty, u8 count)
{
    s32 share;

    if (count == 3)
    {
        share = difficulty / 3;
        difficulty = share + difficulty % 3;
        return share;
    }

    if (count == 2)
    {
        share = difficulty / 2;
        difficulty = share + difficulty % 2;
        return share;
    }

    return share;
}

/**
 * @brief Release the new-item target's inventors.
 */
void FieldLineTargets::release_new_item_target()
{
    clear_and_update();
}

/**
 * @brief Create the target's finished items, then release the targets.
 */
void FieldNewItemTarget::finish_items()
{
    if (made_count > 0)
    {
        u8 creator = inventor_ids[lead_entry];

        for (s32 index = 0; index < made_count; index++)
        {
            reinterpret_cast<LibGameState*>(g_game_state)->func_0040CC70(item_type, 0, creator, 0, true);
        }
    }

    clear_and_update();
}

/**
 * @brief Advance the category-one development target by one step.
 * @return One when the step produced an item, otherwise zero.
 */
s32 FieldNewItemTarget::advance_step()
{
    set_inventors_working();
    s32 result = 0;

    if (pay_cost())
    {
        s32 roll = resident_random_below(100);
        s32 chance = talent - difficulty;

        if (roll < chance)
        {
            made_count++;
            result = 1;
        }

        reduce_remaining_amounts();
    }

    finish_targets(result != 0);
    step_count++;
    status[1] = result;
    return result;
}

/**
 * @brief Set up the new-item development target: draw candidate item types from the inventors' recipe lists.
 * @param object New-item development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill, or zero.
 * @return One on success, or zero for an invalid argument or when no recipe applies.
 */
u8 setup_new_item_target(FieldNewItemTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill)
{
    FieldNewItemPick* pick = object->picks;

    for (s32 index = 0; index < WORKSHOP_RECIPE_SLOTS; index++, pick++)
    {
        pick->item_type = 0;
        pick->entry = 0;
    }

    object->made_count = object->pick_count = object->chosen_pick = object->difficulty = object->base_difficulty = object->lead_entry = 0;
    object->item_type = 0;

    if (!object->setup_workshop(WORKSHOP_KIND_NEW_ITEM, workshop, line, first, second, third, skill))
    {
        return 0;
    }

    FieldLineInventor* entry = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            u8 inventor_id = entry->inventor->inventor_id;
            const u16* recipes;

            if (is_party_inventor(inventor_id))
            {
                recipes = g_party_inventor_recipes[(s32)inventor_id - WORKSHOP_FIRST_PARTY_INVENTOR][object->skill - 1];
            }
            else
            {
                recipes = D_501EE0[inventor_id - 1];
            }

            entry->recipes = recipes;

            if (recipes)
            {
                s32 count = 0;

                for (s32 slot = 0; slot < WORKSHOP_RECIPE_SLOTS; slot++, recipes++)
                {
                    if (*recipes > 0 && !D_001B64F0[*recipes - 1].unused)
                    {
                        count++;
                    }
                }

                entry->recipe_count = count;
            }
        }
    }

    pick = object->picks;

    for (s32 slot = 0; slot < WORKSHOP_RECIPE_SLOTS; slot++)
    {
        u16 best_type = 0;
        s32 best_entry = 0;
        u32 best_roll = 0;
        FieldLineInventor* candidate = object->entries;

        for (s32 index = 0; index < object->inventor_count; index++, candidate++)
        {
            if (target_entry_active(candidate) && candidate->recipes)
            {
                u16 item_type = candidate->recipes[slot];

                if (item_type > 0 && !D_001B64F0[item_type - 1].unused)
                {
                    u32 roll = resident_next_random_word();

                    if (roll >= best_roll)
                    {
                        best_roll = roll;
                        best_type = item_type;
                        best_entry = index;
                    }
                }
            }
        }

        if (best_type)
        {
            pick->item_type = best_type;
            pick->entry = best_entry;
            pick++;
            object->pick_count++;
            object->entries[best_entry].pick_count++;
        }
    }

    if (object->pick_count == 0)
    {
        return 0;
    }

    object->chosen_pick = resident_random_below(object->pick_count);
    FieldNewItemPick* chosen = &object->picks[object->chosen_pick];
    object->item_type = chosen->item_type;
    object->lead_entry = chosen->entry;
    FieldLineInventor* other = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++, other++)
    {
        if (target_entry_active(other) && index != object->lead_entry && other->pick_count <= other->recipe_count / 3)
        {
            other->state = WORKSHOP_INVENTOR_DROPPED;
            object->status[0]--;
        }
    }

    object->total_amounts();
    object->set_value_and_cost(func_414130(&g_game_state->item_types[object->item_type - 1]) / 10);
    s32 difficulty = D_001B64F0[object->item_type - 1].creation_difficulty;
    object->difficulty = difficulty;
    object->base_difficulty = difficulty;
    s32 lead;
    s32 share;

    if (object->status[0] == 3)
    {
        s32 odd = difficulty % 2;
        lead = difficulty / 2 + odd;
        difficulty -= lead;
        odd = difficulty % 2;
        lead += odd;
        share = difficulty / 2;
    }
    else if (object->status[0] == 2)
    {
        share = difficulty / 3;
        lead = difficulty - share;
    }
    else
    {
        lead = difficulty;
        share = 0;
    }

    FieldLineInventor* member = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++, member++)
    {
        if (target_entry_active(member))
        {
            member->difficulty_share = index == object->lead_entry ? lead : share;
        }
    }

    return 1;
}

/**
 * @brief Get the state of the inventor in a column of the line.
 * @param object Line targets.
 * @param column Inventor column.
 * @return The inventor's state, or zero if no inventor works in that column.
 */
u8 get_inventor_state(const FieldLineTargets* object, u8 column)
{
    const u8 count = object->inventor_count;
    u8 state = 0;
    const FieldLineInventor* entry = object->entries;

    for (s32 i = 0; i < count; i++, entry++)
    {
        if (column == entry->column)
        {
            state = entry->state;
            break;
        }
    }

    return state;
}

/**
 * @brief Clear the state of every inventor still taking part in the line.
 * @param object Line targets.
 */
void reset_inventor_states(FieldLineTargets* object)
{
    FieldLineInventor* entry = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->state = WORKSHOP_INVENTOR_IDLE;
        }
    }
}

/**
 * @brief Give every inventor still taking part the step's result, crediting each one's difficulty share on success.
 * @param succeeded Whether the step succeeded.
 */
void FieldLineTargets::finish_targets(bool succeeded)
{
    FieldLineInventor* entry = entries;

    for (s32 index = 0; index < inventor_count; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            s32 state;

            if (succeeded)
            {
                add_target_amount(entry->difficulty_share, entry->inventor);

                state = WORKSHOP_INVENTOR_SUCCEEDED;
            }
            else
            {
                state = WORKSHOP_INVENTOR_FAILED;
            }

            entry->state = state;
        }
    }
}

/**
 * @brief When a roll below 200 beats the inventors' average unk6c, take one to a fifth of that average off the
 * talent.
 */
void FieldLineTargets::reduce_remaining_amounts()
{
    s32 roll = resident_random_below(200);
    s32 share = unk6c / inventor_count;

    if (share < roll)
    {
        s32 remaining = talent - (resident_random_below(share / 5) + 1);

        talent = remaining > 0 ? remaining : 0;
    }
}

/**
 * @brief Pay the receiver's Fol cost when the saved Fol covers it, otherwise flag the shortage.
 * @return True when the cost was paid.
 */
bool ItemCreationTargetPrefix::pay_cost()
{
    bool paid = false;
    ResidentCheckedRecord* record = reinterpret_cast<ResidentCheckedRecord*>(resident_find_entry(resident_get_entry_table(resident_get_system()), 1));
    u16 checksum = record->checksum;
    s32 fol;

    if (checksum != lib_compute_checksum(record->checksum_seed, record->unk26, (u8*)&record->checksum - record->unk26))
    {
        fol = 0;
    }
    else
    {
        fol = record->encoded_fol ^ 0x7CE3C7F7;
    }

    if (fol >= cost)
    {
        fol -= cost;
        set_checked_fol(record, fol);
        paid = true;
    }
    else
    {
        status[2] = 1;
    }

    return paid;
}

/**
 * @brief Clear every inventor's work state, then run the game state update.
 */
void FieldLineTargets::clear_and_update()
{
    FieldLineInventor* entry = entries;

    for (s32 index = 0; index < inventor_count; index++)
    {
        entry->inventor->work_state = 0;
        entry++;
    }

    func_40C690(g_game_state);
}

/**
 * @brief Set every inventor's work state to working.
 */
void FieldLineTargets::set_inventors_working()
{
    FieldLineInventor* entry = entries;

    for (s32 index = 0; index < inventor_count; index++)
    {
        entry->inventor->work_state = 2;
        entry++;
    }
}

/**
 * @brief Store the development's value and derive its Fol cost from it: the inventors' cost percentage plus a random
 * 95 to 105 percent.
 * @param value Value to store.
 */
void FieldLineTargets::set_value_and_cost(u32 value)
{
    this->value = value;
    u32 base;
    s32 total;
    total = cost_percent;
    base = this->value;
    s32 percent = total + (resident_random_below(11) + 95);
    s32 cost = 0.5f + base * (float)percent / 100.0f;
    this->cost = cost > 0 ? cost : 1;
}

/**
 * @brief Total the talents and other values of the inventors still taking part; owning the skill's item adds 20 talent.
 */
void FieldLineTargets::total_amounts()
{
    s32 first = 0;
    s32 second = 0;
    s32 third = 0;
    s32 fourth = 0;
    FieldLineInventor* entry = entries;

    for (s32 i = 0; i < inventor_count; i++, entry++)
    {
        if (target_entry_active(entry))
        {
            first += entry->talent;
            second += entry->unk0c;
            third += entry->cost_percent;
            fourth += entry->unk14;
        }
    }

    u8 kind = skill;

    if (kind > 0 && kind < 8)
    {
        s32 index = g_creation_skill_items[kind] - 1;
        ItemCreationCategoryRecord* item = &g_game_state->item_types[index];

        if (item->inventory_count > 0)
        {
            first += 20;
        }
    }

    talent = first;
    base_talent = first;
    unk6c = second;
    cost_percent = third;
    unk7c = fourth;
}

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
u8 ItemCreationTargetPrefix::setup_workshop(u8 kind, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill)
{
    for (s32 index = 0; index < WORKSHOP_LINE_INVENTORS; index++)
    {
        FieldLineInventor* entry = &entries[index];
        entry->inventor = 0;
        entry->recipes = 0;
        entry->talent = entry->unk0c = entry->cost_percent = entry->unk14 = entry->difficulty_share = 0;
        entry->column = entry->recipe_count = entry->pick_count = entry->state = 0;
    }

    step_count = base_talent = talent = value = cost = unk6c = 0;
    cost_percent = unk7c = 0;

    for (s32 index = 0; index < WORKSHOP_LINE_INVENTORS; index++)
    {
        inventor_ids[index] = 0;
    }

    this->kind = this->workshop = this->line = this->skill = inventor_count = status[0] = 0;
    status[1] = status[2] = 0;
    u8 valid = workshop > 0 && workshop <= WORKSHOP_COUNT;

    if (!valid)
    {
        return 0;
    }

    if (line < 0 || 2 < line)
    {
        return 0;
    }

    if (first > 0 && !valid_inventor_id(first))
    {
        return 0;
    }

    if (second > 0 && !valid_inventor_id(second))
    {
        return 0;
    }

    if (third > 0 && !valid_inventor_id(third))
    {
        return 0;
    }

    if (skill > 0 && !valid_skill(skill))
    {
        return 0;
    }

    this->kind = kind;
    this->workshop = workshop;
    this->line = line;
    inventor_ids[0] = first;
    inventor_ids[1] = second;
    inventor_ids[2] = third;
    this->skill = skill;
    FieldLineInventor* entry = entries;

    for (s32 index = 0; index < WORKSHOP_LINE_INVENTORS; index++)
    {
        s32 id = inventor_ids[index];

        if (id != 0)
        {
            FieldInventorRecord* inventor = inventor_record(g_game_state, id);
            entry->column = index;
            entry->inventor = inventor;
            u8 talent = 0;
            u8 valid_skill = this->skill > 0 && this->skill <= WORKSHOP_SKILL_COUNT;

            if (valid_skill)
            {
                u8 inventor_id = inventor->inventor_id;

                if (is_party_inventor(inventor_id))
                {
                    talent = party_talent_record(inventor_id - WORKSHOP_FIRST_PARTY_INVENTOR)->talents[this->skill - 1];
                }
                else
                {
                    const TransactionInventorTalent* record = inventor_talent_record(inventor_id - 1);

                    if (this->skill == record->skill)
                    {
                        talent = record->talent;
                    }
                }
            }

            entry->talent = talent;
            entry->unk0c = inventor_unk01(inventor->inventor_id);
            entry->cost_percent = inventor_cost_percent(inventor->inventor_id);
            entry->unk14 = inventor_unk05(inventor->inventor_id);

            if (skill > 0 && entry->talent == 0)
            {
                entry->state = WORKSHOP_INVENTOR_DROPPED;
            }
            else
            {
                status[0]++;
            }

            inventor_count++;
            entry++;
        }
    }

    return 1;
}

/**
 * @brief Test whether an item instance has a factor whose record has a nonzero five-bit field at bit 20.
 * @param identifier One-based allocation identifier.
 * @return One when such a factor exists, otherwise zero (also for an invalid or free instance).
 */
u8 can_refine_item(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        s32 factor = func_0040D930(allocation, index);

        if (factor > 0 && factor != 700)
        {
            s32 record = factor - 1;

            if (D_504AA0[record].unk14 > 0)
            {
                count++;
            }
        }
    }

    return count > 0;
}

/**
 * @brief Release the refinement target's inventors.
 */
void FieldLineTargets::release_refinement_target()
{
    clear_and_update();
}

/**
 * @brief Apply the refinement target's factor changes to its allocation, then release the targets.
 */
void FieldRefinementTarget::apply_factor_changes()
{
    if (changes_done > 0)
    {
        ItemCreationAllocationRecord* record = this->item;
        ResidentObject1B64F8* inventory = g_game_state;
        func_40D1E0(inventory, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &inventory->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        func_40D2E0(record, code, count, factors, true, false);
        func_40D260(inventory, record);
        reinterpret_cast<LibGameState*>(inventory)->func_0040D050(code);
    }

    clear_and_update();
}

/**
 * @brief Advance the refinement development target by one step.
 * @return Zero when nothing changed, one for a factor change, two once every planned change is done.
 */
s32 FieldRefinementTarget::advance_step()
{
    if (status[1] == 2)
    {
        return status[1];
    }

    set_inventors_working();
    s32 result = 0;

    if (pay_cost())
    {
        u16* factor = &factors[change_slots[changes_done]];
        const s16* changes = g_factor_refinements[*factor - 1];
        u8 candidates[WORKSHOP_REFINEMENT_CHANGES];
        s32 count = 0;

        for (s32 index = 0; index < WORKSHOP_REFINEMENT_CHANGES; index++)
        {
            if (changes[index] != 0)
            {
                candidates[count++] = index;
            }
        }

        u8 pick = candidates[resident_random_below(count)];
        s32 change = changes[pick];
        s32 threshold = g_refinement_chances[pick];
        s32 roll = resident_random_below(200);
        s32 chance = threshold + talent / 10;

        if (roll < chance)
        {
            result = 1;
        }

        if (result)
        {
            if (change == 0x7FFF)
            {
                *factor = 0;
            }
            else if (change > 0)
            {
                *factor = change;
            }
            else
            {
                u16* slot = factors;

                for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++, slot++)
                {
                    if (*slot == 0)
                    {
                        *slot = -change;
                        break;
                    }
                }
            }

            if (++changes_done >= change_count)
            {
                result = 2;
            }
        }

        reduce_remaining_amounts();
    }

    finish_targets(result != 0);
    step_count++;
    status[1] = result;
    return result;
}

/**
 * @brief Set up the refinement development target for an item instance.
 * @param object Refinement development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill, or zero.
 * @param identifier One-based allocation identifier of the item to refine.
 * @return One on success, or zero for an invalid argument or an item without a qualifying factor.
 */
u8 setup_refinement_target(FieldRefinementTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill, s16 identifier)
{
    object->item = 0;
    object->item_id = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        object->factors[index] = 0;
    }

    object->factor_count = 0;

    for (s32 index = 0; index < 3; index++)
    {
        object->change_slots[index] = 0;
    }

    object->change_count = object->changes_done = 0;

    if (!object->setup_workshop(WORKSHOP_KIND_REFINEMENT, workshop, line, first, second, third, skill))
    {
        return 0;
    }

    object->total_amounts();
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->item = allocation;
    object->item_id = identifier;
    s32 count = 0;
    u32 total = 0;
    u8 slots[8];

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        s32 factor = object->factors[index] = func_0040D930(object->item, index);

        if (factor > 0 && factor != 700)
        {
            object->factor_count++;
            const LibRecord504AA0* record = &D_504AA0[factor - 1];

            if (record->unk14 > 0)
            {
                slots[count++] = index;
            }

            total += record->price;
        }
    }

    if (count == 0)
    {
        return 0;
    }

    object->set_value_and_cost(total / object->factor_count);
    object->change_count = resident_random_below(count < 4 ? count : 3) + 1;

    for (s32 index = 0; index < object->change_count; index++)
    {
        s32 pick = resident_random_below(count);
        object->change_slots[index] = slots[pick];
        count--;

        for (; pick < count; pick++)
        {
            slots[pick] = slots[pick + 1];
        }
    }

    u16 code = object->item->definition_index() + 1;
    s32 difficulty = D_001B64F0[code - 1].creation_difficulty;
    s32 share = split_share(difficulty, object->status[0]);

    FieldLineInventor* entry = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->difficulty_share = index == 0 ? difficulty : share;
        }
    }

    return 1;
}

/**
 * @brief Test whether an item instance of category zero has an empty factor slot.
 * @param identifier One-based allocation identifier.
 * @return One when it has an empty factor slot, otherwise zero (also for an invalid or free instance).
 */
u8 has_empty_factor_slot(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation_in_use(allocation) || transaction_item_category(&D_001B64F0[allocation->definition_index()]) != 0)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        if (func_0040D930(allocation, index) == 0)
        {
            count++;
        }
    }

    return count > 0;
}

/**
 * @brief Test whether an item instance that is a synthesis material has a factor.
 * @param identifier One-based allocation identifier.
 * @return One when it has a factor, otherwise zero (also for an invalid or free instance).
 */
u8 is_factor_material(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, identifier);

    if (!allocation || !allocation_in_use(allocation) || !D_001B64F0[allocation->definition_index()].synthesis_material)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        s32 factor = func_0040D930(allocation, index);

        if (factor > 0 && factor != 700)
        {
            count++;
        }
    }

    return count > 0;
}

/**
 * @brief Release the upgrade target's inventors.
 */
void FieldLineTargets::release_upgrade_target()
{
    clear_and_update();
}

/**
 * @brief Apply the upgrade target's factors to its allocation, consume its material, then release the targets.
 */
void FieldUpgradeTarget::apply_upgrade()
{
    if (factors_added > 0)
    {
        ItemCreationAllocationRecord* record = base;
        ResidentObject1B64F8* inventory = g_game_state;
        func_40D1E0(inventory, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &inventory->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        func_40D2E0(record, code, count, factors, true, false);
        func_40D260(inventory, record);
        reinterpret_cast<LibGameState*>(inventory)->func_0040D050(code);
        func_40C9F0(g_game_state, material_id);
    }

    clear_and_update();
}

/**
 * @brief Advance the upgrade development target by one step.
 * @return One for a completed step, two once every step or factor slot is used.
 */
s32 FieldUpgradeTarget::advance_step()
{
    if (status[1] == 2)
    {
        return status[1];
    }

    set_inventors_working();
    s32 result = 0;

    if (pay_cost())
    {
        FieldUpgradeStep* step = &steps[steps_done++];
        s32 index = step->factor - 1;
        u16 factor = g_upgrade_factors[index];

        if (factor != 0)
        {
            factors[empty_slots[factors_added++]] = factor;
        }

        result = 1;

        if (steps_done >= upgrade_step_count || factors_added >= empty_count)
        {
            result = 2;
        }
    }

    finish_targets(result != 0);
    step_count++;
    status[1] = result;
    return result;
}

/**
 * @brief Set up the combination development target for a base item and a material item.
 * @param object Combination development target.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param base One-based allocation identifier of the item that receives factors.
 * @param material One-based allocation identifier of the item whose factors are transferred.
 * @return One on success, or zero for an invalid argument or items without usable factors.
 */
u8 setup_upgrade_target(FieldUpgradeTarget* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, s16 base, s16 material)
{
    object->material = 0;
    object->material_id = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        object->steps[index].price = 0;
        object->steps[index].factor = 0;
    }

    object->upgrade_step_count = 0;
    object->base = 0;
    object->base_id = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        object->empty_slots[index] = 0;
    }

    object->empty_count = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        object->factors[index] = 0;
    }

    object->steps_done = object->factors_added = 0;

    if (!object->setup_workshop(WORKSHOP_KIND_UPGRADE, workshop, line, first, second, third, 0))
    {
        return 0;
    }

    object->total_amounts();
    ItemCreationAllocationRecord* allocation = transaction_allocation(g_game_state, material);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->material = allocation;
    object->material_id = material;
    FieldUpgradeStep* step = object->steps;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        u16 factor = func_0040D930(object->material, index);

        if (factor > 0 && factor != 700)
        {
            step->price = D_504AA0[factor - 1].price;
            step->factor = factor;
            step++;
            object->upgrade_step_count++;
        }
    }

    if (object->upgrade_step_count == 0)
    {
        return 0;
    }

    allocation = transaction_allocation(g_game_state, base);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->base = allocation;
    object->base_id = base;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        u16 factor = object->factors[index] = func_0040D930(object->base, index);

        if (factor == 0)
        {
            object->empty_slots[object->empty_count] = index;
            object->empty_count++;
        }
    }

    s32 count = object->empty_count;

    if (count == 0)
    {
        return 0;
    }

    count = count < object->upgrade_step_count ? count : object->upgrade_step_count;

    u32 total = 0;
    FieldUpgradeStep* source = object->steps;

    for (s32 index = 0; index < count; index++)
    {
        total += source->price;
        source++;
    }

    object->set_value_and_cost((total + func_0040D760(object->base)) / count);
    u16 code = object->base->definition_index() + 1;
    s32 difficulty = D_001B64F0[code - 1].creation_difficulty;
    s32 share = split_share(difficulty, object->status[0]);
    FieldLineInventor* entry = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->difficulty_share = index == 0 ? difficulty : share;
        }
    }

    return 1;
}
