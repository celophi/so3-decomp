#include "overlays/3454-00/battle_abilities.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_actor_distance.h"
#include "overlays/3454-00/battle_actor_path.h"
#include "overlays/3454-00/battle_checks.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_plan.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_spells.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/lib/character_ids.h"
#include "overlays/lib/sound_effects.h"

/** Heights of a target above the ground, one bit each, and the mark for an attack a character doesn't have. */
enum BattleTargetHeight
{
    TARGET_HEIGHT_HIGH = 1,
    TARGET_HEIGHT_MIDDLE = 2,
    TARGET_HEIGHT_LOW = 4,
    TARGET_HEIGHT_NO_ATTACK = 8
};

/** Heights that the twelve normal attacks of a character reach. */
struct BattleAttackHeights
{
    u8 flags[ACTION_CHARGE];
};

extern BattleAttackHeights g_ally_attack_heights[];
extern u8 g_battle_skills_reaching_up[];
extern u8 g_is_attack_spell[];
extern s32 g_spell_hit_counts[];
extern float g_spell_ranges[];

/**
 * @brief Return whether a character's HP is below a fraction of its maximum.
 * @param record Character record.
 * @param divisor Divisor of the maximum.
 * @return Whether the HP is lower.
 */
static inline bool is_hp_below(LibCharacterRecord* record, s32 divisor)
{
    s32 hp = character_hp(record);
    return hp < character_max_hp(record) / divisor;
}

/**
 * @brief Return whether a character's MP is below a fraction of its maximum.
 * @param record Character record.
 * @param divisor Divisor of the maximum.
 * @return Whether the MP is lower.
 */
static inline bool is_mp_below(LibCharacterRecord* record, s32 divisor)
{
    s32 mp = character_mp(record);
    return mp < character_max_mp(record) / divisor;
}

/**
 * @brief Find what the first character that a player controls is aiming at.
 * @param characters Actors of the battle.
 * @return Its target, or null.
 */
static inline BattleActor* find_controlled_target(BattleCharacterManager* characters)
{
    for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        BattlePlayerActor* actor = (BattlePlayerActor*)characters->actors[i];

        if (actor != 0 && battle_get_side(actor, 0) == 0 && actor->player_controlled != 0)
        {
            return actor->target;
        }
    }

    return 0;
}

/**
 * @brief Find an opponent for a character that the computer controls.
 *
 * It takes the nearest one, or the target of the controlled character when the strategy asks for it.
 *
 * @param keeps_target Nonzero to keep the last target while it is near, and to store the new one.
 * @return Opponent, or null.
 */
BattleActor* BattlePlayerActor::find_ally_target(s32 keeps_target)
{
    BattleCharacterManager* characters = g_battle->app->characters;
    BattleActor* target = 0;
    float nearest = 1e30f;

    if (nearest_opponent != 0 && keeps_target != 0)
    {
        if (nearest_opponent->is_down() || is_out_of_battle((const BattleObjectB84*)nearest_opponent))
        {
            nearest_opponent = 0;
        }
        else
        {
            if (get_gap(this, nearest_opponent) < 3000.0f)
            {
                return nearest_opponent;
            }

            nearest_opponent = 0;
        }
    }

    if (follows_player_target != 0)
    {
        target = find_controlled_target(g_battle->app->characters);
    }

    s32 preferred_controller = -1;
    s32 count = 0;

    if (g_battle->flags.is_versus != 0)
    {
        for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
        {
            BattleActor* actor = characters->actors[i];

            if (actor != 0 && actor != this && !actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor) && actor->controller != CONTROLLER_COMPUTER)
            {
                count++;
            }
        }
    }

    if (count != 0)
    {
        if (g_battle->versus_bits.player_count == 1)
        {
            preferred_controller = CONTROLLER_FIRST_PLAYER;
        }
        else if (resident_random_below(100) < 50)
        {
            preferred_controller = CONTROLLER_FIRST_PLAYER;
        }
        else
        {
            preferred_controller = CONTROLLER_SECOND_PLAYER;
        }
    }

    if (target == 0)
    {
        for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
        {
            BattleActor* actor = characters->actors[i];
            float gap = get_gap(this, actor);

            if (actor != 0 && battle_get_side(actor, this) == 1 && !actor->is_down() && !is_out_of_battle((const BattleObjectB84*)actor))
            {
                s32 state = actor->state;

                if (((state == ACTOR_STATE_ATTACK || state == ACTOR_STATE_ENEMY_SKILL || state == ACTOR_STATE_SPECIAL_ATTACK || state == ACTOR_STATE_ABILITY) &&
                     actor->target != this) ||
                    state == ACTOR_STATE_RUN || state == ACTOR_STATE_STANDING || state == ACTOR_STATE_PUSHED || state == ACTOR_STATE_HURT ||
                    state == ACTOR_STATE_CAST || state == ACTOR_STATE_USE_ITEM || (actor->disable_flags & BATTLE_ACTOR_DISABLE_MASK))
                {
                    if (gap < nearest)
                    {
                        nearest = gap;
                        target = actor;
                    }

                    if (preferred_controller >= 0 && preferred_controller == actor->controller)
                    {
                        target = actor;
                        break;
                    }
                }
            }
        }
    }

    if (keeps_target != 0)
    {
        nearest_opponent = target;
    }

    return target;
}

/**
 * @brief Find the first normal attack that reaches a target.
 * @param self Character.
 * @param character Place of the character in the table of attack heights.
 * @param gap Distance to the target.
 * @param step Receives the step of the attack in its chain, or 0 when none reaches.
 */
static inline void find_reaching_step(BattlePlayerActor* self, s32 character, float gap, s32& step)
{
    for (s32 attack_kind = 0; attack_kind < 2; attack_kind++)
    {
        s32 first_action = attack_kind != BATTLE_ATTACK_LIGHT ? ACTION_FIRST_HEAVY : 0;

        step = 0;

        for (s32 action = first_action; action < first_action + ACTION_REACH_COUNT; action++)
        {
            BattleActionData* data = self->action_data[action];

            if (data != 0 && !(data->selection_range * 8 < gap) && !(g_ally_attack_heights[character].flags[action] & TARGET_HEIGHT_NO_ATTACK))
            {
                step = action - first_action;
                return;
            }
        }
    }
}

/**
 * @brief Find the first normal attack that reaches a target at its height.
 * @param self Character.
 * @param character Place of the character in the table of attack heights.
 * @param gap Distance to the target.
 * @param target_height Height of the target.
 * @param step Receives the step of the attack in its chain; unchanged when none fits.
 */
static inline void find_fitting_step(BattlePlayerActor* self, s32 character, float gap, const u8& target_height, s32& step)
{
    for (s32 attack_kind = 0; attack_kind < 2; attack_kind++)
    {
        s32 first_action = attack_kind != BATTLE_ATTACK_LIGHT ? ACTION_FIRST_HEAVY : 0;

        for (s32 action = first_action; action < first_action + ACTION_REACH_COUNT; action++)
        {
            BattleActionData* data = self->action_data[action];

            if (data != 0 && !(data->selection_range * 8 < gap))
            {
                u8 heights = g_ally_attack_heights[character].flags[action];

                if (!(heights & TARGET_HEIGHT_NO_ATTACK) && (heights & target_height))
                {
                    step = action - first_action;
                    return;
                }
            }
        }
    }
}

/**
 * @brief Return the heights at which an attack has to hit to reach a target.
 * @param height Height of the target above the ground; up is negative.
 * @param varies Whether a target that is a little up counts as low too, at random.
 * @return TARGET_HEIGHT_ flags.
 */
static inline void get_target_height(float height, bool varies, u8& heights)
{
    heights = TARGET_HEIGHT_LOW;

    // TODO: targets between 350 and 600 up count as low, looks like an original bug.
    if (height < -300.0f && height < -600.0f)
    {
        heights = TARGET_HEIGHT_HIGH;
    }

    if (height < -200.0f && height > -350.0f)
    {
        heights = TARGET_HEIGHT_HIGH | TARGET_HEIGHT_MIDDLE;
    }

    if (height > -200.0f)
    {
        heights = TARGET_HEIGHT_MIDDLE;

        if (varies && resident_random_below(100) < 30)
        {
            heights |= TARGET_HEIGHT_LOW;
        }
    }

    if (height > -140.0f)
    {
        heights = TARGET_HEIGHT_MIDDLE | TARGET_HEIGHT_LOW;
    }
}

/**
 * @brief Find out whether a character should change its distance to reach the height of its target.
 * @param target Target actor, or null.
 * @return DISTANCE_ value; farther if the fitting attack has the longer reach.
 */
s32 BattlePlayerActor::compare_attack_range(BattleActor* target)
{
    if (needs_other_distance == 0)
    {
        return DISTANCE_KEEP;
    }

    if (target == 0)
    {
        needs_other_distance = 0;

        return DISTANCE_KEEP;
    }

    float gap = get_gap(this, target);
    s32 character = record->character_id - 1;
    BattleStage* stage = g_battle->app->stage_holder->stage;
    float ground;
    FieldVec4A position = target->position;
    bool has_ground = stage->sample_ground_height(&position, &ground);

    if (!has_ground)
    {
        ground = 0.0f;
    }

    float height = target->position.y - ground;
    u8 target_height;
    get_target_height(height, false, target_height);
    s32 fitting_step = 0;
    s32 reaching_step;
    find_reaching_step(this, character, gap, reaching_step);
    find_fitting_step(this, character, gap, target_height, fitting_step);

    if (fitting_step == reaching_step)
    {
        needs_other_distance = 0;

        return DISTANCE_KEEP;
    }

    return reaching_step < fitting_step ? DISTANCE_FARTHER : DISTANCE_CLOSER;
}

/**
 * @brief List the actors of the own side that are still in the battle.
 * @param self Actor whose side counts.
 * @param members Receives the actors.
 * @return Number of actors.
 */
static inline s32 collect_members(BattleActor* self, BattleActor** members)
{
    s32 i;
    BattleCharacterManager* characters = g_battle->app->characters;
    s32 count = 0;

    for (i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        BattleActor* actor = characters->actors[i];

        if (actor != 0 && battle_get_side(actor, self) == 0 && !is_out_of_battle((const BattleObjectB84*)actor))
        {
            members[count++] = actor;
        }
    }

    return count;
}

/**
 * @brief Sort actors by their relationship with a character.
 * @param self Character.
 * @param members Actors to sort.
 * @param count Number of actors.
 * @param settings System settings that hold the relationships.
 */
static inline void sort_by_relationship(BattleActor* self, BattleActor** members, s32 count, LibSystemSettings* settings)
{
    for (s32 first = 0; first < count; first++)
    {
        for (s32 second = 1; second < count; second++)
        {
            s32 first_relationship = lib_get_relationship(settings, members[first]->record->character_id, self->record->character_id);
            s32 second_relationship = lib_get_relationship(settings, members[second]->record->character_id, self->record->character_id);

            if (first_relationship < second_relationship)
            {
                BattleActor* member = members[first];
                members[first] = members[second];
                members[second] = member;
            }
        }
    }
}

/**
 * @brief List the members of the own side, sorted by their relationship with a character.
 * @param members Receives the actors, up to 11.
 * @return Number of actors.
 */
s32 BattleActor::list_party_by_relationship(BattleActor** members)
{
    LibSystemSettings* settings = (LibSystemSettings*)resident_find_entry(resident_get_entry_table(resident_get_system()), RESIDENT_ENTRY_SYSTEM_SETTINGS);
    s32 count = collect_members(this, members);

    if (count == 0)
    {
        return 0;
    }

    sort_by_relationship(this, members, count, settings);

    return count;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Return whether a character knows a spell and can pay for it.
 * @param self Character.
 * @param spell Spell.
 * @param fury_cost Receives the fury cost.
 * @return Nonzero if it can cast the spell.
 */
static inline s32 can_cast_attack_spell(BattlePlayerActor* self, s32 spell, float* fury_cost)
{
    if (spell == SPELL_METEOR_SWARM)
    {
        return 0;
    }

    s32 index = lib_find_symbology(self->record->character_id, spell);
    s32 mastery = self->get_equipment()->get_skill_mastery(self->record->character_id, index, 0, 0, 0, 0, 0);

    if (self->can_pay_ability_points(spell, 0, 0) != 0 && self->can_pay_ability_fury(spell, fury_cost) != 0)
    {
        return mastery == 1;
    }

    return 0;
}

/**
 * @brief Plan the attack spell whose damage comes closest to the HP a target has left.
 * @param target Opponent, or null.
 * @return 1 if one was planned.
 */
s32 BattlePlayerActor::plan_attack_spell(BattleActor* target)
{
    if (target == 0)
    {
        return 0;
    }

    if (target->is_actor_invincible() != 0 && attack_skill_level >= 6)
    {
        return 0;
    }

    if (is_mp_below(get_record(), 10))
    {
        return 0;
    }

    if ((character_flags(record) & CHARACTER_STATUS_SILENCE) != 0 || is_attack_banned())
    {
        return 0;
    }

    if (battle_get_side(this, 0) == battle_get_side(target, this))
    {
        return 0;
    }

    s32 damage;
    u32 elements;
    float fury_cost;
    s32 damages[SPELL_COUNT];
    damages[0] = 0;

    const FieldVec4A* position = &target->position;
    s32 count = 0;

    for (s32 spell = 1; spell < SPELL_COUNT; spell++)
    {
        damages[spell] = 0;

        if (g_is_attack_spell[spell] == 0)
        {
            continue;
        }

        if (can_cast_attack_spell(this, spell, &fury_cost) == 0)
        {
            continue;
        }

        if (spell == SPELL_GREMLIN_LAIR && position->y < -120.0f)
        {
            continue;
        }

        s32 level = get_ability_mastery(spell);

        if (level <= -1)
        {
            level = -level;
        }

        if (lib_get_spell_power(spell, 1, level, record, &damage, 0, 0, &elements, 0, 0, 0) != 0)
        {
            damage *= g_spell_hit_counts[spell];

            float damage_rate = get_element_damage_rate(this, target, elements);

            if (damage_rate == DEADLY_ELEMENT_RATE)
            {
                if (!is_status_immune((const BattleObjectB84*)target) && target->defeat_resistance < 0x80)
                {
                    damage = 10000000;
                }
            }
            else
            {
                damage *= damage_rate;
            }

            count++;
            damages[spell] = damage;
        }
    }

    if (count == 0)
    {
        return 0;
    }

    s32 best = SPELL_NONE;
    s32 smallest_difference = 100000000;

    for (s32 spell = 1; spell < SPELL_COUNT; spell++)
    {
        if (damages[spell] == 0)
        {
            continue;
        }

        s32 difference = ABS(damages[spell] - character_hp(target->record));

        if (difference < smallest_difference && damages[spell] > 0)
        {
            smallest_difference = difference;
            best = spell;
        }
    }

    if (best == SPELL_NONE)
    {
        return 0;
    }

    planned_ability_range = g_spell_ranges[best];
    planned_ability = best;
    plan = BATTLE_PLAN_CAST_SPELL;
    plan_action = 0;
    plan_target = target;

    if (planned_ability_range == 0.0f && defense_skill_level >= 3)
    {
        plan_mode = BATTLE_PLAN_MODE_PREPARE_SPELL;
        spell_target = plan_target;
    }

    return 1;
}

#pragma pop

/**
 * @brief Return whether a character knows a spell and can pay for it.
 * @param self Character.
 * @param spell Spell.
 * @return Whether it can cast the spell.
 */
static inline bool can_cast_spell(BattlePlayerActor* self, s32 spell)
{
    float fury_cost;
    s32 index = lib_find_symbology(self->record->character_id, spell);
    s32 mastery = self->get_equipment()->get_skill_mastery(self->record->character_id, index, 0, 0, 0, 0, 0);

    if (self->can_pay_ability_points(spell, 0, 0) != 0 && self->can_pay_ability_fury(spell, &fury_cost) != 0)
    {
        return mastery == 1;
    }

    return false;
}

/**
 * @brief Plan to cast a spell.
 *
 * A character that is good at defending keeps away from the enemies first.
 *
 * @param self Character.
 * @param spell Spell.
 * @param target Target of the spell.
 */
static inline void plan_spell(BattlePlayerActor* self, s32 spell, BattleActor* target)
{
    self->planned_ability = spell;
    self->plan = BATTLE_PLAN_CAST_SPELL;
    self->plan_action = 0;
    self->plan_target = target;

    if (self->defense_skill_level >= 3)
    {
        self->plan_mode = BATTLE_PLAN_MODE_PREPARE_SPELL;
        self->spell_target = self->plan_target;
    }
}

/**
 * @brief Return the next magic that is at work.
 * @param magic Magic of the battle.
 * @return Magic, or null after the last one.
 */
static inline BattleMagicScript* next_script(BattleMagicManager* magic)
{
    BattleMagicScript* script;

    do
    {
        s32 slot = magic->next_slot;

        if (slot >= BattleMagicManager::SLOT_COUNT)
        {
            return 0;
        }

        magic->next_slot = slot + 1;
        script = magic->scripts[slot];
    } while (script == 0);

    return script;
}

/**
 * @brief Return whether a spell of the party is already at work.
 * @param magic Magic of the battle.
 * @param spell Spell.
 * @return Whether it is.
 */
static inline bool is_spell_running(BattleMagicManager* magic, s32 spell)
{
    magic->next_slot = 0;

    while (true)
    {
        BattleMagicScript* script = next_script(magic);

        if (script != 0)
        {
            if (script->caster == 0 || battle_get_side(script->caster, 0) != 0 || script->spell != spell)
            {
                continue;
            }

            return true;
        }

        return false;
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Plan a spell that strengthens the own side or weakens an opponent.
 *
 * The spells against opponents are used only when their average level is higher.
 *
 * @return 1 if one was planned.
 */
s32 BattlePlayerActor::plan_support_spell()
{
    if (is_mp_below(get_record(), 10))
    {
        return 0;
    }

    if (character_flags(record) & CHARACTER_STATUS_SILENCE || is_attack_banned())
    {
        return 0;
    }

    BattleCharacterManager* characters = g_battle->app->characters;
    bool can_boost_attack = false;
    bool can_boost_defense = false;
    bool can_boost_all = false;
    bool can_slow = false;
    bool can_silence = false;
    bool can_guard_magic = false;
    bool can_lower_defense = false;

    if (can_cast_spell(this, SPELL_GROWTH))
    {
        can_boost_attack = true;
    }

    if (can_cast_spell(this, SPELL_PROTECTION))
    {
        can_boost_defense = true;
    }

    if (can_cast_spell(this, SPELL_ANGEL_FEATHER))
    {
        can_boost_all = true;
    }

    if (can_cast_spell(this, SPELL_GRAVITATION))
    {
        can_slow = true;
    }

    if (can_cast_spell(this, SPELL_SILENCE))
    {
        can_silence = true;
    }

    if (can_cast_spell(this, SPELL_REFLECTION))
    {
        can_guard_magic = true;
    }

    if (can_cast_spell(this, SPELL_ACID_RAIN))
    {
        can_lower_defense = true;
    }

    s32 own_level = 0;
    s32 own_count = 0;
    s32 enemy_level = 0;
    s32 enemy_count = 0;

    for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        BattleActor* actor = characters->actors[i];

        if (actor != 0)
        {
            if (battle_get_side(actor, this) == 0)
            {
                own_level += lib_character_level(actor->record);
                own_count++;
            }
            else
            {
                enemy_level += lib_character_level(actor->record);
                enemy_count++;
            }
        }
    }

    if (own_count != 0)
    {
        own_level /= own_count;
    }

    if (enemy_count != 0)
    {
        enemy_level /= enemy_count;
    }

    BattlePlayerActor* members[BattleCharacterManager::ACTOR_COUNT];
    s32 count = list_party_by_relationship((BattleActor**)members);
    planned_ability_range = 0.0f;

    if (ability_cooldown == 0.0f && check_timers[BATTLE_CHECK_SUPPORT] == 0.0f)
    {
        if (can_boost_attack)
        {
            for (s32 i = 0; i < count; i++)
            {
                BattlePlayerActor* member = members[i];

                if (member != 0 && !member->is_down() && member->wants_attack_boost != 0 && member->attack_boost_timer == 0.0f)
                {
                    plan_spell(this, SPELL_GROWTH, member);
                    return 1;
                }
            }
        }

        if (can_boost_defense)
        {
            for (s32 i = 0; i < count; i++)
            {
                BattlePlayerActor* member = members[i];

                if (member != 0 && !member->is_down() && member->wants_defense_boost != 0 && member->defense_boost_timer == 0.0f)
                {
                    plan_spell(this, SPELL_PROTECTION, member);
                    return 1;
                }
            }
        }

        if (can_boost_all)
        {
            for (s32 i = 0; i < count; i++)
            {
                BattlePlayerActor* member = members[i];

                if (member != 0 && !member->is_down() && member->wants_all_boost != 0 && member->all_boost_timer == 0.0f)
                {
                    plan_spell(this, SPELL_ANGEL_FEATHER, member);
                    return 1;
                }
            }
        }

        if (can_slow && slow_target != 0 && !is_spell_running(g_battle->app->magic, SPELL_GRAVITATION))
        {
            BattleActor* target = slow_target;

            if (target != 0 && battle_get_side(target, this) == 1 && !target->is_down() && !is_out_of_battle((const BattleObjectB84*)target) &&
                own_level < enemy_level && target->slow_timer == 0.0f && target->debuff_resistance <= 0x80)
            {
                plan_spell(this, SPELL_GRAVITATION, target);
                return 1;
            }

            slow_target = 0;
        }

        if (can_silence && silence_target != 0)
        {
            BattleActor* target = silence_target;

            if (target != 0 && battle_get_side(target, this) == 1 && !target->is_down() && !is_out_of_battle((const BattleObjectB84*)target) &&
                !(character_flags(target->record) & CHARACTER_STATUS_SILENCE) && target->debuff_resistance <= 0x80 && own_level + 5 < enemy_level)
            {
                plan_spell(this, SPELL_SILENCE, target);
                return 1;
            }

            silence_target = 0;
        }

        if (can_guard_magic)
        {
            for (s32 i = 0; i < count; i++)
            {
                BattlePlayerActor* member = members[i];

                if (member != 0 && !member->is_down() && member->wants_magic_guard != 0 && member->magic_guard_timer == 0.0f)
                {
                    planned_ability = SPELL_REFLECTION;
                    plan = BATTLE_PLAN_CAST_SPELL;
                    plan_action = 0;
                    plan_target = member;
                    wants_attack_boost = 0;

                    if (defense_skill_level >= 3)
                    {
                        plan_mode = BATTLE_PLAN_MODE_PREPARE_SPELL;
                        spell_target = plan_target;
                    }

                    return 1;
                }
            }
        }

        if (can_lower_defense && defense_down_target != 0)
        {
            BattleActor* target = defense_down_target;

            if (target != 0 && battle_get_side(target, this) == 1 && !target->is_down() && !is_out_of_battle((const BattleObjectB84*)target) &&
                own_level + 5 < enemy_level && target->defense_down_timer == 0.0f)
            {
                plan_spell(this, SPELL_ACID_RAIN, target);
                return 1;
            }

            defense_down_target = 0;
        }
    }

    return 0;
}

#pragma pop

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Plan a spell that heals, cures or revives a member of the own side.
 * @return 1 if one was planned.
 */
s32 BattlePlayerActor::plan_healing_spell()
{
    if (character_flags(record) & CHARACTER_STATUS_SILENCE || is_attack_banned())
    {
        return 0;
    }

    bool can_heal_all = false;
    bool can_heal_one = false;
    bool can_cure_poison = false;
    bool can_cure_all = false;
    bool can_revive = false;

    if (can_cast_spell(this, SPELL_FAIRY_LIGHT))
    {
        can_heal_all = true;
    }

    if (can_cast_spell(this, SPELL_HEALING))
    {
        can_heal_one = true;
    }

    if (can_cast_spell(this, SPELL_ANTIDOTE))
    {
        can_cure_poison = true;
    }

    if (can_cast_spell(this, SPELL_CURE_CONDITION))
    {
        can_cure_all = true;
    }

    if (can_cast_spell(this, SPELL_RAZE_DEAD))
    {
        can_revive = true;
    }

    BattlePlayerActor* members[BattleCharacterManager::ACTOR_COUNT];
    s32 count = list_party_by_relationship((BattleActor**)members);
    planned_ability_range = 0.0f;

    if (ability_cooldown == 0.0f)
    {
        if (can_heal_all || can_heal_one)
        {
            s32 hurt_count = 0;
            BattlePlayerActor* hurt = 0;

            for (s32 i = 0; i < count; i++)
            {
                BattlePlayerActor* member = members[i];

                if (member != 0 && !member->is_down())
                {
                    if (is_hp_below(member->get_record(), 3) || (member->needs_healing != 0 && is_hp_below(member->get_record(), 2)))
                    {
                        hurt_count++;

                        if (hurt == 0)
                        {
                            hurt = member;
                        }
                    }
                }
            }

            if (hurt != 0)
            {
                if (can_heal_all && (hurt_count >= 2 || !can_heal_one))
                {
                    plan_spell(this, SPELL_FAIRY_LIGHT, hurt);
                    return 1;
                }

                if (can_heal_one)
                {
                    plan_spell(this, SPELL_HEALING, hurt);
                    return 1;
                }
            }
        }

        if (can_cure_poison)
        {
            for (s32 i = 0; i < count; i++)
            {
                BattlePlayerActor* member = members[i];

                if (member != 0 && !member->is_down() && character_flags(member->record) & CHARACTER_STATUS_POISON)
                {
                    plan_spell(this, SPELL_ANTIDOTE, member);
                    return 1;
                }
            }
        }

        if (can_cure_all)
        {
            for (s32 i = 0; i < count; i++)
            {
                BattlePlayerActor* member = members[i];

                if (member != 0)
                {
                    if (character_flags(member->get_record()) & (CHARACTER_STATUS_PARALYSIS | CHARACTER_STATUS_PETRIFICATION | CHARACTER_STATUS_POISON) &&
                        !(character_flags(member->get_record()) & CHARACTER_STATUS_DOWN))
                    {
                        plan_spell(this, SPELL_CURE_CONDITION, member);
                        return 1;
                    }
                }
            }
        }

        if (can_revive)
        {
            for (s32 i = 0; i < count; i++)
            {
                BattlePlayerActor* member = members[i];

                if (member != 0 && character_flags(member->record) & CHARACTER_STATUS_DOWN)
                {
                    plan_spell(this, SPELL_RAZE_DEAD, member);
                    return 1;
                }
            }
        }
    }

    return 0;
}

#pragma pop

/**
 * @brief Return whether the ability in a slot is used as a heavy attack.
 * @param slot Ability slot.
 * @return Whether it is.
 */
static inline bool is_heavy_slot(s32 slot)
{
    if (slot >= 2)
    {
        return true;
    }

    return false;
}

/**
 * @brief Return the time until an action connects, with the walk into its range.
 * @param self Attacker.
 * @param action Action.
 * @param gap Distance to the target.
 * @return Time in seconds.
 */
static inline float get_time_to_hit(BattlePlayerActor* self, s32 action, float gap)
{
    BattleActionData* data = self->action_data[action];

    if (data == 0)
    {
        return 2.0f;
    }

    float max_range = data->max_range * 8;

    if (max_range < gap)
    {
        return self->action_times[action] + (gap - max_range) / self->planned_speed;
    }

    float min_range = data->min_range * 8;

    if (!(min_range <= gap))
    {
        return self->action_times[action] + (min_range - gap) / self->planned_speed;
    }

    return self->action_times[action];
}

/**
 * @brief Return whether an action connects before a target has the full fury its aura needs.
 * @param self Attacker.
 * @param action Action.
 * @param target_fury Fury of the target.
 * @param gap Distance to the target.
 * @return Whether it does.
 */
static inline bool is_before_full_fury(BattlePlayerActor* self, s32 action, float target_fury, float gap)
{
    return target_fury + 90.0f * get_time_to_hit(self, action, gap) < 100.0f;
}

/**
 * @brief Return whether an action connects before the attack of a target does.
 * @param self Attacker.
 * @param action Action.
 * @param target_index Place of the target in the list of the battle.
 * @param gap Distance to the target.
 * @return Whether it does.
 */
static inline bool is_before_target_hits(BattlePlayerActor* self, s32 action, s32 target_index, float gap)
{
    return self->state_times[target_index] + get_time_to_hit(self, action, gap) < self->threats[self->plan_action][target_index].hit_time;
}

/**
 * @brief Return whether a character has the fury for the ability in a slot.
 * @param self Character.
 * @param slot Ability slot.
 * @param scaled_cost Receives the cost, or null.
 * @return Nonzero if it has.
 */
static inline s32 can_pay_slot_fury(BattlePlayerActor* self, s32 slot, float* scaled_cost)
{
    s32 cost;
    s32 heavy_cost;

    if (scaled_cost != 0)
    {
        *scaled_cost = 0.0f;
    }

    if (slot < 0 || slot >= 6)
    {
        return 0;
    }

    s32 ability = self->slot_abilities[slot];

    if (ability <= 0 || ability > ABILITY_LAST_PAID)
    {
        return 0;
    }

    if (lib_get_ability_costs(ability, self->get_record(), self->equipment, 0, 0, 0, &cost, 0, &heavy_cost, 0, 0))
    {
        if (slot == 2 || slot == 3)
        {
            cost = heavy_cost;
        }

        return (u8)self->can_pay_fury(scaled_cost, cost, 1.0f);
    }

    return 0;
}

/**
 * @brief Forget the chain of attacks a character was in.
 * @param self Character.
 */
static inline void clear_chain(BattlePlayerActor* self)
{
    self->chained_attack_count = 0;
    self->continues_chain = 0;
    self->is_chain_decided = 0;
}

/**
 * @brief Return whether a character may spend all its fury.
 * @param self Character.
 * @return Whether it may.
 */
static inline bool spends_all_fury(BattlePlayerActor* self)
{
    return self->fury_policy == BATTLE_FURY_SPEND;
}

/**
 * @brief Return the action that uses an ability.
 * @param self Character.
 * @param ability Spell or battle skill.
 * @return Action, or a negative number if the character doesn't have the skill.
 */
static inline s32 get_ability_action(BattlePlayerActor* self, s32 ability)
{
    if (ability < ABILITY_FIRST_BATTLE_SKILL)
    {
        return ability + ACTION_FIRST_ABILITY - 1;
    }

    return lib_find_battle_skill(self->record->character_id, ability) - 8;
}

/**
 * @brief Return how likely a character uses an ability instead of a normal attack.
 * @param self Character.
 * @param current HP, or MP for a spell caster.
 * @param maximum Maximum of that value.
 * @return Chance in percent.
 */
static inline s32 get_ability_chance(BattlePlayerActor* self, s32 current, s32 maximum)
{
    s32 chance = current * 50 / maximum + 10;

    chance = ee_movz(chance, 60, chance < 60);

    if (spends_all_fury(self))
    {
        chance += 15;
    }

    if (self->saves_hp == 0 && chance < 25)
    {
        chance = 25;
    }

    return chance;
}

/**
 * @brief Start an ability or attack that connects before the target has the full fury its aura needs.
 * @param attack_kind BATTLE_ATTACK_ value.
 * @param target Opponent.
 * @param target_fury Fury of the target.
 * @return 1 if something started.
 */
s32 BattlePlayerActor::start_fast_attack(s32 attack_kind, BattleActor* target, float target_fury)
{
    if (fury_policy != BATTLE_FURY_SPEND && !(fury_policy == BATTLE_FURY_KEEP_SOME && character_fury(record) > 25.0f) &&
        !(fury_policy == BATTLE_FURY_KEEP_HALF && character_fury(record) > 50.0f))
    {
        return 0;
    }

    if (is_attack_banned())
    {
        return 0;
    }

    if (target == 0)
    {
        return 0;
    }

    if (target->is_actor_invincible() != 0 && attack_skill_level >= 6)
    {
        return 0;
    }

    s32 target_index = g_battle->app->characters->find_actor_index(target);

    if (target_index < 0 || target_index > BattleCharacterManager::ACTOR_COUNT)
    {
        return 0;
    }

    float gap = get_gap(this, target);
    has_attack_hit = 0;
    s32 character = record->character_id - 1;
    s32 count = 0;
    s32 actions[4];
    s32 slots[4];
    float ground;
    u8 heavy_slots[4];
    BattleStage* stage = g_battle->app->stage_holder->stage;
    FieldVec4A position = target->position;
    bool has_ground = stage->sample_ground_height(&position, &ground);

    if (!has_ground)
    {
        ground = 0.0f;
    }

    float height = target->position.y - ground;
    u8 target_height;
    get_target_height(height, true, target_height);

    for (s32 slot = 0; slot < 4; slot++)
    {
        if (slot_abilities[slot] <= 0 || slot_abilities[slot] > ABILITY_LAST)
        {
            continue;
        }

        if (!(slot & 1))
        {
            if (!(gap < 500.0f))
            {
                continue;
            }
        }
        else if (gap < 500.0f)
        {
            continue;
        }

        u8 is_heavy = is_heavy_slot(slot);
        s32 ability = slot_abilities[slot];

        if (ability == ABILITY_AERIAL || ability == ABILITY_CHARGE)
        {
            if (resident_random_below(100) < 50 && character_hp(record) > 50.0f)
            {
                s32 dash = select_dash_attack((Battle276030Object*)this, slot, target, 1, 0);

                if (dash == ABILITY_AERIAL)
                {
                    if (gap > 100.0f || slot_abilities[slot] != dash)
                    {
                        continue;
                    }

                    dash = ACTION_AERIAL;
                }

                if (dash == ABILITY_CHARGE)
                {
                    if (gap > 250.0f || slot_abilities[slot] != dash)
                    {
                        continue;
                    }

                    dash = ACTION_CHARGE;
                }

                if (dash != 0)
                {
                    actions[count] = dash;
                    slots[count] = slot;
                    heavy_slots[count++] = is_heavy;
                }
            }
        }
        else if (ability <= ABILITY_LAST_BATTLE_SKILL)
        {
            s32 action = get_ability_action(this, ability);

            if (action < 0)
            {
                continue;
            }

            if (slot_abilities[slot] >= ABILITY_FIRST_BATTLE_SKILL)
            {
                u8 reaches_up = g_battle_skills_reaching_up[slot_abilities[slot] - ABILITY_FIRST_BATTLE_SKILL];

                if (attack_skill_level >= 5 && reaches_up == 0 && !(target_height & TARGET_HEIGHT_LOW))
                {
                    continue;
                }

                u32 elements = attack_elements;

                if (action_data[action] != 0)
                {
                    if (is_heavy != attack_kind)
                    {
                        continue;
                    }

                    elements |= action_data[action]->elements;
                    float damage_rate = get_element_damage_rate(this, target, elements);

                    if (attack_kind == BATTLE_ATTACK_HEAVY || is_before_full_fury(this, action, target_fury, gap))
                    {
                        if (can_pay_slot_fury(this, slot, 0) != 0 && can_pay_slot_cost(this, slot, 0, 0) != 0 && damage_rate > 0.0f)
                        {
                            actions[count] = action;
                            slots[count] = slot;
                            heavy_slots[count++] = is_heavy;
                        }
                    }
                }
            }
            else if (slot_abilities[slot] > 0 && slot_abilities[slot] < ABILITY_FIRST_BATTLE_SKILL)
            {
                s32 power;
                u32 elements;

                if (lib_get_spell_power(slot_abilities[slot], 1, 1, get_record(), &power, 0, 0, &elements, 0, 0, 0) != 0)
                {
                    float damage_rate = get_element_damage_rate(this, target, elements);

                    if (attack_kind == BATTLE_ATTACK_HEAVY || is_before_full_fury(this, action, target_fury, gap))
                    {
                        if (can_pay_slot_fury(this, slot, 0) != 0 && can_pay_slot_cost(this, slot, 0, 0) != 0 && damage_rate > 0.0f)
                        {
                            actions[count] = action;
                            slots[count] = slot;
                            heavy_slots[count++] = is_heavy;
                        }
                    }
                }
            }
        }
    }

    s32 current;
    s32 maximum;

    if (record->character_id == CHARACTER_SOPHIA || record->character_id == CHARACTER_ADRAY)
    {
        current = character_mp(record);
        maximum = character_max_mp(record);
    }
    else
    {
        current = character_hp(record);
        maximum = character_max_hp(record);
    }

    // TODO: this does nothing; my guess is that it should have caught a maximum of 0.
    if (maximum == 1)
    {
        maximum = 1;
    }

    s32 ability_chance = get_ability_chance(this, current, maximum);

    if (count > 0 && resident_random_below(100) < ability_chance && avoids_abilities == 0 && avoids_spells == 0 && has_placed_object == 0 &&
        (saves_hp == 0 || current >= maximum / 5))
    {
        s32 choice = resident_random_below(count);
        ability_slot = slots[choice];

        if (heavy_slots[choice] != 0)
        {
            can_cancel = 0;
        }
        else
        {
            can_cancel = 1;
        }

        if (record->character_id == CHARACTER_SOPHIA && actions[choice] >= ACTION_FIRST_ABILITY)
        {
            float distance = get_gap(this, plan_target);
            float range = g_spell_ranges[actions[choice] - ACTION_FIRST_ABILITY + 1];
            this->target = target;

            if (range > 0.0f && distance > range)
            {
                FieldVec4A place;
                max_reach = range;

                if (find_reachable_place(&place, 1))
                {
                    destination = place;
                }

                start_moving(this);
                next_state = ACTOR_STATE_ABILITY;
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)this, ACTOR_STATE_ABILITY);
                begin_ability();
            }
        }
        else
        {
            start_action_on_target((Battle277C90Object4*)this, plan_target, actions[choice]);
        }

        clear_chain(this);
        return 1;
    }

    s32 first_action = attack_kind != BATTLE_ATTACK_LIGHT ? ACTION_FIRST_HEAVY : 0;

    for (s32 action = first_action; action < first_action + ACTION_REACH_COUNT; action++)
    {
        BattleActionData* data = action_data[action];

        if (data == 0 || data->selection_range * 8 < gap)
        {
            continue;
        }

        u8 heights = g_ally_attack_heights[character].flags[action];
        u32 elements = attack_elements;

        if (heights & TARGET_HEIGHT_NO_ATTACK)
        {
            continue;
        }

        if (!(heights & target_height) && attack_skill_level >= 3)
        {
            needs_other_distance = 1;
            break;
        }

        if (attack_kind == BATTLE_ATTACK_HEAVY || is_before_full_fury(this, action, target_fury, gap))
        {
            elements |= data->elements;
            float damage_rate = get_element_damage_rate(this, target, elements);

            if (can_pay_attack_fury((Battle290590Object3*)this, action, 0, 0, 1.0f) != 0 && damage_rate > 0.0f)
            {
                start_action_on_target((Battle277C90Object4*)this, target, action);
                clear_chain(this);
                return 1;
            }
        }

        break;
    }

    return 0;
}

/**
 * @brief Start an ability or attack on a target.
 *
 * It chooses an ability at random when the HP or MP allow it, and the first attack in reach otherwise.
 *
 * @param attack_kind BATTLE_ATTACK_ value.
 * @param target Opponent.
 * @param must_be_fast Whether it has to connect before the attack of the target.
 * @return 1 if something started.
 */
s32 BattlePlayerActor::start_planned_attack(s32 attack_kind, BattleActor* target, bool must_be_fast)
{
    if (fury_policy != BATTLE_FURY_SPEND && !(fury_policy == BATTLE_FURY_KEEP_SOME && character_fury(record) > 25.0f) &&
        !(fury_policy == BATTLE_FURY_KEEP_HALF && character_fury(record) > 50.0f))
    {
        return 0;
    }

    if (is_attack_banned())
    {
        return 0;
    }

    if (target == 0)
    {
        return 0;
    }

    if (target->is_actor_invincible() != 0 && attack_skill_level >= 6)
    {
        return 0;
    }

    s32 target_index = g_battle->app->characters->find_actor_index(target);

    if (target_index < 0 || target_index > BattleCharacterManager::ACTOR_COUNT)
    {
        return 0;
    }

    float gap = get_gap(this, target);
    has_attack_hit = 0;
    s32 character = record->character_id - 1;
    s32 count = 0;
    s32 actions[4];
    s32 slots[4];
    u8 heavy_slots[4];
    float ground;
    BattleState* battle = g_battle;
    BattleStage* stage = battle->app->stage_holder->stage;
    FieldVec4A position = target->position;
    bool has_ground = stage->sample_ground_height(&position, &ground);

    if (!has_ground)
    {
        ground = 0.0f;
    }

    float height = target->position.y - ground;
    u8 target_height;
    get_target_height(height, true, target_height);

    for (s32 slot = 0; slot < 4; slot++)
    {
        if (slot_abilities[slot] <= 0 || slot_abilities[slot] > ABILITY_LAST)
        {
            continue;
        }

        if (!(slot & 1))
        {
            if (!(gap < 500.0f))
            {
                continue;
            }
        }
        else if (gap < 500.0f)
        {
            continue;
        }

        u8 is_heavy = is_heavy_slot(slot);
        s32 ability = slot_abilities[slot];

        if (ability == ABILITY_AERIAL || ability == ABILITY_CHARGE)
        {
            if (resident_random_below(100) < 50 && character_hp(record) > 50.0f)
            {
                s32 dash = select_dash_attack((Battle276030Object*)this, slot, target, 1, 0);

                if (dash == ABILITY_AERIAL)
                {
                    if (gap > 100.0f || slot_abilities[slot] != dash)
                    {
                        continue;
                    }

                    dash = ACTION_AERIAL;
                }

                if (dash == ABILITY_CHARGE)
                {
                    if (gap > 300.0f || slot_abilities[slot] != dash)
                    {
                        continue;
                    }

                    dash = ACTION_CHARGE;
                }

                if (dash != 0)
                {
                    actions[count] = dash;
                    slots[count] = slot;
                    heavy_slots[count++] = is_heavy;
                }
            }
        }
        else if (ability <= ABILITY_LAST_BATTLE_SKILL)
        {
            s32 action = get_ability_action(this, ability);

            if (action < 0)
            {
                continue;
            }

            if (slot_abilities[slot] >= ABILITY_FIRST_BATTLE_SKILL)
            {
                u8 reaches_up = g_battle_skills_reaching_up[slot_abilities[slot] - ABILITY_FIRST_BATTLE_SKILL];

                if (attack_skill_level >= 5 && reaches_up == 0 && !(target_height & TARGET_HEIGHT_LOW))
                {
                    continue;
                }

                u32 elements = attack_elements;

                if (action_data[action] != 0)
                {
                    elements |= action_data[action]->elements;
                    float damage_rate = get_element_damage_rate(this, target, elements);

                    if (is_heavy == attack_kind && (!must_be_fast || is_before_target_hits(this, action, target_index, gap) || resident_random_below(100) < 20))
                    {
                        if (can_pay_slot_fury(this, slot, 0) != 0 && can_pay_slot_cost(this, slot, 0, 0) != 0 && damage_rate > 0.0f)
                        {
                            actions[count] = action;
                            slots[count] = slot;
                            heavy_slots[count++] = is_heavy;
                        }
                    }
                }
            }
            else if (slot_abilities[slot] > 0 && slot_abilities[slot] < ABILITY_FIRST_BATTLE_SKILL)
            {
                s32 power;
                u32 elements;

                if (lib_get_spell_power(slot_abilities[slot], 1, 1, get_record(), &power, 0, 0, &elements, 0, 0, 0) != 0)
                {
                    float damage_rate = get_element_damage_rate(this, target, elements);

                    if (is_heavy == attack_kind && (!must_be_fast || is_before_target_hits(this, action, target_index, gap)))
                    {
                        if (can_pay_slot_fury(this, slot, 0) != 0 && can_pay_slot_cost(this, slot, 0, 0) != 0 && damage_rate > 0.0f)
                        {
                            actions[count] = action;
                            slots[count] = slot;
                            heavy_slots[count++] = is_heavy;
                        }
                    }
                }
            }
        }
    }

    s32 current;
    s32 maximum;

    if (record->character_id == CHARACTER_SOPHIA || record->character_id == CHARACTER_ADRAY)
    {
        current = character_mp(record);
        maximum = character_max_mp(record);
    }
    else
    {
        current = character_hp(record);
        maximum = character_max_hp(record);
    }

    // TODO: this does nothing; my guess is that it should have caught a maximum of 0.
    if (maximum == 1)
    {
        maximum = 1;
    }

    s32 ability_chance = get_ability_chance(this, current, maximum);

    if (count > 0 && resident_random_below(100) < ability_chance && avoids_abilities == 0 && avoids_spells == 0 && has_placed_object == 0 &&
        (saves_hp == 0 || current > maximum / 5))
    {
        s32 choice = resident_random_below(count);
        ability_slot = slots[choice];

        if (heavy_slots[choice] != 0)
        {
            can_cancel = 0;
        }
        else
        {
            can_cancel = 1;
        }

        if (record->character_id == CHARACTER_SOPHIA && actions[choice] >= ACTION_FIRST_ABILITY)
        {
            float distance = get_gap(this, plan_target);
            float range = g_spell_ranges[actions[choice] - ACTION_FIRST_ABILITY + 1];
            this->target = target;

            if (range > 0.0f && distance > range)
            {
                FieldVec4A place;
                max_reach = range;

                if (find_reachable_place(&place, 1))
                {
                    destination = place;
                }

                start_moving(this);
                next_state = ACTOR_STATE_ABILITY;
            }
            else
            {
                battle_actor_set_state((Battle2A0720Object4*)this, ACTOR_STATE_ABILITY);
                begin_ability();
            }
        }
        else
        {
            start_action_on_target((Battle277C90Object4*)this, plan_target, actions[choice]);
        }

        clear_chain(this);
        return 1;
    }

    s32 first_action = attack_kind != BATTLE_ATTACK_LIGHT ? ACTION_FIRST_HEAVY : 0;

    for (s32 action = first_action; action < first_action + ACTION_REACH_COUNT; action++)
    {
        BattleActionData* data = action_data[action];

        if (data == 0 || data->selection_range * 8 < gap)
        {
            continue;
        }

        u8 heights = g_ally_attack_heights[character].flags[action];
        u32 elements = attack_elements;

        if (heights & TARGET_HEIGHT_NO_ATTACK)
        {
            continue;
        }

        if (!(heights & target_height) && attack_skill_level >= 4)
        {
            needs_other_distance = 1;
            break;
        }

        elements |= data->elements;
        float damage_rate = get_element_damage_rate(this, target, elements);

        if (can_pay_attack_fury((Battle290590Object3*)this, action, 0, 0, 1.0f) != 0 && damage_rate > 0.0f)
        {
            start_action_on_target((Battle277C90Object4*)this, target, action);
            clear_chain(this);
            return 1;
        }

        break;
    }

    return 0;
}

/**
 * @brief Return whether a hit takes less than a fraction of the maximum HP of its target.
 * @param target Actor that was hit.
 * @param hp_damage HP damage.
 * @param divisor Divisor of the maximum.
 * @return Whether the damage is smaller.
 */
static inline bool is_small_damage(BattleActor* target, s32 hp_damage, s32 divisor)
{
    s32 max_hp = character_max_hp(target->record);
    return hp_damage < max_hp / divisor;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Remember which support spell would help after a hit that did little damage.
 * @param target Actor that was hit.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param is_guarded Nonzero if the target guarded the hit.
 */
void BattlePlayerActor::record_player_damage_dealt(BattleActor* target, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 is_guarded)
{
    if (is_guarded == 0 && (hp_damage > 0 || mp_damage > 0))
    {
        has_attack_hit = 1;
        is_chain_decided = 0;

        if (is_small_damage(target, hp_damage, 30))
        {
            wants_attack_boost = 1;
        }

        if (attack_boost_timer > 0.0f && target->debuff_resistance <= 0x80)
        {
            if (is_small_damage(target, hp_damage, 30))
            {
                defense_down_target = target;
            }
        }

        if (is_small_damage(target, hp_damage, 25))
        {
            wants_all_boost = 1;
        }
    }
}

#pragma pop

/**
 * @brief Reset the parts of the plan that end when the state of a character changes.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void BattlePlayerActor::reset_plan_on_state_change(u8 new_state, u8 previous_state)
{
    if ((u32)(previous_state - ACTOR_STATE_APPROACH) <= ACTOR_STATE_BACK_DODGE - ACTOR_STATE_APPROACH || previous_state == ACTOR_STATE_DODGE)
    {
        is_walking_to_evade = 0;
    }

    if (previous_state >= ACTOR_STATE_ATTACK && new_state == ACTOR_STATE_STANDING)
    {
        is_plan_running = 0;
        is_following_up = 0;
        is_recovering_fury = 0;
    }

    if (new_state == ACTOR_STATE_ATTACK || new_state == ACTOR_STATE_ABILITY || new_state == ACTOR_STATE_ENEMY_SKILL || new_state == ACTOR_STATE_SPECIAL_ATTACK)
    {
        action_time = 0.0f;
    }

    if (new_state == ACTOR_STATE_HURT || new_state == ACTOR_STATE_PUSHED)
    {
        is_plan_running = 0;
        is_recovering_fury = 0;
    }
}

/**
 * @brief Remember the shortest time the current action needed, and end the plan.
 * @param unused Unused.
 * @param records_time Nonzero to remember the time.
 */
void BattlePlayerActor::record_action_time(BattleActor* unused, s32 records_time, s32)
{
    if (records_time)
    {
        s32 action = this->action;

        if (action >= 0 && action < ACTION_COUNT)
        {
            float previous = action_times[action];
            float time = action_time;

            if (previous > time || previous == 0.0f)
            {
                action_times[action] = time;
            }
        }
    }

    is_following_up = 0;
    is_plan_running = 0;
    is_recovering_fury = 0;
    hit_streak = 0;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Remember what an attacker did to a character, for the plans it makes later.
 *
 * It adjusts how likely a dodge is against this attack, and notes which support spells would help.
 *
 * @param attacker Attacker, or null.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param attack_kind 0 if magic hit, and another number for attacks and skills.
 */
void BattlePlayerActor::record_player_damage_taken(BattleActor* attacker, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 attack_kind)
{
    if (attacker == 0)
    {
        return;
    }

    s32 index = g_battle->app->characters->find_actor_index(attacker);

    // TODO: this is never true, looks like an original bug; an attacker that is not listed gets through.
    if (index >= BattleCharacterManager::ACTOR_COUNT && index < 0)
    {
        return;
    }

    damage_by_attacker[index] += hp_damage + mp_damage * 10;

    if (largest_hp_damage < hp_damage && hp_damage < character_max_hp(record) * 2 / 3)
    {
        largest_hp_damage = hp_damage;
    }

    if (largest_mp_damage < mp_damage && mp_damage < character_max_mp(record) * 2 / 3)
    {
        largest_mp_damage = mp_damage;
    }

    if (hp_damage > 0 || mp_damage > 0)
    {
        if (hp_damage > character_max_hp(record) / 10)
        {
            needs_healing = 1;
        }

        if (attack_kind == 0)
        {
            if (hp_damage > character_max_hp(attacker->record) / 10 || mp_damage > character_max_mp(attacker->record) / 10)
            {
                wants_magic_guard = 1;
            }
        }
        else
        {
            if (hp_damage > character_max_hp(attacker->record) / 10 || mp_damage > character_max_mp(attacker->record) / 10)
            {
                wants_defense_boost = 1;
            }

            if (hp_damage > character_max_hp(attacker->record) / 15 || mp_damage > character_max_mp(attacker->record) / 15)
            {
                wants_all_boost = 1;
            }
        }

        if (time_since_hit < 2.0f)
        {
            hit_streak++;
        }
        else
        {
            hit_streak = 1;
        }

        time_since_hit = 0.0f;
        s32 attacker_state = attacker->state;

        if (is_plan_running != 0 && ((active_plan == BATTLE_PLAN_DODGE_HEAVY || active_plan == BATTLE_PLAN_DODGE_LIGHT) || is_following_up != 0) &&
            attacker == active_plan_target && is_evading != 0)
        {
            if (threats[active_plan_action][index].failed_dodges < MAX_FAILED_DODGES)
            {
                threats[active_plan_action][index].failed_dodges++;
            }

            threats[active_plan_action][index].dodge_time += 0.3f;
            threats[active_plan_action][index].range += 100.0f;
        }
        else if (attacker_state == ACTOR_STATE_ATTACK || attacker_state == ACTOR_STATE_ENEMY_SKILL || attacker_state == ACTOR_STATE_SPECIAL_ATTACK ||
                 attacker_state == ACTOR_STATE_ABILITY)
        {
            threats[active_plan_action][index].range += 100.0f;
        }

        if (active_plan == BATTLE_PLAN_DODGE_HEAVY && is_plan_running != 0 && threats[active_plan_action][index].failed_dodges > 4)
        {
            threats[active_plan_action][index].heavy_dodge_bonus -= 10;

            if (threats[active_plan_action][index].heavy_dodge_bonus < 0)
            {
                threats[active_plan_action][index].heavy_dodge_bonus = 0;
            }
        }

        if (active_plan == BATTLE_PLAN_DODGE_LIGHT && is_plan_running != 0 && threats[active_plan_action][index].failed_dodges > 4)
        {
            threats[active_plan_action][index].light_dodge_bonus -= 10;

            if (threats[active_plan_action][index].light_dodge_bonus < 0)
            {
                threats[active_plan_action][index].light_dodge_bonus = 0;
            }
        }

        if (active_plan == BATTLE_PLAN_PUNISH_HEAVY && is_plan_running != 0 && threats[active_plan_action][index].failed_dodges < 8)
        {
            threats[active_plan_action][index].heavy_dodge_bonus += 10;

            if (threats[active_plan_action][index].heavy_dodge_bonus > 100)
            {
                threats[active_plan_action][index].heavy_dodge_bonus = 100;
            }
        }

        if (active_plan == BATTLE_PLAN_PUNISH_LIGHT && is_plan_running != 0 && threats[active_plan_action][index].failed_dodges < 8)
        {
            threats[active_plan_action][index].light_dodge_bonus += 10;

            if (threats[active_plan_action][index].light_dodge_bonus > 100)
            {
                threats[active_plan_action][index].light_dodge_bonus = 100;
            }
        }

        // TODO: the last state is tested twice; my guess is that one was meant to be the ability state.
        if (attacker_state == ACTOR_STATE_ATTACK || attacker_state == ACTOR_STATE_ENEMY_SKILL || attacker_state == ACTOR_STATE_SPECIAL_ATTACK ||
            attacker_state == ACTOR_STATE_ENEMY_SKILL)
        {
            s32 attacker_action = attacker->action;

            if (attacker_action < 0 || attacker_action >= ACTION_COUNT)
            {
                return;
            }

            float time = state_times[index];

            if (threats[attacker_action][index].hit_time > time)
            {
                threats[attacker_action][index].hit_time = time;
            }

            if (damage_by_attacker[index] >= threats[attacker_action][index].damage)
            {
                threats[attacker_action][index].damage = damage_by_attacker[index];
            }
        }
    }

    is_following_up = 0;
    is_plan_running = 0;
    is_recovering_fury = 0;
}

#pragma pop

/** How far a character moves to dodge, and whether it may step aside. */
struct BattleDodgeDistance
{
    float radius_count;
    float steps_aside;
};

extern BattleDodgeDistance g_ally_dodge_distances[];

/** Ways a dodge can go, seen from the opponent. */
enum BattleDodgeDirection
{
    DODGE_SIDE,
    DODGE_OTHER_SIDE,
    DODGE_AWAY,
    DODGE_TOWARD,
    DODGE_DIRECTION_COUNT
};

/**
 * @brief Return the way from one position to another.
 * @param to Position to go to.
 * @param from Position to start from.
 * @return Difference in x, y and z; w keeps the first vector's value.
 */
static inline FieldDelta get_offset(const FieldVec4A& to, const FieldVec4A& from)
{
    FieldDelta result = to;
    float x = result.x;
    result.x = x - from.x;
    result.y -= from.y;
    result.z -= from.z;
    return result;
}

/**
 * @brief Return whether a character wants to get away from the enemies.
 * @param self Character.
 * @return Whether it does.
 */
static inline bool is_retreating(BattlePlayerActor* self)
{
    return self->plan == BATTLE_PLAN_RETREAT;
}

/**
 * @brief Return a distance that depends on the size of an actor.
 * @param radius Radius of the actor.
 * @param count Number of radii.
 * @return Distance.
 */
static inline float get_radius_distance(float radius, float count)
{
    return count * radius;
}

/**
 * @brief Let a dodge try both sides first, in random order.
 * @param order Receives the first three DODGE_ values.
 */
static inline void put_sides_first(u8* order)
{
    if (resident_random_below(100) < 50)
    {
        order[0] = DODGE_SIDE;
        order[1] = DODGE_OTHER_SIDE;
        order[2] = DODGE_AWAY;
    }
    else
    {
        order[1] = DODGE_SIDE;
        order[0] = DODGE_OTHER_SIDE;
        order[2] = DODGE_AWAY;
    }
}

/**
 * @brief Set the destination of a character to a place on the ground beside it.
 * @param self Character.
 * @param origin Position of the character.
 * @param offset Way from there.
 * @param place Receives the destination.
 */
static inline void set_destination(BattlePlayerActor* self, const FieldVec4A* origin, const FieldDelta& offset, FieldVec4A& place)
{
    float height;
    self->target = 0;
    place.x = origin->x + offset.x;
    place.y = origin->y;
    place.z = origin->z + offset.z;
    place.w = 1.0f;
    BattleState* battle = g_battle;
    BattleStageHolder* holder = battle->app->stage_holder;

    if (holder != 0)
    {
        BattleStage* stage = holder->stage;

        if (stage != 0 && stage->sample_ground_height(&place, &height))
        {
            place.y = height;
        }
    }

    self->destination = place;
}

/**
 * @brief Mark that the target of the planned spell gets what it waits for.
 * @param self Caster.
 */
static inline void clear_wish(BattlePlayerActor* self)
{
    switch (self->planned_ability)
    {
    case SPELL_PROTECTION:
        ((BattlePlayerActor*)self->plan_target)->wants_defense_boost = 0;
        break;
    case SPELL_GROWTH:
        ((BattlePlayerActor*)self->plan_target)->wants_attack_boost = 0;
        break;
    case SPELL_ANGEL_FEATHER:
        ((BattlePlayerActor*)self->plan_target)->wants_all_boost = 0;
        break;
    case SPELL_REFLECTION:
        ((BattlePlayerActor*)self->plan_target)->wants_magic_guard = 0;
        break;
    }
}

/**
 * @brief Start what a character that the computer controls has planned.
 * @return 1 if there was a plan to handle.
 */
s32 BattlePlayerActor::start_ally_plan()
{
    if (plan == BATTLE_PLAN_NONE)
    {
        return 0;
    }

    s32 is_running = is_plan_running;
    s32 state = this->state;

    if (is_running != 0)
    {
        plan = BATTLE_PLAN_NONE;
        return 0;
    }

    if (plan != BATTLE_PLAN_WAIT)
    {
        if (plan_target == 0)
        {
            return 0;
        }

        if (state == ACTOR_STATE_APPROACH && is_walking_to_evade == 0 && is_running == 0)
        {
            next_state = ACTOR_STATE_STANDING;
            start_next_state();
            return 1;
        }
    }

    if (state != ACTOR_STATE_STANDING)
    {
        return 0;
    }

    BattleCharacterManager* characters = g_battle->app->characters;
    s32 index = 0;
    BattleActor* target = plan_target;

    if (target != 0)
    {
        index = characters->find_actor_index(target);

        if (index >= BattleCharacterManager::ACTOR_COUNT || index < 0)
        {
            return 0;
        }
    }

    BattleThreatMemory* threat = &threats[plan_action][index];
    bool started = false;

    switch (plan)
    {
    case BATTLE_PLAN_GUARD:
        started = true;
        break;
    case BATTLE_PLAN_DODGE_HEAVY:
    case BATTLE_PLAN_DODGE_LIGHT:
    case BATTLE_PLAN_RETREAT:
        if (is_evading == 0)
        {
            s32 dodge_level = threat->failed_dodges;
            dodge_level = ee_movz(dodge_level, MAX_FAILED_DODGES, dodge_level < MAX_FAILED_DODGES);
            u8 order[DODGE_DIRECTION_COUNT];
            FieldDelta offset;
            FieldVec4A place;
            FieldDelta direction;
            const FieldVec4A* origin = &position;
            float distance = get_radius_distance(plan_target->radius, g_ally_dodge_distances[dodge_level].radius_count);
            const FieldVec4A* center = &plan_target->position;

            if (is_retreating(this) && distance < 400.0f)
            {
                distance = 400.0f;
            }

            offset = get_offset(*origin, *center);
            lib_normalize_vector3((float*)&offset);
            offset.x *= distance;
            offset.z *= distance;
            *(FieldVec4A*)&direction = *(FieldVec4A*)&offset;
            is_evading = 1;

            if (g_ally_dodge_distances[dodge_level].steps_aside > 0.5f || follow_up != BATTLE_FOLLOW_UP_NONE)
            {
                put_sides_first(order);
            }
            else
            {
                order[2] = DODGE_OTHER_SIDE;
                order[1] = DODGE_SIDE;
                order[0] = DODGE_AWAY;
            }

            order[3] = DODGE_TOWARD;
            bool is_moving_away = false;
            bool has_place = false;

            for (s32 attempt = 0; attempt < 3; attempt++)
            {
                for (s32 i = 0; i < DODGE_DIRECTION_COUNT; i++)
                {
                    if (plan != BATTLE_PLAN_RETREAT && i == 3)
                    {
                        continue;
                    }

                    switch (order[i])
                    {
                    case DODGE_SIDE:
                        is_moving_away = false;
                        offset.x = -direction.z;
                        offset.z = direction.x;
                        offset.y = direction.y;
                        break;
                    // TODO: the z isn't negated, so this isn't the other side of the first one; looks like an original bug.
                    case DODGE_OTHER_SIDE:
                        is_moving_away = false;
                        offset.x = direction.z;
                        offset.z = direction.x;
                        offset.y = direction.y;
                        break;
                    case DODGE_AWAY:
                        is_moving_away = true;
                        *(FieldVec4A*)&offset = *(FieldVec4A*)&direction;
                        break;
                    case DODGE_TOWARD:
                        offset.x = -direction.x;
                        offset.z = -direction.z;
                        offset.y = -direction.y;
                        break;
                    }

                    set_destination(this, origin, offset, place);

                    if (find_reachable_place(&place, 1))
                    {
                        has_place = true;
                        break;
                    }
                }

                if (has_place || plan != BATTLE_PLAN_RETREAT)
                {
                    break;
                }

                distance *= 0.5f;

                if (distance < 100.0f)
                {
                    break;
                }

                offset = get_offset(*origin, *center);
                lib_normalize_vector3((float*)&offset);
                offset.x *= distance;
                offset.z *= distance;
                // TODO: This hides the direction the loop reads, so the shorter distance is never used; it looks like a bug in the original.
                FieldVec4A direction = *(FieldVec4A*)&offset;
            }

            if (find_reachable_place(&place, 1))
            {
                FieldVec4A heading;
                s32 motion = 0;

                if ((dodge_level == 0 || plan == BATTLE_PLAN_RETREAT) && attack_skill_level >= 2 && defense_skill_level >= 3)
                {
                    FieldVec4A facing;
                    FieldVec4A side;
                    ((FieldVec4B*)&rotation)->lib_quaternion_inverse_z_direction(&facing);
                    lib_normalize_vector3((float*)&facing);
                    heading = *(FieldVec4A*)&offset;
                    lib_normalize_vector3((float*)&heading);
                    float dot = heading.x * facing.x + heading.y * facing.y + heading.z * facing.z;
                    vu0_cross_xyz_unit_w(&side, &facing, &heading);

                    if (dot < -0.7f)
                    {
                        motion = DODGE_MOTION_BACK;
                    }
                    else if (dot > -0.7f && dot < 0.7f)
                    {
                        if (side.y < 0.0f)
                        {
                            motion = DODGE_MOTION_SIDE;
                        }
                        else
                        {
                            motion = DODGE_MOTION_OTHER_SIDE;
                        }
                    }
                }

                if (motion != 0)
                {
                    FieldVec4A speed = heading;
                    speed.x *= 22.0f;
                    speed.y = -7.5f;
                    speed.z *= 22.0f;
                    start_dodge(motion, &speed);
                }
                else
                {
                    if (is_moving_away)
                    {
                        follow_up = BATTLE_FOLLOW_UP_NONE;
                    }

                    start_moving(this);
                    next_state = ACTOR_STATE_STANDING;
                }

                is_walking_to_evade = 1;
                started = true;
                unk2e74 = 0;
            }
        }

        break;
    case BATTLE_PLAN_LIGHT_ATTACK:
        if (battle_get_side(plan_target, this) != 0 && start_planned_attack(BATTLE_ATTACK_LIGHT, plan_target, false) != 0)
        {
            started = true;
        }

        break;
    case BATTLE_PLAN_PUNISH_HEAVY:
    case BATTLE_PLAN_PUNISH_LIGHT:
        if (battle_get_side(plan_target, this) != 0)
        {
            if (start_planned_attack(BATTLE_ATTACK_LIGHT, plan_target, true) != 0)
            {
                started = true;
            }
            else if (start_planned_attack(BATTLE_ATTACK_LIGHT, plan_target, false) != 0)
            {
                started = true;
            }
        }

        break;
    case BATTLE_PLAN_ATTACK:
        if (resident_random_below(100) < 70)
        {
            if (battle_get_side(plan_target, this) != 0)
            {
                if (start_planned_attack(BATTLE_ATTACK_LIGHT, plan_target, false) == 0)
                {
                    if (start_planned_attack(BATTLE_ATTACK_HEAVY, plan_target, false) != 0)
                    {
                        started = true;
                    }
                }
                else
                {
                    started = true;
                }
            }
            else if (start_planned_attack(BATTLE_ATTACK_HEAVY, plan_target, false) == 0)
            {
                if (start_planned_attack(BATTLE_ATTACK_LIGHT, plan_target, false) != 0)
                {
                    started = true;
                }
            }
            else
            {
                started = true;
            }
        }

        break;
    case BATTLE_PLAN_HEAVY_ATTACK:
        if (battle_get_side(plan_target, this) != 0 && start_planned_attack(BATTLE_ATTACK_HEAVY, plan_target, false) != 0)
        {
            started = true;
        }

        break;
    case BATTLE_PLAN_FAST_ATTACK:
        if (battle_get_side(plan_target, this) != 0 && start_fast_attack(BATTLE_ATTACK_LIGHT, plan_target, character_fury(plan_target->record)) != 0)
        {
            started = true;
        }

        break;
    case BATTLE_PLAN_CAST_SPELL:
    {
        clear_vector((LibVector4*)&destination);
        this->target = plan_target;
        cast_ability = planned_ability;
        ability_cooldown = 5.0f;
        float gap = get_gap(this, plan_target);

        if (planned_ability_range > 0.0f && gap > planned_ability_range)
        {
            FieldVec4A place;
            max_reach = planned_ability_range;

            if (find_reachable_place(&place, 1))
            {
                destination = place;
            }

            start_moving(this);
            next_state = ACTOR_STATE_CAST;
        }
        else
        {
            battle_actor_set_state((Battle2A0720Object4*)this, ACTOR_STATE_CAST);
        }

        started = true;

        clear_wish(this);
        break;
    }
    case BATTLE_PLAN_APPROACH:
        if (is_evading == 0)
        {
            FieldDelta offset;
            FieldVec4A place;
            FieldVec4A direction;
            const FieldVec4A* origin = &position;

            float distance = 500.0f;
            offset = get_offset(plan_target->position, position);
            lib_normalize_vector3((float*)&offset);
            offset.x *= distance;
            offset.z *= distance;
            direction = *(FieldVec4A*)&offset;
            is_evading = 1;
            set_destination(this, origin, offset, place);

            if (find_reachable_place(&place, 1))
            {
                start_moving(this);
                next_state = ACTOR_STATE_STANDING;
                is_walking_to_evade = 1;
                started = true;
                unk2e74 = 0;
            }
        }

        break;
    }

    if (started)
    {
        is_plan_running = 1;
        active_plan = plan;
        active_plan_action = plan_action;
        active_plan_target = plan_target;
    }

    return 1;
}

/**
 * @brief Set whether an actor has started its state again, and return what it was before.
 * @param actor Actor.
 * @param restarted New value.
 * @return Previous value.
 */
static inline u8 set_restarted(BattleActor* actor, u8 restarted)
{
    u8 previous = actor->was_restarted;
    actor->was_restarted = restarted;
    return previous;
}

/**
 * @brief Return the data of an action.
 * @param actor Actor.
 * @param action Action.
 * @return Data, or null when the actor doesn't have the action.
 */
static inline BattleActionData* get_action_data(BattleActor* actor, s32 action)
{
    BattleActionData** data = actor->action_data;
    return data[action];
}

/**
 * @brief Limit a chance to 0 through 100 percent.
 * @param chance Chance.
 * @return Limited chance.
 */
static inline s32 limit_chance(s32 chance)
{
    chance = ee_movz(chance, 100, chance < 100);
    chance = ee_movn(chance, 0, chance < 0);
    return chance;
}

/**
 * @brief Return the speed an enemy moves at.
 * @param enemy Enemy.
 * @return Speed, or zero before it has been measured.
 */
static inline float get_speed(const BattleEnemyActor* enemy)
{
    if (enemy->is_planned_speed_known != 0)
    {
        return enemy->planned_speed;
    }

    return 0.0f;
}

/**
 * @brief Roll a chance.
 * @param chance Chance in percent.
 * @return Whether it came up.
 */
static inline bool roll_chance(const s16& chance)
{
    if (resident_random_below(100) < chance)
    {
        return true;
    }

    return false;
}

/**
 * @brief Return whether a character's HP is above a fraction of its maximum.
 * @param record Character record.
 * @param divisor Divisor of the maximum.
 * @return Whether the HP is higher.
 */
static inline bool is_hp_above(LibCharacterRecord* record, s32 divisor)
{
    s32 hp = character_hp(record);
    return character_max_hp(record) / divisor < hp;
}

/**
 * @brief Decide once whether a character goes on with its chain, and for how long it holds the button.
 * @param self Character.
 * @param buttons Buttons that go on with the chain.
 */
static inline void decide_chain(BattlePlayerActor* self, const u8& buttons)
{
    if (self->is_chain_decided == 0)
    {
        self->is_chain_decided = 1;
        self->continues_chain = roll_chance(self->hold_chance);

        if (self->continues_chain != 0 && (buttons & (ATTACK_BUTTON_LIGHT_HELD | ATTACK_BUTTON_HEAVY_HELD)) && self->hold_time == 0.0f)
        {
            self->hold_time = 0.5f + 0.6f * self->hold_chance;

            if (self->fury_policy == BATTLE_FURY_KEEP_SOME)
            {
                self->hold_time *= 0.8f;
            }

            if (self->fury_policy == BATTLE_FURY_KEEP_HALF)
            {
                self->hold_time *= 0.5f;
            }
        }
    }
}

/**
 * @brief Set what a character does next.
 * @param self Character.
 * @param plan BATTLE_PLAN_ value.
 * @param action Action of the enemy it reacts to.
 * @param target Target.
 */
static inline void set_plan(BattlePlayerActor* self, s32 plan, s32 action, BattleActor* target)
{
    self->plan = plan;
    self->plan_action = action;
    self->plan_target = target;
}

/**
 * @brief Set what a character does next, and end the plan that runs if it stands still.
 * @param self Character.
 * @param plan BATTLE_PLAN_ value.
 * @param target Target.
 */
static inline void replace_plan(BattlePlayerActor* self, s32 plan, BattleActor* target)
{
    set_plan(self, plan, 0, target);

    if (self->state == ACTOR_STATE_STANDING)
    {
        self->is_plan_running = 0;
    }
}

/**
 * @brief Let a character change its distance to a target next, and end the plan that runs if it stands still.
 * @param self Character.
 * @param plan BATTLE_PLAN_ value.
 * @param target Target.
 */
static inline void plan_move(BattlePlayerActor* self, s32 plan, BattleActor* target)
{
    set_plan(self, plan, 0, target);

    if (self->state == ACTOR_STATE_STANDING)
    {
        self->is_plan_running = 0;
        self->is_evading = 0;
    }
}

/**
 * @brief Return whether a character is closer to an actor than a distance.
 * @param self Character.
 * @param other Actor.
 * @param distance Distance between their bodies.
 * @return Whether it is closer.
 */
static inline bool is_closer_than(BattlePlayerActor* self, BattleActor* other, float distance)
{
    return get_gap(self, other) < distance;
}

/**
 * @brief Find the nearest enemy that can still fight.
 * @param self Character.
 * @param characters Actors of the battle.
 * @param enemy_side Side of the enemies as battle_get_side returns it.
 * @param max_gap Distance at which an enemy no longer counts.
 * @return Enemy, or null.
 */
static inline BattleActor* find_nearest_enemy(BattlePlayerActor* self, BattleCharacterManager* characters, s32 enemy_side, float max_gap)
{
    BattleActor* nearest = 0;
    float nearest_gap = 1e30f;

    for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
    {
        BattleActor* enemy = characters->actors[i];

        if (enemy == 0 || battle_get_side(enemy, self) != enemy_side || enemy->is_down() || is_out_of_battle((const BattleObjectB84*)enemy))
        {
            continue;
        }

        float gap = get_gap(self, enemy);

        if (nearest_gap > gap && gap < max_gap)
        {
            nearest_gap = gap;
            nearest = enemy;
        }
    }

    return nearest;
}

/**
 * @brief Press the buttons that continue or cancel the attack a character is in.
 * @param self Character.
 * @param own_fury Fury of the character.
 */
static inline void continue_attack(BattlePlayerActor* self, float own_fury)
{
    if (self->record->character_id == CHARACTER_MARIA && (self->state == ACTOR_STATE_BACK_DODGE || self->state == ACTOR_STATE_DODGE) && self->is_chain_window_open != 0 &&
        resident_random_below(100) < 30 && own_fury > 50.0f && self->attack_skill_level >= 3)
    {
        self->target = self->find_ally_target(1);

        if (self->target != 0)
        {
            self->buttons |= self->expected_chain_buttons;
        }
    }

    if (self->state == ACTOR_STATE_ATTACK || self->state == ACTOR_STATE_ABILITY)
    {
        if (self->hold_time > 0.0f)
        {
            if (self->is_chain_window_open != 0)
            {
                self->buttons |= self->expected_chain_buttons;
            }
            else if (self->is_cancel_window_open != 0)
            {
                self->buttons |= self->expected_cancel_buttons;
            }
        }

        if (self->has_attack_hit != 0 && (self->fury_policy == BATTLE_FURY_SPEND || (self->fury_policy == BATTLE_FURY_KEEP_SOME && own_fury > 25.0f) ||
                                    (self->fury_policy == BATTLE_FURY_KEEP_HALF && own_fury > 60.0f)))
        {
            if (self->is_chain_window_open != 0 && (self->is_cancel_window_open == 0 || resident_random_below(100) < 15))
            {
                decide_chain(self, self->expected_chain_buttons);

                if (self->continues_chain != 0)
                {
                    self->chained_attack_count++;
                    self->continues_chain = 0;

                    if (self->target != 0)
                    {
                        self->buttons |= self->expected_chain_buttons;
                    }

                    self->has_attack_hit = 0;
                }
            }
            else if (self->is_cancel_window_open != 0)
            {
                if (self->avoids_spells == 0 && self->avoids_abilities == 0 && self->has_placed_object == 0 && (self->saves_hp == 0 || is_hp_above(self->record, 5)))
                {
                    decide_chain(self, self->expected_cancel_buttons);

                    if (self->continues_chain != 0)
                    {
                        self->continues_chain = 0;
                        self->chained_attack_count = 0;

                        if (self->target != 0)
                        {
                            self->buttons |= self->expected_cancel_buttons;
                        }

                        self->has_attack_hit = 0;
                    }
                }
            }
            else
            {
                self->hold_time = 0.0f;
                self->continues_chain = 0;
                self->is_chain_decided = 0;
            }
        }
    }
}

/**
 * @brief Count a timer down to zero.
 * @param timer Timer in seconds.
 */
static inline void count_down(float& timer)
{
    if (timer > 0.0f)
    {
        timer -= g_frame_seconds;
        timer = ee_max(timer, 0.0f);
    }
}

/**
 * @brief Measure how fast a character approaches, once.
 * @param self Character.
 */
static inline void measure_planned_speed(BattlePlayerActor* self)
{
    if (self->is_planned_speed_known == 0 && self->state == ACTOR_STATE_APPROACH)
    {
        const FieldVec4A* current_position = &self->position;
        float distance = vector_distance(&self->last_position, current_position);

        if (distance > 2.0f)
        {
            self->planned_speed = distance / g_frame_seconds;
            self->is_planned_speed_known = 1;
        }
    }
}

/**
 * @brief Count how long a character stands idle, and end a plan that has come to nothing.
 * @param self Character.
 * @param own_fury Fury of the character.
 */
static inline void update_idle_time(BattlePlayerActor* self, float own_fury)
{
    if (self->state == ACTOR_STATE_STANDING)
    {
        self->idle_time += g_frame_seconds;

        if (self->is_plan_running != 0 && ((self->is_evading != 0 && self->idle_time > 10.0f) || (self->is_evading == 0 && self->idle_time > 0.2f) ||
                                           (self->is_recovering_fury != 0 && self->idle_time > 0.2f && own_fury >= 80.0f)))
        {
            self->is_plan_running = 0;
            self->is_recovering_fury = 0;
        }
    }
    else
    {
        self->idle_time = 0.0f;
    }
}

/**
 * @brief Remember an enemy that a silence or slow spell would help against.
 * @param self Character.
 * @param enemy Enemy.
 */
static inline void notice_weakness(BattlePlayerActor* self, BattleEnemyActor* enemy)
{
    // TODO: this reads fields that only enemies have, also when a versus battle has player characters on the other side.
    if (enemy->uses_spells != 0 && enemy->debuff_resistance <= 0x80 && !(character_status_flags(enemy->record) & CHARACTER_STATUS_SILENCE))
    {
        self->silence_target = enemy;
    }

    if (get_speed(enemy) >= 666.0f && enemy->debuff_resistance <= 0x80 && enemy->slow_timer == 0.0f)
    {
        self->slow_target = enemy;
    }
}

/**
 * @brief Follow how long an enemy has been in its state, and drop the plan against it when it stops.
 * @param self Character.
 * @param enemy Enemy.
 * @param index Place of the enemy in the actor list.
 * @param enemy_state State of the enemy.
 * @return Distance to the enemy.
 */
static inline float watch_enemy(BattlePlayerActor* self, BattleActor* enemy, s32 index, s32 enemy_state)
{
    float gap = get_gap(self, enemy);

    if (enemy_state != self->seen_states[index] || set_restarted(enemy, false))
    {
        self->seen_states[index] = enemy_state;

        if (enemy_state == ACTOR_STATE_STANDING)
        {
            self->is_evading = 0;
            self->is_plan_running = 0;
            self->is_recovering_fury = 0;
        }

        if (enemy_state == ACTOR_STATE_STANDING || enemy_state == ACTOR_STATE_APPROACH)
        {
            self->damage_by_attacker[index] = 0;
        }

        self->state_times[index] = 0.0f;
    }
    else
    {
        self->state_times[index] += g_frame_seconds;
    }

    return gap;
}

/**
 * @brief Plan the attack that follows a dodge, once the character has stopped.
 * @param self Character.
 * @param enemy Enemy whose attack was dodged.
 * @param enemy_action Action of the enemy.
 */
static inline void plan_follow_up(BattlePlayerActor* self, BattleActor* enemy, s32 enemy_action)
{
    if (self->state == ACTOR_STATE_STANDING && self->follow_up != BATTLE_FOLLOW_UP_NONE && self->is_evading != 0 && self->is_walking_to_evade == 0)
    {
        if ((self->follow_up & 0xFF) == BATTLE_FOLLOW_UP_LIGHT)
        {
            self->plan = BATTLE_PLAN_LIGHT_ATTACK;
        }

        if (self->follow_up == BATTLE_FOLLOW_UP_HEAVY)
        {
            self->plan = BATTLE_PLAN_HEAVY_ATTACK;
        }

        if (self->follow_up == BATTLE_FOLLOW_UP_FAST)
        {
            self->plan = BATTLE_PLAN_FAST_ATTACK;
        }

        self->plan_action = enemy_action;
        self->plan_target = enemy;
        self->follow_up = BATTLE_FOLLOW_UP_NONE;
        self->is_following_up = 1;
        self->is_plan_running = 0;
        self->is_recovering_fury = 0;
    }
}

/**
 * @brief Plan an attack on an enemy in sight that can't defend itself or stands still.
 * @param self Character.
 * @param enemy Enemy.
 * @param enemy_state State of the enemy.
 */
static inline void plan_opening_attack(BattlePlayerActor* self, BattleActor* enemy, s32 enemy_state)
{
    if (self->attacks != 0)
    {
        if (enemy_state == ACTOR_STATE_HURT)
        {
            if (enemy->knockback_kind == 2)
            {
                if (vector_length(&enemy->velocity) > 5.0f)
                {
                    set_plan(self, BATTLE_PLAN_ATTACK, 0, enemy);
                }
            }
            // TODO: this tests the character itself, my guess is that the enemy was meant.
            else if (self->reaction_step == 0)
            {
                set_plan(self, BATTLE_PLAN_ATTACK, 0, enemy);
            }
        }
        else if (enemy_state == ACTOR_STATE_PUSHED)
        {
            if (vector_length(&enemy->velocity) > 3.0f)
            {
                set_plan(self, BATTLE_PLAN_LIGHT_ATTACK, 0, enemy);
            }
        }
        else if (enemy_state == ACTOR_STATE_USE_ITEM || enemy_state == ACTOR_STATE_CAST)
        {
            set_plan(self, BATTLE_PLAN_HEAVY_ATTACK, 0, enemy);
        }
        else if (enemy->disable_flags & BATTLE_ACTOR_DISABLE_MASK)
        {
            set_plan(self, BATTLE_PLAN_ATTACK, 0, enemy);
        }
    }

    if (enemy_state == ACTOR_STATE_STANDING && self->check_timers[BATTLE_CHECK_FAST_ATTACK] == 0.0f)
    {
        self->check_timers[BATTLE_CHECK_FAST_ATTACK] = 0.1f;

        if (resident_random_below(100) < self->fast_attack_chance)
        {
            set_plan(self, BATTLE_PLAN_FAST_ATTACK, 0, enemy);
        }
    }
}

/**
 * @brief Plan a dodge or a counterattack against a heavy attack that can still hit.
 * @param self Character.
 * @param enemy Enemy that attacks.
 * @param enemy_action Action of the enemy.
 * @param index Place of the enemy in the actor list.
 * @param priority Damage of the attack planned against so far; updated.
 */
static inline void react_to_heavy_attack(BattlePlayerActor* self, BattleActor* enemy, s32 enemy_action, s32 index, s32& priority)
{
    self->check_timers[BATTLE_CHECK_REACTION] = 0.5f;

    if (resident_random_below(100) < self->react_chance)
    {
        s32 chance = limit_chance(self->heavy_dodge_chance + self->threats[enemy_action][index].heavy_dodge_bonus - 50);

        if (self->dodges && resident_random_below(100) < chance && self->state_times[index] < self->threats[enemy_action][index].hit_time - 0.4f)
        {
            if (priority < self->threats[enemy_action][index].damage)
            {
                priority = self->threats[enemy_action][index].damage;
                set_plan(self, BATTLE_PLAN_DODGE_HEAVY, enemy_action, enemy);

                if (self->follows_up != 0 && resident_random_below(100) < self->hold_chance)
                {
                    if (resident_random_below(100) < 10)
                    {
                        self->follow_up = BATTLE_FOLLOW_UP_HEAVY;
                    }
                    else
                    {
                        self->follow_up = BATTLE_FOLLOW_UP_LIGHT;
                    }
                }
            }
        }
        else if (self->strikes_back != 0 && resident_random_below(100) < self->hold_chance)
        {
            if (priority < self->threats[enemy_action][index].damage)
            {
                priority = self->threats[enemy_action][index].damage;
                set_plan(self, BATTLE_PLAN_PUNISH_HEAVY, enemy_action, enemy);
            }
        }
    }
}

/**
 * @brief Plan a guard, a dodge or a counterattack against a light attack that can still hit.
 * @param self Character.
 * @param enemy Enemy that attacks.
 * @param enemy_action Action of the enemy.
 * @param index Place of the enemy in the actor list.
 * @param remaining Time until the attack hits, in seconds.
 * @param fury Fury of the character.
 * @param priority Damage of the attack planned against so far; updated.
 */
static inline void react_to_light_attack(BattlePlayerActor* self, BattleActor* enemy, s32 enemy_action, s32 index, float remaining, float fury, s32& priority)
{
    self->check_timers[BATTLE_CHECK_REACTION] = 0.5f;

    if (resident_random_below(100) < self->react_chance)
    {
        if ((fury + 66.0f * remaining >= 100.0f || fury >= 100.0f) && self->has_aura != 0)
        {
            if (priority < self->threats[enemy_action][index].damage)
            {
                priority = self->threats[enemy_action][index].damage;
                set_plan(self, BATTLE_PLAN_GUARD, enemy_action, enemy);
            }
        }
        else if (priority == 0 && self->plan == BATTLE_PLAN_NONE)
        {
            // TODO: the clamped chance isn't used, looks like an original bug.
            s32 chance = limit_chance(self->light_dodge_chance + self->threats[enemy_action][index].light_dodge_bonus - 50);

            if (resident_random_below(100) < self->light_dodge_chance && self->state_times[index] < self->threats[enemy_action][index].hit_time - 0.4f)
            {
                priority = self->threats[enemy_action][index].damage;
                set_plan(self, BATTLE_PLAN_DODGE_LIGHT, enemy_action, enemy);
            }
            else
            {
                priority = self->threats[enemy_action][index].damage;
                set_plan(self, BATTLE_PLAN_PUNISH_LIGHT, enemy_action, enemy);
            }
        }
    }
}

/**
 * @brief Plan an attack or an attack spell on the preferred target.
 * @param self Character.
 * @param priority Set to 1 when a spell is planned.
 */
static inline void plan_attack(BattlePlayerActor* self, s32& priority)
{
    BattleActor* opponent = self->find_ally_target(1);

    if (opponent != 0)
    {
        if (resident_random_below(100) < self->attack_chance)
        {
            if (resident_random_below(100) < 50 && self->uses_attack_spells != 0 && self->avoids_spells == 0 && self->plan_attack_spell(opponent) != 0)
            {
                priority = 1;
            }

            if (priority == 0)
            {
                if (character_fury(opponent->record) > 80.0f && resident_random_below(100) < 95)
                {
                    replace_plan(self, BATTLE_PLAN_HEAVY_ATTACK, opponent);
                }
                else
                {
                    replace_plan(self, BATTLE_PLAN_LIGHT_ATTACK, opponent);
                }
            }
        }
        else if (self->record->character_id == CHARACTER_SOPHIA || self->record->character_id == CHARACTER_ADRAY)
        {
            if (resident_random_below(100) < 30 && self->uses_attack_spells != 0 && self->avoids_spells == 0 && self->plan_attack_spell(opponent) != 0)
            {
                priority = 1;
            }
        }
    }
}

/**
 * @brief Plan a move to the distance from which the attacks of a character reach.
 * @param self Character.
 */
static inline void plan_other_distance(BattlePlayerActor* self)
{
    BattleActor* opponent = self->find_ally_target(0);

    if (opponent != 0)
    {
        switch (self->compare_attack_range(opponent))
        {
        case DISTANCE_FARTHER:
            plan_move(self, BATTLE_PLAN_RETREAT, opponent);
            break;
        case DISTANCE_CLOSER:
            plan_move(self, BATTLE_PLAN_APPROACH, opponent);
            break;
        }
    }
}

/**
 * @brief Plan to recover fury, away from an attacker if one is near.
 * @param self Character.
 * @param nearest Nearest attacker, or null.
 */
static inline void plan_fury_recovery(BattlePlayerActor* self, BattleActor* nearest)
{
    if (nearest != 0)
    {
        if (get_gap(self, nearest) < 800.0f)
        {
            set_plan(self, BATTLE_PLAN_RETREAT, 0, nearest);
            self->is_recovering_fury = 1;
        }
    }
    else
    {
        set_plan(self, BATTLE_PLAN_NONE, 0, 0);
    }
}

/**
 * @brief Decide what a party member the player doesn't control does next.
 *
 * Follows the attacks of the other side and plans a guard, a dodge or a counterattack for the most important one that can still
 * hit. Without such an attack it plans an attack, a move or a spell, or a retreat to recover.
 */
void BattlePlayerActor::plan_ally_action()
{
    if (g_frame_seconds == 0.0f)
    {
        return;
    }

    if (largest_hp_damage == 0)
    {
        largest_hp_damage = character_max_hp(record) / 8;
        largest_mp_damage = character_max_mp(record) / 16;
    }

    BattleCharacterManager* characters = g_battle->app->characters;
    s32 enemy_side = is_enemy == 0 ? 1 : 0;
    float fury = character_fury(record);
    s32 attacker_count = 0;
    plan = BATTLE_PLAN_NONE;
    plan_target = 0;
    action_time += g_frame_seconds;
    plan_mode_time += g_frame_seconds;
    s32 priority = 0;

    measure_planned_speed(this);

    for (s32 i = 0; i < BATTLE_CHECK_COUNT; i++)
    {
        count_down(check_timers[i]);
    }

    count_down(hold_time);

    last_position = position;
    float own_fury = character_fury(record);

    update_idle_time(this, own_fury);

    if (player_controlled == 0 && strategy < BATTLE_STRATEGY_MANUAL)
    {
        continue_attack(this, own_fury);
    }

    count_down(ability_cooldown);

    BattleActor* nearest = 0;
    float nearest_gap = 1e30f;
    s32 hp_margin = character_max_hp(record) / 20;
    // TODO: the MP margin is taken from the HP, looks like an original bug.
    s32 mp_margin = character_max_hp(record) / 20;
    // TODO: this never changes, so the test of it below is never true; looks like a leftover in the original.
    s32 avoids_computer = 0;

    switch (plan_mode)
    {
    case BATTLE_PLAN_MODE_FIGHT:
        if (defense_skill_level >= 2 &&
            (record->character_id == CHARACTER_SOPHIA || record->character_id == CHARACTER_ADRAY || strategy > BATTLE_STRATEGY_FULL_ATTACK) &&
            (character_hp(record) < largest_hp_damage + hp_margin || character_mp(record) < largest_mp_damage + mp_margin))
        {
            if (has_given_up_recovery == 0)
            {
                plan_mode = BATTLE_PLAN_MODE_RECOVER;
                plan_mode_time = 0.0f;
            }

            break;
        }

        has_given_up_recovery = 0;

        for (s32 i = 0; i < BattleCharacterManager::ACTOR_COUNT; i++)
        {
            BattleActor* enemy = characters->actors[i];

            if (enemy == 0 || battle_get_side(enemy, this) != enemy_side || enemy->is_down() || is_out_of_battle((const BattleObjectB84*)enemy))
            {
                continue;
            }

            if (avoids_computer != 0 && enemy->controller == CONTROLLER_COMPUTER && resident_random_below(100) < 98)
            {
                continue;
            }

            notice_weakness(this, (BattleEnemyActor*)enemy);

            s32 enemy_state = enemy->state;
            float gap = watch_enemy(this, enemy, i, enemy_state);

            if (enemy->target == this && nearest_gap > gap && gap < 1000.0f)
            {
                nearest_gap = gap;
                nearest = enemy;
            }

            if ((enemy_state == ACTOR_STATE_ATTACK || enemy_state == ACTOR_STATE_ENEMY_SKILL || enemy_state == ACTOR_STATE_SPECIAL_ATTACK ||
                 enemy_state == ACTOR_STATE_ABILITY) &&
                enemy->target == this)
            {
                s32 enemy_action = enemy->action;

                if (enemy_action < 0 || enemy_action >= ACTION_COUNT)
                {
                    continue;
                }

                // TODO: the number is never used, looks like a leftover in the original.
                attacker_count++;
                BattleActionData* data = get_action_data(enemy, enemy_action);
                u8 attack_kind = BATTLE_ATTACK_LIGHT;

                if (data != 0)
                {
                    attack_kind = data->is_heavy;
                }

                if (is_plan_running != 0)
                {
                    plan_follow_up(this, enemy, enemy_action);
                    continue;
                }

                if (gap < threats[enemy_action][i].range)
                {
                    float remaining = threats[enemy_action][i].hit_time - state_times[i];

                    if (attack_kind == BATTLE_ATTACK_LIGHT)
                    {
                        if (reacts_to_light_attacks != 0 && check_timers[BATTLE_CHECK_REACTION] == 0.0f)
                        {
                            react_to_light_attack(this, enemy, enemy_action, i, remaining, fury, priority);
                        }
                    }
                    else if (reacts_to_heavy_attacks != 0 && check_timers[BATTLE_CHECK_REACTION] == 0.0f)
                    {
                        react_to_heavy_attack(this, enemy, enemy_action, i, priority);
                    }
                }
            }
            else if (gap <= sight_range && priority == 0 && plan == BATTLE_PLAN_NONE && record->character_id != CHARACTER_SOPHIA &&
                     record->character_id != CHARACTER_ADRAY)
            {
                plan_opening_attack(this, enemy, enemy_state);
            }
        }

        break;
    case BATTLE_PLAN_MODE_RECOVER:
        if (character_hp(record) >= largest_hp_damage + hp_margin && character_mp(record) >= largest_mp_damage + mp_margin)
        {
            plan_mode = BATTLE_PLAN_MODE_FIGHT;
            plan_mode_time = 0.0f;
        }
        else if (plan_mode_time > 60.0f)
        {
            plan_mode = BATTLE_PLAN_MODE_FIGHT;
            has_given_up_recovery = 1;
            plan_mode_time = 0.0f;
        }
        else
        {
            BattleActor* enemy = find_nearest_enemy(this, characters, enemy_side, 1200.0f);

            if (enemy != 0)
            {
                plan_move(this, BATTLE_PLAN_RETREAT, enemy);
            }
        }

        break;
    case BATTLE_PLAN_MODE_PREPARE_SPELL:
    {
        BattleActor* enemy = find_nearest_enemy(this, characters, enemy_side, 800.0f);

        if (enemy != 0 && plan_mode_time < 30.0f)
        {
            plan_move(this, BATTLE_PLAN_RETREAT, enemy);
        }
        else
        {
            plan_mode = BATTLE_PLAN_MODE_FIGHT;
            priority = 1;
            plan = BATTLE_PLAN_CAST_SPELL;
            plan_action = 0;
            plan_target = spell_target;
        }

        break;
    }
    }

    if (plan_mode == BATTLE_PLAN_MODE_FIGHT)
    {
        if (nearest != 0 && hit_streak > 5 && own_fury < 80.0f)
        {
            set_plan(this, BATTLE_PLAN_LIGHT_ATTACK, 0, nearest);
        }

        if (priority == 0 && uses_healing_spells != 0 && avoids_spells == 0 && plan_healing_spell() != 0)
        {
            priority = 1;
        }

        if (priority == 0 && uses_support_spells != 0 && avoids_spells == 0 && plan_support_spell() != 0)
        {
            priority = 1;
        }

        if (priority == 0 &&
            (own_fury < 20.0f || (own_fury < 30.0f && plan == BATTLE_PLAN_NONE) || (own_fury <= 40.0f && fury_policy == BATTLE_FURY_KEEP_SOME) ||
             (own_fury <= 50.0f && fury_policy == BATTLE_FURY_KEEP_HALF)) &&
            defense_skill_level >= 3)
        {
            plan_fury_recovery(this, nearest);
        }

        if (priority == 0 && (record->character_id == CHARACTER_SOPHIA || record->character_id == CHARACTER_ADRAY) && defense_skill_level >= 2 && nearest != 0 &&
            is_closer_than(this, nearest, 1200.0f))
        {
            set_plan(this, BATTLE_PLAN_RETREAT, 0, nearest);
        }

        if (needs_other_distance != 0)
        {
            plan_other_distance(this);
        }

        if (priority == 0 && plan == BATTLE_PLAN_NONE && check_timers[BATTLE_CHECK_ATTACK] == 0.0f)
        {
            check_timers[BATTLE_CHECK_ATTACK] = 0.08f;

            if (own_fury > 40.0f)
            {
                plan_attack(this, priority);
            }
        }
    }
    else if (plan_mode == BATTLE_PLAN_MODE_RECOVER)
    {
        if (priority == 0 && uses_healing_spells != 0 && avoids_spells == 0)
        {
            plan_healing_spell();
        }
    }
}

/** @brief Set how a character plans from its strategy and its skill in attacking and defending. */
void BattlePlayerActor::apply_ally_tactics()
{
    s32 character_id = record->character_id;

    if (character_id == CHARACTER_SOPHIA || character_id == CHARACTER_ADRAY)
    {
        switch (strategy)
        {
        case BATTLE_STRATEGY_BALANCED_SYMBOLOGY:
            uses_healing_spells = 1;
            uses_support_spells = 1;
            uses_attack_spells = 1;
            avoids_spells = 0;
            attack_chance = 10;
            break;
        case BATTLE_STRATEGY_HEAL:
            uses_healing_spells = 1;
            uses_support_spells = 0;
            uses_attack_spells = 0;
            avoids_spells = 0;
            attack_chance = 10;
            break;
        case BATTLE_STRATEGY_ATTACK_SYMBOLOGY:
            uses_healing_spells = 0;
            uses_support_spells = 0;
            uses_attack_spells = 1;
            avoids_spells = 0;
            attack_chance = 10;
            break;
        case BATTLE_STRATEGY_SUPPORT:
            uses_healing_spells = 0;
            uses_support_spells = 1;
            uses_attack_spells = 0;
            avoids_spells = 0;
            attack_chance = 10;
            break;
        case BATTLE_STRATEGY_NO_SYMBOLOGY:
            uses_healing_spells = 0;
            uses_support_spells = 0;
            uses_attack_spells = 0;
            avoids_spells = 1;
            attack_chance = 30;
            break;
        }
    }
    else
    {
        switch (strategy)
        {
        case BATTLE_STRATEGY_FULL_ATTACK:
            fury_policy = BATTLE_FURY_SPEND;
            avoids_abilities = 0;
            saves_hp = 0;
            follows_player_target = 0;
            attack_chance = 60;
            break;
        case BATTLE_STRATEGY_BALANCED:
            fury_policy = BATTLE_FURY_KEEP_SOME;
            avoids_abilities = 0;
            saves_hp = 1;
            follows_player_target = 0;
            attack_chance = 35;
            break;
        case BATTLE_STRATEGY_CONSERVE_FURY:
            fury_policy = BATTLE_FURY_KEEP_HALF;
            avoids_abilities = 0;
            saves_hp = 1;
            follows_player_target = 0;
            attack_chance = 27;
            break;
        case BATTLE_STRATEGY_FOCUS_ATTACK:
            fury_policy = BATTLE_FURY_KEEP_SOME;
            avoids_abilities = 0;
            saves_hp = 1;
            follows_player_target = 1;
            attack_chance = 40;
            break;
        case BATTLE_STRATEGY_NO_SKILLS:
            fury_policy = BATTLE_FURY_KEEP_SOME;
            avoids_abilities = 1;
            saves_hp = 1;
            follows_player_target = 0;
            attack_chance = 35;
            break;
        }
    }

    reacts_to_light_attacks = 0;
    reacts_to_heavy_attacks = 0;
    dodges = 0;
    strikes_back = 0;
    follows_up = 0;
    hold_chance = 10;
    react_chance = 10;

    switch (attack_skill_level)
    {
    case 0:
    case 1:
        reacts_to_heavy_attacks = 0;
        strikes_back = 0;
        follows_up = 0;
        attack_chance += 5;
        break;
    case 2:
        reacts_to_heavy_attacks = 1;
        strikes_back = 1;
        follows_up = 0;
        attack_chance += 3;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        reacts_to_heavy_attacks = 1;
        strikes_back = 1;
        follows_up = 1;
        hold_chance = (attack_skill_level - 3) * 12 + 20;
        break;
    }

    switch (defense_skill_level)
    {
    case 0:
    case 1:
        reacts_to_light_attacks = 0;
        dodges = 0;
        break;
    case 2:
        reacts_to_light_attacks = 1;
        dodges = 0;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        reacts_to_light_attacks = 1;
        dodges = 1;
        // TODO: this uses the level of the attack skill, my guess is that the defense skill was meant.
        react_chance = (attack_skill_level - 3) * 12 + 20;
        break;
    }

    if (g_battle->flags.is_versus != 0)
    {
        uses_attack_spells = 0;
        uses_support_spells = 0;
        uses_healing_spells = 0;
    }

    plan_mode = BATTLE_PLAN_MODE_FIGHT;
    plan_mode_time = 0.0f;
}

/** @brief Clear everything a character has planned and learned. */
void BattlePlayerActor::reset_ally_plan()
{
    for (s32 action = 0; action < ACTION_COUNT; action++)
    {
        for (s32 index = 0; index < BattleCharacterManager::ACTOR_COUNT; index++)
        {
            threats[action][index].range = 200.0f;
            threats[action][index].hit_time = 10.0f;
            threats[action][index].dodge_time = 1.0f;
            threats[action][index].failed_dodges = 0;
            threats[action][index].damage = 100;
            threats[action][index].heavy_dodge_bonus = 50;
            threats[action][index].light_dodge_bonus = 50;
        }

        action_times[action] = 0.0f;
    }

    planned_speed = 2000.0f;
    is_planned_speed_known = 0;
    clear_vector((LibVector4*)&last_position);
    is_evading = 0;
    unk2e21 = 0;
    needs_healing = 0;
    plan_mode = BATTLE_PLAN_MODE_FIGHT;
    plan_mode_time = 0.0f;
    check_timers[BATTLE_CHECK_FAST_ATTACK] = 0.0f;
    check_timers[BATTLE_CHECK_ATTACK] = 0.0f;
    check_timers[BATTLE_CHECK_SUPPORT] = 0.0f;
    check_timers[BATTLE_CHECK_UNUSED] = 0.0f;
    check_timers[BATTLE_CHECK_REACTION] = 0.0f;

    for (s32 index = 0; index < BattleCharacterManager::ACTOR_COUNT; index++)
    {
        seen_states[index] = ACTOR_STATE_STANDING;
        state_times[index] = 0.0f;
        damage_by_attacker[index] = 0;
    }

    follow_up = BATTLE_FOLLOW_UP_NONE;
    is_following_up = 0;
    has_attack_hit = 0;
    is_walking_to_evade = 0;
    plan = BATTLE_PLAN_NONE;
    is_plan_running = 0;
    hit_streak = 0;
    active_plan = BATTLE_PLAN_NONE;
    active_plan_action = 0;
    active_plan_target = 0;
    action_time = 0.0f;
    unk2e1b = 0;
    idle_time = 0.0f;
    unk2e74 = 0.0f;
    time_since_hit = 0.0f;
    planned_ability_range = 0.0f;
    reacts_to_light_attacks = 1;
    reacts_to_heavy_attacks = 1;
    dodges = 1;
    strikes_back = 1;
    follows_up = 1;
    nearest_opponent = 0;
    light_dodge_chance = 50;
    heavy_dodge_chance = 50;
    attack_chance = 40;
    sight_range = 1500.0f;
    fast_attack_chance = 50;
    is_recovering_fury = 0;
    ability_cooldown = 0.0f;
    planned_ability = SPELL_NONE;
    wants_attack_boost = 0;
    wants_defense_boost = 0;
    wants_all_boost = 0;
    slow_target = 0;
    silence_target = 0;
    wants_magic_guard = 0;
    defense_down_target = 0;
    fury_policy = BATTLE_FURY_SPEND;
    avoids_abilities = 0;
    saves_hp = 0;
    follows_player_target = 0;
    chained_attack_count = 0;
    uses_healing_spells = 1;
    uses_support_spells = 1;
    uses_attack_spells = 1;
    avoids_spells = 0;
    hold_time = 0.0f;
    strategy = 0;
    hold_chance = 0;
    react_chance = 0;
    attack_skill_level = 0;
    defense_skill_level = 0;
    has_given_up_recovery = 0;
    continues_chain = 0;
    is_chain_decided = 0;
    needs_other_distance = 0;
    largest_hp_damage = 0;
    largest_mp_damage = 0;
}
