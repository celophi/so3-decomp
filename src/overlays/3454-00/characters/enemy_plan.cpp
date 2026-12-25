#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_placement.h"
#include "overlays/3454-00/characters/enemy_behavior.h"

class BattleActor;

class BattleEnemyActor;

struct Battle28AC40Object2;
struct Battle28AE20Object2;
struct Battle28AE20Object3;
struct Battle28AE20Object4;
struct Battle28B4F0Object3;
struct Battle28B4F0Object4;
struct Battle28BBD0Object;
struct Battle28BBD0Object2;
struct Battle28C440Object2;
struct Battle28C440Object3;
class Battle28C440Object4;
struct Battle28C440Object5;
class Battle28C690Object10;
struct Battle28C690Object11;
class Battle28CC60Object10;
struct Battle28CC60Object11;
struct Battle28D2C0Object15;
struct Battle28D2C0Object2;

extern float D_1B6488;

u32 func_0010CAA0(s32 value0);

float func_004CCBE0(void* object0, void* object1);

struct Battle28AC40Object5
{
    u8 unk00;
    u8 unk01;
    u16 unk02;
};

struct Battle28AC40Object4
{
    Battle28AC40Object5 unk00[7];
    u8 unk1c[0x2];
};

struct Battle28AC40Object2
{
    u8 unk00[0xB84];
    s32 unkb84;
    u8 unkb88[0x196];
    Battle28AC40Object4 unkd1e[289];
    u8 unk2efc[0x10];
    s32 unk2f0c;
    u8 unk2f10[0x9];
    s8 unk2f19;
    s8 unk2f1a;
    u8 unk2f1b[0x1];
    s32 unk2f1c;
    u8 unk2f20[0x40];
    s32 unk2f60;
    s16 unk2f64;
};

struct Battle28AC40Object3
{
    s32 unk00[65];
};

s32 func_00408200(s32 value0, s32 value1, s32 value2, void* object3, void* object4, s32 value5, s32 value6, void* object7, s32 value8, s32 value9, s32 value10);

/**
 * @brief Plan a random attack spell from the active behavior of an enemy.
 *
 * Spells that do less than half damage to the target are left out.
 *
 * @param self Enemy.
 * @param target Opponent.
 * @return 1 if one was planned.
 */
s32 plan_enemy_attack_spell(Battle28AC40Object2* self, void* target)
{
    s32 fury_cost;
    s32 power;
    s32 element;
    Battle28AC40Object3 spells;

    if (resident_random_below(100) < self->unk2f64)
    {
        return 0;
    }

    s32 behavior_index = self->unk2f0c;
    s32 count = 0;

    if (behavior_index >= 0)
    {
        Battle28AC40Object5* choices = self->unkd1e[behavior_index].unk00;

        for (s32 i = 0; i < 6; i++)
        {
            s32 rate = choices[i].unk00;

            if (rate != 0 && rate > resident_random_below(0xFF) && choices[i].unk01 == 2)
            {
                s32 ability = choices[i].unk02;

                if (ability > 0 && ability <= 0x1D && D_3DCF20[ability] != 0 && can_pay_ability_points((BattleActor*)self, ability, 0, 0) != 0 &&
                    can_pay_ability_fury((BattleActor*)self, ability, &fury_cost) != 0)
                {
                    func_00408200(ability, 1, 1, (void*)self->unkb84, &power, 0, 0, &element, 0, 0, 0);

                    if (!(get_element_damage_rate(self, (Battle28FD00Object*)target, element) < 0.5f))
                    {
                        spells.unk00[count++] = ability;
                    }
                }
            }
        }
    }

    if (count == 0)
    {
        return 0;
    }

    self->unk2f60 = spells.unk00[resident_random_below(count)];
    self->unk2f19 = 0xB;
    self->unk2f1a = 0;
    self->unk2f1c = (s32)target;
    return 1;
}

struct Battle28AE20Object6
{
    u8 unk00;
    u8 unk01;
    u16 unk02;
};

struct Battle28AE20Object5
{
    Battle28AE20Object6 unk00[7];
    u8 unk1c[0x2];
};

struct Battle28AE20Object2
{
    u8 unk00[0x559];
    u8 unk559;
    u8 unk55a[0x7C4];
    Battle28AE20Object5 unkd1e[289];
    u8 unk2efc[0x10];
    s32 unk2f0c;
    u8 unk2f10[0x9];
    s8 unk2f19;
    s8 unk2f1a;
    u8 unk2f1b[0x1];
    Battle28AE20Object3* unk2f1c;
    u8 unk2f20[0x28];
    float unk2f48;
    u8 unk2f4c[0x14];
    s32 unk2f60;
    s16 unk2f64;
    u8 unk2f66[0x1C];
    s16 unk2f82;
};

struct Battle28AE20Object4
{
    u8 unk00[0x78];
    Battle28AE20Object3* unk78[1];
};

struct Battle28AE20Object3
{
    u8 unk00[0x556];
    u8 unk556;
    u8 unk557[0x1A5];
    float unk6fc;
    float unk700;
    float unk704;
    float unk708;
    float unk70c;
    float unk710;
    u8 unk714[0x470];
    LibCharacterRecord* unkb84;
};

/**
 * @brief Plan a spell that strengthens the side of an enemy or weakens a character.
 *
 * It tries once per second at most.
 *
 * @param self Enemy.
 * @return 1 if one was planned.
 */
s32 plan_enemy_support_spell(Battle28AE20Object2* self)
{
    s32 ally_side;
    s32 opponent_side;

    if (self->unk559 == 0)
    {
        ally_side = 0;
        opponent_side = 1;
    }
    else
    {
        ally_side = 1;
        opponent_side = 0;
    }

    if (func_0010CAA0(100) < (u32)self->unk2f64)
    {
        return 0;
    }

    bool can_boost_attack = false;
    bool can_boost_defense = false;
    bool can_boost_all = false;
    bool can_slow = false;
    bool can_silence = false;
    bool can_guard_magic = false;
    bool can_lower_defense = false;
    Battle28AE20Object4* characters = (Battle28AE20Object4*)g_battle->app->characters;

    if (self->unk2f0c >= 0)
    {
        Battle28AE20Object6* choice = self->unkd1e[self->unk2f0c].unk00;

        for (s32 i = 0; i < 6; i++)
        {
            if (choice->unk00 != 0 && choice->unk01 == 2)
            {
                s32 ability = choice->unk02;
                s32 cost;

                if (can_pay_ability_points((BattleActor*)self, ability, 0, 0) != 0 && can_pay_ability_fury((BattleActor*)self, ability, &cost) != 0)
                {
                    switch (ability)
                    {
                    case 0x15:
                        can_boost_attack = true;
                        break;
                    case 0x16:
                        can_boost_defense = true;
                        break;
                    case 0x17:
                        can_boost_all = true;
                        break;
                    case 0x18:
                        can_slow = true;
                        break;
                    case 0x19:
                        can_silence = true;
                        break;
                    case 0x1A:
                        can_guard_magic = true;
                        break;
                    case 0x1C:
                        can_lower_defense = true;
                        break;
                    }
                }
            }

            choice++;
        }
    }

    s32 chance = self->unk2f82;

    if (D_1B6488 == 0.0f && self->unk2f48 == 0.0f)
    {
        self->unk2f48 = 1.0f;

        if ((u32)chance < func_0010CAA0(100))
        {
            return 0;
        }

        if (can_boost_attack)
        {
            for (s32 i = 0; i < 11; i++)
            {
                Battle28AE20Object3* other = characters->unk78[i];

                if (other != 0 && ally_side == battle_get_side((BattleActor*)other, self) && !battle_actor_is_down((BattleActor*)other) &&
                    !is_out_of_battle((const BattleObjectB84*)other) && other->unk6fc == 0.0f)
                {
                    self->unk2f60 = 0x15;
                    self->unk2f19 = 0xB;
                    self->unk2f1a = 0;
                    self->unk2f1c = other;
                    return 1;
                }
            }
        }

        if (can_boost_defense)
        {
            for (s32 i = 0; i < 11; i++)
            {
                Battle28AE20Object3* other = characters->unk78[i];

                if (other != 0 && ally_side == battle_get_side((BattleActor*)other, self) && !battle_actor_is_down((BattleActor*)other) &&
                    !is_out_of_battle((const BattleObjectB84*)other) && other->unk700 == 0.0f)
                {
                    self->unk2f60 = 0x16;
                    self->unk2f19 = 0xB;
                    self->unk2f1a = 0;
                    self->unk2f1c = other;
                    return 1;
                }
            }
        }

        if (can_boost_all)
        {
            for (s32 i = 0; i < 11; i++)
            {
                Battle28AE20Object3* other = characters->unk78[i];

                if (other != 0 && ally_side == battle_get_side((BattleActor*)other, self) && !battle_actor_is_down((BattleActor*)other) &&
                    !is_out_of_battle((const BattleObjectB84*)other) && other->unk704 == 0.0f)
                {
                    self->unk2f60 = 0x17;
                    self->unk2f19 = 0xB;
                    self->unk2f1a = 0;
                    self->unk2f1c = other;
                    return 1;
                }
            }
        }

        if (can_slow)
        {
            for (s32 i = 0; i < 11; i++)
            {
                Battle28AE20Object3* other = characters->unk78[i];

                if (other != 0 && opponent_side == battle_get_side((BattleActor*)other, self) && !battle_actor_is_down((BattleActor*)other) &&
                    !is_out_of_battle((const BattleObjectB84*)other) && other->unk710 == 0.0f)
                {
                    self->unk2f60 = 0x18;
                    self->unk2f19 = 0xB;
                    self->unk2f1a = 0;
                    self->unk2f1c = other;
                    return 1;
                }
            }
        }

        if (can_silence)
        {
            for (s32 i = 0; i < 11; i++)
            {
                Battle28AE20Object3* other = characters->unk78[i];

                if (other != 0 && opponent_side == battle_get_side((BattleActor*)other, self) && !battle_actor_is_down((BattleActor*)other) &&
                    !is_out_of_battle((const BattleObjectB84*)other))
                {
                    LibCharacterRecord* record = other->unkb84;

                    if (!(character_flags(record) & 0x40) && (other->unkb84->character_id == 2 || other->unkb84->character_id == 9) && other->unk556 < 0x80)
                    {
                        self->unk2f60 = 0x19;
                        self->unk2f19 = 0xB;
                        self->unk2f1a = 0;
                        self->unk2f1c = other;
                        return 1;
                    }
                }
            }
        }

        if (can_guard_magic)
        {
            for (s32 i = 0; i < 11; i++)
            {
                Battle28AE20Object3* other = characters->unk78[i];

                if (other != 0 && ally_side == battle_get_side((BattleActor*)other, self) && !battle_actor_is_down((BattleActor*)other) &&
                    !is_out_of_battle((const BattleObjectB84*)other) && other->unk708 == 0.0f)
                {
                    self->unk2f60 = 0x1A;
                    self->unk2f19 = 0xB;
                    self->unk2f1a = 0;
                    self->unk2f1c = other;
                    return 1;
                }
            }
        }

        if (can_lower_defense)
        {
            for (s32 i = 0; i < 11; i++)
            {
                Battle28AE20Object3* other = characters->unk78[i];

                if (other != 0 && opponent_side == battle_get_side((BattleActor*)other, self) && !battle_actor_is_down((BattleActor*)other) &&
                    !is_out_of_battle((const BattleObjectB84*)other) && other->unk556 < 0x80 && other->unk70c == 0.0f)
                {
                    self->unk2f60 = 0x1C;
                    self->unk2f19 = 0xB;
                    self->unk2f1a = 0;
                    self->unk2f1c = other;
                    return 1;
                }
            }
        }
    }

    return 0;
}

struct Battle28B4F0Object6
{
    u8 unk00;
    u8 unk01;
    u16 unk02;
};

struct Battle28B4F0Object5
{
    Battle28B4F0Object6 unk00[7];
    u8 unk1c[0x2];
};

struct Battle28B4F0Object3
{
    u8 unk00[0x559];
    u8 unk559;
    u8 unk55a[0x7C4];
    Battle28B4F0Object5 unkd1e[289];
    u8 unk2efc[0x10];
    s32 unk2f0c;
    u8 unk2f10[0x9];
    s8 unk2f19;
    s8 unk2f1a;
    u8 unk2f1b[0x1];
    Battle284220Actor* unk2f1c;
    u8 unk2f20[0x40];
    s32 unk2f60;
    s16 unk2f64;
};

struct Battle28B4F0Object4
{
    u8 unk00[0x78];
    Battle284220Actor* unk78[11];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Prepare an ability on an actor.
 * @param self Acting actor.
 * @param ability Ability.
 * @param target Target.
 */
static inline void prepare_ability(Battle28B4F0Object3* self, s32 ability, Battle284220Actor* target)
{
    self->unk2f60 = ability;
    self->unk2f19 = 0xB;
    self->unk2f1a = 0;
    self->unk2f1c = target;
}

/**
 * @brief Return whether HP are below half of the maximum.
 * @param record Character record or actor to test.
 * @return True if they are.
 */
static inline bool is_weak(LibCharacterRecord* record)
{
    return character_hp(record) < character_max_hp(record) / 2;
}

/**
 * @brief Return whether HP are below half of the maximum.
 * @param record Character record or actor to test.
 * @return True if they are.
 */
static inline bool is_weak(Battle284220Actor* record)
{
    return character_hp(record->unkb84) < character_max_hp(record->unkb84) / 2;
}

/**
 * @brief Plan a spell that heals or cures a member of the side of an enemy.
 * @param self Enemy.
 * @return 1 if one was planned.
 */
s32 plan_enemy_healing_spell(Battle28B4F0Object3* self)
{
    s32 fury_cost;

    if (func_0010CAA0(100) < self->unk2f64)
    {
        return 0;
    }

    bool can_heal_all = false;
    bool can_cure_all = false;
    s32 side = self->unk559 != 0;
    bool can_heal = false;
    bool can_cure_poison = false;
    Battle28B4F0Object4* characters = (Battle28B4F0Object4*)g_battle->app->characters;

    if (self->unk2f0c >= 0)
    {
        const Battle28B4F0Object6* choices = self->unkd1e[self->unk2f0c].unk00;

        for (s32 i = 0; i < 6; i++)
        {
            if (choices[i].unk00 != 0 && choices[i].unk01 == 2)
            {
                s32 ability = choices[i].unk02;

                if (can_pay_ability_points((BattleActor*)self, ability, 0, 0) != 0 && can_pay_ability_fury((BattleActor*)self, ability, &fury_cost) != 0)
                {
                    switch (ability)
                    {
                    case 3:
                        can_heal = true;
                        break;
                    case 0x12:
                        can_heal_all = true;
                        break;
                    case 0x13:
                        can_cure_poison = true;
                        break;
                    case 0x14:
                        can_cure_all = true;
                        break;
                    }
                }
            }
        }
    }

    if (D_1B6488 == 0.0f)
    {
        if (can_heal || can_heal_all)
        {
            s32 count = 0;
            Battle284220Actor* weakest = 0;

            for (s32 i = 0; i < 0xB; i++)
            {
                Battle284220Actor* actor = characters->unk78[i];

                if (actor == 0 || side != battle_get_side((BattleActor*)actor, self) || battle_actor_is_down((BattleActor*)actor) ||
                    is_out_of_battle((const BattleObjectB84*)actor))
                {
                    continue;
                }

                LibCharacterRecord* record = get_record(actor);
                s32 hp = character_hp(record);

                if (hp < character_max_hp(record) / 2)
                {
                    count++;

                    if (weakest == 0 || character_hp(get_record(weakest)) > character_hp(get_record(actor)))
                    {
                        weakest = actor;
                    }
                }
            }

            if (weakest != 0)
            {
                if (can_heal && (count > 1 || !can_heal_all))
                {
                    prepare_ability(self, 3, weakest);
                    return 1;
                }

                if (can_heal_all)
                {
                    prepare_ability(self, 0x12, weakest);
                    return 1;
                }
            }
        }

        if (can_cure_poison)
        {
            for (s32 i = 0; i < 0xB; i++)
            {
                Battle284220Actor* actor = characters->unk78[i];

                if (actor != 0 && side == battle_get_side((BattleActor*)actor, self) && !battle_actor_is_down((BattleActor*)actor) &&
                    !is_out_of_battle((const BattleObjectB84*)actor) && (character_flags(actor->unkb84) & 8))
                {
                    prepare_ability(self, 0x13, actor);
                    return 1;
                }
            }
        }

        if (can_cure_all)
        {
            for (s32 i = 0; i < 0xB; i++)
            {
                Battle284220Actor* actor = characters->unk78[i];

                if (actor != 0 && side == battle_get_side((BattleActor*)actor, self) && !is_out_of_battle((const BattleObjectB84*)actor) &&
                    (character_flags(get_record(actor)) & 0xE) && !(character_flags(get_record(actor)) & 1))
                {
                    prepare_ability(self, 0x14, actor);
                    return 1;
                }
            }
        }
    }

    return 0;
}
#pragma pop

struct Battle28BBD0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x480];
    float unk520;
    u8 unk524[0x6D4];
    Battle28BBD0Object* unkbf8[36];
};

struct Battle28BBD0Object
{
    u8 unk00[0x14];
    u16 unk14;
    u16 unk16;
};

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle28BBD0Object2* self, BattleActor* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->position;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->radius;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Subtract two vectors.
 * @param vector Vector to subtract from.
 * @param other Vector to subtract.
 * @return Difference.
 */
static inline FieldDelta make_delta(const FieldVec4A& vector, const FieldVec4A& other)
{
    FieldDelta result = vector;
    float x = result.x;
    result.x = x - other.x;

    result.y -= other.y;
    result.z -= other.z;
    return result;
}

/**
 * @brief Return whether a target stands behind an enemy and in the range of a special attack.
 * @param self Enemy.
 * @param target Target actor.
 * @return Whether it does.
 * TODO: My guess is that this is behind the enemy, because the target lies against its direction.
 */
bool is_behind_in_reach(Battle28BBD0Object2* self, BattleActor* target)
{
    s32 i;

    for (i = 0xF; i <= 0x11; i++)
    {
        Battle28BBD0Object* skill = self->unkbf8[i];

        if (skill == 0)
        {
            continue;
        }

        float min_distance = skill->unk14 * 8;
        float max_distance = skill->unk16 * 8;
        float gap = get_gap(self, target);

        if (gap <= max_distance && !(gap < min_distance))
        {
            break;
        }
    }

    if (i > 0x11)
    {
        return false;
    }

    FieldVec4A direction;
    func_004CCBE0(&self->unk90, &direction);
    FieldDelta offset;
    offset = make_delta(target->position, self->unk60);

    return (direction.x * offset.x + direction.y * offset.y + direction.z * offset.z < -0.7f) ? true : false;
}

/**
 * @brief Reset the parts of the enemy's plan that end when its state changes.
 * @param self Enemy whose state changes.
 * @param new_state State it enters.
 * @param previous_state State it leaves.
 */
void reset_enemy_plan_on_state_change(BattleEnemyActor* self, u8 new_state, u8 previous_state)
{
    if (previous_state == 1)
    {
        self->is_walking_to_evade = 0;
    }

    if (previous_state >= 5 && new_state == 0)
    {
        self->is_plan_running = 0;
        self->is_following_up = 0;
    }

    if (new_state == 5 || new_state == 10 || new_state == 12 || new_state == 13)
    {
        self->action_time = 0.0f;
    }

    if (new_state == 6 || new_state == 7)
    {
        self->is_plan_running = 0;
    }
}

/**
 * @brief Remember the shortest time the current action needed, and end the plan.
 * @param self Enemy.
 * @param unused Unused.
 * @param records_time Nonzero to remember the time.
 */
void record_enemy_action_time(BattleEnemyActor* self, u32 unused, s32 records_time)
{
    if (records_time)
    {
        s32 action = self->action;

        if (action >= 0 && action < 36)
        {
            float previous = self->action_times[action];
            float time = self->action_time;

            if (!(previous <= time) || previous == 0.0f)
            {
                self->action_times[action] = time;
            }
        }
    }

    self->is_following_up = 0;
    self->is_plan_running = 0;
    self->hit_streak = 0;
}

struct Battle28BEC0Object19
{
    u8 unk00[0x55E];
    u8 unk55e;
    u8 unk55f[0x2];
    u8 unk561;
};

struct Battle28BEC0Actors
{
    u8 unk00[0x78];
    Battle28BEC0Object19* unk78[11];
};

struct Battle28BEC0Object20
{
    u8 unk00[0x70];
    Battle28BEC0Actors* unk70;
};

struct Battle28BEC0Object
{
    u8 unk00[0x18];
    Battle28BEC0Object20* unk18;
};

struct Battle28BEC0Entry
{
    float unk00;
    float unk04;
    s32 unk08;
    float unk0c;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13[0x1];
};

struct Battle28BEC0Object18
{
    u8 unk00[0xF20];
    Battle28BEC0Entry unkf20[36][11];
    u8 unk2e10[0xC];
    float unk2e1c[11];
    u8 unk2e48[0x98];
    s32 unk2ee0[11];
    u8 unk2f0c[0x6];
    u8 unk2f12;
    u8 unk2f13[0x1];
    u8 unk2f14;
    u8 unk2f15[0x1];
    u8 unk2f16;
    u8 unk2f17[0x9];
    u8 unk2f20;
    u8 unk2f21;
    u8 unk2f22[0x2];
    Battle28BEC0Object19* unk2f24;
    u8 unk2f28[0x2C];
    float unk2f54;
    u8 unk2f58[0x4];
    s32 unk2f5c;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Slot of an actor in the scene's list.
 * @param actor Actor to look for.
 * @return Slot, or -1 when the actor is not listed.
 */
static inline s32 find_actor(Battle28BEC0Object19* actor)
{
    Battle28BEC0Object19** current = ((Battle28BEC0Object*)g_battle)->unk18->unk70->unk78;

    for (s32 i = 0; i < 11; current++, i++)
    {
        if (*current == actor)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Remember what an attacker did to an enemy.
 *
 * The enemy learns how well guarding and dodging work against each attack of each opponent.
 *
 * @param self Enemy that was hit.
 * @param attacker Attacker, or null.
 * @param unused Unused.
 * @param unused2 Unused.
 * @param hp_damage HP damage.
 * @param mp_damage MP damage.
 * @param unused3 Unused.
 */
void record_enemy_damage(Battle28BEC0Object18* self, Battle28BEC0Object19* attacker, s32 unused, s32 unused2, s32 hp_damage, s32 mp_damage, s32 unused3)
{
    if (attacker == 0)
    {
        return;
    }

    s32 slot = find_actor(attacker);

    if (slot >= 11 && slot < 0)
    {
        return;
    }

    self->unk2ee0[slot] += hp_damage + mp_damage * 10;

    if (hp_damage > 0 || mp_damage > 0)
    {
        if (self->unk2f54 < 2.0f)
        {
            self->unk2f5c++;
        }
        else
        {
            self->unk2f5c = 1;
        }

        self->unk2f54 = 0.0f;

        s32 kind = attacker->unk55e;

        if (self->unk2f12 != 0 && (self->unk2f20 == 2 || self->unk2f20 == 3 || self->unk2f16 != 0) && attacker == self->unk2f24 && self->unk2f14 != 0)
        {
            if (self->unkf20[self->unk2f21][slot].unk10 < 12)
            {
                self->unkf20[self->unk2f21][slot].unk10++;
            }

            self->unkf20[self->unk2f21][slot].unk0c += 0.3f;
            self->unkf20[self->unk2f21][slot].unk00 += 100.0f;
        }
        else if (kind == 5 || kind == 12 || kind == 13 || kind == 10)
        {
            self->unkf20[self->unk2f21][slot].unk00 += 100.0f;
        }

        if (self->unk2f20 == 2 && self->unk2f12 != 0)
        {
            if (self->unkf20[self->unk2f21][slot].unk10 > 4)
            {
                self->unkf20[self->unk2f21][slot].unk11 -= 10;

                if (self->unkf20[self->unk2f21][slot].unk11 < 0)
                {
                    self->unkf20[self->unk2f21][slot].unk11 = 0;
                }
            }
        }

        if (self->unk2f20 == 3 && self->unk2f12 != 0)
        {
            if (self->unkf20[self->unk2f21][slot].unk10 > 4)
            {
                self->unkf20[self->unk2f21][slot].unk12 -= 10;

                if (self->unkf20[self->unk2f21][slot].unk12 < 0)
                {
                    self->unkf20[self->unk2f21][slot].unk12 = 0;
                }
            }
        }

        if (self->unk2f20 == 4 && self->unk2f12 != 0)
        {
            if (self->unkf20[self->unk2f21][slot].unk10 < 8)
            {
                self->unkf20[self->unk2f21][slot].unk11 += 10;

                if (self->unkf20[self->unk2f21][slot].unk11 > 100)
                {
                    self->unkf20[self->unk2f21][slot].unk11 = 100;
                }
            }
        }

        if (self->unk2f20 == 5 && self->unk2f12 != 0)
        {
            if (self->unkf20[self->unk2f21][slot].unk10 < 8)
            {
                self->unkf20[self->unk2f21][slot].unk12 += 10;

                if (self->unkf20[self->unk2f21][slot].unk12 > 100)
                {
                    self->unkf20[self->unk2f21][slot].unk12 = 100;
                }
            }
        }

        if (kind == 5 || kind == 12 || kind == 13 || kind == 12)
        {
            s32 skill = attacker->unk561;

            if (skill < 0 || skill >= 0x24)
            {
                return;
            }

            if (self->unkf20[skill][slot].unk04 > self->unk2e1c[slot])
            {
                self->unkf20[skill][slot].unk04 = self->unk2e1c[slot];
            }

            if (self->unk2ee0[slot] >= self->unkf20[skill][slot].unk08)
            {
                self->unkf20[skill][slot].unk08 = self->unk2ee0[slot];
            }
        }
    }

    self->unk2f16 = 0;
    self->unk2f12 = 0;
}
#pragma pop

struct Battle28C440Object2
{
    u8 unk00[0x78];
    Battle28C440Object5* unk78[11];
};

class Battle28C440Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84(s32 value0);

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual void func_slot120();

    virtual void func_slot124();

    virtual void func_slot128();

    virtual void func_slot12C();

    virtual void func_slot130();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x664];
    Battle28C440Object5* unkb88;
    u8 unkb8c[0x6C];
    Battle28C440Object3* unkbf8[36];
    u8 unkc88[0x22DC];
    s16 unk2f64;
};

struct Battle28C440Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

struct Battle28C440Object3
{
    u8 unk00[0x14];
    u16 unk14;
    u16 unk16;
};

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle28C440Object4* self, Battle28C440Object5* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->unk60;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->unk520;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Find an actor in a list.
 * @param list Actor list.
 * @param actor Actor.
 * @return Index, or -1 for an actor outside the list.
 */
static inline s32 find_actor(const Battle28C440Object2* list, const Battle28C440Object5* actor)
{
    Battle28C440Object5* const* entry = list->unk78;

    for (s32 i = 0; i < 0xB; i++)
    {
        if (*entry == actor)
        {
            return i;
        }

        entry++;
    }

    return -1;
}

/**
 * @brief Start a random special attack that reaches a target.
 * @param self Enemy.
 * @param target Opponent.
 * @return 1 if an attack started.
 */
s32 start_planned_special_attack(Battle28C440Object4* self, Battle28C440Object5* target)
{
    s32 fury_cost;
    s32 choices[36];
    s32 index = find_actor((Battle28C440Object2*)g_battle->app->characters, target);

    if (index < 0 || index > 0xB)
    {
        return 0;
    }

    if (func_0010CAA0(100) < self->unk2f64)
    {
        return 0;
    }

    float gap = get_gap(self, target);
    s32 count = 0;

    for (s32 i = 0xF; i <= 0x11; i++)
    {
        Battle28C440Object3* skill = self->unkbf8[i];

        if (skill == 0)
        {
            continue;
        }

        float min_distance = skill->unk14 * 8;
        float max_distance = skill->unk16 * 8;

        if (gap <= max_distance && !(gap < min_distance) && can_pay_attack_fury((Battle290590Object3*)self, i, 0, &fury_cost, 1.0f) != 0)
        {
            choices[count++] = i;
        }
    }

    if (count <= 0)
    {
        return 0;
    }

    u8 choice = choices[func_0010CAA0(count)];
    self->unkb88 = target;
    self->func_slot84(choice);
    battle_actor_set_state((Battle2A0720Object4*)self, 0xD);
    self->func_slot130();
    return 1;
}

struct Battle28C690Actors
{
    u8 unk00[0x78];
    Battle28C690Object11* unk78[11];
};

struct Battle28C690Object12
{
    u8 unk00[0x70];
    Battle28C690Actors* unk70;
};

struct Battle28C690Skill
{
    u8 unk00[0x14];
    u16 unk14;
    u16 unk16;
    u8 unk18[0x52];
    u8 unk6a;
};

struct Battle28C690Action
{
    u8 unk00;
    u8 unk01;
    u16 unk02;
};

struct Battle28C690Setting
{
    u8 unk00[0x6];
    Battle28C690Action unk06[6];
};

struct Battle28C690Entry
{
    u8 unk00[0x4];
    float unk04;
    u8 unk08[0xC];
};

struct Battle28C690Setup
{
    Battle28C690Entry entries[11];
};

struct Battle28C690Object
{
    u8 unk00[0x18];
    Battle28C690Object12* unk18;
};

class Battle28C690Object10
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84(u8 value0);

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual void func_slot120();

    virtual void func_slot124();

    virtual void func_slot128();

    virtual void func_slot12C();

    virtual void func_slot130();

    virtual void func_slot134();

    virtual void func_slot138();

    virtual void func_slot13C();

    virtual void func_slot140(s32 value0, void* object1);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x3B];
    s8 unk55f;
    u8 unk560[0x6];
    s8 unk566;
    u8 unk567[0x4C9];
    FieldVec4A unka30;
    u8 unka40[0x4C];
    u8 unka8c[0x18];
    float unkaa4;
    float unkaa8;
    float unkaac;
    u8 unkab0[0x4];
    float unkab4;
    float unkab8;
    float unkabc;
    s32 unkac0;
    u8 unkac4[0x2C];
    FieldVec4A unkaf0;
    FieldVec4A unkb00;
    u8 unkb10[0x78];
    Battle28C690Object11* unkb88;
    u8 unkb8c[0x6C];
    Battle28C690Skill* unkbf8[69];
    s32 unkd0c;
    u8 unkd10[0x8];
    Battle28C690Setting unkd18[16];
    u8 unkef8[0x28];
    Battle28C690Setup unkf20[36];
    u8 unk2e10[0xC];
    float unk2e1c[11];
    float unk2e48[36];
    float unk2ed8;
    u8 unk2edc[0x30];
    s32 unk2f0c;
    u8 unk2f10[0x9];
    u8 unk2f19[0x1];
    u8 unk2f1a;
    u8 unk2f1b[0x49];
    s16 unk2f64;
};

struct Battle28C690Object11
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle28C690Object10* self, Battle28C690Object11* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->unk60;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->unk520;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Point an actor at its destination.
 * @param self Actor.
 */
static inline void set_heading(Battle28C690Object10* self)
{
    FieldVec4A direction;
    vu0_difference_xyz(&direction, &self->unkaf0, &self->unkb00);
    self->unkaac = 0.0f;
    self->unkaa8 = func_00142148(direction.z, direction.x);
}

/**
 * @brief Point an actor at its destination and start its movement.
 * @param self Actor.
 */
static inline void start_moving(Battle28C690Object10* self)
{
    set_heading(self);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, (s32)1);
}

/**
 * @brief Slot of an actor in the scene's list.
 * @param actor Actor to look for.
 * @return Slot, or -1 when the actor is not listed.
 */
static inline s32 find_actor(Battle28C690Object11* actor)
{
    Battle28C690Object11** current = ((Battle28C690Object*)g_battle)->unk18->unk70->unk78;

    for (s32 i = 0; i < 11; current++, i++)
    {
        if (*current == actor)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Time until a skill connects, with the walk into its range.
 * @param self Attacker.
 * @param index Skill slot.
 * @param gap Distance to the target.
 * @return Time.
 */
static inline float skill_time(Battle28C690Object10* self, s32 index, float gap)
{
    Battle28C690Skill* skill = self->unkbf8[index];
    float high = skill->unk16 * 8;
    float time;

    if (high < gap)
    {
        time = self->unk2e48[index] + (gap - high) / self->unk2ed8;
    }
    else
    {
        float low = skill->unk14 * 8;

        if (!(low <= gap))
        {
            time = self->unk2e48[index] + (low - gap) / self->unk2ed8;
        }
        else
        {
            time = self->unk2e48[index];
        }
    }

    return time;
}

/**
 * @brief Whether a skill connects in time.
 * @param self Attacker.
 * @param index Skill slot.
 * @param used Part of the time already used, in percent.
 * @param gap Distance to the target.
 * @return Non-zero when it does.
 */
static inline bool is_fast_enough(Battle28C690Object10* self, s32 index, float used, float gap)
{
    return used + 90.0f * skill_time(self, index, gap) < 100.0f;
}

/**
 * @brief Start an attack that connects before the target can act, or walk up to the target first.
 * @param self Enemy.
 * @param attack_kind 0 for the light attacks, 1 for the heavy ones.
 * @param target Opponent.
 * @param target_fury Fury of the target.
 * @return 1 if something started.
 */
s32 start_fast_enemy_attack(Battle28C690Object10* self, s32 attack_kind, Battle28C690Object11* target, float target_fury)
{
    s32 slot = find_actor(target);

    if (slot < 0 || slot > 11)
    {
        return 0;
    }

    if (func_0010CAA0(100) < self->unk2f64)
    {
        return 0;
    }

    float gap = get_gap(self, target);
    s32 fury_cost;
    s32 candidates[39];

    if (self->unk2f0c >= 0)
    {
        Battle28C690Setting* behavior = &self->unkd18[self->unk2f0c];
        Battle28C690Action* choice = behavior->unk06;

        for (s32 i = 0; i < 6; i++, choice++)
        {
            u32 chance = choice->unk00;

            if (chance == 0)
            {
                continue;
            }

            if (choice->unk01 == 6)
            {
                Battle28C690Skill* skill = self->unkbf8[choice->unk02];

                if (skill != 0 && attack_kind == skill->unk6a && func_0010CAA0(0xFF) < chance)
                {
                    if (attack_kind == 1 || is_fast_enough(self, choice->unk02, target_fury, gap))
                    {
                        if (can_pay_attack_fury((Battle290590Object3*)self, choice->unk02, 0, &fury_cost, 1.0f) != 0)
                        {
                            self->func_slot140(choice->unk02, target);

                            return 1;
                        }
                    }
                }
            }
        }
    }

    s32 count = 0;

    Battle28C690Skill** skill = self->unkbf8;

    for (s32 i = 0; i < 15; skill++, i++)
    {
        if (*skill == 0)
        {
            continue;
        }

        if (attack_kind != (*skill)->unk6a)
        {
            continue;
        }

        if (attack_kind == 1 || is_fast_enough(self, i, target_fury, gap))
        {
            if (can_pay_attack_fury((Battle290590Object3*)self, i, 0, &fury_cost, 1.0f) != 0)
            {
                candidates[count++] = i;
            }
        }
    }

    if (count <= 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&self->unka30);
    self->unkb88 = target;
    self->unkabc = 8.0f + ee_abs(3.0f) * func_0010C8E0();

    s32 index = candidates[func_0010CAA0(count)];
    Battle28C690Skill* chosen = self->unkbf8[index];
    bool is_in_range;

    if (chosen->unk14 * 8 <= gap && !(chosen->unk16 * 8 < gap))
    {
        is_in_range = true;
    }
    else
    {
        is_in_range = false;
    }

    self->func_slot84(index);

    if (is_in_range)
    {
        battle_actor_set_state((Battle2A0720Object4*)self, (s32)5);
        self->func_slot128();
    }
    else
    {
        start_moving(self);
        self->unk55f = 5;
        self->unkd0c = 0;
    }

    return 1;
}

struct Battle28CC60Actors
{
    u8 unk00[0x78];
    Battle28CC60Object11* unk78[11];
};

struct Battle28CC60Object12
{
    u8 unk00[0x70];
    Battle28CC60Actors* unk70;
};

struct Battle28CC60Skill
{
    u8 unk00[0x14];
    u16 unk14;
    u16 unk16;
    u8 unk18[0x52];
    u8 unk6a;
};

struct Battle28CC60Action
{
    u8 unk00;
    u8 unk01;
    u16 unk02;
};

struct Battle28CC60Setting
{
    u8 unk00[0x6];
    Battle28CC60Action unk06[6];
};

struct Battle28CC60Entry
{
    u8 unk00[0x4];
    float unk04;
    u8 unk08[0xC];
};

struct Battle28CC60Setup
{
    Battle28CC60Entry entries[11];
};

struct Battle28CC60Object
{
    u8 unk00[0x18];
    Battle28CC60Object12* unk18;
};

class Battle28CC60Object10
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84(u8 value0);

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual void func_slot120();

    virtual void func_slot124();

    virtual void func_slot128();

    virtual void func_slot12C();

    virtual void func_slot130();

    virtual void func_slot134();

    virtual void func_slot138();

    virtual void func_slot13C();

    virtual void func_slot140(s32 value0, void* object1);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x3B];
    s8 unk55f;
    u8 unk560[0x6];
    s8 unk566;
    u8 unk567[0x4C9];
    FieldVec4A unka30;
    u8 unka40[0x4C];
    u8 unka8c[0x18];
    float unkaa4;
    float unkaa8;
    float unkaac;
    u8 unkab0[0x4];
    float unkab4;
    float unkab8;
    float unkabc;
    s32 unkac0;
    u8 unkac4[0x2C];
    FieldVec4A unkaf0;
    FieldVec4A unkb00;
    u8 unkb10[0x78];
    Battle28CC60Object11* unkb88;
    u8 unkb8c[0x6C];
    Battle28CC60Skill* unkbf8[69];
    s32 unkd0c;
    u8 unkd10[0x8];
    Battle28CC60Setting unkd18[16];
    u8 unkef8[0x28];
    Battle28CC60Setup unkf20[36];
    u8 unk2e10[0xC];
    float unk2e1c[11];
    float unk2e48[36];
    float unk2ed8;
    u8 unk2edc[0x30];
    s32 unk2f0c;
    u8 unk2f10[0x8];
    s8 unk2f18;
    u8 unk2f19[0x1];
    u8 unk2f1a;
    u8 unk2f1b[0x49];
    s16 unk2f64;
};

struct Battle28CC60Object11
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle28CC60Object10* self, Battle28CC60Object11* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->unk60;
    const FieldVec4A* position = &other->unk60;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->unk520;
    float own_radius = self->unk520;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Point an actor at its destination.
 * @param self Actor.
 */
static inline void set_heading(Battle28CC60Object10* self)
{
    FieldVec4A direction;
    vu0_difference_xyz(&direction, &self->unkaf0, &self->unkb00);
    self->unkaac = 0.0f;
    self->unkaa8 = func_00142148(direction.z, direction.x);
}

/**
 * @brief Point an actor at its destination and start its movement.
 * @param self Actor.
 */
static inline void start_moving(Battle28CC60Object10* self)
{
    set_heading(self);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, (s32)1);
}

/**
 * @brief Slot of an actor in the scene's list.
 * @param actor Actor to look for.
 * @return Slot, or -1 when the actor is not listed.
 */
static inline s32 find_actor(Battle28CC60Object11* actor)
{
    Battle28CC60Object11** current = ((Battle28CC60Object*)g_battle)->unk18->unk70->unk78;

    for (s32 i = 0; i < 11; current++, i++)
    {
        if (*current == actor)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Time until a skill connects, with the walk into its range.
 * @param self Attacker.
 * @param index Skill slot.
 * @param gap Distance to the target.
 * @return Time.
 */
static inline float skill_time(Battle28CC60Object10* self, s32 index, float gap)
{
    Battle28CC60Skill* skill = self->unkbf8[index];
    float high = skill->unk16 * 8;
    float time;

    if (high < gap)
    {
        time = self->unk2e48[index] + (gap - high) / self->unk2ed8;
    }
    else
    {
        float low = skill->unk14 * 8;

        if (!(low <= gap))
        {
            time = self->unk2e48[index] + (low - gap) / self->unk2ed8;
        }
        else
        {
            time = self->unk2e48[index];
        }
    }

    return time;
}

/**
 * @brief Whether a skill connects before the target can answer.
 * @param self Attacker.
 * @param index Skill slot.
 * @param slot Slot of the target.
 * @param gap Distance to the target.
 * @return Non-zero when it does.
 */
static inline bool is_fast_enough(Battle28CC60Object10* self, s32 index, s32 slot, float gap)
{
    return self->unk2e1c[slot] + skill_time(self, index, gap) < self->unkf20[self->unk2f1a].entries[slot].unk04;
}

/**
 * @brief Start a spell or attack on a target, or walk up to the target first.
 *
 * The choices of the active behavior come first, then a random attack.
 *
 * @param self Enemy.
 * @param attack_kind 0 for the light attacks, 1 for the heavy ones.
 * @param target Opponent.
 * @param must_be_fast Nonzero if it has to connect before the attack of the target.
 * @return 1 if something started.
 */
s32 start_planned_enemy_attack(Battle28CC60Object10* self, s32 attack_kind, Battle28CC60Object11* target, s32 must_be_fast)
{
    s32 slot = find_actor(target);

    if (slot < 0 || slot > 11)
    {
        return 0;
    }

    if (func_0010CAA0(100) < self->unk2f64)
    {
        return 0;
    }

    float gap = get_gap(self, target);
    s32 fury_cost;
    s32 candidates[39];

    if (self->unk2f0c >= 0)
    {
        Battle28CC60Setting* behavior = &self->unkd18[self->unk2f0c];
        Battle28CC60Action* choice = behavior->unk06;

        for (s32 i = 0; i < 6; i++, choice++)
        {
            u32 chance = choice->unk00;

            if (chance == 0)
            {
                continue;
            }

            if (choice->unk01 == 2)
            {
                self->unk2f18 = 1;

                if (plan_enemy_attack_spell((Battle28AC40Object2*)self, target) != 0)
                {
                    return 1;
                }
            }

            if (choice->unk01 == 6)
            {
                Battle28CC60Skill* skill = self->unkbf8[choice->unk02];

                if (skill != 0 && attack_kind == skill->unk6a && func_0010CAA0(0xFF) < chance)
                {
                    if (must_be_fast == 0 || is_fast_enough(self, choice->unk02, slot, gap) || func_0010CAA0(100) < 30)
                    {
                        if (can_pay_attack_fury((Battle290590Object3*)self, choice->unk02, 0, &fury_cost, 1.0f) != 0)
                        {
                            self->func_slot140(choice->unk02, target);

                            return 1;
                        }
                    }
                }
            }
        }
    }

    s32 count = 0;

    Battle28CC60Skill** skill = self->unkbf8;

    for (s32 i = 0; i < 15; skill++, i++)
    {
        if (*skill == 0)
        {
            continue;
        }

        if (attack_kind != (*skill)->unk6a)
        {
            continue;
        }

        if (must_be_fast == 0 || is_fast_enough(self, i, slot, gap))
        {
            if (can_pay_attack_fury((Battle290590Object3*)self, i, 0, &fury_cost, 1.0f) != 0)
            {
                candidates[count++] = i;
            }
        }
    }

    if (count <= 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&self->unka30);
    self->unkb88 = target;
    self->unkabc = 8.0f + ee_abs(3.0f) * func_0010C8E0();

    s32 index = candidates[func_0010CAA0(count)];
    Battle28CC60Skill* chosen = self->unkbf8[index];
    bool is_in_range;

    if (chosen->unk14 * 8 <= gap && !(chosen->unk16 * 8 < gap))
    {
        is_in_range = true;
    }
    else
    {
        is_in_range = false;
    }

    self->func_slot84(index);

    if (is_in_range)
    {
        battle_actor_set_state((Battle2A0720Object4*)self, (s32)5);
        self->func_slot128();
    }
    else
    {
        start_moving(self);
        self->unk55f = 5;
        self->unkd0c = 0;
    }

    return 1;
}

struct Battle28D2C0Entry
{
    u8 unk00[0x10];
    u8 unk10;
    u8 unk11[0x3];
};

struct Battle28D2C0Setup
{
    Battle28D2C0Entry entries[11];
};

struct Battle28D2C0Actors
{
    u8 unk00[0x78];
    Battle28D2C0Object2* unk78[11];
};

struct Battle28D2C0Range
{
    float unk00;
    float unk04;
};

extern Battle28D2C0Range D_3DCEC0[];

class Battle28D2C0Object10
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20();

    virtual void func_slot24();

    virtual void func_slot28();

    virtual void func_slot2C();

    virtual void func_slot30();

    virtual void func_slot34();

    virtual void func_slot38();

    virtual void func_slot3C();

    virtual void func_slot40();

    virtual void func_slot44();

    virtual void func_slot48();

    virtual void func_slot4C();

    virtual void func_slot50();

    virtual void func_slot54();

    virtual void func_slot58();

    virtual void func_slot5C();

    virtual void func_slot60();

    virtual void func_slot64();

    virtual void func_slot68();

    virtual void func_slot6C();

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78();

    virtual void func_slot7C();

    virtual void func_slot80();

    virtual void func_slot84();

    virtual void func_slot88();

    virtual void func_slot8C();

    virtual void func_slot90();

    virtual void func_slot94();

    virtual void func_slot98();

    virtual void func_slot9C();

    virtual void func_slotA0();

    virtual void func_slotA4();

    virtual void func_slotA8();

    virtual void func_slotAC();

    virtual void func_slotB0();

    virtual void func_slotB4();

    virtual void func_slotB8();

    virtual void func_slotBC();

    virtual void func_slotC0();

    virtual void func_slotC4();

    virtual void func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    virtual void func_slotD4();

    virtual void func_slotD8();

    virtual void func_slotDC();

    virtual void func_slotE0();

    virtual void func_slotE4();

    virtual void func_slotE8();

    virtual void func_slotEC();

    virtual void func_slotF0();

    virtual void func_slotF4();

    virtual void func_slotF8();

    virtual void func_slotFC();

    virtual void func_slot100();

    virtual void func_slot104();

    virtual void func_slot108();

    virtual void func_slot10C();

    virtual void func_slot110();

    virtual void func_slot114();

    virtual void func_slot118();

    virtual void func_slot11C();

    virtual void func_slot120();

    virtual void func_slot124();

    virtual void func_slot128();

    virtual void func_slot12C();

    virtual void func_slot130();

    virtual void func_slot134();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x87];
    s8 unkf7;
    u8 unkf8[0x428];
    float unk520;
    u8 unk524[0x3A];
    u8 unk55e;
    s8 unk55f;
    u8 unk560[0x3];
    s8 unk563;
    u8 unk564[0x2];
    s8 unk566;
    u8 unk567[0x4C9];
    FieldVec4A unka30;
    u8 unka40[0x64];
    float unkaa4;
    float unkaa8;
    float unkaac;
    u8 unkab0[0x4];
    float unkab4;
    float unkab8;
    u8 unkabc[0x4];
    s32 unkac0;
    u8 unkac4[0x2C];
    FieldVec4A unkaf0;
    FieldVec4A unkb00;
    u8 unkb10[0x78];
    Battle28D2C0Object2* unkb88;
    u8 unkb8c[0x180];
    s32 unkd0c;
    u8 unkd10[0x210];
    Battle28D2C0Setup unkf20[37];
    u8 unk2eec[0x20];
    s32 unk2f0c;
    u8 unk2f10;
    u8 unk2f11[0x1];
    u8 unk2f12;
    u8 unk2f13[0x1];
    u8 unk2f14;
    u8 unk2f15;
    u8 unk2f16[0x3];
    u8 unk2f19;
    u8 unk2f1a;
    u8 unk2f1b[0x1];
    Battle28D2C0Object2* unk2f1c;
    u8 unk2f20;
    u8 unk2f21;
    u8 unk2f22[0x2];
    Battle28D2C0Object2* unk2f24;
    u8 unk2f28[0x38];
    s32 unk2f60;
    u8 unk2f64[0x1C];
    s16 unk2f80;
};

struct Battle28D2C0Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x660];
    Battle28D2C0Object15* unkb84;
};

struct Battle28D2C0Object15
{
    u8 unk00[0x30];
    float unk30;
};

/**
 * @brief Slot of an actor in the scene's list.
 * @param actors Actors of the scene.
 * @param actor Actor to look for.
 * @return Slot, or -1 when the actor is not listed.
 */
static inline s32 find_actor(Battle28D2C0Actors* actors, Battle28D2C0Object2* actor)
{
    Battle28D2C0Object2** current = actors->unk78;

    for (s32 i = 0; i < 11; current++, i++)
    {
        if (*current == actor)
        {
            return i;
        }
    }

    return -1;
}

/**
 * @brief Difference of two vectors.
 * @param vector Vector to subtract from.
 * @param other Vector to subtract.
 * @return Difference in x, y and z; w keeps the first vector's value.
 */
static inline FieldVec4A make_delta(const FieldVec4A* vector, const FieldVec4A* other)
{
    FieldVec4A result = *vector;
    float x = result.x;

    result.x = x - other->x;
    result.y -= other->y;
    result.z -= other->z;

    return result;
}

/**
 * @brief Turn the actor along its last move.
 * @param self Actor to turn.
 */
static inline void set_heading(Battle28D2C0Object10* self, FieldVec4A* from, FieldVec4A* to)
{
    FieldVec4A heading;

    vu0_difference_xyz(&heading, from, to);
    self->unkaac = 0.0f;
    self->unkaa8 = func_00142148(heading.z, heading.x);
}

/**
 * @brief Face the way of the last move.
 * @param self Actor to turn.
 */
static inline void face_move(Battle28D2C0Object10* self)
{
    set_heading(self, &self->unkaf0, &self->unkb00);
}

/**
 * @brief Limit a dodge level to 12.
 * @param level Level.
 * @return Limited level.
 */
static inline s32 clamp_level(s32 level)
{
    return ee_movz(level, 12, level < 12);
}

/**
 * @brief Return the distance of a dodge for a radius.
 * @param level Dodge level.
 * @param radius Radius of the opponent.
 * @return Distance.
 */
static inline float scaled_range(s32 level, float radius)
{
    return D_3DCEC0[level].unk00 * radius;
}

/**
 * @brief Return the distance of a dodge from a target.
 * @param level Dodge level.
 * @param target Opponent.
 * @return Distance.
 */
static inline float scaled_range2(s32 level, Battle28D2C0Object2* target)
{
    const Battle28D2C0Range* range = &D_3DCEC0[level];

    return range->unk00 * target->unk520;
}

/**
 * @brief Multiply a radius by a factor.
 * @param scale Factor.
 * @param radius Radius.
 * @return Product.
 */
static inline float scaled(float scale, float radius)
{
    return scale * radius;
}

/**
 * @brief Multiply the radius of a target by the factor of a range.
 * @param range Range entry.
 * @param target Opponent.
 * @return Distance.
 */
static inline float scaled3(const Battle28D2C0Range* range, Battle28D2C0Object2* target)
{
    return range->unk00 * target->unk520;
}

/**
 * @brief Multiply a radius by a factor, both read from memory.
 * @param range Factor.
 * @param radius Radius.
 * @return Product.
 */
static inline float scaled4(const float* range, const float* radius)
{
    return *range * *radius;
}

/**
 * @brief Multiply the radius of a target by the factor of a dodge level.
 * @param level Dodge level.
 * @param target Opponent.
 * @return Distance.
 */
static inline float scaled5(s32 level, Battle28D2C0Object2* target)
{
    float range = D_3DCEC0[level].unk00;
    return range * target->unk520;
}

/**
 * @brief Start what an enemy has planned.
 *
 * In a tutorial battle it only follows the behavior table.
 *
 * @param self Enemy.
 * @return 1 if there was a plan to handle.
 */
s32 start_enemy_plan(Battle28D2C0Object10* self)
{
    if (self->unk2f19 == 0)
    {
        return 0;
    }

    if (g_battle->status->tutorial_id > 0)
    {
        self->func_slot134();

        return 0;
    }

    s32 is_running = self->unk2f12;
    s32 state = self->unk55e;

    if (is_running != 0)
    {
        self->unk2f19 = 0;

        return 0;
    }

    if (self->unk2f19 != 12)
    {
        if (self->unk2f1c == 0)
        {
            return 0;
        }

        if (state == 1 && self->unk2f10 == 0 && is_running == 0)
        {
            self->unk55f = 0;
            self->func_slot28();

            return 1;
        }
    }

    if (state != 0)
    {
        return 0;
    }

    Battle28D2C0Actors* actors = (Battle28D2C0Actors*)g_battle->app->characters;
    s32 slot = 0;
    Battle28D2C0Object2* target = self->unk2f1c;

    if (target != 0)
    {
        slot = find_actor(actors, target);

        if (slot >= 11 || slot < 0)
        {
            return 0;
        }
    }

    Battle28D2C0Entry* entry = &self->unkf20[self->unk2f1a].entries[slot];
    bool started = false;

    if (self->unk2f19 != 1 && self->unk2f19 != 2 && self->unk2f19 != 3)
    {
        self->unk2f0c = find_active_behavior((Battle27EF40Object2*)self);
    }

    switch (self->unk2f19)
    {
    case 1:
        started = true;
        break;

    case 2:
    case 3:
        if (self->unk2f14 == 0)
        {
            s32 dodge_level = entry->unk10;

            if (self->unk2f15 != 0)
            {
                dodge_level++;
            }

            dodge_level = ee_movz(dodge_level, 12, dodge_level < 12);

            u8 order[3];
            float height;
            FieldVec4A offset;
            FieldVec4A position;
            FieldVec4A direction;
            FieldVec4A start;
            float distance = range_distance(self->unk2f1c->unk520, D_3DCEC0[dodge_level].unk00);
            const FieldVec4A* origin = &self->unk60;

            offset = make_delta(origin, &self->unk2f1c->unk60);
            start = offset;
            func_004CF5E0(&offset);
            offset.x *= distance;
            offset.z *= distance;

            direction = offset;

            self->unk2f14 = 1;

            if (!(D_3DCEC0[dodge_level].unk04 <= 0.5f) || self->unk2f15 != 0)
            {
                if (func_0010CAA0(100) < 50)
                {
                    order[0] = 0;
                    order[1] = 1;
                    order[2] = 2;
                }
                else
                {
                    order[1] = 0;
                    order[0] = 1;
                    order[2] = 2;
                }
            }
            else
            {
                order[2] = 1;
                order[1] = 0;
                order[0] = 2;
            }

            bool is_moving_away = false;

            for (s32 i = 0; i < 3; i++)
            {
                switch (order[i])
                {
                case 0:
                    is_moving_away = false;
                    offset.x = -direction.z;
                    offset.z = direction.x;
                    offset.y = direction.y;
                    break;

                case 1:
                    is_moving_away = false;
                    offset.x = direction.z;
                    offset.z = direction.x;
                    offset.y = direction.y;
                    break;

                case 2:
                    is_moving_away = true;
                    offset = direction;
                    break;
                }

                self->unkb88 = 0;
                position.x = origin->x + offset.x;
                position.y = origin->y;
                position.z = origin->z + offset.z;
                position.w = 1.0f;

                BattleState* battle = g_battle;
                BattleStageHolder* stage = battle->app->stage_holder;

                if (stage != 0)
                {
                    void* ground = stage->stage;

                    if (ground != 0 && battle_sample_ground_height((BattleStage*)ground, &position, (Battle265660Object3*)&height))
                    {
                        position.y = height;
                    }
                }

                self->unka30 = position;

                if (find_reachable_place((BattleActor*)self, &position, 1))
                {
                    break;
                }
            }

            if (find_reachable_place((BattleActor*)self, &position, 1))
            {
                if (is_moving_away)
                {
                    self->unk2f15 = 0;
                }

                face_move(self);
                self->unkab4 = self->unkab8;
                self->unkac0 = 0;
                self->unkaa4 = self->unk520 - 4.0f;
                self->unk566 = 0;
                battle_actor_set_state((Battle2A0720Object4*)self, (u8)1);
                self->unk55f = 0;
                self->unk2f10 = 1;
                started = true;
                self->unkd0c = 0;
            }
        }

        break;

    case 7:
        if (start_planned_enemy_attack((Battle28CC60Object10*)self, 0, (Battle28CC60Object11*)self->unk2f1c, 0) != 0)
        {
            started = true;
        }

        break;

    case 4:
    case 5:
        if (start_planned_enemy_attack((Battle28CC60Object10*)self, 0, (Battle28CC60Object11*)self->unk2f1c, 1) != 0)
        {
            started = true;
        }
        else if (start_planned_enemy_attack((Battle28CC60Object10*)self, 0, (Battle28CC60Object11*)self->unk2f1c, 0) != 0)
        {
            started = true;
        }

        break;

    case 6:
        if (func_0010CAA0(100) >= self->unk2f80)
        {
            if (start_planned_enemy_attack((Battle28CC60Object10*)self, 0, (Battle28CC60Object11*)self->unk2f1c, 0) == 0)
            {
                if (start_planned_enemy_attack((Battle28CC60Object10*)self, 1, (Battle28CC60Object11*)self->unk2f1c, 0) != 0)
                {
                    started = true;
                }
            }
            else
            {
                started = true;
            }
        }
        else if (start_planned_enemy_attack((Battle28CC60Object10*)self, 1, (Battle28CC60Object11*)self->unk2f1c, 0) == 0)
        {
            if (start_planned_enemy_attack((Battle28CC60Object10*)self, 0, (Battle28CC60Object11*)self->unk2f1c, 0) != 0)
            {
                started = true;
            }
        }
        else
        {
            started = true;
        }

        break;

    case 8:
        if (start_planned_enemy_attack((Battle28CC60Object10*)self, 1, (Battle28CC60Object11*)self->unk2f1c, 0) != 0)
        {
            started = true;
        }

        break;

    case 9:
        if (start_fast_enemy_attack((Battle28C690Object10*)self, 0, (Battle28C690Object11*)self->unk2f1c, 0.0625f * self->unk2f1c->unkb84->unk30) != 0)
        {
            started = true;
        }

        break;

    case 10:
    {
        float target_fury = 0.0625f * self->unk2f1c->unkb84->unk30;

        if (start_planned_special_attack((Battle28C440Object4*)self, (Battle28C440Object5*)self->unk2f1c) != 0)
        {
            started = true;
        }
        else if (start_fast_enemy_attack((Battle28C690Object10*)self, 0, (Battle28C690Object11*)self->unk2f1c, target_fury) != 0)
        {
            started = true;
        }

        break;
    }

    case 11:
        if (self->unkf7 >= 0 ? true : false)
        {
            clear_vector((LibVector4*)&self->unka30);
            self->unkb88 = self->unk2f1c;
            self->unk563 = self->unk2f60;
            D_1B6488 = 4.0f;
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)11);
            started = true;
        }

        break;

    case 12:
        self->func_slot134();
        break;
    }

    if (started)
    {
        self->unk2f12 = 1;
        self->unk2f20 = self->unk2f19;
        self->unk2f21 = self->unk2f1a;
        self->unk2f24 = self->unk2f1c;
    }

    return 1;
}

struct Battle28DAA0ActionEntry
{
    float range;
    float hit_time;
    s32 priority;
    u8 unk0c[0x5];
    u8 heavy_dodge_bonus;
    u8 light_dodge_bonus;
    u8 unk13;
};

struct Battle28DAA0Action
{
    Battle28DAA0ActionEntry entries[11];
};

struct Battle28DAA0Actor
{
    u8 unk00[0x60];
    FieldVec4A position;
    u8 unk70[0x30];
    FieldVec4A velocity;
    u8 unkb0[0x470];
    float radius;
    u8 unk524[0x1D];
    BattleFlagBits unk541;
    u8 unk542[0x3];
    BattleFlagBits unk545;
    u8 unk546[0x18];
    u8 state;
    u8 unk55f[0x2];
    u8 action;
    u8 unk562[0xA];
    u8 unk56c;
    u8 unk56d;
    u8 unk56e[0x5E];
    s32 statuses;
    u8 unk5d0[0x5B4];
    LibCharacterRecord* record;
    Battle28DAA0Actor* target;
    u8 unkb8c[0x6C];
    Battle2884C0Skill* skills[69];
    u8 unkd0c[0x214];
    Battle28DAA0Action threats[36];
    u8 seen_states[12];
    float state_times[11];
    u8 unk2e48[0x90];
    float speed;
    float time;
    float still_times[12];
    u8 moving;
    u8 speed_known;
    u8 acting;
    u8 initialized;
    u8 evading;
    u8 follow_up;
    u8 following_up;
    u8 waits;
    u8 unk2f18;
    u8 plan;
    u8 plan_action;
    u8 unk2f1b;
    Battle28DAA0Actor* plan_target;
    u8 unk2f20[0x10];
    FieldVec4A last_position;
    float cooldowns[5];
    float unk2f54;
    float idle_time;
    s32 unk2f5c;
    u8 unk2f60[0x6];
    s16 heavy_dodge_chance;
    s16 light_dodge_chance;
    s16 guard_skill_chance;
    s16 approach_chance;
    s16 follow_up_chance;
    s16 second_follow_up_chance;
    s16 attack_chance;
    s16 wait_chance;
    u8 unk2f76[0x2];
    float sight_range;
    s16 heavy_attack_chance;
    s16 forced_heavy_chance;
    s16 heavy_share;
};

struct Battle28DAA0Actors
{
    u8 unk00[0x78];
    Battle28DAA0Actor* unk78[11];
};

struct Battle28DAA0Scene
{
    u8 unk00[0x70];
    Battle28DAA0Actors* unk70;
};

struct Battle28DAA0Battle
{
    u8 unk00[0x18];
    Battle28DAA0Scene* unk18;
};

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle28DAA0Actor* self, Battle28DAA0Actor* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->position;
    const FieldVec4A* position = &other->position;
    offset.x -= position->x;
    offset.y = 0.0f;
    offset.z -= position->z;
    float radius = other->radius;
    float own_radius = self->radius;
    return vector_length(&offset) - radius - own_radius;
}

/**
 * @brief Set an actor's restart flag.
 * @param actor Actor.
 * @param restarted New value.
 * @return Previous value.
 */
static inline u8 set_restarted(Battle28DAA0Actor* actor, u8 restarted)
{
    u8 previous = actor->unk545.ignores_gravity;
    actor->unk545.ignores_gravity = restarted;
    return previous;
}

/**
 * @brief Get a skill of an actor.
 * @param actor Actor.
 * @param index Skill slot.
 * @return Skill, or null when the slot is empty.
 */
static inline Battle2884C0Skill* get_skill(Battle28DAA0Actor* actor, s32 index)
{
    Battle2884C0Skill** skills = actor->skills;
    return skills[index];
}

/**
 * @brief Whether an actor has one of the three guard skills.
 * @param self Actor.
 * @return Whether it has.
 */
static inline bool has_guard_skill(Battle28DAA0Actor* self)
{
    if (self->skills[15] != 0)
    {
        return true;
    }

    if (self->skills[16] != 0)
    {
        return true;
    }

    if (self->skills[17] != 0)
    {
        return true;
    }

    return false;
}

/**
 * @brief Get the reaction an actor has prepared.
 * @param self Actor.
 * @return Reaction, 0 for none.
 */
static inline s32 get_reaction(const Battle28DAA0Actor* self)
{
    return self->follow_up;
}

/**
 * @brief Plan what an actor does next.
 * @param self Actor.
 * @param kind BATTLE_PLAN_ value.
 * @param action Action it reacts to.
 * @param target Target.
 */
static inline void set_plan(Battle28DAA0Actor* self, s32 kind, s32 action, Battle28DAA0Actor* target)
{
    self->plan = kind;
    self->plan_action = action;
    self->plan_target = target;
}

/**
 * @brief Plan what an actor does next and end its pause if it stands still.
 * @param self Actor.
 * @param kind BATTLE_PLAN_ value.
 * @param target Target.
 */
static inline void start_plan(Battle28DAA0Actor* self, s32 kind, Battle28DAA0Actor* target)
{
    set_plan(self, kind, 0, target);

    if (self->state == 0)
    {
        self->acting = 0;
    }
}

/**
 * @brief Decide what an enemy does next.
 *
 * Follows the attacks of the other side and plans a guard, a dodge or a counterattack for the most important one that can still
 * hit. Without such an attack it plans an attack or an approach.
 * @param self Character.
 */
void plan_enemy_action(Battle28DAA0Actor* self)
{
    if (D_1B6690 == 0.0f)
    {
        return;
    }

    if (self->initialized == 0)
    {
        reset_enemy_plan((Battle28F080Object2*)self);
        self->light_dodge_chance = 25;
        self->guard_skill_chance = 50;
        self->attack_chance = 10;
        self->forced_heavy_chance = 0;
        self->heavy_attack_chance = 70;
        self->heavy_share = 50;
        self->heavy_dodge_chance = 50;
        self->approach_chance = 100;
        self->sight_range = 2000.0f;
        self->follow_up_chance = 80;
        self->second_follow_up_chance = 30;
        self->wait_chance = 30;
        self->initialized = 1;
    }

    s32 side = 0;
    BattleState* battle = g_battle;
    Battle28DAA0Actors* actors = (Battle28DAA0Actors*)battle->app->characters;
    float fury = character_fury(self->record);
    s32 attackers = 0;
    self->plan = BATTLE_PLAN_NONE;
    self->plan_target = 0;
    self->time += D_1B6690;
    self->unk2f54 += D_1B6690;
    s32 priority = 0;

    if (!(D_1B6488 <= 0.0f))
    {
        D_1B6488 -= D_1B6690;
        D_1B6488 = ee_max(D_1B6488, 0.0f);
    }

    if (self->speed_known == 0 && self->state == 1)
    {
        const FieldVec4A* position = &self->position;
        float distance = vector_distance(&self->last_position, position);

        if (!(distance <= 2.0f))
        {
            self->speed = distance / D_1B6690;
            self->speed_known = 1;
        }
    }

    for (s32 i = 0; i < 5; i++)
    {
        if (!(self->cooldowns[i] <= 0.0f))
        {
            self->cooldowns[i] -= D_1B6690;
            self->cooldowns[i] = ee_max(self->cooldowns[i], 0.0f);
        }
    }

    self->last_position = self->position;

    if (self->state == 0)
    {
        self->idle_time += D_1B6690;

        if (self->acting != 0 && ((self->evading != 0 && !(self->idle_time <= 10.0f)) || (self->evading == 0 && !(self->idle_time <= 0.2f))))
        {
            self->acting = 0;
        }
    }
    else
    {
        self->idle_time = 0.0f;
    }

    Battle28DAA0Actor* nearest = 0;
    float nearest_gap = 1e30f;

    for (s32 i = 0; i < 11; i++)
    {
        Battle28DAA0Actor* enemy = actors->unk78[i];

        if (enemy == 0 || battle_get_side((BattleActor*)enemy, 0) != side || battle_actor_is_down((BattleActor*)enemy) ||
            is_out_of_battle((const BattleObjectB84*)enemy))
        {
            continue;
        }

        s32 state = enemy->state;
        float gap = get_gap(self, enemy);

        if (state != self->seen_states[i] || set_restarted(enemy, false))
        {
            self->seen_states[i] = state;

            if (state == 0)
            {
                self->evading = 0;
                self->acting = 0;
            }

            if (state == 0 || state == 1)
            {
                self->still_times[i] = 0.0f;
            }

            self->state_times[i] = 0.0f;
        }
        else
        {
            self->state_times[i] += D_1B6690;
        }

        if (enemy->target == self && !(nearest_gap <= gap) && gap < 1000.0f)
        {
            nearest_gap = gap;
            nearest = enemy;
        }

        if ((state == 5 || state == 0xC || state == 0xD || state == 0xA) && enemy->target == self)
        {
            s32 action = enemy->action;

            if (action < 0 || action >= 36)
            {
                continue;
            }

            attackers++;
            Battle2884C0Skill* skill = get_skill(enemy, action);
            u8 kind = 0;

            if (skill != 0)
            {
                kind = skill->is_heavy;
            }

            if (self->acting != 0)
            {
                if (self->state == 0 && self->follow_up != 0 && self->evading != 0 && self->moving == 0)
                {
                    if ((self->follow_up & 0xFF) == 1)
                    {
                        self->plan = BATTLE_PLAN_LIGHT_ATTACK;
                    }

                    if (self->follow_up == 2)
                    {
                        self->plan = BATTLE_PLAN_HEAVY_ATTACK;
                    }

                    if (self->follow_up == 3)
                    {
                        self->plan = BATTLE_PLAN_APPROACH;
                    }

                    self->plan_action = action;
                    self->plan_target = enemy;
                    self->follow_up = 0;
                    self->following_up = 1;
                    self->acting = 0;
                }

                continue;
            }

            if (gap < self->threats[action].entries[i].range)
            {
                float remaining = self->threats[action].entries[i].hit_time - self->state_times[i];

                if (kind == 0)
                {
                    if ((!(fury + 66.0f * remaining < 100.0f) || !(fury < 100.0f)) && self->unk541.slows_in_air != 0)
                    {
                        if (priority < self->threats[action].entries[i].priority)
                        {
                            priority = self->threats[action].entries[i].priority;
                            set_plan(self, BATTLE_PLAN_GUARD, action, enemy);
                        }
                    }
                    else if (priority == 0 && self->plan == BATTLE_PLAN_NONE)
                    {
                        // TODO: the clamped chance isn't used, looks like an original bug.
                        s32 chance = limit_chance(self->light_dodge_chance + self->threats[action].entries[i].light_dodge_bonus - 50);

                        if (func_0010CAA0(100) < self->light_dodge_chance && self->state_times[i] < self->threats[action].entries[i].hit_time - 0.4f)
                        {
                            priority = self->threats[action].entries[i].priority;
                            set_plan(self, BATTLE_PLAN_DODGE_LIGHT, action, enemy);
                        }
                        else if (has_guard_skill(self) && is_behind_in_reach((Battle28BBD0Object2*)self, (BattleActor*)enemy) &&
                                 func_0010CAA0(100) < self->guard_skill_chance)
                        {
                            priority = self->threats[action].entries[i].priority;
                            set_plan(self, BATTLE_PLAN_GUARD_SKILL, action, enemy);
                        }
                        else
                        {
                            priority = self->threats[action].entries[i].priority;
                            set_plan(self, BATTLE_PLAN_PUNISH_LIGHT, action, enemy);
                        }
                    }
                }
                else
                {
                    s32 chance = limit_chance(self->heavy_dodge_chance + self->threats[action].entries[i].heavy_dodge_bonus - 50);

                    if (func_0010CAA0(100) < chance && self->state_times[i] < self->threats[action].entries[i].hit_time - 0.4f)
                    {
                        if (priority < self->threats[action].entries[i].priority)
                        {
                            priority = self->threats[action].entries[i].priority;
                            set_plan(self, BATTLE_PLAN_DODGE_HEAVY, action, enemy);

                            if (func_0010CAA0(100) < self->follow_up_chance)
                            {
                                self->follow_up = 1;
                            }
                            else if (func_0010CAA0(100) < self->second_follow_up_chance)
                            {
                                self->follow_up = 2;
                            }
                        }
                    }
                    else if (priority < self->threats[action].entries[i].priority)
                    {
                        priority = self->threats[action].entries[i].priority;
                        set_plan(self, BATTLE_PLAN_PUNISH_HEAVY, action, enemy);
                    }
                }
            }
        }
        else if (gap <= self->sight_range && priority == 0 && self->plan == BATTLE_PLAN_NONE)
        {
            if (state == 6)
            {
                if (enemy->unk56c == 2)
                {
                    if (!(vector_length(&enemy->velocity) <= 5.0f))
                    {
                        set_plan(self, BATTLE_PLAN_ATTACK, 0, enemy);
                    }
                }
                else if (self->unk56d == 0)
                {
                    set_plan(self, BATTLE_PLAN_ATTACK, 0, enemy);
                }
            }
            else if (state == 7)
            {
                if (!(vector_length(&enemy->velocity) <= 3.0f))
                {
                    set_plan(self, BATTLE_PLAN_LIGHT_ATTACK, 0, enemy);
                }
            }
            else if (state == 9 || state == 0xB)
            {
                set_plan(self, BATTLE_PLAN_HEAVY_ATTACK, 0, enemy);
            }
            else if (enemy->statuses & 0x1F)
            {
                set_plan(self, BATTLE_PLAN_ATTACK, 0, enemy);
            }

            if (state == 0 && self->cooldowns[0] == 0.0f)
            {
                self->cooldowns[0] = 0.1f;

                if (func_0010CAA0(100) < self->approach_chance)
                {
                    set_plan(self, BATTLE_PLAN_APPROACH, 0, enemy);
                }
            }
        }
    }

    if (nearest != 0 && self->unk2f5c > 5 && character_fury(self->record) < 90.0f)
    {
        if (has_guard_skill(self) && is_behind_in_reach((Battle28BBD0Object2*)self, (BattleActor*)nearest))
        {
            start_plan(self, BATTLE_PLAN_GUARD_SKILL, nearest);
        }
        else
        {
            start_plan(self, BATTLE_PLAN_LIGHT_ATTACK, nearest);
        }
    }

    if (priority == 0 && plan_enemy_healing_spell((Battle28B4F0Object3*)self) != 0)
    {
        priority = 1;
    }

    if (priority == 0 && plan_enemy_support_spell((Battle28AE20Object2*)self) != 0)
    {
        priority = 1;
    }

    if (priority == 0)
    {
        float own_fury = character_fury(self->record);

        if (own_fury < 10.0f || (own_fury < 20.0f && self->plan == BATTLE_PLAN_NONE))
        {
            if (nearest != 0)
            {
                set_plan(self, BATTLE_PLAN_DODGE_LIGHT, 0, nearest);
            }
            else
            {
                set_plan(self, BATTLE_PLAN_NONE, 0, 0);
            }
        }
    }

    if (priority == 0 && self->plan == BATTLE_PLAN_NONE && self->cooldowns[1] == 0.0f)
    {
        self->cooldowns[1] = 0.1f;

        if (func_0010CAA0(100) < self->attack_chance && !(character_fury(self->record) <= 40.0f))
        {
            Battle28DAA0Actor* target = 0;
            float target_gap = 1e30f;

            for (s32 i = 0; i < 11; i++)
            {
                Battle28DAA0Actor* enemy = actors->unk78[i];
                float gap = get_gap(self, enemy);

                if (enemy == 0 || battle_get_side((BattleActor*)enemy, self) != side || battle_actor_is_down((BattleActor*)enemy) ||
                    is_out_of_battle((const BattleObjectB84*)enemy))
                {
                    continue;
                }

                s32 state = enemy->state;

                if (((state == 5 || state == 0xC || state == 0xD || state == 0xA) && enemy->target != self) || state == 0 || state == 7 || state == 6 ||
                    state == 0xB || state == 0x10 || state == 9 || enemy->statuses & 0x1F)
                {
                    if (gap < target_gap)
                    {
                        target_gap = gap;
                        target = enemy;
                    }
                }
            }

            if (target != 0)
            {
                if (func_0010CAA0(100) < 50 && plan_enemy_attack_spell((Battle28AC40Object2*)self, target) != 0)
                {
                    priority = 1;
                }

                if (priority == 0)
                {
                    if (has_guard_skill(self) && is_behind_in_reach((Battle28BBD0Object2*)self, (BattleActor*)target) && func_0010CAA0(100) < 50 &&
                        character_fury(target->record) < 95.0f)
                    {
                        start_plan(self, BATTLE_PLAN_GUARD_SKILL, target);
                    }
                    else if (!(character_fury(target->record) <= 90.0f) && func_0010CAA0(100) < self->heavy_attack_chance)
                    {
                        start_plan(self, BATTLE_PLAN_HEAVY_ATTACK, target);
                    }
                    else if (func_0010CAA0(100) < self->forced_heavy_chance)
                    {
                        start_plan(self, BATTLE_PLAN_HEAVY_ATTACK, target);
                    }
                    else
                    {
                        start_plan(self, BATTLE_PLAN_ATTACK, target);
                    }
                }
            }
        }
    }

    if (self->cooldowns[3] == 0.0f && self->state == 0)
    {
        self->cooldowns[3] = 0.25f;

        if (func_0010CAA0(100) < self->wait_chance)
        {
            self->waits = 1;
        }
        else
        {
            self->waits = 0;
        }
    }

    if (self->waits != 0)
    {
        self->follow_up = 0;
        set_plan(self, BATTLE_PLAN_WAIT, 0, 0);
    }
}

// TODO: the effect destructors in this file only match with an inline depth of 6; I haven't worked out what the original did.
#pragma inline_depth(6)

struct ConstantByteSetterOwnertext_0028EC90
{
    u8 unk00[0x2E];
    u8 unk2e;
};

struct Battle28EC90Object
{
    u8 unk00[0x26];
    u8 unk26[2];
    u8 unk28;
    u8 unk29[0x7B];
    u16 unka4;
    u16 unka6;
};

struct Battle28EC90Object2
{
    u8 unk00[0x2F6A];
    s16 unk2f6a;
    u8 unk2f6c[0x2];
    s16 unk2f6e;
    u8 unk2f70[0x2];
    s16 unk2f72;
    s16 unk2f74;
    u8 unk2f76[0x6];
    s16 unk2f7c;
    s16 unk2f7e;
    s16 unk2f80;
    s16 unk2f82;
};

/**
 * @brief Change the chances of an enemy for the chosen difficulty.
 * @param self Enemy.
 */
void apply_enemy_difficulty(Battle28EC90Object2* self)
{
    u8 difficulty;
    Battle28EC90Object* settings = (Battle28EC90Object*)resident_find_entry((resident_get_entry_table(resident_get_system())), 1);
    Battle28EC90Object* checked_settings = settings;
    self->unk2f82 = 5;
    void* checksum_start = checked_settings->unk26;

    if (settings->unka4 != (lib_compute_checksum(settings->unka6, checksum_start, (s32)&checked_settings->unka4 - (s32)checksum_start) & 0xFFFF))
    {
        difficulty = 0;
    }
    else
    {
        difficulty = checked_settings->unk28;
    }

    switch (difficulty)
    {
    case 0:
        self->unk2f74 += 40;
        cap_field(self->unk2f74, 100);
        break;
    case 1:
        self->unk2f82 = 10;
        break;
    case 2:
        self->unk2f82 = 50;
        self->unk2f74 -= 30;

        if (self->unk2f74 > 10)
        {
            self->unk2f74 = 10;
        }

        self->unk2f6a += 30;
        cap_field(self->unk2f6a, 100);
        self->unk2f6e += 50;
        cap_field(self->unk2f6e, 100);
        self->unk2f7c += 20;
        raise_field(self->unk2f7c, 80);
        self->unk2f7e -= 30;
        floor_field(self->unk2f7e, 0);
        self->unk2f80 -= 0xF;
        floor_field(self->unk2f80, 0);
        self->unk2f72 += 30;
        raise_field(self->unk2f72, 80);
        break;
    case 3:
        self->unk2f82 = 100;
        self->unk2f74 = 0;
        self->unk2f6a += 30;
        cap_field(self->unk2f6a, 100);
        self->unk2f6e += 70;
        cap_field(self->unk2f6e, 100);
        self->unk2f7c += 10;
        raise_field(self->unk2f7c, 80);
        self->unk2f7e -= 50;
        floor_field(self->unk2f7e, 0);
        self->unk2f80 -= 20;
        floor_field(self->unk2f80, 0);
        self->unk2f72 += 50;
        raise_field(self->unk2f72, 80);
        break;
    }
}

struct Battle28F080Object5
{
    float unk00;
    float unk04;
    s32 unk08;
    float unk0c;
    s8 unk10;
    s8 unk11;
    s8 unk12;
    u8 unk13[0x1];
};

struct Battle28F080Object4
{
    Battle28F080Object5 unk00[11];
};

struct Battle28F080Object2
{
    u8 unk00[0xF20];
    Battle28F080Object4 unkf20[36];
    s8 unk2e10[12];
    float unk2e1c[11];
    s32 unk2e48[36];
    float unk2ed8;
    float unk2edc;
    s32 unk2ee0[11];
    s32 unk2f0c;
    s8 unk2f10;
    s8 unk2f11;
    s8 unk2f12;
    u8 unk2f13[0x1];
    s8 unk2f14;
    s8 unk2f15;
    s8 unk2f16;
    s8 unk2f17;
    s8 unk2f18;
    s8 unk2f19;
    u8 unk2f1a[0x6];
    s8 unk2f20;
    s8 unk2f21;
    u8 unk2f22[0x2];
    s32 unk2f24;
    u8 unk2f28[0x8];
    FieldVec4A unk2f30;
    float unk2f40;
    float unk2f44;
    float unk2f48;
    float unk2f4c;
    float unk2f50;
    float unk2f54;
    float unk2f58;
    s32 unk2f5c;
    u8 unk2f60[0x4];
    s16 unk2f64;
};

/**
 * @brief Clear everything an enemy has planned and learned.
 * @param self Enemy.
 */
void reset_enemy_plan(Battle28F080Object2* self)
{
    for (s32 action = 0; action < 0x24; action++)
    {
        for (s32 slot = 0; slot < 0xB; slot++)
        {
            self->unkf20[action].unk00[slot].unk00 = 200.0f;
            self->unkf20[action].unk00[slot].unk04 = 10.0f;
            self->unkf20[action].unk00[slot].unk0c = 1.0f;
            self->unkf20[action].unk00[slot].unk10 = 0;
            self->unkf20[action].unk00[slot].unk08 = 100;
            self->unkf20[action].unk00[slot].unk11 = 50;
            self->unkf20[action].unk00[slot].unk12 = 50;
        }

        self->unk2e48[action] = 0;
    }

    self->unk2ed8 = 2000.0f;
    self->unk2f11 = 0;
    clear_vector((LibVector4*)&self->unk2f30);
    self->unk2f14 = 0;
    self->unk2f17 = 0;
    self->unk2f18 = 0;

    for (s32 slot = 0; slot < 11; slot++)
    {
        self->unk2e10[slot] = 0;
        self->unk2e1c[slot] = 0.0f;
        self->unk2ee0[slot] = 0;
    }

    self->unk2f15 = 0;
    self->unk2f16 = 0;
    self->unk2f10 = 0;
    self->unk2f19 = 0;
    self->unk2f12 = 0;
    self->unk2f40 = 0.0f;
    self->unk2f44 = 0.0f;
    self->unk2f48 = 0.0f;
    self->unk2f4c = 0.0f;
    self->unk2f50 = 0.0f;
    self->unk2f20 = 0;
    self->unk2f21 = 0;
    self->unk2f24 = 0;
    self->unk2edc = 0.0f;
    self->unk2f54 = 0.0f;
    self->unk2f58 = 0.0f;
    self->unk2f5c = 0;
    self->unk2f0c = 0;
    self->unk2f64 = 0;
}
