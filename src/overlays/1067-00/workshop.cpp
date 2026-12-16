#include "include_asm.h"
#include "main/resident_data.h"
#include "overlays/1067-00/workshop.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/shop.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/code_widgets.h"

// Resident library ABI spellings used by the Field overlay.
extern "C" ResidentObject1B64F8* D_001B64F8;

extern "C" const u16 D_32348E[];

extern "C" void func_40C690(ResidentObject1B64F8* inventory);

extern "C" const LibRecord504AA0 D_504AA0[];

extern "C" const s16 D_3234A0[][20];

extern "C" const u8 D_32A280[20];

extern "C" void func_40D1E0(ResidentObject1B64F8* inventory, ItemCreationAllocationRecord* record);

extern "C" void func_40D260(ResidentObject1B64F8* inventory, ItemCreationAllocationRecord* record);

extern "C" void func_40D050(ResidentObject1B64F8* inventory, u16 item_type);

extern "C" void func_40D2E0(ItemCreationAllocationRecord* record, u16 item_code, u8 modification_number, const u16* factors, bool new_item,
                            bool suppress_allocation_id);

extern "C" const u16 D_32A2A0[];

extern "C" const u16 D_501EE0[][200];

extern "C" const u16 D_31C730[][7][200];

/** Resident view of the 38 inventor records that follow the item types. */
struct TransactionInventors
{
    u8 unk00[0x10D88];
    FieldByteState0A inventors[38];
};

/** Six-byte NPC inventor record with its talent and one-based creation skill. */
struct TransactionInventorTalent
{
    u8 unk00;
    u8 unk01;
    u8 talent;
    u8 skill;
    s8 unk04;
    s8 unk05;
};

/** Thirteen-byte party inventor record with its eight creation-skill talents. */
struct TransactionPartyTalents
{
    u8 talents[8];
    u8 unk08;
    u8 unk09;
    u8 unk0a;
    s8 unk0b;
    s8 unk0c;
};

extern "C" const TransactionInventorTalent D_501DA0[];

extern "C" const TransactionPartyTalents D_501E50[];

/**
 * @brief Test whether a target entry is still taking part (its state is not three).
 * @param entry Target entry.
 * @return One unless the entry is in state three.
 */
static inline u8 target_entry_active(const FieldStateTargetEntry* entry)
{
    return entry->unk1f != 3;
}

/**
 * @brief Add to a target's amount, keeping it at most 99999999.
 * @param amount Amount to add.
 * @param target Target to credit.
 */
static inline void add_target_amount(u32 amount, FieldByteState0A* target)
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
    return inventor_id >= 29;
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
        return party_talent_record(inventor_id - 29)->unk09;
    }

    return inventor_talent_record(inventor_id - 1)->unk01;
}

/**
 * @brief Read an inventor's signed byte at 0x4 (NPC table) or 0xB (party table).
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline s32 inventor_unk04(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_talent_record(inventor_id - 29)->unk0b;
    }

    return inventor_talent_record(inventor_id - 1)->unk04;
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
        return party_talent_record(inventor_id - 29)->unk0c;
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
    return inventor_id >= 1 && inventor_id < 39;
}

/**
 * @brief Test an optional one-based creation skill: one through nine.
 * @param skill Creation skill.
 * @return One when the skill is valid.
 */
static inline u8 valid_skill(u8 skill)
{
    return skill >= 1 && skill < 10;
}

/**
 * @brief Find a resident inventor record by its one-based ID.
 * @param inventory Resident item inventory.
 * @param inventor_id One-based inventor ID.
 * @return Inventor record.
 */
static inline FieldByteState0A* inventor_record(ResidentObject1B64F8* inventory, u8 inventor_id)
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
 * @brief Forward the object to func_002FB840.
 * @param object Object to forward.
 */
extern "C" void func_002FAE00(FieldStateTargets* object)
{
    func_002FB840(object);
}

/**
 * @brief Create the target's finished items, then release the targets.
 * @param object Category-one development target.
 */
extern "C" void func_002FAE20(FieldClass15BB30* object)
{
    if (object->unk3b0 > 0)
    {
        u8 creator = object->unk80[object->unk3c4];

        for (s32 index = 0; index < object->unk3b0; index++)
        {
            func_40CC70(D_001B64F8, object->unk3c8, 0, creator, 0, true);
        }
    }

    func_002FB840(object);
}

/**
 * @brief Advance the category-one development target by one step.
 * @param object Category-one development target.
 * @return One when the step produced an item, otherwise zero.
 */
extern "C" s32 func_002FAEB0(FieldClass15BB30* object)
{
    func_002FB8A0(object);
    s32 result = 0;

    if (func_002FB6F0(object))
    {
        s32 roll = resident_random_below(100);
        s32 chance = object->unk68 - object->unk3bc;

        if (roll < chance)
        {
            object->unk3b0++;
            result = 1;
        }

        func_002FB650(object);
    }

    func_002FB5B0(object, result != 0);
    object->unk60++;
    object->unk88[1] = result;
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
extern "C" u8 func_002FAF50(FieldClass15BB30* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill)
{
    FieldClass15BB30Pick* pick = object->unk90;

    for (s32 index = 0; index < 200; index++, pick++)
    {
        pick->item_type = 0;
        pick->entry = 0;
    }

    object->unk3b0 = object->unk3b4 = object->unk3b8 = object->unk3bc = object->unk3c0 = object->unk3c4 = 0;
    object->unk3c8 = 0;

    if (!func_002FBA90(object, 1, workshop, line, first, second, third, skill))
    {
        return 0;
    }

    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            u8 inventor_id = entry->target->inventor_id;
            const u16* recipes;

            if (is_party_inventor(inventor_id))
            {
                recipes = D_31C730[(s32)inventor_id - 29][object->unk86 - 1];
            }
            else
            {
                recipes = D_501EE0[inventor_id - 1];
            }

            entry->recipes = recipes;

            if (recipes)
            {
                s32 count = 0;

                for (s32 slot = 0; slot < 200; slot++, recipes++)
                {
                    if (*recipes > 0 && !D_001B64F0[*recipes - 1].unused)
                    {
                        count++;
                    }
                }

                entry->unk1d = count;
            }
        }
    }

    pick = object->unk90;

    for (s32 slot = 0; slot < 200; slot++)
    {
        u16 best_type = 0;
        s32 best_entry = 0;
        u32 best_roll = 0;
        FieldStateTargetEntry* candidate = object->entries;

        for (s32 index = 0; index < object->unk87; index++, candidate++)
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
            object->unk3b4++;
            object->entries[best_entry].unk1e++;
        }
    }

    if (object->unk3b4 == 0)
    {
        return 0;
    }

    object->unk3b8 = resident_random_below(object->unk3b4);
    FieldClass15BB30Pick* chosen = &object->unk90[object->unk3b8];
    object->unk3c8 = chosen->item_type;
    object->unk3c4 = chosen->entry;
    FieldStateTargetEntry* other = object->entries;

    for (s32 index = 0; index < object->unk87; index++, other++)
    {
        if (target_entry_active(other) && index != object->unk3c4 && other->unk1e <= other->unk1d / 3)
        {
            other->unk1f = 3;
            object->unk88[0]--;
        }
    }

    func_002FB9B0(object);
    func_002FB8E0(object, func_414130(&D_001B64F8->item_types[object->unk3c8 - 1]) / 10);
    s32 difficulty = D_001B64F0[object->unk3c8 - 1].creation_difficulty;
    object->unk3bc = difficulty;
    object->unk3c0 = difficulty;
    s32 lead;
    s32 share;

    if (object->unk88[0] == 3)
    {
        s32 odd = difficulty % 2;
        lead = difficulty / 2 + odd;
        difficulty -= lead;
        odd = difficulty % 2;
        lead += odd;
        share = difficulty / 2;
    }
    else if (object->unk88[0] == 2)
    {
        share = difficulty / 3;
        lead = difficulty - share;
    }
    else
    {
        lead = difficulty;
        share = 0;
    }

    FieldStateTargetEntry* member = object->entries;

    for (s32 index = 0; index < object->unk87; index++, member++)
    {
        if (target_entry_active(member))
        {
            member->unk18 = index == object->unk3c4 ? lead : share;
        }
    }

    return 1;
}

u8 func_002FB510(const FieldStateTargets* object, u8 key)
{
    const u8 count = object->unk87;
    u8 result = 0;
    const FieldStateTargetEntry* entry = object->entries;

    for (s32 i = 0; i < count; i++, entry++)
    {
        if (key == entry->unk1c)
        {
            result = entry->unk1f;
            break;
        }
    }

    return result;
}

/**
 * @brief Clear the state of every populated target that is not in state three.
 * @param object Receiver containing the target entries.
 */
extern "C" void func_002FB560(FieldStateTargets* object)
{
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->unk1f = 0;
        }
    }
}

/**
 * @brief Finish every target that is not in state three, crediting each target's amount on success.
 * @param object Receiver containing the target entries.
 * @param succeeded Whether the step succeeded.
 */
extern "C" void func_002FB5B0(FieldStateTargets* object, bool succeeded)
{
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            s32 state;

            if (succeeded)
            {
                add_target_amount(entry->unk18, entry->target);

                state = 1;
            }
            else
            {
                state = 2;
            }

            entry->unk1f = state;
        }
    }
}

/**
 * @brief Randomly reduce the targets' remaining amount at 0x68 by up to a fifth of the per-target amount at 0x6C.
 * @param object Receiver containing the target entries.
 */
extern "C" void func_002FB650(FieldStateTargets* object)
{
    s32 roll = resident_random_below(200);
    s32 share = object->unk6c / object->unk87;

    if (share < roll)
    {
        s32 remaining = object->unk68 - (resident_random_below(share / 5) + 1);

        object->unk68 = remaining > 0 ? remaining : 0;
    }
}

/**
 * @brief Pay the receiver's Fol cost when the saved Fol covers it, otherwise flag the shortage.
 * @param object Receiver containing the cost.
 * @return True when the cost was paid.
 */
extern "C" bool func_002FB6F0(ItemCreationTargetPrefix* object)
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

    if (fol >= object->unk78)
    {
        fol -= object->unk78;
        set_checked_fol(record, fol);
        paid = true;
    }
    else
    {
        object->unk88[2] = 1;
    }

    return paid;
}

/**
 * @brief Clear every populated target's byte at 0xA, then run the game state update.
 * @param object Receiver containing the target entries.
 */
extern "C" void func_002FB840(FieldStateTargets* object)
{
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++)
    {
        entry->target->unk0a = 0;
        entry++;
    }

    func_40C690(D_001B64F8);
}

void func_002FB8A0(FieldStateTargets* object)
{
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++)
    {
        entry->target->unk0a = 2;
        entry++;
    }
}

/**
 * @brief Store the receiver's value at 0x70 and derive its Fol cost from it with a random markup.
 * @param object Receiver containing the targets' totals.
 * @param value Value to store.
 */
extern "C" void func_002FB8E0(FieldStateTargets* object, u32 value)
{
    object->unk70 = value;
    u32 base;
    s32 total;
    total = object->unk74;
    base = object->unk70;
    s32 percent = total + (resident_random_below(11) + 95);
    s32 cost = 0.5f + base * (float)percent / 100.0f;
    object->unk78 = cost > 0 ? cost : 1;
}

/**
 * @brief Total the active targets' amounts and store them in the receiver's totals.
 * @param object Receiver containing the target entries.
 */
extern "C" void func_002FB9B0(FieldStateTargets* object)
{
    s32 first = 0;
    s32 second = 0;
    s32 third = 0;
    s32 fourth = 0;
    FieldStateTargetEntry* entry = object->entries;

    for (s32 i = 0; i < object->unk87; i++, entry++)
    {
        if (target_entry_active(entry))
        {
            first += entry->unk08;
            second += entry->unk0c;
            third += entry->unk10;
            fourth += entry->unk14;
        }
    }

    u8 kind = object->unk86;

    if (kind > 0 && kind < 8)
    {
        s32 index = D_32348E[kind] - 1;
        ItemCreationCategoryRecord* item = &D_001B64F8->item_types[index];

        if (item->inventory_count > 0)
        {
            first += 20;
        }
    }

    object->unk68 = first;
    object->unk64 = first;
    object->unk6c = second;
    object->unk74 = third;
    object->unk7c = fourth;
}

/**
 * @brief Reset the targets and set them up for a workshop line and up to three inventors.
 * @param object Targets to set up.
 * @param kind Development kind.
 * @param workshop One-based workshop ID from one through twelve.
 * @param line Line index from zero through two.
 * @param first First inventor ID, or zero.
 * @param second Second inventor ID, or zero.
 * @param third Third inventor ID, or zero.
 * @param skill One-based creation skill from one through nine, or zero.
 * @return One on success, or zero for an invalid argument.
 */
extern "C" u8 func_002FBA90(ItemCreationTargetPrefix* object, u8 kind, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill)
{
    for (s32 index = 0; index < 3; index++)
    {
        FieldStateTargetEntry* entry = &object->entries[index];
        entry->target = 0;
        entry->recipes = 0;
        entry->unk08 = entry->unk0c = entry->unk10 = entry->unk14 = entry->unk18 = 0;
        entry->unk1c = entry->unk1d = entry->unk1e = entry->unk1f = 0;
    }

    object->unk60 = object->unk64 = object->unk68 = object->unk70 = object->unk78 = object->unk6c = 0;
    object->unk74 = object->unk7c = 0;

    for (s32 index = 0; index < 3; index++)
    {
        object->unk80[index] = 0;
    }

    object->unk83 = object->unk84 = object->unk85 = object->unk86 = object->unk87 = object->unk88[0] = 0;
    object->unk88[1] = object->unk88[2] = 0;
    u8 valid = workshop > 0 && workshop < 13;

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

    object->unk83 = kind;
    object->unk84 = workshop;
    object->unk85 = line;
    object->unk80[0] = first;
    object->unk80[1] = second;
    object->unk80[2] = third;
    object->unk86 = skill;
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < 3; index++)
    {
        s32 id = object->unk80[index];

        if (id != 0)
        {
            FieldByteState0A* inventor = inventor_record(D_001B64F8, id);
            entry->unk1c = index;
            entry->target = inventor;
            u8 talent = 0;
            u8 valid_skill = object->unk86 > 0 && object->unk86 < 10;

            if (valid_skill)
            {
                u8 inventor_id = inventor->inventor_id;

                if (is_party_inventor(inventor_id))
                {
                    talent = party_talent_record(inventor_id - 29)->talents[object->unk86 - 1];
                }
                else
                {
                    const TransactionInventorTalent* record = inventor_talent_record(inventor_id - 1);

                    if (object->unk86 == record->skill)
                    {
                        talent = record->talent;
                    }
                }
            }

            entry->unk08 = talent;
            entry->unk0c = inventor_unk01(inventor->inventor_id);
            entry->unk10 = inventor_unk04(inventor->inventor_id);
            entry->unk14 = inventor_unk05(inventor->inventor_id);

            if (skill > 0 && entry->unk08 == 0)
            {
                entry->unk1f = 3;
            }
            else
            {
                object->unk88[0]++;
            }

            object->unk87++;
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
u8 func_002FBED0(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < 8; index++)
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
 * @brief Forward the object to func_002FB840.
 * @param object Object to forward.
 */
extern "C" void func_002FBFC0(FieldStateTargets* object)
{
    func_002FB840(object);
}

/**
 * @brief Apply the refinement target's factor changes to its allocation, then release the targets.
 * @param object Refinement development target.
 */
extern "C" void func_002FBFE0(FieldClass15BB50* object)
{
    if (object->unkb4 > 0)
    {
        ItemCreationAllocationRecord* record = object->unk90;
        ResidentObject1B64F8* inventory = D_001B64F8;
        func_40D1E0(inventory, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &inventory->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        func_40D2E0(record, code, count, object->unk96, true, false);
        func_40D260(inventory, record);
        func_40D050(inventory, code);
    }

    func_002FB840(object);
}

/**
 * @brief Advance the refinement development target by one step.
 * @param object Refinement development target.
 * @return Zero when nothing changed, one for a factor change, two once every planned change is done.
 */
extern "C" s32 func_002FC120(FieldClass15BB50* object)
{
    if (object->unk88[1] == 2)
    {
        return object->unk88[1];
    }

    func_002FB8A0(object);
    s32 result = 0;

    if (func_002FB6F0(object))
    {
        u16* factor = &object->unk96[object->unkac[object->unkb4]];
        const s16* changes = D_3234A0[*factor - 1];
        u8 candidates[20];
        s32 count = 0;

        for (s32 index = 0; index < 20; index++)
        {
            if (changes[index] != 0)
            {
                candidates[count++] = index;
            }
        }

        u8 pick = candidates[resident_random_below(count)];
        s32 change = changes[pick];
        s32 threshold = D_32A280[pick];
        s32 roll = resident_random_below(200);
        s32 chance = threshold + object->unk68 / 10;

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
                u16* slot = object->unk96;

                for (s32 index = 0; index < 8; index++, slot++)
                {
                    if (*slot == 0)
                    {
                        *slot = -change;
                        break;
                    }
                }
            }

            if (++object->unkb4 >= object->unkb0)
            {
                result = 2;
            }
        }

        func_002FB650(object);
    }

    func_002FB5B0(object, result != 0);
    object->unk60++;
    object->unk88[1] = result;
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
extern "C" u8 func_002FC310(FieldClass15BB50* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, u8 skill, s16 identifier)
{
    object->unk90 = 0;
    object->unk94 = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->unk96[index] = 0;
    }

    object->unka8 = 0;

    for (s32 index = 0; index < 3; index++)
    {
        object->unkac[index] = 0;
    }

    object->unkb0 = object->unkb4 = 0;

    if (!func_002FBA90(object, 2, workshop, line, first, second, third, skill))
    {
        return 0;
    }

    func_002FB9B0(object);
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->unk90 = allocation;
    object->unk94 = identifier;
    s32 count = 0;
    u32 total = 0;
    u8 slots[8];

    for (s32 index = 0; index < 8; index++)
    {
        s32 factor = object->unk96[index] = func_0040D930(object->unk90, index);

        if (factor > 0 && factor != 700)
        {
            object->unka8++;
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

    func_002FB8E0(object, total / object->unka8);
    object->unkb0 = resident_random_below(count < 4 ? count : 3) + 1;

    for (s32 index = 0; index < object->unkb0; index++)
    {
        s32 pick = resident_random_below(count);
        object->unkac[index] = slots[pick];
        count--;

        for (; pick < count; pick++)
        {
            slots[pick] = slots[pick + 1];
        }
    }

    u16 code = object->unk90->definition_index() + 1;
    s32 difficulty = D_001B64F0[code - 1].creation_difficulty;
    s32 share = split_share(difficulty, object->unk88[0]);

    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->unk18 = index == 0 ? difficulty : share;
        }
    }

    return 1;
}

/**
 * @brief Test whether an item instance of category zero has an empty factor slot.
 * @param identifier One-based allocation identifier.
 * @return One when it has an empty factor slot, otherwise zero (also for an invalid or free instance).
 */
u8 func_002FC730(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation_in_use(allocation) || transaction_item_category(&D_001B64F0[allocation->definition_index()]) != 0)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < 8; index++)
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
u8 func_002FC880(s16 identifier)
{
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, identifier);

    if (!allocation || !allocation_in_use(allocation) || !D_001B64F0[allocation->definition_index()].synthesis_material)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < 8; index++)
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
 * @brief Forward the object to func_002FB840.
 * @param object Object to forward.
 */
extern "C" void func_002FC9D0(FieldStateTargets* object)
{
    func_002FB840(object);
}

/**
 * @brief Apply the upgrade target's factors to its allocation, consume its material, then release the targets.
 * @param object Upgrade development target.
 */
extern "C" void func_002FC9F0(FieldClass15BB70* object)
{
    if (object->unk104 > 0)
    {
        ItemCreationAllocationRecord* record = object->unkdc;
        ResidentObject1B64F8* inventory = D_001B64F8;
        func_40D1E0(inventory, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &inventory->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        func_40D2E0(record, code, count, object->unkf0, true, false);
        func_40D260(inventory, record);
        func_40D050(inventory, code);
        func_40C9F0(D_001B64F8, object->unk94);
    }

    func_002FB840(object);
}

/**
 * @brief Advance the upgrade development target by one step.
 * @param object Upgrade development target.
 * @return One for a completed step, two once every step or factor slot is used.
 */
extern "C" s32 func_002FCB40(FieldClass15BB70* object)
{
    if (object->unk88[1] == 2)
    {
        return object->unk88[1];
    }

    func_002FB8A0(object);
    s32 result = 0;

    if (func_002FB6F0(object))
    {
        FieldClass15BB70Step* step = &object->unk98[object->unk100++];
        s32 index = step->unk04 - 1;
        u16 factor = D_32A2A0[index];

        if (factor != 0)
        {
            object->unkf0[object->unke2[object->unk104++]] = factor;
        }

        result = 1;

        if (object->unk100 >= object->unkd8 || object->unk104 >= object->unkec)
        {
            result = 2;
        }
    }

    func_002FB5B0(object, result != 0);
    object->unk60++;
    object->unk88[1] = result;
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
extern "C" u8 func_002FCC50(FieldClass15BB70* object, u8 workshop, u8 line, u8 first, u8 second, u8 third, s16 base, s16 material)
{
    object->unk90 = 0;
    object->unk94 = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->unk98[index].unk00 = 0;
        object->unk98[index].unk04 = 0;
    }

    object->unkd8 = 0;
    object->unkdc = 0;
    object->unke0 = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->unke2[index] = 0;
    }

    object->unkec = 0;

    for (s32 index = 0; index < 8; index++)
    {
        object->unkf0[index] = 0;
    }

    object->unk100 = object->unk104 = 0;

    if (!func_002FBA90(object, 3, workshop, line, first, second, third, 0))
    {
        return 0;
    }

    func_002FB9B0(object);
    ItemCreationAllocationRecord* allocation = transaction_allocation(D_001B64F8, material);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->unk90 = allocation;
    object->unk94 = material;
    FieldClass15BB70Step* step = object->unk98;

    for (s32 index = 0; index < 8; index++)
    {
        u16 factor = func_0040D930(object->unk90, index);

        if (factor > 0 && factor != 700)
        {
            step->unk00 = D_504AA0[factor - 1].price;
            step->unk04 = factor;
            step++;
            object->unkd8++;
        }
    }

    if (object->unkd8 == 0)
    {
        return 0;
    }

    allocation = transaction_allocation(D_001B64F8, base);

    if (!allocation || !allocation->allocated)
    {
        return 0;
    }

    object->unkdc = allocation;
    object->unke0 = base;

    for (s32 index = 0; index < 8; index++)
    {
        u16 factor = object->unkf0[index] = func_0040D930(object->unkdc, index);

        if (factor == 0)
        {
            object->unke2[object->unkec] = index;
            object->unkec++;
        }
    }

    s32 count = object->unkec;

    if (count == 0)
    {
        return 0;
    }

    count = count < object->unkd8 ? count : object->unkd8;

    u32 total = 0;
    FieldClass15BB70Step* source = object->unk98;

    for (s32 index = 0; index < count; index++)
    {
        total += source->unk00;
        source++;
    }

    func_002FB8E0(object, (total + func_40D760(object->unkdc)) / count);
    u16 code = object->unkdc->definition_index() + 1;
    s32 difficulty = D_001B64F0[code - 1].creation_difficulty;
    s32 share = split_share(difficulty, object->unk88[0]);
    FieldStateTargetEntry* entry = object->entries;

    for (s32 index = 0; index < object->unk87; index++, entry++)
    {
        if (target_entry_active(entry))
        {
            entry->unk18 = index == 0 ? difficulty : share;
        }
    }

    return 1;
}
