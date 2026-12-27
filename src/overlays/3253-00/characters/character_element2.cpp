#include "overlays/3253-00/characters/character_element2.h"
#include "overlays/3253-00/outside_functions.h"
#include "overlays/3253-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_attack.h"
#include "overlays/3454-00/battle_effect_body.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3253-00/characters/character_damage.h"
#include "overlays/3253-00/characters/character_element.h"
#include "overlays/3253-00/characters/character_element3.h"
#include "overlays/3253-00/characters/character_manager.h"
#include "overlays/3253-00/characters/character_movement.h"
#include "overlays/3253-00/characters/character_status.h"
#include "overlays/3253-00/effects/effect_global.h"
#include "overlays/lib/camera_context.h"
#include "overlays/lib/quaternion.h"
#include "overlays/lib/vector.h"

/**
 * @brief Return the free distance between two actors on the ground.
 * @param self First actor.
 * @param other Second actor, or null.
 * @return Distance without both radii, or the largest float without a second actor.
 */
static inline float distance_between(const BattleActor* self, const BattleActor* other)
{
    if (other == 0)
    {
        return 3.4028235e38f;
    }

    FieldVec4A offset = self->position;
    float x = offset.x;
    offset.x = x - other->position.x;
    offset.y = 0.0f;
    offset.z -= other->position.z;
    float other_radius = other->radius;
    float own_radius = self->radius;
    return vector_length(&offset) - other_radius - own_radius;
}

/**
 * @brief Choose the opponent an actor attacks.
 *
 * An actor that lures attacks is picked most of the time. Else it is the nearest, sometimes the one with the least HP,
 * or one that nobody else attacks.
 *
 * @param spread_chance Chance out of 255 to leave out the targets of others.
 * @return Chosen actor, or 0.
 */
s32 BattleActor::choose_attack_target(u32 spread_chance)
{
    BattleActor* found;
    s32 side;
    bool by_hp = false;
    bool avoid_shared = false;

    if (target_spread_chance > resident_random_below(0xFF))
    {
        by_hp = true;
    }

    if (resident_random_below(0xFF) < spread_chance)
    {
        avoid_shared = true;
    }

    BattleCharacterManager* characters = g_battle->app->characters;

    if (by_hp || avoid_shared)
    {
        float nearest = 3.4028235e38f;
        s32 lowest_hp = 0x5F5E0FF;
        found = 0;
        side = is_enemy == 0 ? 1 : 0;

        for (s32 i = 0; i < 11; i++)
        {
            BattleActor* candidate = (BattleActor*)(void*)characters->actors[i];

            if (candidate != 0 && side == candidate->is_enemy && !candidate->is_down() &&
                !is_out_of_battle((const BattleObjectB84*)candidate))
            {
                if (!(candidate->unk718 < 1.0f) && ((u32)resident_next_random_word() & 0xFFFF) < 0xCB20)
                {
                    found = candidate;
                    break;
                }

                float distance = distance_between(this, candidate);

                if (avoid_shared)
                {
                    bool shared = false;

                    for (s32 j = 0; j < 11; j++)
                    {
                        BattleActor* attacker = (BattleActor*)(void*)characters->actors[j];

                        if (attacker == 0 || side == attacker->is_enemy)
                        {
                            continue;
                        }

                        s32 attacker_state = attacker->state;

                        if (attacker == 0 || attacker_state == 0 || attacker_state == 4 || attacker->target != candidate ||
                            attacker->is_down())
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
                    s32 hp = character_hp(candidate->record);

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
    side = is_enemy == 0 ? 2 : 1;
    find_nearest_actor(characters, (BattleActor*)this, (BattleActor**)&attacker_state, side & 0xFF);
    return attacker_state;
}

/**
 * @brief Disable an actor and spin it around.
 * @param turns Turns to make.
 * @param speed Speed of the spin.
 */
void BattleActor::spin_actor(float turns, float speed)
{
    if (is_out_of_battle((const BattleObjectB84*)this) || is_down() || is_status_immune((const BattleObjectB84*)this))
    {
        return;
    }

    battle_actor_set_state((Battle2A0720Object4*)this, 0x10);
    action_timer = 6.2831855f * turns;
    action_value = speed;
    action_value2 = 0.0f;
    disable_flags |= 0x10;
}

/**
 * @brief Disable an actor with the third disable flag.
 */
void BattleActor::func_002AFE70()
{
    if (is_out_of_battle((const BattleObjectB84*)this) || is_down() || is_status_immune((const BattleObjectB84*)this))
    {
        return;
    }

    battle_actor_set_state((Battle2A0720Object4*)this, 0x10);
    renews_disable_4 = 1;
    disable_flags |= 4;
}

struct Battle2AAA10Object
{
    u8 unk00[0x542];
    u8 overrides_knockback_power : 1;
    u8 overrides_knockback_resistance : 1;
    u8 unk542_2 : 1;
    u8 suppresses_hits : 1;
    u8 renews_disable_2 : 1;
    u8 is_changing_equipment : 1;
    u8 renews_disable_4 : 1;
    u8 is_updating_conditions : 1;
    u8 unk543[0x91];
    s32 unk5cc;
};

/**
 * @brief Disable an actor with the second disable flag.
 * @param self Actor to change.
 */
void func_002AFF00(Battle2AAA10Object* self)
{
    if (is_out_of_battle((const BattleObjectB84*)self) || ((BattleActor*)self)->is_down() || is_status_immune((const BattleObjectB84*)self))
    {
        return;
    }

    battle_actor_set_state((Battle2A0720Object4*)self, 0x10);
    self->renews_disable_2 = 1;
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
static inline u8 check_63(u16 checksum, LibSystemSettings* settings)
{
    if (checksum != (lib_compute_checksum(settings->key, &settings->checksum_start, (s32)&settings->checksum - (s32)&settings->checksum_start) & 0xFFFF))
    {
        return false;
    }

    return settings->difficulty;
}

/**
 * @brief Bring a defeated actor back.
 * @param self Actor to revive.
 * @param hp_rate Share of the HP to restore.
 * @param mp_rate Share of the MP to restore.
 */
void revive_actor(BattleActor* self, float hp_rate, float mp_rate)
{
    FieldVec4A vector;
    s32 result = character_flags(self->record);

    if (self->is_enemy == 0 && result & 1 && !is_out_of_battle((const BattleObjectB84*)self))
    {
        if (self->is_defeat_handled != 0)
        {
            LibCharacterRecord* target = self->record;
            self->is_defeat_handled = 0;
            remove_character_flags(self->record, 1);
            s32 state = hp_rate * character_max_hp(target);

            if (state <= 0)
            {
                state = 1;
            }

            lose_hp((BattleActor*)self, -state, 1);
            s32 state2 = mp_rate * character_max_mp(target);

            if (state2 <= 0)
            {
                state2 = 1;
            }

            lose_mp((BattleActor*)self, -state2, 1);
            self->next_state = 0;

            if (self->state == 8)
            {
                self->part_index = -1;
                self->set_motion(8, 0.0f, 0, 0);
                BattleMotion* motion = self->motion_player.motions[self->motion_player.index];
                float frame = self->downed_motion_frame;

                if (motion != 0)
                {
                    motion->frame = frame;
                }

                battle_actor_set_state((Battle2A0720Object4*)self, 6);
                self->reaction_step = 3;
                self->knockback_kind = 1;
                self->down_timer = 0.0f;
            }

            self->collision_flags = 0xF;
            ((BattleActor*)self)->find_free_place(&vector, 1, 0, 0, 1, 50.0f);
            self->position = vector;
            LibSystemSettings* target2 = (LibSystemSettings*)g_battle->settings;
            u16 valuea4 = target2->checksum;

            u8 state3 = check_63(valuea4, target2);

            if (state3 <= 1 && self->invincibility_timer < 90.0f)
            {
                self->invincibility_timer = 90.0f;
            }

            if (result & 2)
            {
                ((BattleActor*)self)->paralyze_actor(1);
            }

            if (result & 0x20)
            {
                ((BattleActor*)self)->freeze_actor(1);
            }

            if (result & 4)
            {
                petrify_actor((BattleActor*)self, 1);
            }
        }
    }
}
#pragma pop

/**
 * @brief Let a flying enemy that stands still come down.
 */
void BattleEnemyActor::start_landing()
{
    if (state == 0 && is_flying != 0 && !(flight_height <= 0.0f) && !(default_flight_height <= 0.0f))
    {
        if (is_landing == 0)
        {
            is_landing = 1;
        }
    }
}

/**
 * @brief Let an enemy that stands still fly again.
 */
void BattleEnemyActor::start_flying()
{
    if (state == 0 && is_flying == 0 && flight_height <= 0.0f && !(default_flight_height <= 0.0f) && is_landing == 0)
    {
        is_flying = 1;
        flight_height = default_flight_height;
        velocity.y = 0.0f;
        battle_actor_set_state((Battle2A0720Object4*)this, 0xFF);
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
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
 * @param amount Amount to add.
 * @param bonus Bonus number, or negative for a random one.
 */
void BattleActor::fill_bonus_gauge(s32 amount, s32 bonus)
{
    s32 state3;
    s32 result = bonus;
    BattleStatus* target = g_battle->status;

    if (target->unk08_bits.has_bonus_gauge != 0)
    {
        void* value10 = g_battle->bonus_values;
        amount <<= 5;
        amount += gauge_bonus * 0x18;
        amount = amount *
                 ((target->bonus_rate_key & 0xFF00) >> 8 == ((target->encoded_bonus_rate ^ target->bonus_rate_key) & 0xFF)
                      ? (g_battle->status->encoded_bonus_rate ^ g_battle->status->bonus_rate_key) - 0x48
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
            ((LibProtectedValues*)value10)->set_checked_word((s32)D_3DD240[result]);
        }
    }
}
#pragma pop

struct Battle2AB240Object2
{
    u8 unk00[0x598];
    s16 unk598;
    u8 unk59a[0x166];
    float unk700;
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
 * The four dances boost attack, restore HP, restore MP and confuse. The rank of the ability raises the effect.
 *
 * @param self Actor to change.
 * @param dancer Actor that dances.
 * @param ability Ability number.
 */
void apply_dance_ability(Battle2AB240Object2* self, BattleActor* dancer, s32 ability)
{
    s32 rank = dancer->get_ability_level(ability);

    if (rank != 0)
    {
        rank = absolute(rank);

        switch (ability)
        {
        case 0x61:
            if (!(self->unk700 > 1800.0f) || self->unk598 < (u32)((rank - 1) * 32 + 0x180))
            {
                self->unk700 = 1800.0f;
                self->unk598 = (rank - 1) * 32 + 0x180;
            }

            break;

        case 0x62:
            lose_hp((BattleActor*)self, -((rank - 1) * 30 + 30 + resident_random_below(3)), 1);
            break;

        case 0x63:
            lose_mp((BattleActor*)self, -((rank - 1) * 4 + 5 + resident_random_below(2)), 1);
            break;

        case 100:
            ((BattleActor*)self)->confuse_actor();
            break;
        }
    }
}

/**
 * @brief Count one use of ability 0x94 if the actor has it set.
 * @param self Actor that enters the battle.
 */
void func_002B0860(BattlePlayerActor* self)
{
    if (self->get_ability_level(0x7E) > 0)
    {
        self->add_ability_use(0x7E);
    }
}

struct Battle2AB490Object4
{
    u8 unk00[0x8];
    float unk08;
    float unk0c;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Set the frame of the current motion.
 * @param self Actor to change.
 * @param speed Frame to store.
 */
static inline void set_motion_speed(BattleActor* self, float speed)
{
    BattleMotion* motion = self->motion_player.motions[self->motion_player.index];

    if (motion != 0)
    {
        motion->frame = speed;
    }
}

/**
 * @brief Advance an actor that is disabled.
 * @param self Actor to update.
 * @return 1 once it can act again, otherwise 0.
 */
s32 update_disabled_actor(BattleActor* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    Battle2AB490Object4 data;
    FieldVec4A vector3;
    s32 result = character_flags(self->record);

    if (result & 1)
    {
        return 1;
    }

    if (!(result & 0x26) && !(self->disable_flags & 0x1F))
    {
        battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
        self->motion_speed = 1.0f;
        self->stand_blend_frames = self->default_stand_blend_frames;

        if (!(self->flight_height <= 0.0f))
        {
            self->is_flying = 1;
        }

        return 1;
    }

    if (result & 0x24 || self->disable_flags & 2)
    {
        self->motion_speed = 0.0f;
        self->stand_blend_frames = 0.0f;
    }
    else if (result & 2 || self->disable_flags & 4)
    {
        float scale4 = self->action_timer;
        scale4 += g_battle->frame_step;

        if (scale4 <= 2.0f)
        {
            self->set_motion(7, 0.0f, 0, 0);
            set_motion_speed(self, 12.0f);
        }
        else
        {
            set_motion_speed(self, 12.2f + 0.8f * battle_random_unit());

            if (!(scale4 < 4.0f))
            {
                scale4 = 0.0f;
            }
        }

        self->motion_speed = 0.0f;
        self->stand_blend_frames = 0.0f;
        self->action_timer = scale4;
    }
    else if (self->disable_flags & 1)
    {
        if (self->action_step == 0)
        {
            self->set_motion(7, 0.0f, 0, 0);
            set_motion_speed(self, 12.0f);

            self->motion_speed = 0.0f;
            self->action_step++;
        }
        else
        {
            float scale2 = self->action_timer;
            scale2 += (float)g_battle->frame_step * (0.062f + battle_random_scaled(0.015f));
            float scale = 12.0f + 1.8f * lib_sine_degree9(scale2);

            set_motion_speed(self, scale);

            self->action_timer = scale2;
        }
    }
    else if (self->disable_flags & 0x10)
    {
        if (self->action_step == 0)
        {
            self->set_motion(7, 0.0f, 0, 0);
            self->action_step++;
        }

        set_motion_speed(self, 12.0f);

        float value680 = self->action_value2;
        float scale3 = self->action_value;

        if (!(value680 < self->action_timer))
        {
            scale3 *= 0.92f;
            self->action_value = scale3;

            if (scale3 <= 0.034906585f)
            {
                self->disable_flags &= ~0x10;
            }
        }

        value680 += scale3;
        self->action_value2 = value680;
        ((FieldVec4B*)&self->rotation)->lib_quaternion_inverse_z_direction(&vector);
        clear_vector((LibVector4*)&vector2);
        float result3 = battle_get_angle_between((FieldVec4A*)&vector2, (FieldVec4A*)&vector, 0);
        result3 += scale3;
        lib_compute_sine_cosine_pair_degree9((float)result3, (LibVector4*)&data);
        clear_vector((LibVector4*)&vector);
        vector.x = data.unk08;
        vector.z = data.unk0c;
        lib_normalize_vector3((float*)&vector);
        clear_vector((LibVector4*)&vector3);
        lib_direction_angles_xz((LibVector4*)&vector3, (const LibVector4*)&vector, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->rotation, (const float*)&vector3);
    }

    return 0;
}
#pragma pop

struct Battle2AB980Object2
{
    u8 unk00[0x90];
    FieldVec4A unk90;
    u8 unka0[0x1EC];
    LibTransform* unk28c;
    u8 unk290[0x400];
    s32 unk688;
    u8 unk68c[0x36C];
    FieldVec4A unka00;
    u8 unka10[0x70];
    FieldVec4A unka80;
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

    float angle = func_00132768(z / x);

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
    LibTransform* body = self->unk28c;

    if (body != 0)
    {
        if (body->matrix_ready == 0)
        {
            body->update_transform_matrix();
        }

        clear_vector((LibVector4*)&forward);
        forward.x = 1.0f;
        vu0_dot_matrix_rows((void*)body->get_transform_matrix(), &forward, &direction);
        direction.y = 0.0f;
        lib_normalize_vector3((float*)&direction);
        old_direction = self->unka80;
        clear_vector((LibVector4*)&origin);
        float turn = direction_angle(origin, old_direction);
        turn -= direction_angle(old_direction, direction);
        ((FieldVec4B*)&self->unk90)->lib_quaternion_inverse_z_direction(&direction);
        turn += direction_angle(origin, direction);
        lib_compute_sine_cosine_pair_degree9(turn, (LibVector4*)&turned);
        clear_vector((LibVector4*)&angles);
        direction.x = turned.z;
        direction.z = turned.w;
        lib_direction_angles_xz((LibVector4*)&angles, (const LibVector4*)&direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->unka00, (float*)&angles);
        self->unk688 = 0;
        self->unk90 = self->unka00;
    }
}
#pragma pop

/**
 * @brief Store the direction the actor's model faces.
 */
void BattleActor::store_model_direction()
{
    FieldVec4A vector;
    LibTransform* target = body_joint;

    if (target != 0)
    {
        if (target->matrix_ready == 0)
        {
            target->update_transform_matrix();
        }

        FieldVec4A vector2;
        clear_vector((LibVector4*)&vector2);
        vector2.x = 1.0f;
        vu0_dot_matrix_rows((void*)target->get_transform_matrix(), &vector2, &vector);
        vector.y = 0.0f;
        lib_normalize_vector3((float*)&vector);
        model_direction = vector;
    }
}

/**
 * @brief Return the free distance between two actors.
 * @param target Second actor, or null.
 * @return Distance without the radii, or the largest float.
 */
float BattleActor::get_gap_between_actors(BattleActor* target)
{
    FieldVec4A vector;

    if (target == 0)
    {
        return 3.4028235e38f;
    }

    vector = position;
    const FieldVec4A& other = target->position;
    vector.x -= other.x;
    vector.y = 0.0f;
    vector.z -= other.z;
    float radius0 = target->radius;
    float radius1 = radius;
    return vector_length(&vector) - radius0 - radius1;
}
