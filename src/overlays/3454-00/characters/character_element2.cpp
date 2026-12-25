#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/character_damage.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_manager.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/effects/effect_global.h"

struct Battle2AA4B0Object2
{
    u8 unk00[0x78];
    void* unk78[11];
};

struct Battle2AA4B0Object3
{
    u8 unk00[0x60];
    float unk60;
    u8 unk64[0x4];
    float unk68;
    u8 unk6c[0x4B4];
    float unk520;
    u8 unk524[0x1F4];
    float unk718;
    u8 unk71c[0x468];
    LibCharacterRecord* unkb84;
};

struct Battle2AA4B0Object4
{
    u8 unk00[0x55E];
    u8 unk55e;
    u8 unk55f[0x629];
    void* unkb88;
};

/**
 * @brief Return the free distance between two actors on the ground.
 * @param self First actor.
 * @param other Second actor, or null.
 * @return Distance without both radii, or the largest float without a second actor.
 */
static inline float distance_between(const BattleActor* self, const Battle2AA4B0Object3* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->position;
    float x = offset.x;
    offset.x = x - other->unk60;
    offset.y = 0.0f;
    offset.z -= other->unk68;
    float other_radius = other->unk520;
    float own_radius = self->radius;
    return vector_length(&offset) - other_radius - own_radius;
}

/**
 * @brief Choose the opponent an actor attacks.
 *
 * An actor that lures attacks is picked most of the time. Else it is the nearest, sometimes the one with the least HP,
 * or one that nobody else attacks.
 *
 * @param self Attacker.
 * @param spread_chance Chance out of 255 to leave out the targets of others.
 * @return Chosen actor, or 0.
 */
s32 choose_attack_target(BattleActor* self, u32 spread_chance)
{
    Battle2AA4B0Object3* found;
    s32 side;
    bool by_hp = false;
    bool avoid_shared = false;

    if (self->target_spread_chance > func_0010CAA0(0xFF))
    {
        by_hp = true;
    }

    if (func_0010CAA0(0xFF) < spread_chance)
    {
        avoid_shared = true;
    }

    Battle2AA4B0Object2* characters = (Battle2AA4B0Object2*)g_battle->app->characters;

    if (by_hp || avoid_shared)
    {
        float nearest = 3.4028235e38f;
        s32 lowest_hp = 0x5F5E134;
        found = 0;
        side = self->is_enemy == 0 ? 1 : 0;

        for (s32 i = 0; i < 11; i++)
        {
            Battle2AA4B0Object3* candidate = (Battle2AA4B0Object3*)characters->unk78[i];

            if (candidate != 0 && side == battle_get_side((BattleActor*)candidate, self) && !battle_actor_is_down((BattleActor*)candidate) &&
                !is_out_of_battle((const BattleObjectB84*)candidate))
            {
                if (!(candidate->unk718 < 1.0f) && ((u32)func_0010CF80() & 0xFFFF) < 0xCB20)
                {
                    found = candidate;
                    break;
                }

                float distance = distance_between(self, candidate);

                if (avoid_shared)
                {
                    bool shared = false;

                    for (s32 j = 0; j < 11; j++)
                    {
                        Battle2AA4B0Object4* attacker = (Battle2AA4B0Object4*)characters->unk78[j];

                        if (attacker == 0 || side == battle_get_side((BattleActor*)attacker, 0))
                        {
                            continue;
                        }

                        s32 attacker_state = attacker->unk55e;

                        if (attacker == 0 || attacker_state == 0 || attacker_state == 4 || attacker->unkb88 != candidate ||
                            battle_actor_is_down((BattleActor*)attacker))
                        {
                            continue;
                        }

                        shared = true;
                        break;
                    }

                    if (shared)
                    {
                        continue;
                    }
                }

                if (by_hp)
                {
                    s32 hp = character_hp(candidate->unkb84);

                    if (hp < lowest_hp && distance < nearest)
                    {
                        found = candidate;
                        lowest_hp = hp;
                        nearest = 650.0f + distance;
                    }
                }
                else if (distance < nearest)
                {
                    found = candidate;
                    nearest = distance;
                }
            }
        }

        if (found != 0)
        {
            return (s32)found;
        }
    }

    s32 attacker_state = 0;
    side = self->is_enemy == 0 ? 2 : 1;
    find_nearest_actor((BattleCharacterManager*)characters, (Battle273110Object4*)self, (Battle273110Object5*)&attacker_state, side & 0xFF);
    return attacker_state;
}

/**
 * @brief Disable an actor and spin it around.
 * @param self Actor to change.
 * @param turns Turns to make.
 * @param speed Speed of the spin.
 */
void spin_actor(BattleActor* self, float turns, float speed)
{
    if (is_out_of_battle((const BattleObjectB84*)self) || battle_actor_is_down(self) || is_status_immune((const BattleObjectB84*)self))
    {
        return;
    }

    battle_actor_set_state((Battle2A0720Object4*)self, 0x10);
    self->action_timer = 6.2831855f * turns;
    self->action_value = speed;
    self->action_value2 = 0.0f;
    self->disable_flags |= 0x10;
}

/**
 * @brief Disable an actor with the third disable flag.
 * @param self Actor to change.
 */
void func_002AA980(BattleActor* self)
{
    if (is_out_of_battle((const BattleObjectB84*)self) || battle_actor_is_down(self) || is_status_immune((const BattleObjectB84*)self))
    {
        return;
    }

    battle_actor_set_state((Battle2A0720Object4*)self, 0x10);
    self->unk542_bits.touches_ground = 1;
    self->disable_flags |= 4;
}

struct Battle2AAA10ObjectBits542
{
    u8 bit0 : 4;
    u8 bit4 : 1;
    u8 bit5 : 3;
};

struct Battle2AAA10Object
{
    u8 unk00[0x542];
    union
    {
    u8 unk542;
    Battle2AAA10ObjectBits542 unk542_bits;
    };
    u8 unk543[0x89];
    s32 unk5cc;
};

/**
 * @brief Disable an actor with the second disable flag.
 * @param self Actor to change.
 */
void func_002AAA10(Battle2AAA10Object* self)
{
    if (is_out_of_battle((const BattleObjectB84*)self) || battle_actor_is_down((BattleActor*)self) || is_status_immune((const BattleObjectB84*)self))
    {
        return;
    }

    battle_actor_set_state((Battle2A0720Object4*)self, 0x10);
    self->unk542_bits.bit4 = 1;
    self->unk5cc |= 2;
}

/**
 * @brief Slow an actor down for at least the given time.
 * @param actor Actor to slow down.
 * @param duration Shortest time.
 */
void extend_slow_time(ObjAAAA0* actor, float duration)
{
    if (actor->unk710 <= duration)
    {
        actor->unk710 = duration;
    }
}

/**
 * @brief Raise the time left of a defense boost.
 * @param actor Actor to change.
 * @param duration Lowest time left.
 */
void extend_defense_boost(ObjAAAA0* actor, float duration)
{
    if (actor->unk700 <= duration)
    {
        actor->unk700 = duration;
    }
}

/**
 * @brief Give an actor an attack boost, unless a longer and stronger one runs.
 * @param actor Actor to change.
 * @param strength Boost in 1/256.
 * @param duration Time it lasts.
 */
void extend_attack_boost(ObjAAAA0* actor, u32 strength, float duration)
{
    if (actor->unk6FC <= duration || (u32)actor->unk590 < strength)
    {
        actor->unk6FC = duration;
        actor->unk590 = strength;
    }
}

/**
 * @brief Raise the time until an actor recovers fury again.
 * @param actor Actor to change.
 * @param delay Lowest time left.
 */
void delay_fury_recovery(ObjAAAA0* actor, float delay)
{
    if (actor->unk6C8 <= delay)
    {
        actor->unk6C8 = delay;
    }
}

class Battle2AAB30Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x64];
    s32 unkd4;
    u8 unkd8[0x118];
    Battle2AAB30Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x310];
    s8 unk524;
    u8 unk525[0x1C];
    union
    {
    u8 unk541;
    BattleFlagBits unk541_bits;
    };
    u8 unk542[0x17];
    u8 unk559;
    u8 unk55a[0x4];
    u8 unk55e;
    s8 unk55f;
    u8 unk560[0xC];
    s8 unk56c;
    s8 unk56d;
    u8 unk56e[0x14A];
    float unk6b8;
    u8 unk6bc[0x80];
    s32 unk73c;
    u8 unk740[0x24];
    float unk764;
    u8 unk768[0x41C];
    LibCharacterRecord* unkb84;
};

struct Battle2AAB30Object
{
    u8 unk00[0x90];
    float unk90;
};

struct Battle2AAB30Object3
{
    u8 unk00[0x26];
    u8 unk26[2];
    u8 unk28;
    u8 unk29[0x7B];
    u16 unka4;
    u16 unka6;
};

void find_free_place(BattleActor* self, void* object, s8 value, s32 value2, s32 value3, s32 value4, float amount);

u16 func_00457470(u16 value0, void* object1, s32 value2);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Read a level from the saved settings if their checksum is right.
 * @param checksum Stored checksum.
 * @param settings Settings to read.
 * @return The level, or 0 for a wrong checksum.
 *
 * TODO: My guess is that it is the difficulty; a revived actor only gets its safe time on the two lowest values.
 */
static inline u8 check_63(u16 checksum, Battle2AAB30Object3* settings)
{
    if (checksum != (func_00457470(settings->unka6, settings->unk26, (s32)&settings->unka4 - (s32)settings->unk26) & 0xFFFF))
    {
        return false;
    }

    return settings->unk28;
}

/**
 * @brief Bring a defeated actor back.
 * @param self Actor to revive.
 * @param hp_rate Share of the HP to restore.
 * @param mp_rate Share of the MP to restore.
 */
void revive_actor(Battle2AAB30Object4* self, float hp_rate, float mp_rate)
{
    FieldVec4A vector;
    s32 result = character_flags(self->unkb84);

    if (self->unk559 == 0 && result & 1 && !is_out_of_battle((const BattleObjectB84*)self))
    {
        if (self->unk541_bits.overrides_silent_hit != 0)
        {
            LibCharacterRecord* target = self->unkb84;
            self->unk541_bits.overrides_silent_hit = 0;
            remove_character_flags(self->unkb84, 1);
            s32 state = hp_rate * character_max_hp(target);

            if (state <= 0)
            {
                state = 1;
            }

            lose_hp((BattleActor*)self, -state, 1, 0, 0);
            s32 state2 = mp_rate * character_max_mp(target);

            if (state2 <= 0)
            {
                state2 = 1;
            }

            lose_mp((BattleActor*)self, -state2, 1, 0, 0);
            self->unk55f = 0;

            if (self->unk55e == 8)
            {
                self->unkd4 = -1;
                self->func_slot20(8, 0.0f, 0, 0);
                Battle2AAB30Object* motion = self->unk1f0[self->unk213];
                float frame = self->unk764;

                if (motion != 0)
                {
                    motion->unk90 = frame;
                }

                battle_actor_set_state((Battle2A0720Object4*)self, 6);
                self->unk56d = 3;
                self->unk56c = 1;
                self->unk73c = 0;
            }

            self->unk524 = 0xF;
            find_free_place((BattleActor*)self, &vector, 1, 0, 0, 1, 50.0f);
            self->unk60 = vector;
            Battle2AAB30Object3* target2 = (Battle2AAB30Object3*)g_battle->settings;
            u16 valuea4 = target2->unka4;

            u8 state3 = check_63(valuea4, target2);

            if (state3 <= 1 && self->unk6b8 < 90.0f)
            {
                self->unk6b8 = 90.0f;
            }

            if (result & 2)
            {
                paralyze_actor((Battle294670Object2*)self, 1);
            }

            if (result & 0x20)
            {
                freeze_actor((Battle293B60Object4*)self, 1);
            }

            if (result & 4)
            {
                petrify_actor((Battle293600Object2*)self, 1);
            }
        }
    }
}
#pragma pop

/**
 * @brief Let a flying enemy that stands still come down.
 * @param self Enemy to change.
 */
void start_landing(BattleEnemyActor* self)
{
    if (self->state == 0 && self->is_flying != 0 && !(self->flight_height <= 0.0f) && !(self->default_flight_height <= 0.0f))
    {
        if (self->unk545_bits.slows_in_air == 0)
        {
            self->unk545_bits.slows_in_air = 1;
        }
    }
}

/**
 * @brief Let an enemy that stands still fly again.
 * @param self Enemy to change.
 */
void start_flying(BattleEnemyActor* self)
{
    if (self->state == 0 && self->is_flying == 0 && self->flight_height <= 0.0f && !(self->default_flight_height <= 0.0f) &&
        self->unk545_bits.slows_in_air == 0)
    {
        self->is_flying = 1;
        self->flight_height = self->default_flight_height;
        self->velocity.y = 0.0f;
        battle_actor_set_state((Battle2A0720Object4*)self, 0xFF);
        battle_actor_set_state((Battle2A0720Object4*)self, 0);
    }
}

/**
 * @brief Empty the bonus gauge if it is full.
 * @param unused Not used.
 */
void clear_full_bonus_gauge(s32 unused)
{
    void* values = g_battle->bonus_values;

    if (((LibProtectedValues*)values)->get_large_value() >= 0x1900 && g_battle->status->unk08_bits.has_bonus_gauge != 0)
    {
        ((LibProtectedValues*)values)->set_large_value(0);
        ((LibProtectedValues*)values)->set_small_value(0);
        ((LibProtectedValues*)values)->set_checked_word(0);
    }
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Fill the bonus battle gauge, and choose the bonus when it is full.
 * @param self Actor that made the hit.
 * @param amount Amount to add.
 * @param bonus Bonus number, or negative for a random one.
 */
void fill_bonus_gauge(BattleActor* self, s32 amount, s32 bonus)
{
    s32 state3;
    s32 result = bonus;
    BattleStatus* target = g_battle->status;

    if (target->unk08_bits.has_bonus_gauge != 0)
    {
        void* value10 = g_battle->bonus_values;
        amount <<= 5;
        amount += self->gauge_bonus * 0x18;
        amount = amount *
                 ((target->bonus_rate_key & 0xFF00) >> 8 == ((target->encoded_bonus_rate ^ target->bonus_rate_key) & 0xFF)
                      ? (g_battle->status->encoded_bonus_rate ^ g_battle->status->bonus_rate_key) - 0x27
                      : 0) /
                 100;
        ((LibProtectedValues*)value10)->set_large_value(amount + ((LibProtectedValues*)value10)->get_large_value());

        if (result <= -1)
        {
            result = resident_random_below(4);
        }

        if (((LibProtectedValues*)value10)->get_large_value() >= 0x1900 && ((LibProtectedValues*)value10)->get_small_value() == 0 &&
            ((LibProtectedValues*)value10)->get_checked_word() == 0)
        {
            ((LibProtectedValues*)value10)->set_checked_word((s32)D_3DCBA0[result]);
        }
    }
}
#pragma pop

struct Battle2AB240Object2
{
    u8 unk00[0x590];
    s16 unk590;
    u8 unk592[0x16A];
    float unk6fc;
};

/** @brief Return the absolute value. */
static inline s32 absolute(s32 value)
{
    if (value >= 0)
    {
        return value;
    }

    return -value;
}

/**
 * @brief Apply the effect of a dance to an actor it reaches.
 *
 * The four dances boost attack, restore HP, restore MP and confuse. The rank of the ability and the chain raise the
 * effect.
 *
 * @param self Actor to change.
 * @param dancer Actor that dances.
 * @param ability Ability number.
 */
void apply_dance_ability(Battle2AB240Object2* self, BattleActor* dancer, s32 ability)
{
    s32 rank = dancer->get_ability_level(ability);

    if (rank != 0 && g_battle->status->phase == 4)
    {
        rank = absolute(rank);
        s32 chain_bonus = dancer->get_chain_bonus();

        switch (ability)
        {
        case 0x61:
            if (!(self->unk6fc > 1800.0f) || self->unk590 < (u32)((rank - 1) * 32 + 0x180 + chain_bonus * 64 / 16))
            {
                self->unk6fc = 1800.0f;
                self->unk590 = (u32)((rank - 1) * 32 + 0x180 + chain_bonus * 64 / 16);
            }

            break;

        case 0x62:
            lose_hp((BattleActor*)self, -((chain_bonus * ((rank - 1) * 0x2D + 40 + resident_random_below(6))) >> 4), 1, 0, 0);
            break;

        case 0x63:
            lose_mp((BattleActor*)self, -((chain_bonus * ((rank - 1) * 0x12 + 20 + resident_random_below(4))) >> 4), 1, 0, 0);
            break;

        case 100:
            confuse_actor((Battle294160Object2*)self);
            break;
        }
    }
}

class Battle2AB440Object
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

    virtual s32 func_slot6C(s32 value0);

    virtual void func_slot70();

    virtual void func_slot74();

    virtual void func_slot78(s32 value0);
};

/**
 * @brief Count one use of ability 0x94 if the actor has it set.
 * @param self Actor that enters the battle.
 */
void func_002AB440(Battle2AB440Object* self)
{
    if (self->func_slot6C(0x94) > 0)
    {
        self->func_slot78(0x94);
    }
}

class Battle2AB490Object3
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x8C];
    u8 unk90[352];
    Battle2AB490Object2* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x31F];
    s8 unk533;
    u8 unk534[0x3C];
    u8 unk570;
    u8 unk571[0x5B];
    s32 unk5cc;
    u8 unk5d0[0x8C];
    float unk65c;
    u8 unk660[0x18];
    float unk678;
    float unk67c;
    float unk680;
    u8 unk684[0x18];
    float unk69c;
    float unk6a0;
    u8 unk6a4[0x4];
    float unk6a8;
    u8 unk6ac[0x4D8];
    LibCharacterRecord* unkb84;
};

struct Battle2AB490Object2
{
    u8 unk00[0x90];
    float unk90;
};

struct Battle2AB490Object4
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

float func_004CE4C0(void* object0, const void* object1);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Set the frame of the current motion.
 * @param self Actor to change.
 * @param speed Frame to store.
 */
static inline void set_motion_speed(Battle2AB490Object3* self, float speed)
{
    Battle2AB490Object2* motion = self->unk1f0[self->unk213];

    if (motion != 0)
    {
        motion->unk90 = speed;
    }
}

/**
 * @brief Advance an actor that is disabled.
 * @param self Actor to update.
 * @return 1 once it can act again, otherwise 0.
 */
s32 update_disabled_actor(Battle2AB490Object3* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle2AB490Object4 data;
    FieldVec4A vector3;
    s32 result = character_flags(self->unkb84);

    if (result & 1)
    {
        return 1;
    }

    if (!(result & 0x26) && !(self->unk5cc & 0x1F))
    {
        battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
        self->unk65c = 1.0f;
        self->unk69c = self->unk6a0;

        if (!(self->unk6a8 <= 0.0f))
        {
            self->unk533 = 1;
        }

        return 1;
    }

    if (result & 0x24 || self->unk5cc & 2)
    {
        self->unk65c = 0.0f;
        self->unk69c = 0.0f;
    }
    else if (result & 2 || self->unk5cc & 4)
    {
        float scale4 = self->unk678;
        scale4 += g_battle->frame_step;

        if (scale4 <= 2.0f)
        {
            self->func_slot20(7, 0.0f, 0, 0);
            set_motion_speed(self, 12.0f);
        }
        else
        {
            set_motion_speed(self, 12.5f + 1.1f * battle_random_unit());

            if (!(scale4 < 4.0f))
            {
                scale4 = 0.0f;
            }
        }

        self->unk65c = 0.0f;
        self->unk69c = 0.0f;
        self->unk678 = scale4;
    }
    else if (self->unk5cc & 1)
    {
        if (self->unk570 == 0)
        {
            self->func_slot20(7, 0.0f, 0, 0);
            set_motion_speed(self, 12.0f);

            self->unk65c = 0.0f;
            self->unk570++;
        }
        else
        {
            float scale2 = self->unk678;
            scale2 += (float)g_battle->frame_step * (0.062f + battle_random_scaled(0.015f));
            float scale = 12.0f + 1.8f * func_004CC690(scale2);

            set_motion_speed(self, scale);

            self->unk678 = scale2;
        }
    }
    else if (self->unk5cc & 0x10)
    {
        if (self->unk570 == 0)
        {
            self->func_slot20(7, 0.0f, 0, 0);
            self->unk570++;
        }

        set_motion_speed(self, 12.0f);

        float value680 = self->unk680;
        float scale3 = self->unk67c;

        if (!(value680 < self->unk678))
        {
            scale3 *= 0.92f;
            self->unk67c = scale3;

            if (scale3 <= 0.034906585f)
            {
                self->unk5cc &= ~0x10;
            }
        }

        value680 += scale3;
        self->unk680 = value680;
        func_004CCBE0(self->unk90, &vector);
        clear_vector((LibVector4*)&vector2);
        float result3 = battle_get_angle_between((FieldVec4A*)&vector2, (FieldVec4A*)&vector, 0);
        result3 += scale3;
        func_004CC2D0((float)result3, (void*)&data);
        clear_vector((LibVector4*)&vector);
        vector.x = data.unk08;
        vector.z = data.unk0c;
        func_004CF5E0(&vector);
        clear_vector((LibVector4*)&vector3);
        func_004CEE30(&vector3, &vector, 0.0f);
        func_004CE4C0(self->unk90, &vector3);
    }

    return 0;
}
#pragma pop

struct Battle2AB980Object2
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    u8 unka0[0x1EC];
    Battle2AB980Object* unk28c;
    u8 unk290[0x3F8];
    s32 unk688;
    u8 unk68c[0x374];
    FieldVec4A unka00;
    u8 unka10[0x70];
    FieldVec4A unka80;
};

class Battle2AB980Object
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
};

/**
 * @brief Return the angle from one point to another on the ground.
 * @param from First point.
 * @param to Second point.
 * @return Angle in radians.
 */
static inline float direction_angle(const FieldVec4A& from, const FieldVec4A& to)
{
    float x = to.x - from.x;
    float z = to.z - from.z;

    if (x == 0.0f)
    {
        x = 0.0001f;
    }

    float angle = func_00141938(z / x);

    if (0.0f < x)
    {
        if (angle < 0.0f)
        {
            angle += 6.2831855f;
        }
    }
    else
    {
        angle += 3.1415927f;
    }

    return angle;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Turn an actor by the turn its motion made, so that the next motion starts in the same direction.
 * @param self Actor to change.
 */
void align_actor_to_model(Battle2AB980Object2* self)
{
    FieldVec4A direction;
    FieldVec4A forward;
    FieldVec4A old_direction;
    FieldVec4A origin;
    FieldVec4A turned;
    FieldVec4A angles;
    Battle2AB980Object* body = self->unk28c;

    if (body != 0)
    {
        if (body->unk61 == 0)
        {
            body->func_slot60();
        }

        clear_vector((LibVector4*)&forward);
        forward.x = 1.0f;
        vu0_dot_matrix_rows((void*)body->func_slot64(), &forward, &direction);
        direction.y = 0.0f;
        func_004CF5E0(&direction);
        old_direction = self->unka80;
        clear_vector((LibVector4*)&origin);
        float turn = direction_angle(origin, old_direction);
        turn -= direction_angle(old_direction, direction);
        func_004CCBE0(&self->unk90, &direction);
        turn += direction_angle(origin, direction);
        func_004CC2D0(turn, &turned);
        clear_vector((LibVector4*)&angles);
        direction.x = turned.z;
        direction.z = turned.w;
        func_004CEE30(&angles, &direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->unka00, (float*)&angles);
        self->unk688 = 0;
        self->unk90 = self->unka00;
    }
}
#pragma pop

class Battle2ABCA0Object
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

    virtual s32 func_slot64();

    u8 unk04[0x5D];
    u8 unk61;
};

/**
 * @brief Store the direction the actor's model faces.
 * @param self Actor to update.
 */
void store_model_direction(BattleActor* self)
{
    FieldVec4A vector;
    Battle2ABCA0Object* target = (Battle2ABCA0Object*)self->body_joint;

    if (target != 0)
    {
        if (target->unk61 == 0)
        {
            target->func_slot60();
        }

        FieldVec4A vector2;
        clear_vector((LibVector4*)&vector2);
        vector2.x = 1.0f;
        vu0_dot_matrix_rows((void*)target->func_slot64(), &vector2, &vector);
        vector.y = 0.0f;
        func_004CF5E0(&vector);
        self->model_direction = vector;
    }
}

struct Battle2ABD90Object2
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

/**
 * @brief Return the free distance between two actors.
 * @param self First actor.
 * @param target Second actor, or null.
 * @return Distance without the radii, or the largest float.
 */
float get_gap_between_actors(BattleActor* self, Battle2ABD90Object2* target)
{
    FieldVec4A vector;

    if (target == 0)
    {
        return 3.4028235e38f;
    }

    vector = self->position;
    const FieldVec4A& other = target->unk60;
    vector.x -= other.x;
    vector.y = 0.0f;
    vector.z -= other.z;
    float radius0 = target->unk520;
    float radius1 = self->radius;
    return vector_length(&vector) - radius0 - radius1;
}
