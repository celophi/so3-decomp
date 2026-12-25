#include "overlays/3454-00/characters/player_actions.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_item_effects.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_player_actor.h"
#include "overlays/3454-00/characters/ally_plan.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_equipment.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_status.h"
#include "overlays/3454-00/characters/character_update.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/player_character.h"
#include "overlays/3454-00/characters/skill_start_effect.h"
#include "overlays/3454-00/interface/bonus_announcement.h"
#include "overlays/3454-00/interface/camera_motion.h"
#include "overlays/3454-00/interface/technique_name.h"

class BattleActor;
struct ResidentSoundEmitter;

class BattlePlayerActor;

struct Battle2497F0Object2;
class Battle2763F0Object;
struct Battle2763F0Object2;
struct Battle277C90Object2;
struct Battle277C90Object6;
struct Battle277C90Object7;
struct Battle278710Object;
class Battle278710Object2;
struct Battle278C40Object;
class Battle287720Object11;
struct Battle2884C0Actor;
struct Battle290620Object2;
class Battle291410Object2;
struct Battle2916B0Object4;
class Battle291A40Object13;
class Battle2A7900Object8;

extern u8 D_3DD1D0[];

s32 func_0010CF80();

s32 func_00407FC0(void* object0, s32 value1);

void func_00409DA0(void* object0, s32 value1, s32 value2, s32 value3, s32 value4);

/** @brief Update the state in which a character casts a spell. */
void BattlePlayerActor::update_cast()
{
    if (update_skill_cast((Battle291A40Object13*)this))
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
    }
}

/**
 * @brief Start to cast a spell on a target, unless attacks are banned.
 * @param self Caster.
 * @param target Target actor.
 * @param ability Ability number of the spell.
 */
void start_cast_on_target(BattleActor* self, s32 target, s8 ability)
{
    if (self->attack_ban_timer <= 0.0f)
    {
        clear_vector((LibVector4*)&self->destination);
        self->target = (BattleActor*)target;
        self->cast_ability = ability;
        battle_actor_set_state((Battle2A0720Object4*)self, 0xB);
    }
}

class Battle277C90Object4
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x3B];
    s8 unk55f;
    u8 unk560[0x6];
    s8 unk566;
    u8 unk567[0x1C9];
    float unk730;
    u8 unk734[0x2FC];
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
    u8 unkaf0[16];
    u8 unkb00[132];
    Battle277C90Object7* unkb84;
    Battle277C90Object5* unkb88;
    u8 unkb8c[0x6C];
    Battle277C90Object6* unkbf8[54];
    u8 unkcd0[0x2];
    u8 unkcd2;
    u8 unkcd3[0x3];
    s8 unkcd6;
    s8 unkcd7;
    s8 unkcd8;
    s8 unkcd9;
    u8 unkcda[0x2];
    s8 unkcdc;
    s8 unkcdd;
    u8 unkcde[0x2];
    u8 unkce0;
    u8 unkce1;
    u8 unkce2[0x76];
    void* unkd58;
    u8 unkd5c[0x30];
    s32 unkd8c[1];

    /** @brief Character record. */
    Battle277C90Object7* get_unkb84() const
    {
    return unkb84;
    }
};

struct Battle277C90Object5
{
    u8 unk00[0x60];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
};

struct Battle277C90Object7
{
    s16 unk00;
};

struct Battle277C90Object6
{
    u8 unk00[0x14];
    u16 unk14;
    u16 unk16;
};

struct Battle277C90Object
{
    u8 unk00[0x4];
    Battle277C90Object2* unk04;
};

struct Battle277C90Object2
{
    u8 unk00[0x26];
    u8 unk26[1];
    u8 unk27;
    u8 unk28[0x7C];
    u16 unka4;
    u16 unka6;
};

u16 func_00457470(u16 value0, void* object1, s32 value2);

/**
 * @brief Whether the ability in a slot can be used.
 * @param self Actor.
 * @param slot Ability slot.
 * @param reason Cleared when given.
 * @return Non-zero when it can be used.
 */
static inline s32 can_use_slot(Battle277C90Object4* self, s32 slot, s32* reason)
{
    s32 cost;
    s32 cost2;

    if (reason != 0)
    {
        *reason = 0;
    }

    if (slot < 0 || slot >= 6)
    {
        return 0;
    }

    s32 ability = self->unkd8c[slot];

    if (ability <= 0 || ability > 0x8E)
    {
        return 0;
    }

    if (func_004095C0(ability, self->get_unkb84(), self->unkd58, 0, 0, 0, &cost, 0, &cost2, 0, 0) != 0)
    {
        if (slot == 2 || slot == 3)
        {
            cost = cost2;
        }

        return (u8)can_pay_fury((BattleActor*)self, 0, cost, 1.0f);
    }

    return 0;
}

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle277C90Object4* self, Battle277C90Object5* other)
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
static inline void set_heading(Battle277C90Object4* self)
{
    FieldVec4A direction;
    vu0_difference_xyz(&direction, self->unkaf0, self->unkb00);
    self->unkaac = 0.0f;
    self->unkaa8 = func_00142148(direction.z, direction.x);
}

/**
 * @brief Point an actor at its destination and start its movement.
 * @param self Actor.
 */
static inline void start_moving(Battle277C90Object4* self)
{
    set_heading(self);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, 1);
}

/**
 * @brief Read a battle setting when the settings pass their checksum.
 * @param settings Battle settings.
 * @return Setting, or zero for a failed checksum.
 */
static inline u8 read_setting(Battle277C90Object2* settings)
{
    u16 checksum = settings->unka4;

    if (checksum != (func_00457470(settings->unka6, settings->unk26, (u8*)&settings->unka4 - settings->unk26) & 0xFFFF))
    {
        return 0;
    }

    return settings->unk27;
}

/**
 * @brief Start a skill on a target, or walk up to the target first when it is out of reach.
 * @param self Character that attacks.
 * @param target Target of the skill.
 * @param action Skill; 0xC, 0xD and everything from 0x12 use the ability of the current slot.
 * @return Nonzero if the skill or the walk was started.
 */
s32 func_00277C90(Battle277C90Object4* self, Battle277C90Object5* target, s32 action)
{
    if (target == 0)
    {
        return 0;
    }

    if (battle_actor_is_down((BattleActor*)target))
    {
        return 0;
    }

    if (!(self->unk730 <= 0.0f))
    {
        return 0;
    }

    if (battle_get_side((BattleActor*)target, self) == 0)
    {
        return 0;
    }

    if (action <= -1 || action >= 0x24)
    {
        return 0;
    }

    self->unkcd7 = 0;
    self->unkcd8 = 0;
    self->unkcd9 = 0;
    self->unkcdc = 0;
    self->unkcdd = 0;

    if (action >= 0x12 || action == 0xC || action == 0xD)
    {
        s32 slot = self->unkce0;

        if (can_use_slot(self, slot, 0) == 0)
        {
            return 0;
        }

        if (can_pay_slot_cost((Battle275CA0Object*)self, slot, 0, 0) == 0)
        {
            return 0;
        }

        self->unkce1 = slot;

        if (slot == 2 || slot == 3)
        {
            self->unkcd6 = 1;
        }
        else
        {
            self->unkcd6 = 0;
        }
    }
    else if (can_pay_attack_fury((Battle290590Object3*)self, action, 0, 0, roll_attack_effects((Battle274A90Object3*)self, action, 1)) == 0)
    {
        return 0;
    }

    clear_vector((LibVector4*)&self->unka30);
    self->unkb88 = target;
    float gap = get_gap(self, target);
    Battle277C90Object6* skill;

    if ((self->unkb84->unk00 == 2 && action >= 0x12) || (self->unkb84->unk00 == 9 && action >= 0x17))
    {
        skill = 0;
    }
    else
    {
        skill = self->unkbf8[action];
        self->func_slot84(action & 0xFF);
    }

    bool in_reach;

    if (skill == 0 || (skill->unk14 * 8 <= gap && !(skill->unk16 * 8 < gap)) || (self->unkcd2 != 0 && read_setting(((Battle277C90Object*)g_battle)->unk04)))
    {
        in_reach = true;
    }
    else
    {
        in_reach = false;
    }

    if (action >= 0x12)
    {
        if (in_reach)
        {
            battle_actor_set_state((Battle2A0720Object4*)self, 10);
            self->func_slot104();
        }
        else
        {
            start_moving(self);
            self->unk55f = 10;
        }
    }
    else if (in_reach)
    {
        battle_actor_set_state((Battle2A0720Object4*)self, 5);
        self->func_slot100();
    }
    else
    {
        start_moving(self);
        self->unk55f = 5;
    }

    return 1;
}

/** @brief Do nothing while a character is defeated. */
void BattlePlayerActor::update_defeated()
{
}

/** @brief Update a push and go back to standing once it is over. */
void BattlePlayerActor::update_pushed()
{
    if (update_hit_reaction(this))
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
    }
}

/** @brief Update a hit reaction or a launch and go back to standing once it is over. */
void BattlePlayerActor::update_hurt()
{
    u8 is_over;

    if (knockback_kind == 1)
    {
        is_over = update_launch();
    }
    else
    {
        is_over = update_hit_reaction(this);
    }

    if (is_over & 0xFF)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
    }
}

/**
 * @brief Test the hits of the current action until its motion ends, then start the next state.
 * @param self Character.
 * @return 1 while the motion runs, 0 once it has ended.
 */
s32 update_player_action(BattleActor* self)
{
    u8 is_finished;
    BattleBodyPart* motion = self->part_set.parts[self->part_set.index];

    if (motion == 0)
    {
        is_finished = 1;
    }
    else
    {
        is_finished = motion->is_finished;
    }

    if ((is_finished & 0xFF) == 1)
    {
        self->start_next_state();
        return 0;
    }

    test_attack_hits((Battle2916B0Object4*)self);
    return 1;
}

/** @brief Update the hit windows of a character's attack until its motion ends. */
void BattlePlayerActor::update_attack()
{
    u8 state;
    BattleBodyPart* motion = part_set.parts[part_set.index];

    if (motion == 0)
    {
        state = 1;
    }
    else
    {
        state = motion->is_finished;
    }

    if ((state & 0xFF) == 1)
    {
        start_next_state();
        return;
    }

    test_attack_hits((Battle2916B0Object4*)this);
}

class Battle2783A0Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot68(void* value0, s32 value1);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
};

/**
 * @brief Pay the fury for a step of a skill and show the effect of a changed cost.
 * @param self Character that attacks.
 * @param skill Skill number.
 * @param step Step of the skill.
 * @param can_extend Nonzero to allow the longer version of the skill.
 * @return Nonzero if there was enough fury.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
s32 pay_skill_step_fury(BattlePlayerActor* self, s32 skill, s32 step, s32 can_extend)
{
    float scale;
    FieldVec4A vector;
    s32 state = step;

    if (can_extend != 0 && self->func_slot7C() != 0)
    {
        state++;
    }

    float result = roll_attack_effects((Battle274A90Object3*)self, skill, 0);

    if (can_pay_attack_fury((Battle290590Object3*)self, skill, state, &scale, result) != 0)
    {
        if (result != 1.0f)
        {
            self->add_ability_use(0x8D);

            if (self->is_player_controlled() != 0)
            {
                resident_sound_play(g_sound, 0xC, 0, 0, 0x7F, 0x40, 0);
            }

            self->chain_flags |= 0x100;
            self->chain_flags |= 0x100;
            Battle2783A0Object* target = (Battle2783A0Object*)new (0) BattleCommonModelEffect;

            if (target != 0)
            {
                vector = self->position;
                vector.y -= 0.5f * self->height;

                if (target->func_slot68(&vector, 0x2F) == 0 && target != 0)
                {
                    target->func_slot08(1);
                }
            }
        }

        battle_actor_use_fury(self, scale);
        return 1;
    }

    return 0;
}

/**
 * @brief Return whether the ability in use comes from one of the slots 2 and 3.
 * @param actor Character.
 * @return Nonzero if it does.
 */
u8 uses_player_long_slot(const void* actor)
{
    const ByteGetterOwnertext_0026E060* receiver = (const ByteGetterOwnertext_0026E060*)actor;
    return receiver->unkcd6;
}

/**
 * @brief Check whether the player pressed a button that continues a chain.
 * @param self Character that attacks.
 * @param skill Next skill; negative to fail without a sound.
 * @param step Step of the skill.
 * @param buttons Buttons that count; 0 to pick them.
 * @return Nonzero if the chain goes on.
 */
s32 check_chain_input(BattlePlayerActor* self, s32 skill, s32 step, u32 buttons)
{
    s32 state;
    s32 state4 = step;
    s32 state6 = buttons;
    s32 state5 = skill;

    if (state6 <= 0)
    {
        bool state2 = 0;

        if (state6 <= -10)
        {
            state2 = 1;
        }

        if (self->func_slot7C() != 0)
        {
            if (!state2)
            {
                state6 = 2;
            }
            else
            {
                state6 = 0x20;
            }

            state4++;
        }
        else if (!state2)
        {
            state6 = 1;
        }
        else
        {
            state6 = 0x10;
        }
    }

    bool state3 = 1;

    if (self->buttons & state6)
    {
        if (state5 < 0)
        {
            state5 = -state5;
            state3 = 0;
        }

        if (can_pay_attack_fury((Battle290590Object3*)self, state5, state4, &state, roll_attack_effects((Battle274A90Object3*)self, state5, 1)) != 0)
        {
            self->is_chain_window_open = 0;
            return 1;
        }

        if (self->player_controlled != 0 && state3)
        {
            resident_sound_play(g_sound, 0x11, 0, 0, 0x7F, 0x40, 0);
        }
    }

    self->is_chain_window_open = 1;
    self->expected_chain_buttons = state6;
    return 0;
}

class Battle278710Object4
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

    virtual void func_slot38(s32 value0, s32 value1);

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

    virtual s32 func_slot7C();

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

    virtual s16 func_slotC8();

    virtual void func_slotCC();

    virtual void func_slotD0();

    u8 unk04[0x1EC];
    Battle278710Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x35C];
    s8 unk570;
    s8 unk571;
    s8 unk572;
    s8 unk573;
    u8 unk574[0x104];
    s32 unk678;
    s32 unk67c;
    s32 unk680;
    s32 unk684;
    u8 unk688[0x4FC];
    void* unkb84;
    void* unkb88;
    u8 unkb8c[0x14B];
    u8 unkcd7;
    s8 unkcd8;
    u8 unkcd9[0x3];
    s8 unkcdc;
    u8 unkcdd[0x1];
    s8 unkcde;
    u8 unkcdf[0x1];
    s8 unkce0;
    u8 unkce1[0x2];
    u8 unkce3;
    u8 unkce4[0x2];
    s8 unkce6;
    u8 unkce7;
    u8 unkce8[0x68];
    Battle277C90Object5* unkd50;
    u8 unkd54[0x38];
    s32 unkd8c[18];
    s32 unkdd4;
    u8 unkdd8[0x4];
    s32 unkddc;
};

struct Battle278710Object
{
    u8 unk00[0x74];
    Battle278710Object2* unk74;
    u8 unk78[0x18];
    float unk90;
};

class Battle278710Object2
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

    virtual void func_slot50(float* value0, float value1);
};

s32 select_slot_ability(Battle2763F0Object* self, u8 buttons, Battle2763F0Object2* target, bool value3);

/**
 * @brief Read the frame a running animation has reached.
 * @param animation Animation.
 * @return Frame.
 */
static inline float animation_frame(Battle278710Object* animation)
{
    float frame = 0.0f;

    if (animation->unk74 != 0)
    {
        animation->unk74->func_slot50(&frame, animation->unk90);
    }

    return frame;
}

/**
 * @brief Read the frame the actor's animation has reached.
 * @param self Actor.
 * @return Frame, or zero without an animation.
 */
static inline float current_frame(Battle278710Object4* self)
{
    Battle278710Object* animation = self->unk1f0[self->unk213];

    if (animation == 0)
    {
        return 0.0f;
    }

    return animation_frame(animation);
}

/**
 * @brief Stop the four timed effects of an actor.
 * @param self Actor.
 */
static inline void reset_timers(Battle278710Object4* self)
{
    self->unk570 = 0;
    self->unk678 = 0;
    self->unk571 = 0;
    self->unk67c = 0;
    self->unk572 = 0;
    self->unk680 = 0;
    self->unk573 = 0;
    self->unk684 = 0;
}

/**
 * @brief Show the length of a chain above an actor.
 * @param effects Effects of the scene.
 * @param self Actor.
 * @param count Length.
 */
static inline void show_chain(void* effects, Battle278710Object4* self, s32 count)
{
    add_word_popup((s32)effects, (BattleActor*)self, 4, self->func_slotC8(), count);
}

/**
 * @brief Make a chain of abilities one longer.
 * @param self Actor.
 */
static inline void extend_chain(Battle278710Object4* self)
{
    s32 count = self->unkce7 + 1;

    if (count > 99)
    {
        count = 99;
    }

    self->unkce7 = count;

    s32 bonus = func_00407FC0(self->unkb84, count);

    self->unkcde = (bonus + 0x2D) ^ 0xC7;
    self->unkce6 = (bonus + 0x71) ^ 0x32;
    show_chain(g_battle->app->word_popups, self, count);
    func_00112400(D_1B65F8, 0x11, 0, 0, 0x7F, 0x40, 0);

    BattleTrophies* log = g_battle->status->trophies;

    if (log != 0)
    {
        count_cancel_bonus(log, (BattlePlayerActor*)self);
    }
}

/**
 * @brief Watch for the button that cancels an attack into an ability, and start the ability.
 * @param self Character that attacks.
 * @param buttons Buttons that count, or 0 to pick them.
 * @return True if an ability was started.
 */
bool check_ability_cancel(Battle278710Object4* self, u8 buttons)
{
    float frame = current_frame(self);

    if (frame < 1.0f)
    {
        self->unkcd7 = 0;
        self->unkcd8 = 0;
        self->unkcdc = 0;
    }
    else
    {
        self->unkcd8 = 1;

        bool chosen = false;

        if ((buttons & 0xFF) == 0)
        {
            if (self->func_slot7C() != 0)
            {
                buttons = 4;
                chosen = true;
            }
            else
            {
                buttons = 8;
            }
        }

        if (self->unkcd7 == 0)
        {
            self->unkcd7 = self->unkce3 & buttons;
        }

        if (!(frame < 2.0f) && self->unkcd7 != 0 && select_slot_ability((Battle2763F0Object*)self, buttons, (Battle2763F0Object2*)self->unkb88, 1) == 0)
        {
            self->func_slot38(0xFF, 0xFF);
            self->unkce0 = self->unkdd4;

            s32 action = self->unkddc;

            if (action >= 0x1A)
            {
                if (func_00277C90((Battle277C90Object4*)self, (Battle277C90Object5*)self->unkb88, action - 8) != 0)
                {
                    reset_timers(self);

                    if (chosen)
                    {
                        func_002709E0((BattleEffectBody*)self, 0, 0);
                    }

                    s32 ability = self->unkd8c[self->unkdd4];

                    if (ability == 30 || ability == 33 || ability == 34 || ability == 37)
                    {
                        self->func_slotD0();
                    }
                    else
                    {
                        extend_chain(self);
                    }

                    return 1;
                }
            }
            else
            {
                s32 ability = self->unkd8c[self->unkdd4];

                if (ability == 130 || ability == 129)
                {
                    if (ability == 130)
                    {
                        if (func_00277C90((Battle277C90Object4*)self, self->unkd50, 13) != 0)
                        {
                            reset_timers(self);

                            if (chosen)
                            {
                                func_002709E0((BattleEffectBody*)self, 0, 0);
                            }

                            extend_chain(self);

                            return 1;
                        }
                    }
                    else if (func_00277C90((Battle277C90Object4*)self, self->unkd50, 12) != 0)
                    {
                        reset_timers(self);

                        if (chosen)
                        {
                            func_002709E0((BattleEffectBody*)self, 0, 0);
                        }

                        extend_chain(self);

                        return 1;
                    }
                }
            }
        }

        self->unkcdc = buttons;
    }

    return 0;
}

class Battle278C40Object2
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual float func_slot20(s32 value0, float value1, s32 value2, s32 value3);

    u8 unk04[0x54];
    ResidentSoundEmitter* unk58;
    u8 unk5c[0x44];
    float unka0;
    float unka4;
    float unka8;
    u8 unkac[0x28];
    s32 unkd4;
    u8 unkd8[0x118];
    Battle278C40Object* unk1f0[8];
    u8 unk210[0x3];
    u8 unk213;
    u8 unk214[0x31C];
    u8 unk530;
    u8 unk531;
    u8 unk532[0x14];
    union
    {
    u8 unk546;
    BattleFlagBits unk546_bits;
    };
    u8 unk547[0x18];
    s8 unk55f;
    u8 unk560[0x10];
    u8 unk570;
    u8 unk571[0xEB];
    float unk65c;
    u8 unk660[0x8];
    float unk668;
    u8 unk66c[0x48];
    float unk6b4;
    u8 unk6b8[0x28];
    float unk6e0;
    u8 unk6e4[0x3AC];
    u8 unka90[244];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x15D];
    u8 unkce5;
};

struct Battle278C40Object
{
    u8 unk00[0x98];
    float unk98;
};

/**
 * @brief Update a dodge: play its motion, jump off, and wait for the landing.
 * @param self Character that dodges.
 * @return Nonzero once the dodge is over.
 */
s32 update_dodge_step(Battle278C40Object2* self)
{
    float scale3;
    float value98 = scale3;

    switch (self->unk570)
    {
    case 0:
        self->unkd4 = -1;
        self->func_slot20(self->unkce5, 0.0f, 0, 0);
        self->unk55f = 0;

        if (self->unk6e0 <= 0.0f && self->unk6b4 < 15.0f)
        {
            self->unk6b4 = 15.0f;
            self->unk546_bits.overrides_silent_hit = 1;
        }

        self->unk6e0 = 14.0f;

        if (!(0.0625f * self->unkb84->scaled_fury < 100.0f))
        {
            battle_actor_use_fury((BattleActor*)self, 1.0f);
        }

        play_emitter_sound(self->unk58, 0x14E, 0x68, 0x5DC);
        self->unk570++;
    case 1:
        Battle278C40Object* motion = self->unk1f0[self->unk213];

        if (motion != 0)
        {
            value98 = motion->unk98;
        }

        if (!(value98 < 1.0f))
        {
            knock_back_actor((Battle2928D0Object2*)self, (Battle2928D0Object3*)self->unka90, 0, 1);
            float scale2 = self->unka4;
            s32 state = 1;

            while (scale2 < 0.0f)
            {
                state++;
                scale2 += 0.98f;

                if (state > 0x12B)
                {
                    break;
                }
            }

            float scale = 10.0f / state;
            self->unk668 = scale;
            self->unk65c = scale;
            self->unk570++;
        }

        break;
    case 2:
        float result = ee_abs(self->unka0);
        float result2 = ee_abs(self->unka8);

        if (result <= 1.0f && result2 <= 1.0f && (self->unk530 != 0 || self->unk531 != 0))
        {
            if (self->unk546_bits.overrides_silent_hit != 0)
            {
                self->unk6b4 = 0.0f;
                self->unk546_bits.overrides_silent_hit = 0;
            }

            self->unk65c = 1.0f;
            self->unk570++;
        }

        break;
    case 3:
        return 1;
    }

    return 0;
}

/** @brief Update a dodge and let the character stand again once it is over. */
void BattlePlayerActor::update_dodge()
{
    if (update_dodge_step((Battle278C40Object2*)this) != 0)
    {
        start_next_state();
    }
}

/** @brief Update a dodge to the back and let the character stand again once it is over. */
void BattlePlayerActor::update_back_dodge()
{
    if (update_dodge_step((Battle278C40Object2*)this) != 0)
    {
        start_next_state();
    }
}

struct Battle278F70Object2
{
    FieldVec4A unk00;
};

/**
 * @brief Start a dodge, slower when the character moves slowly.
 * @param motion Motion of the dodge; 0xC jumps back.
 * @param velocity Velocity of a full dodge, or null.
 * @return 1 if the dodge started, 0 without a velocity.
 */
s32 BattlePlayerActor::start_dodge(s32 motion, void* velocity)
{
    float full_speed;
    float minimum_factor;

    if ((Battle278F70Object2*)velocity == 0)
    {
        return 0;
    }

    s32 next_state = 3;

    if (motion == 0xC)
    {
        next_state = 2;
    }

    FieldVec4A scaled_velocity = ((Battle278F70Object2*)velocity)->unk00;

    if (record->character_id == 4)
    {
        full_speed = 0.73f;
        minimum_factor = 0.55f;
    }
    else
    {
        full_speed = 0.98f;
        minimum_factor = 0.62f;
    }

    float speed = movement_speed;

    if (speed <= full_speed)
    {
        float speed_factor = speed;
        speed_factor -= 0.1f;

        if (speed_factor <= minimum_factor)
        {
            speed_factor = minimum_factor;
        }

        float height_factor = 1.24f * speed_factor;

        if (!(height_factor < 0.92f))
        {
            speed_factor = 0.92f;
        }

        scaled_velocity.x *= speed_factor;
        scaled_velocity.y *= height_factor;
        scaled_velocity.z *= speed_factor;
    }

    dodge_velocity = scaled_velocity;
    battle_actor_set_state((Battle2A0720Object4*)this, next_state & 0xFF);
    dodge_motion = motion;
    return 1;
}

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(BattlePlayerActor* self, BattleActor* other)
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
 * @brief Walk to the target and start the next state once it is in reach.
 *
 * A target that is too near runs down a timer, and the next state starts when it is over.
 *
 */
void BattlePlayerActor::update_approach()
{
    if (path_state == 1)
    {
        start_next_state();
        return;
    }

    if (path_state == 2)
    {
        // The original measured the distance twice.
        float distance = get_gap(this, target);

        if (get_gap(this, target) <= max_reach)
        {
            path_state = 1;
            start_next_state();
            return;
        }

        battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
        return;
    }

    if (target != 0)
    {
        if (battle_actor_is_down(target) || is_out_of_battle((const BattleObjectB84*)target))
        {
            battle_actor_set_state((Battle2A0720Object4*)this, (u8)0);
            return;
        }

        float gap = get_gap(this, target);

        if (gap < min_reach)
        {
            approach_timer -= g_battle->frame_ticks;
        }

        if ((gap <= max_reach && !(gap < min_reach)) || approach_timer <= 0.0f)
        {
            path_state = 1;
            start_next_state();
        }
    }

    if (g_battle->status->phase == 4 && (factor_flags & 0x80000000))
    {
        try_random_stumble(this);
    }
}

class Battle279410Object3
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
    u8 unkd8[0x448];
    float unk520;
    u8 unk524[0x1F];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    u8 unk544[0x144];
    float unk688;
    u8 unk68c[0xC];
    float unk698;
    u8 unk69c[0x364];
    FieldVec4A unka00;
    u8 unka10[0x174];
    LibCharacterRecord* unkb84;
    BattleActor* unkb88;
    u8 unkb8c[0x146];
    u8 unkcd2;
    u8 unkcd3[0x1];
    s8 unkcd4;
    u8 unkcd5[0x5];
    s8 unkcda;
    u8 unkcdb[0x4];
    u8 unkcdf;
    u8 unkce0;
    u8 unkce1[0x77];
    void* unkd58;
    u8 unkd5c[0x30];
    s32 unkd8c[6];

    LibCharacterRecord* get_unkb84()
    {
    return unkb84;
    }
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle279410Object3* self, BattleActor* other)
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
 * @brief Whether the ability in a slot can be used.
 * @param self Actor.
 * @param slot Ability slot.
 * @param time Cleared when given.
 * @return Non-zero when it can be used.
 */
static inline s32 can_use_slot(Battle279410Object3* self, s32 slot, float* time)
{
    s32 cost;
    s32 cost2;

    *time = 0.0f;

    if (slot < 0 || slot >= 6)
    {
        return 0;
    }

    s32 ability = self->unkd8c[slot];

    if (ability <= 0 || ability > 0x8E)
    {
        return 0;
    }

    if (func_004095C0(ability, (void*)(self->get_unkb84()), self->unkd58, (void*)0, (void*)0, (void*)0, (void*)&cost, (void*)0, (void*)&cost2, (void*)0,
                      (void*)0))
    {
        if (slot == 2 || slot == 3)
        {
            cost = cost2;
        }

        return (u8)can_pay_fury((BattleActor*)self, (Battle290620Object2*)time, (float)cost, (float)1.0f);
    }

    return 0;
}

/**
 * @brief Turn a direction into a rotation.
 * @param rotation Receives the rotation.
 * @param direction Direction.
 */
static inline void set_direction(FieldVec4A* rotation, FieldVec4A* direction)
{
    FieldVec4A angles;
    clear_vector((LibVector4*)&angles);
    func_004CEE30(&angles, direction, 0.0f);
    func_004CE4C0(rotation, &angles);
}

/**
 * @brief Turn an actor away from the direction of a target.
 * @param self Actor.
 * @param target Target, or zero.
 */
static inline void face_target(Battle279410Object3* self, BattleActor* target)
{
    if (target != 0 && (void*)target != (void*)self)
    {
        FieldVec4A direction = target->position;
        direction.x = self->unk60.x - direction.x;
        direction.y = self->unk60.y - direction.y;
        direction.z = self->unk60.z - direction.z;
        func_004CF5E0(&direction);
        direction.x = -direction.x;
        direction.y = 0.0f;
        direction.z = -direction.z;
        direction.w = 1.0f;
        set_direction(&self->unka00, &direction);
        self->unk688 = 0.0f;
        self->unk90 = self->unka00;
    }
}

/**
 * @brief Pay the costs of the ability in the current slot and start its name, effect and camera.
 *
 * If a cost cannot be paid it plays a sound and goes back to standing.
 *
 */
void BattlePlayerActor::begin_ability()
{
    Battle279410Object3* self = (Battle279410Object3*)this;
    s32 hp_cost;
    s32 mp_cost;
    float fury_cost;
    s32 slot;
    LibCharacterRecord* record;
    s32 sound = -1;
    slot = self->unkce0;
    self->unkcdf = self->unkd8c[slot];

    if (can_pay_slot_cost((Battle275CA0Object*)self, slot, (Battle275CA0Object2*)&hp_cost, (Battle275CA0Object3*)&mp_cost) != 0)
    {
        if (can_use_slot(self, slot, &fury_cost) == 0)
        {
            sound = 0x11;
        }
    }
    else
    {
        sound = 3;
    }

    if (sound != -1)
    {
        if (self->func_slotAC() != 0)
        {
            func_00112400(D_1B65F8, sound, 0, 0, 0x7F, 0x40, 0);
        }

        battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
        return;
    }

    battle_actor_use_fury((BattleActor*)self, fury_cost);
    record = self->unkb84;

    if (hp_cost > 0)
    {
        lower_hp(record, character_hp(record) - hp_cost);
    }

    if (mp_cost > 0)
    {
        lower_mp(record, character_mp(record) - mp_cost);
    }

    if (slot == 2 || slot == 3)
    {
        self->unkcd4 = 1;
        func_002709E0((BattleEffectBody*)self, (s32)1, (s32)0);
    }
    else
    {
        self->unkcd4 = 0;
    }

    show_technique_name((Battle2603B0Object*)g_battle->app->technique_name, self, (s32)self->unkcdf, (s32)0);
    create_skill_start_effect((BattlePlayerActor*)self);

    if (self->unkcdf < 0x1E)
    {
        func_00409DA0(self->unkd58, self->unkb84->character_id, self->unkcdf, 1, 0);
    }
    else
    {
        self->func_slot78(self->unkcdf);
    }

    if (self->unkcd2 != 0 && !func_00290C00((BattlePlayerActor*)self) && g_battle->unk2c_bits.is_versus == 0)
    {
        bool usual;
        s32 ability = self->unkcdf;
        usual = true;

        for (u32 i = 0; i < 0x10; i++)
        {
            if (ability == D_3DD1D0[i])
            {
                usual = false;
                break;
            }
        }

        BattleCamera* camera = g_battle->app->camera;

        if (usual)
        {
            if (ability == 0x5E)
            {
                set_camera_mode((Battle2492C0Object6*)camera, (s32)0x11, (s32)0);
                camera->mode_time_left = 480.0f;
                camera->swing_distance = 3200.0f;
            }
            else
            {
                set_camera_mode((Battle2492C0Object6*)camera, (s32)4, (s32)0);
            }
        }
        else if (ability == 0x48)
        {
            if (get_gap(self, self->unkb88) <= 1100.0f)
            {
                set_camera_mode((Battle2492C0Object6*)camera, (s32)4, (s32)0);
            }
        }
        else
        {
            {
                float height;
                float radius;
                height = self->unk698;
                float near_range = 30.0f;
                float lift = 85.0f;
                FieldVec4A* position = &self->unk60;
                radius = self->unk520;
                set_camera_focus(camera, (Battle2497F0Object2*)position, 1, near_range + radius, lift + height);
            }

            set_camera_framing(camera, 1, 2, 0.0f);
            set_camera_mode((Battle2492C0Object6*)camera, (s32)5, (s32)0);
        }
    }

    self->unkd4 = -1;
    face_target(self, self->unkb88);
    self->unk543_bits.has_experience_bonus = 1;
    self->unkcda = 0;
}

class Battle279C30Object4
{
public:
    virtual void func_slot08();

    virtual void func_slot0C();

    virtual void func_slot10();

    virtual void func_slot14();

    virtual void func_slot18();

    virtual void func_slot1C();

    virtual void func_slot20(s32 value0, s32 value1, s32 value2, float value3);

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
    u8 unkd8[0x46B];
    union
    {
    u8 unk543;
    BattleFlagBits unk543_bits;
    };
    u8 unk544[0x1B];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0x126];
    s32 unk688;
    u8 unk68c[0xC];
    float unk698;
    u8 unk69c[0x364];
    FieldVec4A unka00;
    u8 unka10[0x174];
    LibCharacterRecord* unkb84;
    BattleActor* unkb88;
    u8 unkb8c[0x146];
    u8 unkcd2;
    u8 unkcd3[0x1];
    s8 unkcd4;
    u8 unkcd5[0x63];
    s32 unkd38;
    u8 unkd3c[0x1C];
    void* unkd58;
    u8 unkd5c[0x30];
    s32 unkd8c[19];
    s32 unkdd8;
};

class Battle279C30Object
{
public:
    virtual void func_slot08(s32 value0);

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

    virtual s32 func_slot68(const FieldVec4A* position, s32 kind);

    u8 unk04[0x2A4];
    s32 unk2a8;
    u8 unk2ac[0x1CC];
    s8 unk478;
    s8 unk479;
};

struct Battle279C30Object2Bits2c
{
    u8 bit0 : 7;
    u8 bit7 : 1;
};

struct Battle279C30Object2
{
    u8 unk00[0x18];
    BattleData_18* unk18;
    u8 unk1c[0x10];
    union
    {
    u8 unk2c;
    Battle279C30Object2Bits2c unk2c_bits;
    };
};

float func_004CE4C0(void* object0, const void* object1);

/**
 * @brief Whether the ability in a slot can be paid for.
 * @param self Actor.
 * @param slot Ability slot.
 * @param scale Receives the damage scale.
 * @return Non-zero when it can be used.
 */
static inline s32 can_pay_slot(Battle279C30Object4* self, s32 slot, float* scale)
{
    s32 cost;
    s32 cost2;
    *scale = 0.0f;

    if (slot < 0 || slot >= 6)
    {
        return 0;
    }

    s32 ability = self->unkd8c[slot];

    if (ability <= 0 || ability > 0x8E)
    {
        return 0;
    }

    if (func_004095C0(ability, (void*)self->unkb84, self->unkd58, 0, 0, 0, &cost, 0, &cost2, 0, 0) != 0)
    {
        if (slot == 2 || slot == 3)
        {
            cost = cost2;
        }

        return (u8)can_pay_fury((BattleActor*)self, (Battle290620Object2*)scale, cost, 1.0f);
    }

    return 0;
}

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4

/**
 * @brief Pay the costs of an attack and start its motion.
 *
 * The dash attacks also cost HP and MP, the others only fury. If a cost cannot be paid it plays a sound and goes back to standing.
 *
 */
void BattlePlayerActor::begin_attack()
{
    Battle279C30Object4* self = (Battle279C30Object4*)this;

    if (self->unk561 == 0xC || self->unk561 == 0xD)
    {
        s32 hp_cost;
        s32 mp_cost;
        float fury_cost;
        s32 slot = self->unkdd8;
        s32 error_sound = -1;
        s32 ability = self->unkd8c[slot];

        if (can_pay_slot_cost((Battle275CA0Object*)self, slot, (Battle275CA0Object2*)&hp_cost, (Battle275CA0Object3*)&mp_cost) != 0)
        {
            if (can_pay_slot(self, slot, &fury_cost) == 0)
            {
                error_sound = 0x11;
            }
        }
        else
        {
            error_sound = 3;
        }

        if (error_sound != -1)
        {
            if (self->func_slotAC() != 0)
            {
                func_00112400(D_1B65F8, error_sound, 0, 0, 0x7F, 0x40, 0);
            }

            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            return;
        }

        battle_actor_use_fury((BattleActor*)self, fury_cost);
        LibCharacterRecord* record = self->unkb84;

        if (hp_cost > 0)
        {
            lower_hp(record, character_hp(record) - hp_cost);
        }

        if (mp_cost > 0)
        {
            lower_mp(record, character_mp(record) - mp_cost);
        }

        if (slot == 2 || slot == 3)
        {
            self->unkcd4 = 1;
            func_002709E0((BattleEffectBody*)self, 1, 0);
        }
        else
        {
            self->unkcd4 = 0;
        }

        play_attack_voice((BattleActor*)self, 1);
        show_technique_name((Battle2603B0Object*)(((Battle279C30Object2*)g_battle)->unk18->technique_name), self, ability, 0);
        create_skill_start_effect((BattlePlayerActor*)self);
        self->func_slot78(ability);

        if (self->unkcd2 != 0 && !func_00290C00((BattlePlayerActor*)self) && ((Battle279C30Object2*)g_battle)->unk2c_bits.bit7 == 0)
        {
            set_camera_mode((Battle2492C0Object6*)(((Battle279C30Object2*)g_battle)->unk18->camera), 4, 0);
        }

        self->func_slot5C();
        self->unkd4 = -1;
        self->func_slot20(self->unk561 * 8 + 40, 0, 0, 0.0f);
        self->unk55f = 0;
    }
    else
    {
        float fury_factor = roll_attack_effects((Battle274A90Object3*)self, self->unk561, 0);

        if (can_pay_attack_fury((Battle290590Object3*)self, self->unk561, 0, 0, fury_factor) == 0)
        {
            func_00112400(D_1B65F8, 0x11, 0, 0, 0x7F, 0x40, 0);
            battle_actor_set_state((Battle2A0720Object4*)self, 0);
            return;
        }

        if (fury_factor != 1.0f)
        {
            self->func_slot78(0x8D);

            if (self->func_slotAC() != 0)
            {
                func_00112400(D_1B65F8, 0xC, 0, 0, 0x7F, 0x40, 0);
            }

            self->unkd38 |= 0x100;
            self->unkd38 |= 0x100;
            Battle279C30Object* effect = (Battle279C30Object*)new (0) BattleCommonModelEffect;

            if (effect != 0)
            {
                FieldVec4A position = self->unk60;
                position.y -= 0.5f * self->unk698;

                if (effect->func_slot68(&position, 0x2F) == 0 && effect != 0)
                {
                    effect->func_slot08(1);
                }
            }
        }

        float fury_cost;
        can_pay_attack_fury((Battle290590Object3*)self, self->unk561, 0, &fury_cost, fury_factor);
        battle_actor_use_fury((BattleActor*)self, fury_cost);
        self->func_slot5C();
        self->unkd4 = -1;
        self->func_slot20(self->unk561 * 8 + 40, 0, 0, 0.0f);
        self->unk55f = 0;

        if (self->unkcd2 != 0 && !func_00290C00((BattlePlayerActor*)self) && ((Battle279C30Object2*)g_battle)->unk2c_bits.bit7 == 0)
        {
            set_camera_mode((Battle2492C0Object6*)(((Battle279C30Object2*)g_battle)->unk18->camera), 4, 0);
        }

        s32 attack = self->unk561;

        if (attack >= 0 && attack < 6)
        {
            play_attack_voice((BattleActor*)self, 0);
        }
        else
        {
            play_attack_voice((BattleActor*)self, 1);
            func_002709E0((BattleEffectBody*)self, 1, 0);
        }
    }

    BattleActor* target = self->unkb88;

    if (target != 0 && (void*)target != (void*)self)
    {
        FieldVec4A direction = target->position;
        FieldVec4A rotation;
        direction.x = self->unk60.x - direction.x;
        direction.y = self->unk60.y - direction.y;
        direction.z = self->unk60.z - direction.z;
        func_004CF5E0(&direction);
        direction.x = -direction.x;
        direction.y = 0.0f;
        direction.z = -direction.z;
        direction.w = 1.0f;
        clear_vector((LibVector4*)&rotation);
        func_004CEE30(&rotation, &direction, 0.0f);
        func_004CE4C0(&self->unka00, &rotation);
        self->unk688 = 0;
        self->unk90 = self->unka00;
    }

    self->unk543_bits.has_experience_bonus = 1;
}
#pragma pop

/** @brief Enter the state a character was walking up for. */
void BattlePlayerActor::start_next_state()
{
    u8 next_state = this->next_state;

    switch (next_state)
    {
    case 5:
        battle_actor_set_state((Battle2A0720Object4*)this, 5);
        begin_attack();
        return;
    case 8:
        battle_actor_set_state((Battle2A0720Object4*)this, 8);
        motion_speed = 0;
        return;
    case 10:
        battle_actor_set_state((Battle2A0720Object4*)this, 10);
        begin_ability();
        return;
    default:
        battle_actor_set_state((Battle2A0720Object4*)this, next_state);
        return;
    }
}

/**
 * @brief Set the running rate from how far the stick is pushed.
 *
 * The rate is at least 0.6, and 1 from 0.95 on.
 *
 * @param self Character.
 */
void update_run_input_rate(BattlePlayerActor* self)
{
    FieldVec4A direction = self->path_movement;
    float rate = ee_max(ee_abs(direction.x), ee_abs(direction.z));

    if (rate < 0.6f)
    {
        rate = 0.6f;
    }

    if (!(rate <= 0.95f))
    {
        rate = 1.0f;
    }

    self->run_input_rate = rate;
}

class Battle27A6A0Object2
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

    u8 unk04[0x51C];
    float unk520;
    u8 unk524[0x20];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    u8 unk545;
    u8 unk546[0xD];
    u8 unk553;
    u8 unk554[0x4];
    u8 unk558;
    u8 unk559[0x5];
    u8 unk55e;
    s8 unk55f;
    u8 unk560[0x6];
    s8 unk566;
    u8 unk567[0x65];
    s32 unk5cc;
    u8 unk5d0[0x20];
    s32 unk5f0;
    u8 unk5f4[0x4];
    s32 unk5f8;
    u8 unk5fc[0x60];
    float unk65c;
    u8 unk660[0x8];
    float unk668;
    u8 unk66c[0x100];
    float unk76c;
    u8 unk770[0x334];
    float unkaa4;
    float unkaa8;
    float unkaac;
    u8 unkab0[0x4];
    float unkab4;
    float unkab8;
    u8 unkabc[0x4];
    s32 unkac0;
    u8 unkac4[0x2C];
    u8 unkaf0[16];
    u8 unkb00[132];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x140];
    float unkcc8;
    float unkccc;
    u8 unkcd0[0x2];
    u8 unkcd2;
    u8 unkcd3;
    u8 unkcd4[0x7];
    u8 unkcdb;
    u8 unkcdc[0x7];
    u8 unkce3;
    u8 unkce4;
    u8 unkce5[0x6];
    s8 unkceb;
    u8 unkcec[0x6C];
    LibCharacterEquipment* unkd58;
    u8 unkd5c[0x90];
    u8 unkdec[32];
    s32 unke0c;
    s32 unke10;
};

/**
 * @brief Whether an actor is on the side that is being controlled.
 * @param self Actor.
 * @return True on the same side.
 */
static inline bool is_same_side(Battle27A6A0Object2* self)
{
    u8 side = g_battle->status->controlled_member;
    return self->unk558 == side;
}

/**
 * @brief Length of the current frame.
 * @return Frame time.
 */
static inline float frame_time()
{
    return g_battle->frame_step;
}

/**
 * @brief Return the phase of the battle.
 * @param battle Battle.
 * @return Phase.
 */
static inline u8 phase_of(const BattleState* battle)
{
    return battle->status->phase;
}

/** @brief Update a character for one frame: who controls it, its plan, and the handler of its state. */
void BattlePlayerActor::update()
{
    Battle27A6A0Object2* self = (Battle27A6A0Object2*)this;
    s32 value5f8;
    s32 value553;
    FieldVec4A vector;

    if (g_battle->status->phase <= 8)
    {
        if (self->unk544_bits.is_countered != 0 && !(self->unk545 & 1) && g_battle->status->pause_flags == 0)
        {
            if (g_battle->unk2c_bits.is_versus != 0)
            {
                value553 = self->unk553;

                if (value553 == 0 || value553 == 1)
                {
                    self->unkcd2 = 1;
                }
                else
                {
                    self->unkcd2 = 0;
                }
            }
            else if (is_same_side(self))
            {
                self->unkcd2 = 1;
            }
            else
            {
                self->unkcd2 = 0;
            }

            if (g_battle->status->phase == 4)
            {
                plan_ally_action((Battle2884C0Actor*)self);

                if (self->unkcd2 != 0)
                {
                    check_secret_commands((Battle273B70Object4*)self->unkdec, self);
                }
                else
                {
                    self->unke0c = 0;
                    self->unke10 = 0;
                }

                value5f8 = self->unk5f8;

                if (value5f8 & 0x7000)
                {
                    if (!(self->unk76c < 3600.0f))
                    {
                        wear_protective_accessories((BattlePlayerActor*)self, 1, 1);
                    }

                    if (!(self->unk5cc & 1))
                    {
                        if (value5f8 & 0x4000)
                        {
                            self->unkccc += frame_time();

                            if (!(self->unkccc <= 60.0f))
                            {
                                self->unkccc = 0.0f;
                                stun_actor((Battle294AA0Object3*)self, 1, 1);
                            }
                        }
                        else if (g_battle->status->unk07_bits.is_escaping == 0)
                        {
                            stun_actor((Battle294AA0Object3*)self, 1, 1);
                        }
                    }
                }
            }

            if (self->unkcdb == 0)
            {
                self->unkcd3 = self->unkcd2;
                self->unkcdb = 1;
            }

            self->func_slot54();

            switch (self->unk55e)
            {
            case 0:
                if (g_battle->status->unk07_bits.is_escaping != 0)
                {
                    battle_actor_set_state((Battle2A0720Object4*)self, (u8)0xF);
                }
                else if (phase_of(g_battle) == 4)
                {
                    if (read_character_flags(self->unkb84) & 0x10)
                    {
                        if ((u32)(func_0010CF80() & 0xFFFF) <= 0xBB7 && choose_random_destination((BattleActor*)self, 50.0f) != 0)
                        {
                            vu0_difference_xyz(&vector, self->unkaf0, self->unkb00);
                            self->unkaac = 0.0f;
                            self->unkaa8 = func_00142148(vector.z, vector.x);
                            self->unkab4 = self->unkab8;
                            self->unkac0 = 0;
                            self->unkaa4 = self->unk520 - 4.0f;
                            self->unk566 = 0;
                            battle_actor_set_state((Battle2A0720Object4*)self, (u8)1);
                            self->unk55f = 0;
                        }
                    }
                    else if (self->unkcd2 == 0 && self->unkd58->battle_strategy != 5)
                    {
                        start_ally_plan((Battle287720Object11*)self);
                    }
                    else
                    {
                        self->func_slot108();
                    }
                }

                break;
            case 1:
                self->func_slotD8();
                break;
            case 4:
                if (g_battle->status->unk07_bits.is_escaping != 0)
                {
                    battle_actor_set_state((Battle2A0720Object4*)self, (u8)0xF);
                }
                else
                {
                    if (read_character_flags(self->unkb84) & 0x10)
                    {
                        battle_actor_set_state((Battle2A0720Object4*)self, (u8)0);
                    }
                    else
                    {
                        if (g_battle->status->phase == 4)
                        {
                            if (self->unk5f0 & 0x80000000)
                            {
                                try_random_stumble((BattlePlayerActor*)self);
                            }

                            self->func_slot108();
                        }

                        update_run_input_rate((BattlePlayerActor*)self);
                    }
                }

                break;
            case 5:
                self->func_slotDC();
                break;
            case 6:
                self->unk65c = self->unk668;
                self->func_slotE0();
                break;
            case 7:
                self->unk65c = self->unk668;
                self->func_slotE4();
                break;
            case 8:
                self->func_slotE8();
                break;
            case 10:
                self->func_slotEC();
                break;
            case 2:
                self->func_slotF4();
                break;
            case 3:
                self->func_slotF8();
                break;
            case 0xB:
                self->func_slotF0();
                break;
            case 0xE:
                update_victory_pose((Battle2775F0Object2*)self);
                break;
            case 0x10:
                self->func_slotFC();
                break;
            case 0x11:
                update_taunt((BattlePlayerActor*)self);
                break;
            case 9:
                update_item_use((Battle2743D0Object5*)self);
                break;
            case 0xF:
                if (update_escape((Battle291410Object2*)self))
                {
                    battle_actor_set_state((Battle2A0720Object4*)self, (u8)0xFF);
                    self->func_slot20(0, 0.0f, 0, 0);
                }

                break;
            }

            self->unkce4 = self->unkce3;
            self->unkce3 = 0;

            if (g_battle->status->phase == 4 && self->unkceb != 8)
            {
                self->unkcc8 -= g_battle->frame_ticks;

                if (self->unkcc8 <= 0.0f)
                {
                    apply_next_item_effect((BattlePlayerActor*)self);
                }
            }
        }

        ((BattleActor*)((Battle2A7900Object8*)self))->BattleActor::update();
    }
}

/** @brief Do nothing for an ability that has no handler of its own. */
void BattlePlayerActor::update_ability()
{
}

class BattlePlayerActor;

class Battle27AFB0Object2;
struct Battle28AA20Object2;
struct Battle2A8300Object2;
struct Battle3AB000Object2;

extern u8 D_15F660[];

struct Battle27AD10Object3
{
    s32 unk00;
};

struct Battle27AD10Object2
{
    Battle27AD10Object3 unk00[853];
    void* unkd54;
    u8 unkd58[0x4];
    s32 unkd5c[6];
    s32 unkd74[1];
};

struct Battle27AD10Object
{
    u8 unk00[0xD5C];
    s32 unkd5c;
    u8 unkd60[0x14];
    s32 unkd74;
};

/**
 * @brief Destroy a character and free the files of its abilities.
 *
 * A file that several slots share is freed once.
 *
 * @param self Character, or null.
 * @param mode Positive to free the memory of the character as well.
 * @return The character.
 */
// TODO: The vtable is stored by hand; make this a real constructor or destructor once the class is known.
void* destroy_player_actor(Battle27AD10Object2* self, s16 mode)
{
    if (self != 0)
    {
        self->unk00[0].unk00 = (s32)D_15F660;

        for (s32 i = 0; i < 6; i++)
        {
            void* allocation = (void*)self->unkd74[i];

            if (allocation != 0)
            {
                operator delete(allocation);
                s32 next_index = i + 1;
                self->unkd74[i] = 0;
                self->unkd5c[i] = 0;

                if (next_index < 6)
                {
                    Battle27AD10Object* slot = (Battle27AD10Object*)((s32)self + next_index * 4);

                    do
                    {
                        if (slot->unkd74 == (s32)allocation)
                        {
                            slot->unkd74 = 0;
                            slot->unkd5c = 0;
                        }

                        next_index++;
                        slot = (Battle27AD10Object*)((u8*)slot + 4);
                    } while (next_index < 6);
                }
            }
        }

        operator delete(self->unkd54);
        self->unkd54 = 0;
        destroy_battle_actor((Battle2A8300Object2*)self, 0);

        if (mode > 0)
        {
            operator delete(self);
        }
    }

    return self;
}

struct Battle27AE10Object
{
    s32 unk00;
    s32 unk04;
};

/** @brief Construct a character with empty ability slots and a cleared plan. */
BattlePlayerActor::BattlePlayerActor()
{
    Battle27AE10Object* data = (Battle27AE10Object*)ability_data;

    do
    {
        data->unk00 = 0;
        data->unk04 = 0;
        data++;
    } while ((void*)data != (void*)&ready_slot);

    input_index = 0;
    input_count = 0;
    secret_command_flags = 0;
    default_stand_blend_frames = 10.0f;
    stand_blend_frames = 10.0f;
    item_effect_timer = 0.0f;
    unkcc4 = 0;
    equipment_stun_timer = 0.0f;
    max_movement_speed = 1.3f;
    ability_active = 0;
    player_controlled = 0;
    is_victory_pose_held = 0;
    uses_long_slot = 0;
    cancel_buttons = 0;
    is_control_known = 0;
    disabled_menu_commands = 0;
    buttons = 0;
    previous_buttons = 0;
    is_first_button_far = -1;
    is_second_button_far = -1;
    chain_flags = 0;
    target_spread_chance = 0x80;
    is_enemy = 0;
    reset_chain();
    item_target_count = 0;
    item_effect_index = 8;
    hp_cost_bonus = 0;
    mp_cost_bonus = 0;
    ability_files[0] = 0;
    ability_file_allocations[0] = 0;
    slot_abilities[0] = 0;
    ability_files[1] = 0;
    ability_file_allocations[1] = 0;
    slot_abilities[1] = 0;
    ability_files[2] = 0;
    ability_file_allocations[2] = 0;
    slot_abilities[2] = 0;
    ability_files[3] = 0;
    ability_file_allocations[3] = 0;
    slot_abilities[3] = 0;
    ability_files[4] = 0;
    ability_file_allocations[4] = 0;
    slot_abilities[4] = 0;
    ability_files[5] = 0;
    ability_file_allocations[5] = 0;
    slot_abilities[5] = 0;

    for (s32 i = 0; i < 0xB; i++)
    {
        item_targets[i] = 0;
    }

    selected_target = 0;
    equipment = 0;
    motion_file = 0;
    reset_ally_plan((Battle28AA20Object2*)this);
    unk2e1b[0] = 0;
    unkcda = 0;
    dash_effect = 0;
    input_index = 0;
    input_count = 0;
}
