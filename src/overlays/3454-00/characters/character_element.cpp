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
struct Battle270480Object4;
struct Battle272A10Object;
struct Battle2901D0Object2;
struct Battle2901D0Object3;
struct Battle290440Object;
struct Battle290590Object2;
struct Battle291A40Object15;
struct Battle291A40Object18;
struct Battle291A40Object4;
class Battle291A40Object5;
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
 * @param self Actor that uses the ability.
 * @param ability Ability number.
 */
void pay_ability_costs(BattleActor* self, s32 ability)
{
    s32 hp_cost;
    s32 mp_cost;
    float fury_cost;
    can_pay_ability_points(self, ability, (Battle2901D0Object2*)&hp_cost, (Battle2901D0Object3*)&mp_cost);
    can_pay_ability_fury((BattleActor*)(Battle290440Object*)self, ability, &fury_cost);
    battle_actor_use_fury(self, fury_cost);
    LibCharacterRecord* record = self->record;

    if (hp_cost > 0)
    {
        lower_hp(record, character_hp(record) - hp_cost);
    }

    if (mp_cost > 0)
    {
        lower_mp(record, character_mp(record) - mp_cost);
    }

    void* equipment = (void*)self->get_equipment();

    if (equipment != 0)
    {
        ((LibCharacterEquipment*)equipment)->func_00409DA0(self->record->character_id, ability, 1, 0);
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
 * @param self Actor that uses the ability.
 * @param ability Ability number.
 * @param hp_cost_out Receives the HP cost, or null.
 * @param mp_cost_out Receives the MP cost, or null.
 * @return 1 if both can be paid, otherwise 0.
 */
s32 can_pay_ability_points(BattleActor* self, s32 ability, Battle2901D0Object2* hp_cost_out, Battle2901D0Object3* mp_cost_out)
{
    s32 hp_cost;
    s32 mp_cost;
    LibCharacterRecord* record = self->record;

    if (!!func_004095C0(ability, record, (void*)self->get_equipment(), &mp_cost, &hp_cost, 0, 0, 0, 0, 0, 0))
    {
        if (!(self->free_mp_cost_timer <= 0.0f))
        {
            mp_cost = 0;
        }

        if (!(self->free_hp_cost_timer <= 0.0f))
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

        LibCharacterRecord* current_record = self->record;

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
 * @param self Actor that uses the ability.
 * @param ability Ability number.
 * @param cost_out Receives the scaled fury cost, or null.
 * @return Nonzero if it can be paid.
 */
s32 can_pay_ability_fury(BattleActor* self, s32 ability, void* cost_out)
{
    s32 cost;
    void* record = self->record;

    if (!!func_004095C0(ability, (LibCharacterRecord*)record, (void*)self->get_equipment(), 0, 0, 0, &cost, 0, 0, 0, 0))
    {
        return can_pay_fury(self, (Battle290620Object2*)cost_out, cost, 1.0f);
    }

    return 1;
}

/**
 * @brief Take fury from an actor. The rest stays between zero and the maximum.
 * @param self Actor to change.
 * @param amount Fury to take; nothing happens for zero and less.
 */
void battle_actor_use_fury(BattleActor* self, float amount)
{
    if (!(amount <= 0.0f))
    {
        LibCharacterRecord* record = self->record;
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

    return can_pay_fury((BattleActor*)self, (Battle290620Object2*)cost, (float)(u32)target->unk01, rate);
}

struct Battle290620Object2
{
    float unk00;
};

/**
 * @brief Scale a fury cost by an actor's abilities and test it.
 * @param self Actor to test.
 * @param cost Output scaled cost, or null.
 * @param amount Base cost.
 * @param rate Factor for the cost.
 * @return 1 if the actor has enough fury, otherwise 0.
 */
s32 can_pay_fury(BattleActor* self, Battle290620Object2* cost, float amount, float rate)
{

    if (amount == 0.0f)
    {
        if (cost != 0)
        {
            cost->unk00 = 0.0f;
        }

        return 1;
    }

    if (self->get_tactical_skill_state(4) != 0)
    {
        amount *= 3.0f;
    }

    if (self->get_tactical_skill_state(3) != 0)
    {
        amount *= 0.5f;
    }

    amount += self->fury_cost_bonus;
    amount *= rate * ((float)(u32)self->fury_cost_rate / 256.0f);

    if (amount < 1.0f)
    {
        amount = 1.0f;
    }

    if (cost != 0)
    {
        cost->unk00 = amount;
    }

    if (0.0625f * self->record->scaled_fury - amount < 0.0f)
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
 * @param self Actor to defeat.
 * @param force Nonzero to skip the resistance.
 * @param rate Factor for the experience.
 * @return Nonzero if the actor lost all HP.
 */
s32 try_instant_defeat(BattleActor* self, s32 force, float rate)
{
    if (battle_actor_is_down(self))
    {
        return 0;
    }

    if (is_out_of_battle((const BattleObjectB84*)self))
    {
        return 0;
    }

    if (g_battle->unk2c_bits.is_versus != 0)
    {
        return 0;
    }

    if (force == 0)
    {
        if (is_status_immune((const BattleObjectB84*)self) || is_actor_invincible(self) != 0)
        {
            self->unk543_bits.is_countered = 0;
            return 0;
        }

        if (self->defeat_resistance > func_0010CAA0(0xFF))
        {
            self->unk543_bits.is_countered = 0;
            return 0;
        }

        if (self->factor_flags & 0x100000)
        {
            return 0;
        }
    }

    lower_hp(self->record, 0);

    if (battle_get_side(self, 0) == 1)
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
        s32 experience = scale * (character_experience(self->record) / 256);
        experience += scale * (character_experience(self->record) % 256) / 256;
        set_character_experience(self->record, experience);
    }

    return 1;
}

/**
 * @brief Return the flags that keep an actor from acting.
 * @param self Actor to test.
 * @return Flags, or 0 if it can act.
 */
u8 get_actor_disable_flags(BattleActor* self)
{
    return (self->disable_flags & 0x1F) != 0;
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
 * @param self Actor to test.
 * @return True while the timer runs.
 */
bool func_00290C00(BattlePlayerActor* self)
{
    return self->attack_ban_timer > 0.0f;
}

/**
 * @brief Return whether an actor cannot be hit at the moment.
 * @param self Actor to test.
 * @return Nonzero if it cannot.
 */
s32 is_actor_invincible(BattleActor* self)
{
    if (!(self->brief_invincibility_timer <= 0.0f) || !(self->down_invincibility_timer <= 0.0f) || !(self->invincibility_timer <= 0.0f))
    {
        return 1;
    }

    if (!(self->attack_ban_timer <= 0.0f) || !(self->doom_timer <= 0.0f))
    {
        return 1;
    }

    return (self->factor_flags3 & 0x7000) != 0;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return whether an enemy is able to cast a skill now.
 * @param self Enemy to test.
 * @return Nonzero if it is.
 */
s32 can_enemy_cast(BattleEnemyActor* self)
{
    if (self->unk540_bits.ignores_gravity == 0 || !!battle_actor_is_down(self))
    {
        return 0;
    }

    LibCharacterRecord* target = self->record;

    if (character_mp(target) <= 0 || self->state == 0xB || character_flags(target) & 0x40)
    {
        return 0;
    }

    return 1;
}
#pragma pop

struct Battle290E00Object
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Return whether an actor has less than 30 percent of its HP.
 * @param self Actor to test, or null.
 * @return 1 if it has, or without an actor.
 */
s32 is_hp_low(Battle290E00Object* self)
{
    if (self == 0)
    {
        return 1;
    }

    LibCharacterRecord* target = self->unkb84;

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
 * @param self Actor to test, or null.
 * @return 1 if it is, otherwise 0.
 */
u8 battle_actor_is_down(BattleActor* self)
{
    if (self == 0)
    {
        return 1;
    }

    LibCharacterRecord* record = self->record;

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

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Wait a few frames for a new actor to be set up, then fade it in.
 * @param self Actor that appears.
 */
void update_actor_appearance(BattleEnemyActor* self)
{
    Battle2910F0Object3 data;
    FieldVec4A vector;
    float scale;

    if (self->appearance_delay > 0)
    {
        self->appearance_delay--;
        s32 count = self->appearance_delay;

        if (count == 3)
        {
            battle_effect_body_set_visible(self, 1);
            data.unk00 = 1.0f;
            data.unk04 = 1.0f;
            data.unk08 = 1.0f;
            data.unk0c = 0;
            battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&data);
            set_model_render_mode((Battle270480Object4*)self, 2);
        }
        else if (count == 2)
        {
            create_tint_palettes((Battle281180Object14*)self);
        }
        else if (count == 0)
        {
            if (self->is_enemy == 0)
            {
                s32 result = character_flags(self->record);

                if (result & 2)
                {
                    paralyze_actor((Battle294670Object2*)self, 1);
                }

                if (result & 4)
                {
                    petrify_actor((Battle293600Object2*)self, 1);
                }

                if (result & 8)
                {
                    poison_actor((Battle292EA0Object2*)self, 1);
                }
            }
        }

        return;
    }

    bool state = 0;
    scale = self->action_timer;

    if (g_battle->unk2c_bits.is_versus != 0 || (self->is_enemy == 1 && g_battle->status->unk08_bits.has_boss != 0))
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
    battle_effect_body_set_color((Battle270810Object6*)self, &vector);

    if (state)
    {
        set_model_render_mode((Battle270480Object4*)self, 0);
        scale = 0.0f;
        self->unk540_bits.has_experience_bonus = 1;
        self->life_step++;
    }

    self->action_timer = scale;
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
 * @param self Actor to set up.
 */
void start_actor_downed(BattleActor* self)
{
    Battle291330Object2 velocity;

    if (self->is_enemy == 0)
    {
        if (character_flags(self->record) & 1)
        {
            self->collision_flags = 0;
            velocity.unk04 = -0.5f;
            velocity.unk0c = 1.0f;
            velocity.unk00 = 0;
            velocity.unk08 = 0;
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)&velocity, 1, 1);
            battle_actor_set_state((Battle2A0720Object4*)self, 6);
            self->next_state = 8;
            self->unk541_bits.overrides_silent_hit = 1;
        }
    }

    self->unk540_bits.silent_hit = 1;
}

class Battle291410Object2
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
    FieldVec4A unk90;
    u8 unka0[0x484];
    s8 unk524;
    u8 unk525[0x1B];
    union
    {
    u8 unk540;
    BattleFlagBits unk540_bits;
    };
    union
    {
    u8 unk541;
    BattleFlagBits unk541_bits;
    };
    u8 unk542[0x3];
    union
    {
    u8 unk545;
    BattleFlagBits unk545_bits;
    };
    u8 unk546[0x13];
    u8 unk559;
    u8 unk55a[0x19];
    u8 unk573;
    u8 unk574[0x110];
    float unk684;
    float unk688;
    s32 unk68c;
    u8 unk690[0x1C];
    float unk6ac;
    u8 unk6b0[0x350];
    FieldVec4A unka00;
    FieldVec4A unka10;
};

float func_004CE4C0(void* object0, const void* object1);

void set_model_render_mode(Battle270480Object4* self, u8 value);

/**
 * @brief Let an actor leave the battle: turn it around, wait, and fade it out.
 * @param self Actor that leaves.
 * @return Nonzero once it is gone.
 */
u8 update_escape(Battle291410Object2* self)
{
    FieldVec4A vector;
    FieldVec4A vector2;
    FieldVec4A vector3;
    FieldVec4A vector4;
    u8 state2 = 0;

    if (g_battle->get_unk68()->phase >= 5 && (g_battle->status->unk07 & 7) != 2)
    {
        self->func_slot20(0, 0.0f, 0, 0);
    }
    else
    {
        switch (self->unk573)
        {
        case 0:
            func_004CDA40(&vector2, &self->unk90);
            vector2.y -= 3.1415927f;
            func_004CE4C0(&vector, &vector2);
            self->unka00 = vector;
            self->unka10 = self->unk90;
            self->unk688 = 0.25f;
            self->unk68c = 0;

            if (self->unk559 == 0 && !(self->unk541 & 1) && g_battle->status->phase < 5)
            {
                play_escape_voice((BattleActor*)self);
                self->unk541_bits.ignores_invincibility = 1;
            }

            self->unk573++;
        case 1:
            self->unk6ac -= g_battle->frame_step;

            if (self->unk6ac <= 0.0f)
            {
                self->unk684 = 1.0f;
                self->unk524 = 3;
                vector3.x = 1.0f;
                vector3.y = 1.0f;
                vector3.z = 1.0f;
                vector3.w = 1.0f;
                battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&vector3);
                set_model_render_mode((Battle270480Object4*)self, 2);
                self->unk540_bits.is_countered = 1;
                self->unk573++;
            }

            break;
        case 2:
            vector4.w = self->unk684;
            vector4.x = 1.0f;
            vector4.y = 1.0f;
            vector4.z = 1.0f;
            battle_effect_body_set_color((Battle270810Object6*)self, (const FieldVec4A*)&vector4);

            {
                self->unk684 -= 0.03f * (float)g_battle->frame_step;
            }

            if (self->unk684 <= 0.0f)
            {
                self->unk684 = 0.0f;
                self->unk524 = 0;
                set_model_render_mode((Battle270480Object4*)self, 0);
                battle_effect_body_set_visible((BattleEffectBody*)self, 0);
                self->unk573++;
            }

            break;
        default:
            s32 done = 1;
            state2 = done;
            self->unk545_bits.overrides_silent_hit = done;
            self->unk545_bits.ignores_invincibility = done;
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
    BattleFlagBits unk542;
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

void battle_apply_attack_hit(BattleActor* self, BattleActor* target, const FieldVec4A* hit, s32 kind, s32 index, const FieldVec4A* origin, s32 power,
                             Battle298760Skill* skill, u8 value2);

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
    if (self->unk542.has_experience_bonus != 0)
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
                    battle_apply_attack_hit((BattleActor*)self, (BattleActor*)target, (const FieldVec4A*)&hits[i], 1, self->unk561, 0, angle, 0, 0);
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
 * @param self Attacker.
 */
void clear_actor_attack_hits(BattleActor* self)
{
    Battle2919A0Object* target = (Battle2919A0Object*)&self->hit_timers;
    Battle2919A0Object2* target2 = (Battle2919A0Object2*)&self->hit_counts;

    for (s32 i = 0; i < 0xB; i++)
    {
        target->unk00 = 0.0f;
        target2->unk00 = 0;
        target++;
        target2++;
    }

    u8 value561 = self->action;

    if (value561 <= -1 || value561 >= 0x24)
    {
        return;
    }

    BattleActionData* target3 = self->action_data[value561];

    if (target3 != 0)
    {
        self->attack_hit_sound = target3->hit_sound;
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
    BattleData_18* unk18;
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
    Battle291A40Object5* unkba0;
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

class Battle291A40Object5
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    u8 unk04[0x10];
    s32 unk14;
    s32 unk18;
    u8 unk1c[0x40];
    float unk5c;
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
static inline Battle291A40Object5* create_effect(Battle291A40Object13* self)
{
    Battle291A40Object5* effect = (Battle291A40Object5*)func_00100AC0(0x68, 0);

    if (effect != 0)
    {
        effect = (Battle291A40Object5*)(s32)func_003A3460((Battle3A3460Object2*)effect, (BattleActor*)self);
    }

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

            effect->unk14 = 2;
            effect->unk18 = handle;
        }
        else if (effect != 0)
        {
            effect->func_slot10();
            effect = 0;
        }
    }

    return effect;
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

                if (target != 0 && (battle_get_side((BattleActor*)target, self) & 0xFF) == (battle_get_side((BattleActor*)self, 0) & 0xFF))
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

            if (can_pay_ability_points((BattleActor*)self, self->unk563, 0, 0) != 0 && can_pay_ability_fury((BattleActor*)self, self->unk563, 0) != 0 &&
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

                pay_ability_costs((BattleActor*)((s32)self), self->unk563);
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
                            if ((battle_get_side((BattleActor*)target, self) & 0xFF) != (battle_get_side((BattleActor*)self, 0) & 0xFF))
                            {
                                continue;
                            }

                            if ((battle_get_side((BattleActor*)target, self) & 0xFF) == 1 && battle_actor_is_down((BattleActor*)target))
                            {
                                continue;
                            }
                        }

                        if (self->unk563 == 0x11)
                        {
                            if ((battle_get_side((BattleActor*)target, self) & 0xFF) == (battle_get_side((BattleActor*)self, 0) & 0xFF) ||
                                battle_actor_is_down((BattleActor*)target))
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

                    set_camera_mode((Battle2492C0Object6*)camera, 5, 0);
                    set_camera_framing((BattleCamera*)camera, 0, 1, 0.0f);
                }

                self->unk573++;
            }
            else
            {
                add_word_popup((s32)((Battle291A40Object*)g_battle)->unk18->word_popups, (BattleActor*)self, 1, 0, 0);

                if ((battle_get_side((BattleActor*)self, 0) & 0xFF) == 0)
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
 * @param self Enemy.
 */
void func_00292840(BattleEnemyActor* self)
{
}

/**
 * @brief Enemies have no abilities set in slots.
 * @param self Enemy to read.
 * @return Always 0.
 */
s32 func_00292850(BattleEnemyActor* self)
{
    return 0;
}

/**
 * @brief Fit the speed of the fall motion to the time until the actor lands.
 * @param self Actor that falls.
 */
void set_fall_motion_speed(BattleActor* self)
{
    float scale = self->velocity.y;
    s32 state = 1;

    if (scale < 0.0f)
    {
    loop_2:
        state++;
        scale += 0.98f;

        if (state < 300)
        {
            if (scale < 0.0f)
            {
                goto loop_2;
            }
        }
    }

    self->reaction_motion_speed = 10.0f / state;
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
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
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

    self->unk544_bits.slows_in_air = airborne;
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
        self->unk544_bits.touches_ground = 0;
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
            self->unk544_bits.touches_ground = 0;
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
