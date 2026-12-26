#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_element_palette.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/magic_manager.h"
#include "overlays/3454-00/effects/magic_charge_effect.h"
#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/data_read_manager.h"
#include "overlays/3454-00/interface/effect_manager.h"
#include "overlays/3454-00/interface/technique_name.h"
#include "overlays/3454-00/magic/magic_kernel.h"

class BattleActor;

class BattleEnemyActor;
class BattlePlayerActor;

struct Battle258B80Object3;
struct Battle272A10Object;
struct Battle2901D0Object2;
struct Battle2901D0Object3;
struct Battle290440Object;
struct Battle290590Object2;
struct Battle291A40Object15;
struct Battle291A40Object18;
struct Battle291A40Object4;
struct Battle291A40Object7;
struct Battle291A40Object8;
struct Battle2928D0Object;
struct Battle298760Skill;
struct Battle3806E0Object;
struct Battle3A1B60Object2;
struct Battle3A1C20Object2;
struct Battle3A3460Object2;

u32 func_0010CAA0(s32 value0);

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Take the HP, MP and fury cost of an ability and count its use.
 * @param ability Ability number.
 */
void BattleActor::pay_ability_costs(s32 ability)
{
    s32 hp_cost;
    s32 mp_cost;
    float fury_cost;
    can_pay_ability_points(ability, (Battle2901D0Object2*)&hp_cost, (Battle2901D0Object3*)&mp_cost);
    ((BattleActor*)((Battle290440Object*)this))->can_pay_ability_fury(ability, &fury_cost);
    battle_actor_use_fury(fury_cost);
    LibCharacterRecord* record = this->record;

    if (hp_cost > 0)
    {
        lower_hp(record, character_hp(record) - hp_cost);
    }

    if (mp_cost > 0)
    {
        lower_mp(record, character_mp(record) - mp_cost);
    }

    void* equipment = (void*)get_equipment();

    if (equipment != 0)
    {
        ((LibCharacterEquipment*)equipment)->func_00409DA0(this->record->character_id, ability, 1, 0);
    }
}
#pragma pop

struct Battle2901D0Object2
{
    s32 unk00;
};

struct Battle2901D0Object3
{
    s32 unk00;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Read the HP and MP cost of an ability and test whether an actor can pay both.
 *
 * The costs are zero while the timers for free abilities run. The actor must have more than the cost.
 *
 * @param ability Ability number.
 * @param hp_cost_out Receives the HP cost, or null.
 * @param mp_cost_out Receives the MP cost, or null.
 * @return 1 if both can be paid, otherwise 0.
 */
s32 BattleActor::can_pay_ability_points(s32 ability, Battle2901D0Object2* hp_cost_out, Battle2901D0Object3* mp_cost_out)
{
    s32 hp_cost;
    s32 mp_cost;
    LibCharacterRecord* record = this->record;

    if (!!func_004095C0(ability, record, (void*)get_equipment(), &mp_cost, &hp_cost, 0, 0, 0, 0, 0, 0))
    {
        if (!(free_mp_cost_timer <= 0.0f))
        {
            mp_cost = 0;
        }

        if (!(free_hp_cost_timer <= 0.0f))
        {
            hp_cost = 0;
        }

        if (hp_cost_out != 0)
        {
            hp_cost_out->unk00 = hp_cost;
        }

        if (mp_cost_out != 0)
        {
            mp_cost_out->unk00 = mp_cost;
        }

        LibCharacterRecord* current_record = this->record;

        if (hp_cost > 0)
        {
            s32 hp = character_hp(current_record);

            if (hp - hp_cost <= 0)
            {
                return 0;
            }
        }

        if (mp_cost > 0)
        {
            s32 mp = character_mp(current_record);

            if (mp - mp_cost <= 0)
            {
                return 0;
            }
        }
    }

    return 1;
}
#pragma pop

/**
 * @brief Return whether an actor has the fury for an ability.
 * @param ability Ability number.
 * @param cost_out Receives the scaled fury cost, or null.
 * @return Nonzero if it can be paid.
 */
s32 BattleActor::can_pay_ability_fury(s32 ability, void* cost_out)
{
    s32 cost;
    void* record = this->record;

    if (!!func_004095C0(ability, (LibCharacterRecord*)record, (void*)get_equipment(), 0, 0, 0, &cost, 0, 0, 0, 0))
    {
        return can_pay_fury((Battle290620Object2*)cost_out, cost, 1.0f);
    }

    return 1;
}

/**
 * @brief Take fury from an actor. The rest stays between zero and the maximum.
 * @param amount Fury to take; nothing happens for zero and less.
 */
void BattleActor::battle_actor_use_fury(float amount)
{
    if (!(amount <= 0.0f))
    {
        LibCharacterRecord* record = this->record;
        float fury = 0.0625f * record->scaled_fury - amount;
        fury *= 16.0f;
        fury = ee_max(fury, 0.0f);
        fury = ee_min(fury, 1600.0f);
        fury *= 0.0625f;
        float max_fury = 0.0625f * record->scaled_max_fury;

        if (!(fury <= max_fury))
        {
            fury = max_fury;
        }

        record->scaled_fury = 16.0f * fury;
    }
}

struct Battle290590Object4
{
    Battle290590Object2* unk00;
};

struct Battle290590Object3
{
    u8 unk00[0xBF8];
    Battle290590Object4 unkbf8[1];
};

struct Battle290590Object5
{
    u8 unk00;
    u8 unk01;
    u8 unk02[0x6];
};

struct Battle290590Object2
{
    u8 unk00[0x1];
    u8 unk01;
    u8 unk02[0x1E];
    Battle290590Object5 unk20[1];
};

/**
 * @brief Return whether an actor has the fury for one part of an attack.
 * @param self Attacker.
 * @param action Action number.
 * @param part Part of the action.
 * @param cost Output fury cost, or null.
 * @param rate Factor for the cost.
 * @return Nonzero if it can be paid.
 */
s32 can_pay_attack_fury(Battle290590Object3* self, s32 action, s32 part, void* cost, float rate)
{
    Battle290590Object5* target;
    Battle290590Object2* list = self->unkbf8[action].unk00;

    if (part < 0 || part >= 6)
    {
        target = 0;
    }
    else
    {
        target = &list->unk20[part];
    }

    return ((BattleActor*)self)->can_pay_fury((Battle290620Object2*)cost, (float)(u32)target->unk01, rate);
}

struct Battle290620Object2
{
    float unk00;
};

/**
 * @brief Scale a fury cost by an actor's abilities and test it.
 * @param cost Output scaled cost, or null.
 * @param amount Base cost.
 * @param rate Factor for the cost.
 * @return 1 if the actor has enough fury, otherwise 0.
 */
s32 BattleActor::can_pay_fury(Battle290620Object2* cost, float amount, float rate)
{
    if (amount == 0.0f)
    {
        if (cost != 0)
        {
            cost->unk00 = 0.0f;
        }

        return 1;
    }

    if (get_tactical_skill_state(4) != 0)
    {
        amount *= 3.0f;
    }

    if (get_tactical_skill_state(3) != 0)
    {
        amount *= 0.5f;
    }

    amount += fury_cost_bonus;
    amount *= rate * ((float)(u32)fury_cost_rate / 256.0f);

    if (amount < 1.0f)
    {
        amount = 1.0f;
    }

    if (cost != 0)
    {
        cost->unk00 = amount;
    }

    if (0.0625f * record->scaled_fury - amount < 0.0f)
    {
        return 0;
    }

    return 1;
}

/**
 * @brief An actor without tactical skills always answers 0.
 * @return Always 0.
 */
s32 BattleActor::get_tactical_skill_state(s32)
{
    return 0;
}

/**
 * @brief Decode the experience after validating its checksum.
 * @param record Character record.
 * @return Experience, or zero for an invalid checksum.
 */
static inline s32 character_experience(const LibCharacterRecord* record)
{
    if (record->flags_experience_checksum != (record->checksum_salt ^ (record->encoded_experience ^ (record->encoded_flags + record->checksum_salt))))
    {
        return 0;
    }

    return record->encoded_experience ^ LIB_CHARACTER_XOR_WORD;
}

/**
 * @brief Try to defeat an actor at once.
 * @param force Nonzero to skip the resistance.
 * @param rate Factor for the experience.
 * @return Nonzero if the actor lost all HP.
 */
s32 BattleActor::try_instant_defeat(s32 force, float rate)
{
    if (battle_actor_is_down())
    {
        return 0;
    }

    if (is_out_of_battle((const BattleObjectB84*)this))
    {
        return 0;
    }

    if (g_battle->unk2c_bits.is_versus != 0)
    {
        return 0;
    }

    if (force == 0)
    {
        if (is_status_immune((const BattleObjectB84*)this) || is_actor_invincible() != 0)
        {
            is_countered = 0;
            return 0;
        }

        if (defeat_resistance > func_0010CAA0(0xFF))
        {
            is_countered = 0;
            return 0;
        }

        if (factor_flags & 0x100000)
        {
            return 0;
        }
    }

    lower_hp(record, 0);

    if (battle_get_side(0) == 1)
    {
        if (rate > 1.0f)
        {
            rate = 1.0f;
        }
        else if (rate < 0.0f)
        {
            rate = 0.0f;
        }

        s32 scale = 256.0f * rate;
        s32 experience = scale * (character_experience(record) / 256);
        experience += scale * (character_experience(record) % 256) / 256;
        set_character_experience(record, experience);
    }

    return 1;
}

/**
 * @brief Return the flags that keep an actor from acting.
 * @return Flags, or 0 if it can act.
 */
u8 BattleActor::get_actor_disable_flags()
{
    return (disable_flags & 0x1F) != 0;
}

/**
 * @brief Return whether an actor's aura still stops attacks.
 * @param self Actor to test.
 * @return 1 if it does, otherwise 0.
 */
u8 is_aura_active(Battle272360Object3* self)
{
    return !(self->unk6bc <= 0.0f);
}

struct BattleObject6C4
{
    u8 pad[0x6C4];
    float value;
};

/**
 * @brief Return whether an actor is still open after its own attack.
 * @param actor Actor to test.
 * @return True while the recovery timer runs.
 */
bool is_recovering_from_attack(const BattleObject6C4* actor)
{
    return !(actor->value <= 0.0f);
}

/**
 * @brief Return whether an item keeps an actor from attacking.
 * @return True while the timer runs.
 */
bool BattlePlayerActor::func_00290C00()
{
    return attack_ban_timer > 0.0f;
}

/**
 * @brief Return whether an actor cannot be hit at the moment.
 * @return Nonzero if it cannot.
 */
s32 BattleActor::is_actor_invincible()
{
    if (!(brief_invincibility_timer <= 0.0f) || !(down_invincibility_timer <= 0.0f) || !(invincibility_timer <= 0.0f))
    {
        return 1;
    }

    if (!(attack_ban_timer <= 0.0f) || !(doom_timer <= 0.0f))
    {
        return 1;
    }

    return (factor_flags3 & 0x7000) != 0;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return whether an enemy is able to cast a skill now.
 * @return Nonzero if it is.
 */
s32 BattleEnemyActor::can_enemy_cast()
{
    if (has_skills == 0 || !!battle_actor_is_down())
    {
        return 0;
    }

    LibCharacterRecord* target = record;

    if (character_mp(target) <= 0 || state == 0xB || character_flags(target) & 0x40)
    {
        return 0;
    }

    return 1;
}
#pragma pop

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return whether an actor has less than 30 percent of its HP.
 * @return 1 if it has, or without an actor.
 */
s32 BattleActor::is_hp_low()
{
    if (this == 0)
    {
        return 1;
    }

    LibCharacterRecord* target = record;

    if ((float)character_hp(target) / (float)character_max_hp(target) < 0.3f)
    {
        return 1;
    }

    return 0;
}
#pragma pop

struct BattleObjectB84
{
    u8 pad[0x540];
    u8 unk540_0 : 5;
    u8 unk540_5 : 1;
    u8 unk540_6 : 1;
    u8 unk540_7 : 1;
    u8 pad541[0xB84 - 0x541];
    void* unkB84;
};

/**
 * @brief Return whether an actor takes no status effects.
 * @param object Actor to test.
 * @return Nonzero if it takes none.
 */
u8 is_status_immune(const BattleObjectB84* object)
{
    if (!object || !object->unkB84)
    {
        return 1;
    }

    return object->unk540_6;
}

/**
 * @brief Return whether an actor has left the battle.
 * @param actor Actor to test.
 * @return Nonzero if it has.
 */
u8 is_out_of_battle(const BattleObjectB84* actor)
{
    if (!actor || !actor->unkB84)
    {
        return 1;
    }

    return actor->unk540_5;
}

/**
 * @brief Return whether an actor is out of action.
 *
 * Members of the party also count while they are petrified. Without an actor or a record the answer is 1.
 *
 * @return 1 if it is, otherwise 0.
 */
u8 BattleActor::battle_actor_is_down()
{
    if (this == 0)
    {
        return 1;
    }

    LibCharacterRecord* record = this->record;

    if (record == 0)
    {
        return 1;
    }

    if (record->stat_limit_type == 0)
    {
        if (character_flags(record) & 5)
        {
            return 1;
        }
    }
    else if (character_flags(record) & 1)
    {
        return 1;
    }

    return 0;
}

struct Battle2910F0Object3
{
    float unk00;
    float unk04;
    float unk08;
    s32 unk0c;
};

/**
 * @brief Wait a few frames for a new actor to be set up, then fade it in.
 */
void BattleEnemyActor::update_actor_appearance()
{
    Battle2910F0Object3 data;
    FieldVec4A vector;
    float scale;

    if (appearance_delay > 0)
    {
        appearance_delay--;
        s32 count = appearance_delay;

        if (count == 3)
        {
            battle_effect_body_set_visible(1);
            data.unk00 = 1.0f;
            data.unk04 = 1.0f;
            data.unk08 = 1.0f;
            data.unk0c = 0;
            battle_effect_body_set_color((Battle270810Object6*)this, (const FieldVec4A*)&data);
            set_model_render_mode(2);
        }
        else if (count == 2)
        {
            create_tint_palettes();
        }
        else if (count == 0)
        {
            if (is_enemy == 0)
            {
                s32 result = character_flags(record);

                if (result & 2)
                {
                    paralyze_actor(1);
                }

                if (result & 4)
                {
                    petrify_actor(1);
                }

                if (result & 8)
                {
                    poison_actor(1);
                }
            }
        }

        return;
    }

    bool state = 0;
    scale = action_timer;

    if (g_battle->unk2c_bits.is_versus != 0 || (is_enemy == 1 && g_battle->status->unk08_bits.has_boss != 0))
    {
        scale = 1.0f;
    }
    else
    {
        scale += 0.034f * frame_step(g_battle);
    }

    if (!(scale < 1.0f))
    {
        scale = 1.0f;
        state = 1;
    }

    vector.x = 1.0f;
    vector.y = 1.0f;
    vector.z = 1.0f;
    vector.w = scale;
    battle_effect_body_set_color((Battle270810Object6*)this, &vector);

    if (state)
    {
        set_model_render_mode(0);
        scale = 0.0f;
        has_appeared = 1;
        life_step++;
    }

    action_timer = scale;
}

struct Battle291330Object2
{
    s32 unk00;
    float unk04;
    s32 unk08;
    float unk0c;
};

/**
 * @brief Put a party member that enters the battle defeated on the ground, and let the actor appear.
 */
void BattleActor::start_actor_downed()
{
    Battle291330Object2 velocity;

    if (is_enemy == 0)
    {
        if (character_flags(record) & 1)
        {
            collision_flags = 0;
            velocity.unk04 = -0.5f;
            velocity.unk0c = 1.0f;
            velocity.unk00 = 0;
            velocity.unk08 = 0;
            knock_back_actor((Battle2928D0Object2*)this, (Battle2928D0Object3*)&velocity, 1, 1);
            battle_actor_set_state((Battle2A0720Object4*)this, 6);
            next_state = 8;
            is_defeat_handled = 1;
        }
    }

    can_appear = 1;
}

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Let an actor leave the battle: turn it around, wait, and fade it out.
 * @return Nonzero once it is gone.
 */
u8 BattleActor::update_escape()
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    u8 state2 = 0;

    if (g_battle->get_unk68()->phase >= 5 && (g_battle->status->unk07 & 7) != 2)
    {
        set_motion(0, 0.0f, 0, 0);
    }
    else
    {
        switch (action_counter4)
        {
        case 0:
            func_004CDA40(&vector2, &rotation);
            vector2.y -= 3.1415927f;
            func_004CE4C0(&vector, &vector2);
            turn_target_rotation = vector;
            turn_start_rotation = rotation;
            turn_ticks = 0.25f;
            turn_elapsed = 0.0f;

            if (is_enemy == 0 && !(has_played_escape_voice) && g_battle->status->phase < 5)
            {
                play_escape_voice();
                has_played_escape_voice = 1;
            }

            action_counter4++;
        case 1:
            escape_delay -= g_battle->frame_step;

            if (escape_delay <= 0.0f)
            {
                action_value3 = 1.0f;
                collision_flags = 3;
                vector3.x = 1.0f;
                vector3.y = 1.0f;
                vector3.z = 1.0f;
                vector3.w = 1.0f;
                battle_effect_body_set_color((Battle270810Object6*)this, (const FieldVec4A*)&vector3);
                set_model_render_mode(2);
                has_left_battle = 1;
                action_counter4++;
            }

            break;
        case 2:
            vector4.w = action_value3;
            vector4.x = 1.0f;
            vector4.y = 1.0f;
            vector4.z = 1.0f;
            battle_effect_body_set_color((Battle270810Object6*)this, (const FieldVec4A*)&vector4);

            {
                action_value3 -= 0.03f * (float)g_battle->frame_step;
            }

            if (action_value3 <= 0.0f)
            {
                action_value3 = 0.0f;
                collision_flags = 0;
                set_model_render_mode(0);
                battle_effect_body_set_visible(0);
                action_counter4++;
            }

            break;
        default:
            s32 done = 1;
            state2 = done;
            has_vanished = done;
            skips_state_update = done;
            break;
        }
    }

    return state2;
}

struct Battle2916B0Object6
{
    u8 unk00[0x90];
    float unk90;
};

struct Battle2916B0Object7
{
    u8 unk00[0x558];
    u8 unk558;
};

struct Battle2916B0Window
{
    u8 unk00;
    u8 unk01[0x1];
    u16 unk02;
    u16 unk04;
    u16 unk06;
};

struct Battle2916B0Object5
{
    u8 unk00[0x10];
    u8 unk10;
    u8 unk11[0xF];
    Battle2916B0Window unk20[6];
    u16 unk50;
    u16 unk52[6];
};

struct Battle2916B0Hit
{
    u8 unk00[0x20];
};

struct Battle2916B0Object10
{
    u8 unk00[0x30];
};

struct Battle2916B0Object4
{
    u8 unk00[0x10];
    void* unk10;
    u8 unk14[0x1DC];
    Battle2916B0Object6* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x32E];
    u8 overrides_knockback_power : 1;
    u8 overrides_knockback_resistance : 1;
    u8 unk542_2 : 1;
    u8 suppresses_hits : 1;
    u8 renews_disable_2 : 1;
    u8 is_changing_equipment : 1;
    u8 renews_disable_4 : 1;
    u8 is_updating_conditions : 1;
    u8 unk543[0x16];
    u8 unk559;
    u8 unk55a[0x7];
    u8 unk561;
    u8 unk562[0x2A];
    u16 unk58c;
    u8 unk58e[0x72];
    s32 unk600[11];
    float unk62c[11];
    u8 unk658[0x5A0];
    Battle2916B0Object5* unkbf8[36];
};

s32 find_attack_targets(Battle272A10Object* value, void* value2, void* value3, void* value4, s32 value5, s32 value6, s32 value7, void* value8, void* value9,
                        void* value10, u8 value11, u8 value12);

/**
 * @brief Return the motion with a number.
 * @param animations Motions of the actor.
 * @param index Number of the motion.
 * @return Motion, or null.
 */
static inline Battle2916B0Object6* animation_at(Battle2916B0Object6** animations, s32 index)
{
    return animations[index];
}

/**
 * @brief Time of the running animation.
 * @param self Actor.
 * @return Time, or zero without an animation.
 */
static inline float animation_time(Battle2916B0Object4* self)
{
    Battle2916B0Object6** animations = self->unk1f0;
    Battle2916B0Object6* animation = animation_at(animations, self->unk213);

    if (animation == 0)
    {
        return 0.0f;
    }

    return animation->unk90;
}

/**
 * @brief Hit window of a skill.
 * @param skill Skill.
 * @param index Window.
 * @return Window, or zero for a bad index.
 */
static inline Battle2916B0Window* get_window(Battle2916B0Object5* skill, s32 index)
{
    if (index < 0 || index >= 6)
    {
        return 0;
    }

    return &skill->unk20[index];
}

/**
 * @brief Hit every target inside the active windows of an attack.
 * @param self Attacker.
 * @return True if something was hit.
 */
bool test_attack_hits(Battle2916B0Object4* self)
{
    if (self->suppresses_hits != 0)
    {
        return false;
    }

    s32 slot = self->unk561;

    if (slot <= -1 || slot >= 0x24)
    {
        return false;
    }

    Battle2916B0Object5* skill = self->unkbf8[slot];
    s32 flags = 0;

    if (skill == 0)
    {
        return false;
    }

    s32 time = animation_time(self);
    s32 angle;

    for (s32 i = 0; i < 6; i++)
    {
        Battle2916B0Window* window = get_window(skill, i);

        if (window != 0 && window->unk02 <= time && window->unk04 >= time)
        {
            flags = (flags | window->unk00) & 0xFF;
            angle = (window->unk06 << 8) / 1024;
            self->unk58c = skill->unk52[i];
        }
    }

    if ((flags & 0xFF) == 0)
    {
        float* timers = self->unk62c;

        for (s32 i = 0; i < 11; i++)
        {
            *timers++ = 0.0f;
        }

        return false;
    }

    Battle2916B0Object7* targets[12];
    Battle2916B0Hit hits[11];
    Battle2916B0Object10 work;
    void* owner = self->unk10;
    s32 found = find_attack_targets((Battle272A10Object*)owner, self, 0, targets, flags, self->unk559 == 1 ? 1 : 2, 1, hits, &work, 0, 0, 1);
    s32 count = 0;

    if (found > 0)
    {
        for (s32 i = 0; i < found; i++)
        {
            Battle2916B0Object7* target = targets[i];

            if (target != 0)
            {
                s32 index = target->unk558;

                if (self->unk600[index] < skill->unk10 && self->unk62c[index] <= 0.0f)
                {
                    ((BattleActor*)self)->battle_apply_attack_hit((BattleActor*)target, (const FieldVec4A*)&hits[i], 1, self->unk561, 0, angle, 0, 0);
                    count++;
                    self->unk600[index]++;
                    self->unk62c[index] = (s32)skill->unk50;
                }
            }
        }
    }

    return count >= 1;
}

struct Battle2919A0Object
{
    float unk00;
};

struct Battle2919A0Object2
{
    s32 unk00;
};

/**
 * @brief Forget which targets an attack has already hit.
 */
void BattleActor::clear_actor_attack_hits()
{
    Battle2919A0Object* target = (Battle2919A0Object*)&hit_timers;
    Battle2919A0Object2* target2 = (Battle2919A0Object2*)&hit_counts;

    for (s32 i = 0; i < 0xB; i++)
    {
        target->unk00 = 0.0f;
        target2->unk00 = 0;
        target++;
        target2++;
    }

    u8 value561 = action;

    if (value561 <= -1 || value561 >= 0x24)
    {
        return;
    }

    BattleActionData* target3 = action_data[value561];

    if (target3 != 0)
    {
        attack_hit_sound = target3->hit_sound;
    }
}

struct Battle291A40ObjectBits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle291A40Object
{
    u8 unk00[0x18];
    BattleApp* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle291A40ObjectBits2c unk2c_bits;
    };
    u8 unk2d[0x27];
    float unk54;
    u8 unk58[0x10];
    BattleStatus* unk68;
};

class Battle291A40Object13
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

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

    virtual s32 func_slotAC();

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x34];
    s32 unkd4;
    u8 unkd8[0x118];
    Battle291A40Object4* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x344];
    u8 unk558;
    u8 unk559[0xA];
    u8 unk563;
    u8 unk564[0x5];
    u8 unk569;
    u8 unk56a[0x9];
    u8 unk573;
    u8 unk574[0x12];
    s16 unk586;
    u8 unk588[0xF0];
    float unk678;
    u8 unk67c[0x4];
    float unk680;
    u8 unk684[0x4];
    float unk688;
    float unk68c;
    u8 unk690[0x370];
    FieldVec4A unka00;
    FieldVec4A unka10;
    u8 unka20[0x164];
    LibCharacterRecord* unkb84;
    Battle291A40Object13* unkb88;
    u8 unkb8c[0x14];
    BattleMagicCharge* unkba0;
};

struct Battle291A40Object4
{
    u8 unk00[0xC];
    Battle291A40Object15* unk0c;
    u8 unk10[0x88];
    float unk98;
    u8 unk9c[0x8];
    s32 unka4;
    u8 unka8[0x15B];
    u8 unk203;
    u8 unk204[0x4];
    s8 unk208;
};

struct Battle291A40Object15
{
    float unk00;
    float unk04;
};

struct Battle291A40Object7
{
    u8 unk00[0x10];
    s32 unk10;
    Battle258B80Object3* unk14;
    u8 unk18[0x74];
    Battle291A40Object8* unk8c[4];
    u8 unk9c[8];
    s32 unka4[1];
};

struct Battle291A40Object8Bitsd6
{
    u8 bit0 : 1;
    u8 bit1 : 1;
    u8 bit2 : 1;
    u8 bit3 : 2;
    u8 bit5 : 1;
    u8 bit6 : 2;
};

struct Battle291A40SkillTable
{
    u8 values[0x1E];
};

extern const Battle291A40SkillTable D_3DCEA0;

struct Battle291A40Object8
{
    u8 unk00[0x54];
    Battle291A40Object13* unk54;
    u8 unk58[0x7E];
    union
    {
    u8 unkd6;
    Battle291A40Object8Bitsd6 unkd6_bits;
    };
};

struct Battle291A40Object18
{
    u8 unk00[0x78];
    Battle291A40Object13* unk78[11];
};

float func_004CE4C0(void* object0, const void* object1);

s32 func_00408200(s32 value0, s32 value1, s32 value2, void* object3, void* object4, s32 value5, s32 value6, void* object7, s32 value8, s32 value9, s32 value10);

void* func_00100AC0(s32 value0, s32 value1);

/**
 * @brief Pause or resume the running animation.
 * @param self Actor.
 * @param playing Whether the animation advances.
 */
static inline void set_animation_playing(Battle291A40Object13* self, s32 playing)
{
    Battle291A40Object4* animation = self->unk1f0[self->unk213];

    if (animation != 0)
    {
        animation->unk208 = playing;
    }
}

/**
 * @brief Animation of a table.
 * @param animations Animations of the actor.
 * @param index Index.
 * @return Animation.
 */
static inline Battle291A40Object4* animation_at(Battle291A40Object4** animations, s32 index)
{
    return animations[index];
}

/**
 * @brief Section of an animation.
 * @param self Actor.
 * @param index Index of the section.
 * @return Section of the running animation, or zero when it has fewer.
 */
static inline Battle291A40Object15* get_section(Battle291A40Object13* self, s32 index)
{
    Battle291A40Object4** animations = self->unk1f0;
    Battle291A40Object4* animation = animation_at(animations, self->unk213);

    if (index >= animation->unka4)
    {
        return 0;
    }

    return &animation->unk0c[index];
}

/**
 * @brief Time to turn during a section, a quarter second at most.
 * @param section Section of the animation.
 * @return Time.
 */
static inline float turn_time(Battle291A40Object15* section)
{
    float time = D_1B6690 * (section->unk04 - section->unk00);

    if (time >= 0.25f)
    {
        time = 0.25f;
    }

    return time;
}

/**
 * @brief Turn an actor to a direction.
 * @param self Actor.
 * @param direction Direction.
 * @param time Time to take.
 */
static inline void set_heading(Battle291A40Object13* self, FieldVec4A* direction, float time)
{
    FieldVec4A heading;

    clear_vector((LibVector4*)&heading);
    func_004CEE30(&heading, direction, 0.0f);
    func_004CE4C0(&self->unka00, &heading);

    if (time == 0.0f)
    {
        self->unk688 = 0.0f;
        self->unk90 = self->unka00;
    }
    else
    {
        self->unka10 = self->unk90;
        self->unk688 = time;
        self->unk68c = 0.0f;
    }
}

/**
 * @brief Turn an actor to another one.
 * @param self Actor.
 * @param target Actor to face.
 * @param time Time to take.
 */
static inline void face_actor(Battle291A40Object13* self, Battle291A40Object13* target, float time)
{
    if (target != 0 && target != self)
    {
        FieldVec4A direction = target->unk60;

        direction.x = self->unk60.x - direction.x;
        direction.y = self->unk60.y - direction.y;
        direction.z = self->unk60.z - direction.z;
        func_004CF5E0(&direction);
        direction.x = -direction.x;
        direction.y = 0.0f;
        direction.z = -direction.z;
        direction.w = 1.0f;
        set_heading(self, &direction, time);
    }
}

/**
 * @brief Whether a slot of the skill display is in a state.
 * @param display Skill display.
 * @param slot Slot.
 * @param state State to look for.
 * @return Whether the slot is in it.
 */
static inline bool slot_is(Battle291A40Object7* display, s32 slot, s32 state)
{
    return (display->unk9c[slot] == state) & 0xFF;
}

/**
 * @brief Mark a slot's window as confirmed.
 * @param display Skill display.
 * @param slot Slot.
 * @param owner Actor that uses the skill.
 */
static inline void confirm_slot(Battle291A40Object7* display, s32 slot, Battle291A40Object13* owner)
{
    if (display->unk9c[slot] == 2 && display->unk10 != 0)
    {
        Battle291A40Object8* window = display->unk8c[slot];

        window->unk54 = owner;
        window->unkd6_bits.bit5 = 1;
    }
}

/**
 * @brief Start the skill of a slot.
 * @param display Skill display.
 * @param slot Slot.
 * @param owner Actor that uses the skill.
 * @param count Number of targets.
 * @param targets Targets.
 */
static inline void start_slot(Battle291A40Object7* display, s32 slot, Battle291A40Object13* owner, s32 count, Battle291A40Object13** targets)
{
    if (display->unk9c[slot] == 2 && display->unk10 != 0)
    {
        display->unk9c[slot] = 3;

        Battle291A40Object8* window = display->unk8c[slot];

        window->unk54 = owner;
        set_script_targets((Battle3808A0Object3*)window, count, (Battle3808A0Object*)targets);
        window->unkd6_bits.bit0 = 1;
    }
}

/**
 * @brief Free a slot of the skill display.
 * @param display Skill display.
 * @param slot Slot.
 */
static inline void clear_slot(Battle291A40Object7* display, s32 slot)
{
    if (slot > 3 || slot < 0)
    {
        return;
    }

    if (display->unk10 != 0)
    {
        display->unk8c[slot]->unkd6_bits.bit2 = 0;
        display->unk9c[slot] = 0;
    }
}

/**
 * @brief Close a slot of the skill display, whatever it is doing.
 * @param display Skill display.
 * @param slot Slot.
 */
static inline void cancel_slot(s32 slot, Battle291A40Object7* display)
{
    if (slot > 3 || slot < 0)
    {
        return;
    }

    if (display->unk9c[slot] == 1)
    {
        if (((Battle291A40Object*)g_battle)->unk68->phase == 4)
        {
            cancel_file_read(display->unk14, display->unka4[slot]);
        }
    }
    else if (display->unk9c[slot] == 2)
    {
        end_magic_script((Battle3806E0Object*)display->unk8c[slot]);
    }

    clear_slot(display, slot);
}

/**
 * @brief Whether the running animation is playing its last part.
 * @param self Actor.
 * @return Whether it is, also without an animation.
 */
static inline u8 animation_done(Battle291A40Object13* self)
{
    Battle291A40Object4* animation = self->unk1f0[self->unk213];

    if (animation == 0)
    {
        return 1;
    }

    return animation->unk203;
}

/**
 * @brief Create the effect of a skill and register it with the scene.
 * @param self Actor.
 * @return New effect, or zero.
 */
static inline BattleMagicCharge* create_effect(Battle291A40Object13* self)
{
    BattleMagicCharge* effect = new (0) BattleMagicCharge((BattleActor*)self);

    if (effect != 0)
    {
        s32 handle = battle_add_effect((Battle243E90Object3*)(((Battle291A40Object*)g_battle)->unk18->effects), effect, 1, 2);

        if (handle >= 0)
        {
            float time = (self->unk569 + 10) * self->unk680;

            if (time > 1.0f)
            {
                effect->unk5c = 1.0f / time;
            }
            else
            {
                effect->unk5c = 1.0f;
            }

            effect->pool = 2;
            effect->slot = handle;
        }
        else if (effect != 0)
        {
            effect->destroy();
            effect = 0;
        }
    }

    return (BattleMagicCharge*)effect;
}

/**
 * @brief Advance the casting of a skill.
 * @param self Actor that casts.
 * @return Nonzero once the cast is over.
 */
s32 update_skill_cast(Battle291A40Object13* self)
{
    if (((Battle291A40Object*)g_battle)->unk68->phase >= 5)
    {
        return 0;
    }

    Battle291A40SkillTable needs_enemy = D_3DCEA0;

    switch (self->unk573)
    {
    case 0:
    {
        u8 skill = self->unk563;

        if (skill > 0 && skill < 0x1E && skill != 0x11)
        {
            if (needs_enemy.values[skill] != 0)
            {
                Battle291A40Object13* target = self->unkb88;

                if (target != 0 && (((BattleActor*)target)->battle_get_side(self) & 0xFF) == (((BattleActor*)self)->battle_get_side(0) & 0xFF))
                {
                    self->unk586 = -1;
                    self->unk563 = 0;

                    return 1;
                }
            }

            self->unk586 =
                queue_magic_file((Battle264A70Object9*)((Battle291A40Object7*)((Battle291A40Object*)g_battle)->unk18->magic), (BattleActor*)self, self->unk563);

            if (self->unk586 >= 0)
            {
                self->unkd4 = -1;
                self->func_slot20(10, 0.0f, 0, 0);
                set_animation_playing(self, 0);

                if (self->unkb88 != self)
                {
                    Battle291A40Object15* section = get_section(self, 0);

                    if (section != 0)
                    {
                        face_actor(self, self->unkb88, turn_time(section));
                    }
                }

                self->unk573++;
            }

            break;
        }

        self->unk586 = -1;
        self->unk563 = 0;

        return 1;
    }

    case 1:
    {
        Battle291A40Object4* motion = self->unk1f0[self->unk213];
        float time;

        if (motion != 0)
        {
            time = motion->unk98;
        }

        if (time >= 1.0f)
        {
            s32 duration;

            if (motion != 0)
            {
                motion->unk208 = 1;
            }

            if (func_00408200(self->unk563, 1, 1, (void*)self->unkb84, 0, 0, 0, 0, 0, (s32)&duration, 0) != 0)
            {
                self->unk680 = duration / 56.0f;
            }
            else
            {
                self->unk680 = 4.25f;
            }

            self->unkba0 = create_effect(self);
            self->unk573++;
        }

        break;
    }

    case 2:
        self->unk678 += ((Battle291A40Object*)g_battle)->unk54;

        if (self->unk678 > (self->unk569 + 10) * self->unk680 && slot_is((Battle291A40Object7*)((Battle291A40Object*)g_battle)->unk18->magic, self->unk586, 2))
        {
            set_animation_playing(self, 0);
            self->unk678 = 0.0f;
            self->unk680 = 0.0f;

            if (self->unkb88 != self)
            {
                Battle291A40Object15* section = get_section(self, 2);

                face_actor(self, self->unkb88, turn_time(section));
            }

            if (self->unkba0 != 0)
            {
                release_magic_charge((Battle3A1C20Object2*)self->unkba0);
            }

            confirm_slot((Battle291A40Object7*)((Battle291A40Object*)g_battle)->unk18->magic, self->unk586, self);
            self->unk573++;
        }

        break;

    case 3:
    {
        Battle291A40Object4* motion = self->unk1f0[self->unk213];
        float time;

        if (motion != 0)
        {
            time = motion->unk98;
        }

        if (time >= 3.0f)
        {
            if (self->unkba0 != 0)
            {
                end_magic_charge((Battle3A1B60Object2*)self->unkba0);
                self->unkba0 = 0;
            }

            if (((BattleActor*)self)->can_pay_ability_points(self->unk563, 0, 0) != 0 && ((BattleActor*)self)->can_pay_ability_fury(self->unk563, 0) != 0 &&
                !(character_flags(self->unkb84) & 0x40))
            {
                if (self->func_slot6C(0x95) != 0)
                {
                    self->func_slot78(0x95);

                    if (self->func_slotAC() != 0)
                    {
                        func_00112400(D_1B65F8, 0xC, 0, 0, 0x7F, 0x40, 0);
                    }
                }

                s16 character = self->unkb84->character_id;

                if (character != 2 && character != 9)
                {
                    if (self->func_slot6C(0x91) != 0 && func_0040A970(self->unk563) != 0)
                    {
                        self->func_slot78(0x91);

                        if (self->func_slotAC() != 0)
                        {
                            func_00112400(D_1B65F8, 0xC, 0, 0, 0x7F, 0x40, 0);
                        }
                    }

                    if (self->func_slot6C(0x90) != 0 && func_0040A9B0(self->unk563) != 0)
                    {
                        self->func_slot78(0x90);

                        if (self->func_slotAC() != 0)
                        {
                            func_00112400(D_1B65F8, 0xC, 0, 0, 0x7F, 0x40, 0);
                        }
                    }
                }

                ((BattleActor*)((s32)self))->pay_ability_costs(self->unk563);
                show_technique_name((Battle2603B0Object*)(((Battle291A40Object*)g_battle)->unk18->technique_name), self, self->unk563, 0);
                set_animation_playing(self, 1);

                Battle291A40Object13* targets[11];
                s32 count = 0;

                if (self->unk563 == 3 || self->unk563 == 0x11)
                {
                    Battle291A40Object18* actors = (Battle291A40Object18*)((Battle291A40Object*)g_battle)->unk18->characters;

                    for (s32 i = 0; i < 11; i++)
                    {
                        Battle291A40Object13* target = actors->unk78[i];

                        if (target == 0 || is_out_of_battle((const BattleObjectB84*)target))
                        {
                            continue;
                        }

                        if (self->unk563 == 3)
                        {
                            if ((((BattleActor*)target)->battle_get_side(self) & 0xFF) != (((BattleActor*)self)->battle_get_side(0) & 0xFF))
                            {
                                continue;
                            }

                            if ((((BattleActor*)target)->battle_get_side(self) & 0xFF) == 1 && ((BattleActor*)target)->battle_actor_is_down())
                            {
                                continue;
                            }
                        }

                        if (self->unk563 == 0x11)
                        {
                            if ((((BattleActor*)target)->battle_get_side(self) & 0xFF) == (((BattleActor*)self)->battle_get_side(0) & 0xFF) ||
                                ((BattleActor*)target)->battle_actor_is_down())
                            {
                                continue;
                            }
                        }

                        targets[count] = target;
                        count++;
                    }
                }
                else
                {
                    count = 1;
                    targets[0] = self->unkb88;
                }

                start_slot((Battle291A40Object7*)((Battle291A40Object*)g_battle)->unk18->magic, self->unk586, self, count, targets);

                if (((Battle291A40Object*)g_battle)->unk2c_bits.bit7 == 0 && self->unk558 == ((Battle291A40Object*)g_battle)->unk68->controlled_member)
                {
                    void* camera = ((Battle291A40Object*)g_battle)->unk18->camera;

                    ((BattleCamera*)camera)->set_camera_mode(5, 0);
                    ((BattleCamera*)camera)->set_camera_framing(0, 1, 0.0f);
                }

                self->unk573++;
            }
            else
            {
                add_word_popup((s32)((Battle291A40Object*)g_battle)->unk18->word_popups, (BattleActor*)self, 1, 0, 0);

                if ((((BattleActor*)self)->battle_get_side(0) & 0xFF) == 0)
                {
                    func_00112400(D_1B65F8, 3, 0, 0, 0x7F, 0x40, 0);
                }

                cancel_slot(self->unk586, (Battle291A40Object7*)((Battle291A40Object*)g_battle)->unk18->magic);
                set_animation_playing(self, 0);
                self->unk586 = -1;
                self->unk563 = 0;
                self->unk573 += 2;
            }
        }

        break;
    }

    case 4:
    {
        Battle291A40Object7* display = (Battle291A40Object7*)((Battle291A40Object*)g_battle)->unk18->magic;
        s32 slot = self->unk586;

        if (slot_is(display, slot, 4))
        {
            clear_slot(display, slot);
            self->unk586 = -1;
            self->unk563 = 0;
            set_animation_playing(self, 0);
            self->unk573++;
        }
    }

    break;

    default:
        if (animation_done(self) == 1)
        {
            return 1;
        }

        break;
    }

    return 0;
}

/**
 * @brief Enemies are never controlled by a player.
 * @return Always 0.
 */
s32 BattleActor::is_player_controlled()
{
    BattleEnemyActor* self = (BattleEnemyActor*)this;
    return 0;
}

/**
 * @brief Enemies do not count the uses of their abilities.
 */
void BattleEnemyActor::func_00292840()
{
}

/**
 * @brief Enemies have no abilities set in slots.
 * @return Always 0.
 */
s32 BattleEnemyActor::func_00292850()
{
    return 0;
}

/**
 * @brief Fit the speed of the fall motion to the time until the actor lands.
 */
void BattleActor::set_fall_motion_speed()
{
    float scale = velocity.y;
    s32 state = 1;

    while (scale < 0.0f)
    {
        state++;
        scale += 0.98f;

        if (state >= 300)
        {
            break;
        }
    }

    reaction_motion_speed = 10.0f / state;
}

struct Battle2928D0Object3
{
    FieldVec4A unk00;
};

class Battle2928D0Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x9C];
    FieldVec4A unka0;
    u8 unkb0[0x24];
    s32 unkd4;
    u8 unkd8[0x118];
    Battle2928D0Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x31C];
    s8 unk530;
    u8 unk531[0x1];
    s8 unk532;
    u8 unk533;
    u8 unk534[0x10];
    u8 was_strengthened : 1;
    u8 has_petrify_tint : 1;
    u8 has_poison_tint : 1;
    u8 has_freeze_tint : 1;
    u8 slows_in_air : 1;
    u8 is_ready : 1;
    u8 touches_ground : 1;
    u8 ignores_gravity : 1;
    u8 unk545[0x19];
    u8 unk55e;
    u8 unk55f[0xD];
    s8 unk56c;
    s8 unk56d;
    u8 unk56e[0x5E];
    s32 unk5cc;
    u8 unk5d0[0x98];
    float unk668;
    u8 unk66c[0x3C];
    float unk6a8;
    u8 unk6ac[0x4D8];
    LibCharacterRecord* unkb84;
};

struct Battle2928D0Object
{
    u8 unk00[0x209];
    s8 unk209;
};

/**
 * @brief Throw an actor back and start the fitting motion.
 * @param self Actor that was hit.
 * @param velocity Velocity to give.
 * @param kind 1 to launch, 2 to stagger, 3 to push.
 * @param airborne Nonzero to slow the actor down in the air.
 */
void knock_back_actor(Battle2928D0Object2* self, Battle2928D0Object3* velocity, s32 kind, s32 airborne)
{
    FieldVec4A vector = velocity->unk00;
    float result = ee_abs(vector.x);
    float result2 = ee_abs(vector.z);

    if (result < 0.6f && result2 < 0.6f)
    {
        vector.x = 0.6f;
    }

    if (kind == 1 && !(vector.y < -3.0f))
    {
        vector.y = -3.0f;
    }

    if ((kind == 2 || kind == 3) && vector.y < -3.0f)
    {
        vector.y = 0.0f;
    }

    self->slows_in_air = airborne;
    bool state6 = false;

    if ((!(read_character_flags(self->unkb84) & 1) && read_character_flags(self->unkb84) & 0x26) || self->unk5cc & 0x1F || self->unk55e == 0x10)
    {
        state6 = true;
    }

    if (!state6 && !(self->unk6a8 <= 0.0f))
    {
        self->unk533 = 1;
    }

    if (kind != 1 && self->unk533 != 0)
    {
        vector.y = 0.0f;
    }

    s32 state5 = 1;
    self->unka0 = vector;
    self->unk56d = 0;
    self->unk56c = kind;
    self->unk532 = 1;
    self->unk530 = 0;

    switch (kind)
    {
    case 1:
        float scale = self->unka0.y;

        while (scale < 0.0f)
        {
            state5++;
            scale += 0.98f;

            if (state5 > 0x12B)
            {
                break;
            }
        }

        self->unk668 = 10.0f / state5;
        self->touches_ground = 0;
        self->unk533 = 0;

        if (!state6)
        {
            self->unkd4 = -1;
            self->func_slot20(8, 0.0f, 0, 0);
        }

        break;
    case 2:
        self->unk668 = 1.0f;

        if (vector.y <= -3.0f)
        {
            self->touches_ground = 0;
        }

        if (!state6)
        {
            self->unkd4 = -1;
            s32 state3 = 0x21;

            switch (self->unk533)
            {
            case 0:
                state3 = 7;
                break;
            }

            self->func_slot20(state3, 0.0f, 0, 0);
            Battle2928D0Object* motion = self->unk1f0[self->unk213];

            if (motion != 0)
            {
                motion->unk209 = 1;
                return;
            }
        }

        break;
    case 3:
        if (!state6)
        {
            self->unkd4 = -1;
            s32 state4 = 0x22;

            switch (self->unk533)
            {
            case 0:
                state4 = 9;
                break;
            }

            self->func_slot20(state4, 0.0f, 0, 0);
            Battle2928D0Object* motion2 = self->unk1f0[self->unk213];

            if (motion2 != 0)
            {
                motion2->unk209 = 1;
            }
        }

        break;
    }
}
