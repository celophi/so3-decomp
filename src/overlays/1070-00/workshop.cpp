#include "include_asm.h"
#include "overlays/1070-00/text_00315E30.h"
#include "overlays/1067-00/window_model.h"
#include "overlays/1067-00/object_slots.h"
#include "overlays/lib/object_registry.h"
#include "overlays/1067-00/credits.h"
#include "main/resident_data.h"
#include "sdk/main/libc_guess_00137290.h"
#include "main/archive.h"
#include "main/decode.h"
#include "main/resource_queue.h"
#include "overlays/lib/animation_channels.h"
#include "overlays/1067-00/workshop.h"
#include "overlays/1067-00/event_actor.h"
#include "overlays/1067-00/field_script.h"
#include "overlays/1067-00/shop.h"
#include "overlays/lib/item_allocation.h"
#include "overlays/lib/code_widgets.h"
#include "overlays/lib/game_state.h"
#include "overlays/1067-00/script_object.h"
#include "overlays/1067-00/status_window.h"
#include "overlays/1067-00/battle_start.h"
#include "overlays/1067-00/item_panel.h"
#include "overlays/1067-00/menu_camera.h"
#include "overlays/1067-00/paired_actors.h"
#include "overlays/1067-00/save_data.h"
#include "overlays/1067-00/script_sound_commands.h"
#include "main/dma_queue.h"
#include "overlays/1067-00/field_runtime.h"
#include "overlays/lib/label_widgets.h"
#include "overlays/lib/panel.h"
#include "overlays/lib/renderer.h"
#include "overlays/lib/transform_owner_inlines.h"
#include "overlays/lib/transitions.h"
#include "sdk/main/libkernl_00121940.h"
#include "overlays/lib/camera.h"
#include "overlays/lib/render_buffer.h"
#include "overlays/lib/field_runtime.h"

enum
{
    WORKSHOP_FACTOR_SLOTS = 8,
    WORKSHOP_REFINEMENT_CHANGES = 20,
    WORKSHOP_SKILL_COUNT = 9
};

/**
 * @brief Test whether an inventor is still taking part in the line.
 * @param entry Line inventor.
 * @return One unless the inventor dropped out.
 */
static inline u8 target_entry_active(const FieldLineInventor* entry)
{
    return entry->state != WORKSHOP_INVENTOR_DROPPED;
}

extern LibGameState* g_game_state;

void func_003189D0(void);

void func_00317FB0(void)
{
    func_003189D0();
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
            g_game_state->create_item(item_type, 0, creator, 0, true);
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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/workshop", func_00318100);

u8 func_003186B0(const FieldLineTargets* object, u8 key)
{
    const u8 count = object->inventor_count;
    u8 result = 0;
    const FieldLineInventor* entry = object->entries;

    for (s32 i = 0; i < count; i++, entry++)
    {
        if (key == entry->column)
        {
            result = entry->state;
            break;
        }
    }

    return result;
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
 * @brief Add to an inventor's invention points, keeping them at most 99999999.
 * @param amount Points to add.
 * @param target Inventor to credit.
 */
static inline void add_invention_points(u32 amount, LibInventorRecord* target)
{
    amount += target->points;
    target->points = amount < 100000000 ? amount : 99999999;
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
                add_invention_points(entry->difficulty_share, entry->inventor);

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

INCLUDE_ASM("build/overlays/1070-00/asm/nonmatchings/workshop", func_00318890);

/**
 * @brief Clear every inventor's work state, then run the game state update.
 */
void FieldLineTargets::clear_and_update()
{
    FieldLineInventor* entry = entries;

    for (s32 index = 0; index < inventor_count; index++)
    {
        entry->inventor->work_state = LIB_INVENTOR_STANDBY;
        entry++;
    }

    lib_rank_inventors(g_game_state);
}

void func_00318A30(FieldLineTargets* object)
{
    FieldLineInventor* entry = object->entries;

    for (s32 index = 0; index < object->inventor_count; index++)
    {
        entry->inventor->work_state = 2;
        entry++;
    }
}

/**
 * @brief Store the receiver's value at 0x70 and derive its Fol cost from it with a random markup.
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

extern const u16 g_creation_skill_items[];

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
 * @brief Find the profile of an inventor met in the world.
 * @param index Inventor ID minus one.
 * @return Profile at that index.
 */
static inline const LibInventorProfile* inventor_profile(s32 index)
{
    return &g_inventor_profiles[index];
}

/**
 * @brief Find a party character's inventor profile.
 * @param index Inventor ID minus LIB_FIRST_PARTY_INVENTOR.
 * @return Profile at that index.
 */
static inline const LibPartyInventorProfile* party_inventor_profile(s32 index)
{
    return &g_party_inventor_profiles[index];
}

/**
 * @brief Test whether an inventor is a party character.
 * @param inventor_id Inventor ID.
 * @return One for party characters' inventor IDs, otherwise zero.
 */
static inline u8 is_party_inventor(u8 inventor_id)
{
    return inventor_id >= LIB_FIRST_PARTY_INVENTOR;
}

/**
 * @brief Read an inventor's last signed profile byte.
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline s32 inventor_unk05(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_inventor_profile(inventor_id - LIB_FIRST_PARTY_INVENTOR)->unk0c;
    }

    return inventor_profile(inventor_id - 1)->unk05;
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
        return party_inventor_profile(inventor_id - LIB_FIRST_PARTY_INVENTOR)->cost_percent;
    }

    return inventor_profile(inventor_id - 1)->cost_percent;
}

/**
 * @brief Read an inventor's profile byte that FieldLineTargets::reduce_remaining_amounts averages.
 * @param inventor_id Inventor ID.
 * @return The byte.
 */
static inline u8 inventor_unk01(u8 inventor_id)
{
    if (is_party_inventor(inventor_id))
    {
        return party_inventor_profile(inventor_id - LIB_FIRST_PARTY_INVENTOR)->unk09;
    }

    return inventor_profile(inventor_id - 1)->unk01;
}

/**
 * @brief Find an inventor by their one-based ID.
 * @param state Game state.
 * @param inventor_id One-based inventor ID.
 * @return Inventor record.
 */
static inline LibInventorRecord* inventor_record(LibGameState* state, u8 inventor_id)
{
    return &state->inventors[inventor_id - 1];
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
 * @brief Test an optional inventor ID: zero or one through thirty-eight.
 * @param inventor_id Inventor ID, or zero.
 * @return One when the ID is valid.
 */
static inline u8 valid_inventor_id(u8 inventor_id)
{
    return inventor_id >= 1 && inventor_id < LIB_INVENTOR_COUNT + 1;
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
    for (s32 index = 0; index < LIB_LINE_INVENTOR_COUNT; index++)
    {
        FieldLineInventor* entry = &entries[index];
        entry->inventor = 0;
        entry->recipes = 0;
        entry->talent = entry->unk0c = entry->cost_percent = entry->unk14 = entry->difficulty_share = 0;
        entry->column = entry->recipe_count = entry->pick_count = entry->state = 0;
    }

    step_count = base_talent = talent = value = cost = unk6c = 0;
    cost_percent = unk7c = 0;

    for (s32 index = 0; index < LIB_LINE_INVENTOR_COUNT; index++)
    {
        inventor_ids[index] = 0;
    }

    this->kind = this->workshop = this->line = this->skill = inventor_count = status[0] = 0;
    status[1] = status[2] = 0;
    u8 valid = workshop > 0 && workshop <= LIB_WORKSHOP_COUNT;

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

    for (s32 index = 0; index < LIB_LINE_INVENTOR_COUNT; index++)
    {
        s32 id = inventor_ids[index];

        if (id != 0)
        {
            LibInventorRecord* inventor = inventor_record(g_game_state, id);
            entry->column = index;
            entry->inventor = inventor;
            u8 talent = 0;
            u8 valid_skill = this->skill > 0 && this->skill <= WORKSHOP_SKILL_COUNT;

            if (valid_skill)
            {
                u8 inventor_id = inventor->id;

                if (is_party_inventor(inventor_id))
                {
                    talent = party_inventor_profile(inventor_id - LIB_FIRST_PARTY_INVENTOR)->talents[this->skill - 1];
                }
                else
                {
                    const LibInventorProfile* record = inventor_profile(inventor_id - 1);

                    if (this->skill == record->skill)
                    {
                        talent = record->talent;
                    }
                }
            }

            entry->talent = talent;
            entry->unk0c = inventor_unk01(inventor->id);
            entry->cost_percent = inventor_cost_percent(inventor->id);
            entry->unk14 = inventor_unk05(inventor->id);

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
 * @brief Test whether an item instance has a factor that can be refined (one with a nonzero LibFactorRecord::unk14).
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
        s32 factor = lib_allocation_factor(allocation, index);

        if (factor > 0 && factor != 700)
        {
            s32 record = factor - 1;

            if (g_factor_records[record].unk14 > 0)
            {
                count++;
            }
        }
    }

    return count > 0;
}

void func_00319150(void)
{
    func_003189D0();
}

/**
 * @brief Apply the refinement target's factor changes to its allocation, then release the targets.
 */
void FieldRefinementTarget::apply_factor_changes()
{
    if (changes_done > 0)
    {
        ItemCreationAllocationRecord* record = this->item;
        LibGameState* state = g_game_state;
        lib_uncount_allocation_factors(state, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &state->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        lib_allocation_initialize(record, code, count, factors, true, false);
        lib_count_allocation_factors(state, record);
        state->recount_item_type(code);
    }

    clear_and_update();
}

extern const u8 g_refinement_chances[WORKSHOP_REFINEMENT_CHANGES];

extern const s16 g_factor_refinements[][WORKSHOP_REFINEMENT_CHANGES];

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
        s32 factor = object->factors[index] = lib_allocation_factor(object->item, index);

        if (factor > 0 && factor != 700)
        {
            object->factor_count++;
            const LibFactorRecord* record = &g_factor_records[factor - 1];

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
    s32 difficulty = g_item_catalog[code - 1].creation_difficulty;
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

    if (!allocation || !allocation_in_use(allocation) || transaction_item_category(&g_item_catalog[allocation->definition_index()]) != 0)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        if (lib_allocation_factor(allocation, index) == 0)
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

    if (!allocation || !allocation_in_use(allocation) || !g_item_catalog[allocation->definition_index()].synthesis_material)
    {
        return 0;
    }

    s32 count = 0;

    for (s32 index = 0; index < WORKSHOP_FACTOR_SLOTS; index++)
    {
        s32 factor = lib_allocation_factor(allocation, index);

        if (factor > 0 && factor != 700)
        {
            count++;
        }
    }

    return count > 0;
}

void func_00319B60(void)
{
    func_003189D0();
}

/**
 * @brief Apply the upgrade target's factors to its allocation, consume its material, then release the targets.
 */
void FieldUpgradeTarget::apply_upgrade()
{
    if (factors_added > 0)
    {
        ItemCreationAllocationRecord* record = base;
        LibGameState* state = g_game_state;
        lib_uncount_allocation_factors(state, record);
        u16 code = record->definition_index() + 1;
        ItemCreationCategoryRecord* item = &state->item_types[code - 1];
        u8 count = item->modification_count + 1;

        if (99 < count)
        {
            count = 99;
        }

        item->modification_count = count;
        lib_allocation_initialize(record, code, count, factors, true, false);
        lib_count_allocation_factors(state, record);
        state->recount_item_type(code);
        lib_remove_allocation(g_game_state, material_id);
    }

    clear_and_update();
}

extern const u16 g_upgrade_factors[];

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
        u16 factor = lib_allocation_factor(object->material, index);

        if (factor > 0 && factor != 700)
        {
            step->price = g_factor_records[factor - 1].price;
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
        u16 factor = object->factors[index] = lib_allocation_factor(object->base, index);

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

    object->set_value_and_cost((total + lib_allocation_price(object->base)) / count);
    u16 code = object->base->definition_index() + 1;
    s32 difficulty = g_item_catalog[code - 1].creation_difficulty;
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
