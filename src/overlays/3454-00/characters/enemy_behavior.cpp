#include "overlays/3454-00/characters/enemy_behavior.h"
#include "overlays/3454-00/outside_functions.h"
#include "overlays/3454-00/battle_symbols.h"
#include "overlays/3454-00/battle_actor.h"
#include "overlays/3454-00/battle_body_parts.h"
#include "overlays/3454-00/battle_enemy_actor.h"
#include "overlays/3454-00/battle_object.h"
#include "overlays/3454-00/battle_stage.h"
#include "overlays/3454-00/characters/base_polygon.h"
#include "overlays/3454-00/characters/battle_field.h"
#include "overlays/3454-00/characters/character_element.h"
#include "overlays/3454-00/characters/character_element2.h"
#include "overlays/3454-00/characters/character_element3.h"
#include "overlays/3454-00/characters/character_movement.h"
#include "overlays/3454-00/characters/character_voice.h"
#include "overlays/3454-00/characters/enemy_plan.h"
#include "overlays/3454-00/interface/technique_name.h"

class BattleActor;

class BattleEnemyActor;

struct Battle27DCE0Object;
struct Battle27DDF0Object;
struct Battle27E060Object2;
struct Battle27E420Object3;
struct Battle27E740Object3;
struct Battle27E9A0Object2;
struct Battle27EAF0Object7;
struct Battle27F2D0Object2;
class Battle28D2C0Object10;
struct Battle28DAA0Actor;
struct Battle28F080Object2;

extern u16 D_1B6118[4];

u32 func_0010CAA0(s32 value0);

s32 func_0010CF80();

float func_004CCBE0(void* object0, void* object1);

class Battle27D990Object3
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

    u8 unk04[0x5C];
    FieldVec4A unk60;
    u8 unk70[0x4B0];
    float unk520;
    u8 unk524[0x42];
    u8 unk566;
    u8 unk567[0x185];
    float unk6ec;
    u8 unk6f0[0x68];
    float unk758;
    float unk75c;
    u8 unk760[0x428];
    BattleActor* unkb88;
    u8 unkb8c[0x180];
    float unkd0c;
    float unkd10;
};

/**
 * @brief Horizontal distance between two actors, less both radii.
 * @param self First actor.
 * @param other Second actor.
 * @return Distance, or the largest float without a second actor.
 */
static inline float get_gap(Battle27D990Object3* self, BattleActor* other)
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

/** @brief Walk an enemy to its target and stop within reach, or give up after too long. */
void BattleEnemyActor::update_approach()
{
    Battle27D990Object3* self = (Battle27D990Object3*)this;

    if (self->unkd0c > 0.0f)
    {
        self->unkd0c += g_battle->frame_ticks;

        if (self->unkd0c >= self->unkd10)
        {
            self->unk566 = 1;
        }
    }

    if (self->unk566 == 1)
    {
        self->func_slot28();
        return;
    }

    if (self->unk566 == 2)
    {
        float gap2 = get_gap(self, self->unkb88);
        float gap = get_gap(self, self->unkb88);

        if (gap <= self->unk758)
        {
            self->unk566 = 1;
            self->func_slot28();
            return;
        }

        battle_actor_set_state((Battle2A0720Object4*)self, 0);
        return;
    }

    if (self->unkb88 == 0)
    {
        return;
    }

    if (battle_actor_is_down(self->unkb88) || is_out_of_battle((const BattleObjectB84*)self->unkb88))
    {
        battle_actor_set_state((Battle2A0720Object4*)self, 0);
        return;
    }

    float gap = get_gap(self, self->unkb88);

    if (gap < self->unk75c)
    {
        self->unk6ec -= g_battle->frame_ticks;
    }

    if ((gap <= self->unk758 && !(gap < self->unk75c)) || self->unk6ec <= 0.0f)
    {
        self->unk566 = 1;
        self->func_slot28();
    }
}

struct Battle27DCE0Object
{
    u8 unk00[0x6A];
    u8 unk6a;
};

/** @brief Pay the fury of a special attack and start its motion. */
void BattleEnemyActor::begin_special_attack()
{
    float fury_cost;

    if (can_pay_attack_fury((Battle290590Object3*)this, action, 0, 0, 1.0f) == 0)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    clear_attack_hits();
    set_motion((action - 0xF) * 8 + 160, 0.0f, 0, 0);
    next_state = 0;
    can_pay_attack_fury((Battle290590Object3*)this, action, 0, &fury_cost, 1.0f);
    battle_actor_use_fury(this, fury_cost);
    Battle27DCE0Object* action_data = (Battle27DCE0Object*)this->action_data[action];

    if (action_data != 0 && action_data->unk6a != 0)
    {
        func_002709E0(this, 1, 0);
        play_attack_voice(this, 1);
        return;
    }

    play_attack_voice(this, 0);
}

struct Battle27DDF0Object
{
    u8 unk00[0x64];
    u16 unk64;
    u8 unk66[0x4];
    u8 unk6a;
};

/**
 * @brief Pay the fury for an enemy's skill, turn to the target and start the motion.
 * @param announces Nonzero to show the name of the skill.
 */
void BattleEnemyActor::begin_skill(s32 announces)
{
    float scale;
    FieldVec4A vector;
    FieldVec4A vector2;

    if (can_pay_attack_fury((Battle290590Object3*)this, action, 0, 0, 1.0f) == 0)
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
        return;
    }

    clear_attack_hits();
    Battle27DDF0Object* target = (Battle27DDF0Object*)action_data[action];

    if (target != 0)
    {
        s32 value64 = target->unk64;

        if (value64 != 0 && announces != 0)
        {
            show_technique_name((Battle2603B0Object*)g_battle->app->technique_name, this, value64, 1);
        }

        if (value64 == 0xCA || value64 == 180 || value64 == 170)
        {
            BattleCamera* target3 = g_battle->app->camera;

            switch (value64)
            {
            case 0xCA:
                target3->wide_view_time = 0x44888000;
                break;
            case 180:
                *(float*)&target3->wide_view_time = 900.0f;
                break;
            case 170:
                *(float*)&target3->wide_view_time = 480.0f;
                break;
            }
        }
    }

    BattleActor* target2 = this->target;

    if (target2 != 0 && (void*)target2 != (void*)this)
    {
        vector = target2->position;
        vector.x = position.x - vector.x;
        vector.y = position.y - vector.y;
        vector.z = position.z - vector.z;
        func_004CF5E0(&vector);
        vector.x = -vector.x;
        vector.y = 0.0f;
        vector.z = -vector.z;
        vector.w = 1.0f;
        clear_vector((LibVector4*)&vector2);
        func_004CEE30(&vector2, &vector, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&turn_target_rotation, (float*)&vector2);
        turn_ticks = 0.0f;
        rotation = turn_target_rotation;
    }

    set_motion((action - 0x12) * 6 + 0xB8, 0.0f, 0, 0);
    next_state = 0;
    can_pay_attack_fury((Battle290590Object3*)this, action, 0, &scale, 1.0f);
    battle_actor_use_fury(this, scale);

    if (target != 0 && target->unk6a != 0)
    {
        func_002709E0(this, 1, 0);
    }
}

class Battle27E060Object3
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

    u8 unk04[0x5C];
    float unk60;
    float unk64;
    float unk68;
    u8 unk6c[0x24];
    FieldVec4A unk90;
    u8 unka0[0x4BF];
    s8 unk55f;
    u8 unk560[0x1];
    u8 unk561;
    u8 unk562[0x126];
    s32 unk688;
    u8 unk68c[0x374];
    FieldVec4A unka00;
    u8 unka10[0x178];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle27E060Object2* unkbf8[1];
};

struct Battle27E060Object2
{
    u8 unk00[0x6A];
    u8 unk6a;
};

/** @brief Pay the fury of an attack, turn to the target and start the motion. */
void BattleEnemyActor::begin_attack()
{
    Battle27E060Object3* self = (Battle27E060Object3*)this;
    float fury_cost;
    FieldVec4A direction;
    FieldVec4A angles;

    if (can_pay_attack_fury((Battle290590Object3*)self, self->unk561, 0, 0, 1.0f) == 0)
    {
        battle_actor_set_state((Battle2A0720Object4*)self, 0);
        return;
    }

    self->func_slot5C();
    BattleActor* opponent = self->unkb88;

    if (opponent != 0 && (void*)opponent != (void*)self)
    {
        direction = opponent->position;
        direction.x = self->unk60 - direction.x;
        direction.y = self->unk64 - direction.y;
        direction.z = self->unk68 - direction.z;
        func_004CF5E0(&direction);
        direction.x = -direction.x;
        direction.y = 0.0f;
        direction.z = -direction.z;
        direction.w = 1.0f;
        clear_vector((LibVector4*)&angles);
        func_004CEE30(&angles, &direction, 0.0f);
        lib_quaternion_from_euler((FieldVec4B*)&self->unka00, (float*)&angles);
        self->unk688 = 0;
        self->unk90 = self->unka00;
    }

    self->func_slot20(self->unk561 * 8 + 40, 0.0f, 0, 0);
    self->unk55f = 0;
    can_pay_attack_fury((Battle290590Object3*)self, self->unk561, 0, &fury_cost, 1.0f);
    battle_actor_use_fury((BattleActor*)self, fury_cost);
    s32 action = self->unk561;
    Battle27E060Object2* action_data = self->unkbf8[action];

    if ((action >= 6 && action <= 0xB) || (action_data != 0 && action_data->unk6a != 0))
    {
        play_attack_voice((BattleActor*)self, 1);
        func_002709E0((BattleEffectBody*)self, 1, 0);
    }
    else if (action >= 0 && action < 6)
    {
        play_attack_voice((BattleActor*)self, 0);
    }
}

/**
 * @brief Enter the state an enemy was walking up for.
 *
 * When an attack ends without a hit it is counted for the trophies.
 *
 * @param self Enemy.
 */
void start_next_enemy_state(BattleEnemyActor* self)
{
    u8 current_state;
    u8 next_state = self->next_state;

    switch (next_state)
    {
    case 5:
        battle_actor_set_state((Battle2A0720Object4*)self, 5);
        u8 attack_flags = self->unk543;
        self->unk543_bits.slows_in_air = 0;
        self->begin_attack();
        return;
    case 0xC:
        battle_actor_set_state((Battle2A0720Object4*)self, 0xC);
        u8 skill_flags = self->unk543;
        self->unk543_bits.slows_in_air = 0;
        self->begin_skill(1);
        return;
    case 0xD:
        battle_actor_set_state((Battle2A0720Object4*)self, 0xD);
        u8 special_flags = self->unk543;
        self->unk543_bits.slows_in_air = 0;
        self->begin_special_attack();
        return;
    default:
        if (self->unk543_bits.slows_in_air == 0 && next_state == 0 &&
            ((current_state = self->state, current_state == 0xD) || current_state == 5 || current_state == 0xC))
        {
            s16 character_id = self->record->character_id;

            if (character_id != 0x1FA && character_id != 0x235)
            {
                BattleTrophies* trophies = g_battle->status->trophies;

                if (trophies != 0)
                {
                    func_00234420(trophies, (s32)self);
                }
            }
        }

        battle_actor_set_state((Battle2A0720Object4*)self, self->next_state);
        return;
    }
}

/** @brief Update the state in which an enemy casts a spell. */
void BattleEnemyActor::update_cast()
{
    if (update_skill_cast((Battle291A40Object13*)this))
    {
        battle_actor_set_state((Battle2A0720Object4*)this, 0);
    }
}

class Battle27E420Object7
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
    u8 unk70[0x20];
    FieldVec4A unk90;
    u8 unka0[0x480];
    float unk520;
    u8 unk524[0x644];
    u8 unkb68[0x20];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle27E420Object3* unkbf8[36];
};

struct Battle27E420Object3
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
static inline float get_gap(Battle27E420Object7* self, BattleActor* other)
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
 * @brief Start a random special attack on the first character within its range and angle.
 * @param self Enemy.
 * @return 1 if an attack started.
 * TODO: My guess is that this is for attackers behind the enemy, because the direction is turned around before the test.
 */
s32 start_enemy_special_in_reach(Battle27E420Object7* self)
{
    s32 choices[8];
    s32 count = 0;

    for (s32 i = 0; i < 3; i++)
    {
        if (self->unkbf8[i + 0xF] != 0)
        {
            choices[count++] = i + 0xF;
        }
    }

    if (count <= 0)
    {
        return 0;
    }

    s32 choice = choices[func_0010CAA0(count)];
    Battle27E420Object3* skill = self->unkbf8[choice];

    if (skill == 0)
    {
        return 0;
    }

    FieldVec4A direction;
    func_004CCBE0(&self->unk90, &direction);
    float angle = func_00142148(direction.z, direction.x) - 3.1415927f;
    BattleCharacterManager* manager = g_battle->app->characters;
    float min_distance = skill->unk14 * 8;
    float max_distance = skill->unk16 * 8;

    for (s32 i = 0; i < 0xB; i++)
    {
        BattleActor* target = manager->actors[i];

        if (target == 0 || battle_get_side(target, 0) != 0 || battle_actor_is_down(target))
        {
            continue;
        }

        float gap = get_gap(self, target);

        if (gap <= max_distance && !(gap < min_distance))
        {
            float turn = func_00142148(target->position.z - self->unk60.z, target->position.x - self->unk60.x) - angle;

            if (turn >= 3.1415927f)
            {
                turn -= 6.2831855f;
            }
            else if (angle <= -3.1415927f)
            {
                turn += 6.2831855f;
            }

            if (ee_abs(turn) <= 0.87266463f)
            {
                self->unkb88 = target;
                self->func_slot84(choice & 0xFF);
                battle_actor_set_state((Battle2A0720Object4*)self, 0xD);
                self->func_slot130();
                return 1;
            }
        }
    }

    return 0;
}

class Battle27E740Object2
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

    virtual void func_slot12C(s32 value0);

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
    u8 unka40[0x64];
    float unkaa4;
    float unkaa8;
    float unkaac;
    u8 unkab0[0x4];
    float unkab4;
    float unkab8;
    float unkabc;
    s32 unkac0;
    u8 unkac4[0x2C];
    u8 unkaf0[16];
    u8 unkb00[136];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle27E740Object3* unkbf8[197];
    u8 unkf0c[0x2];
    u8 unkf0e;
};

struct Battle27E740Object3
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
static inline float get_gap(Battle27E740Object2* self, BattleActor* other)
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
 * @brief Point an actor at its destination.
 * @param self Actor.
 */
static inline void set_heading(Battle27E740Object2* self)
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
static inline void start_moving(Battle27E740Object2* self)
{
    set_heading(self);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, 1);
}

/**
 * @brief Start a skill of an enemy, or walk up to the target first when it is out of reach.
 * @param self Enemy that attacks.
 * @param action Skill from 0x12 to 0x23.
 * @param opponent Target, or null to pick one.
 */
void start_enemy_skill(Battle27E740Object2* self, s32 action, BattleActor* opponent)
{
    if (action <= 0x11 || action >= 0x24)
    {
        return;
    }

    BattleActor* target = opponent;

    if (opponent == 0)
    {
        target = (BattleActor*)choose_attack_target((BattleActor*)self, self->unkf0e);
    }

    if (target != 0)
    {
        clear_vector((LibVector4*)&self->unka30);
        self->unkb88 = target;
        self->unkabc = 8.0f + ee_abs(3.0f) * func_0010C8E0();

        float gap = get_gap(self, target);
        Battle27E740Object3* target2 = self->unkbf8[action];

        if (target2 != 0)
        {
            bool state;

            if (target2->unk14 * 8 <= gap && !(target2->unk16 * 8 < gap))
            {
                state = true;
            }
            else
            {
                state = false;
            }

            self->func_slot84(action & 0xFF);

            if (state)
            {
                battle_actor_set_state((Battle2A0720Object4*)self, 0xC);
                self->func_slot12C(1);
                return;
            }

            start_moving(self);
            self->unk55f = 0xC;
        }
    }
}

struct Battle27E9A0Object2
{
    u8 unk00[0x78];
    void* unk78[11];
};

struct Battle27E9A0Object5
{
    s32 unk00[12];
};

/**
 * @brief Start to cast a spell on a random character, if the enemy can pay for it.
 * @param self Enemy.
 * @param ability Ability number of the spell.
 */
void start_enemy_cast(BattleEnemyActor* self, s32 ability)
{
    Battle27E9A0Object5 candidates;

    if (can_enemy_cast(self) != 0 && ability > 0 && D_3DCF20[ability] != 0 && can_pay_ability_points(self, ability, 0, 0) != 0 &&
        can_pay_ability_fury(self, ability, 0) != 0)
    {
        s32 count;
        s32 i;
        Battle27E9A0Object2* characters = (Battle27E9A0Object2*)g_battle->app->characters;
        count = 0;

        for (i = 0; i < 11; i++)
        {
            void* actor = characters->unk78[i];

            if (actor != 0 && !(battle_get_side((BattleActor*)actor, 0) & 0xFF) && !battle_actor_is_down((BattleActor*)actor))
            {
                candidates.unk00[count++] = (s32)actor;
            }
        }

        if (count > 0)
        {
            s32 target = candidates.unk00[func_0010CAA0(count)];
            clear_vector((LibVector4*)&self->destination);
            self->target = (BattleActor*)target;
            self->cast_ability = ability;
            battle_actor_set_state((Battle2A0720Object4*)self, 0xB);
        }
    }
}

class Battle27EAF0Object8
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
    u8 unk524[0x3B];
    s8 unk55f;
    u8 unk560[0x6];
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
    float unkabc;
    s32 unkac0;
    u8 unkac4[0x2C];
    u8 unkaf0[16];
    u8 unkb00[88];
    u8 unkb58[0x30];
    BattleActor* unkb88;
    u8 unkb8c[0x6C];
    Battle27EAF0Object7* unkbf8[18];
    u8 unkc40[0x2C8];
    s32 unkf08;
    u8 unkf0c[0x2];
    u8 unkf0e;
    u8 unkf0f[0x2];
    s8 unkf11;
    u8 unkf12[0x6];
    u8 unkf18;
};

struct Battle27EAF0Object7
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
static inline float get_gap(Battle27EAF0Object8* self, BattleActor* other)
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
 * @brief Point an actor at its destination.
 * @param self Actor.
 */
static inline void set_heading(Battle27EAF0Object8* self)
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
static inline void start_moving(Battle27EAF0Object8* self)
{
    set_heading(self);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, (u8)1);
}

/**
 * @brief Draw a random value in a range.
 * @param low Lower bound.
 * @param high Upper bound.
 * @return Random value from low up to high.
 */
static inline float random_from(float low, float high)
{
    return low + ee_abs(high - low) * func_0010C8E0();
}

/**
 * @brief Pick a target and a random attack, and start the attack or the walk to the target.
 *
 * The behavior can force one attack, limit the choice to the light or the heavy ones, or ask for a special attack.
 *
 */
void BattleEnemyActor::start_random_attack()
{
    Battle27EAF0Object8* self = (Battle27EAF0Object8*)this;
    s32 choices[36];
    s32 special_choices[8];
    BattleActor* target = (BattleActor*)choose_attack_target((BattleActor*)self, self->unkf0e);

    if (target != 0)
    {
        bool special = false;
        s32 index = -1;

        if (self->unkf18 == 0)
        {
            if (self->unkf08 >= 0)
            {
                index = self->unkf08;

                if (index <= -1 || index >= 0xF)
                {
                    index = -1;
                }
            }

            if (index == -1)
            {
                s32 count = 0;
                s32 first;
                s32 last;

                if (self->unkf11 == 7)
                {
                    first = 0;
                    last = 6;
                }
                else if (self->unkf11 == 8)
                {
                    first = 6;
                    last = 0xC;
                }
                else
                {
                    first = 0;
                    last = 0xF;
                }

                Battle27EAF0Object7** entry = self->unkbf8;

                for (s32 i = first; i < last; entry++, i++)
                {
                    if (*entry != 0)
                    {
                        choices[count++] = i;
                    }
                }

                if (count <= 0)
                {
                    return;
                }

                index = choices[func_0010CAA0(count)];
            }

            if (index <= -1 || index >= 0xF)
            {
                return;
            }
        }
        else
        {
            s32 count = 0;
            self->unkf18 = 0;

            for (s32 i = 0; i < 3; i++)
            {
                if (self->unkbf8[i + 0xF] != 0)
                {
                    special_choices[count++] = i + 0xF;
                }
            }

            if (count <= 0)
            {
                return;
            }

            index = special_choices[func_0010CAA0(count)];
            special = true;
        }

        Battle27EAF0Object7* skill = self->unkbf8[index];

        if (skill == 0)
        {
            return;
        }

        clear_vector((LibVector4*)&self->unka30);
        self->unkb88 = target;
        self->unkabc = random_from(8.0f, 11.0f);
        float gap = get_gap(self, target);
        bool in_range;

        if (skill->unk14 * 8 <= gap && !(skill->unk16 * 8 < gap))
        {
            in_range = true;
        }
        else
        {
            in_range = false;
        }

        self->func_slot84(index & 0xFF);

        if (special)
        {
            if (in_range)
            {
                battle_actor_set_state((Battle2A0720Object4*)self, (u8)0xD);
                self->func_slot130();
            }
            else
            {
                start_moving(self);
                self->unk55f = 0xD;
            }
        }
        else if (in_range)
        {
            battle_actor_set_state((Battle2A0720Object4*)self, (u8)5);
            self->func_slot128();
        }
        else
        {
            start_moving(self);
            self->unk55f = 5;
        }
    }

    self->unkf18 = 0;
}

struct Battle27EF40Object
{
    u8 unk00;
    u8 unk01[0x3];
    u16 unk04;
    u8 unk06[0x18];
};

struct Battle27EF40Object2
{
    u8 unk00[0xB84];
    LibCharacterRecord* unkb84;
    u8 unkb88[0x144];
    s32 unkccc[19];
    Battle27EF40Object unkd18[16];
};

// TODO: this one only matches with level 4; I haven't worked out what the original did.
#pragma push
#pragma optimization_level 4
/**
 * @brief Find the first behavior of an enemy whose condition holds.
 *
 * A behavior waits for low HP, low MP, either of them, or for its timer, which then starts again.
 *
 * @param self Enemy.
 * @return Index of the behavior, or -1.
 */
s32 find_active_behavior(Battle27EF40Object2* self)
{
    u32 kind;
    Battle27EF40Object* behavior = self->unkd18;

    for (s32 i = 0; i < 16; i++, behavior++)
    {
        u32 kind = behavior->unk00;

        if (kind == 0)
        {
            continue;
        }

        if (kind == 3 || kind == 4 || kind == 1)
        {
            s32 max_hp = character_max_hp(self->unkb84);
            s32 max_mp = character_max_mp(self->unkb84);

            if (max_hp == 0)
            {
                max_hp = 1;
            }

            if (max_mp == 0)
            {
                max_mp = 1;
            }

            s32 hp = character_hp(self->unkb84) * 10 / max_hp;
            s32 mp = character_mp(self->unkb84) * 10 / max_mp;
            s32 limit_tenths = behavior->unk04 / 10;

            if (kind == 1 && (limit_tenths >= hp || limit_tenths >= mp))
            {
                return i;
            }

            if (kind == 3 && limit_tenths >= hp)
            {
                return i;
            }

            if (kind == 4 && limit_tenths >= mp)
            {
                return i;
            }
        }
        else if (self->unkccc[i] > behavior->unk04 * 60)
        {
            self->unkccc[i] = 0;

            return i;
        }
    }

    return -1;
}
#pragma pop

struct Battle27F2D0Object4
{
    u8 unk00;
    u8 unk01;
    u16 unk02;
};

struct Battle27F2D0Object3
{
    u8 unk00[0x1];
    u8 unk01;
    u16 unk02;
    u8 unk04[0x2];
    Battle27F2D0Object4 unk06[6];
};

class Battle27F2D0Object5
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

    virtual void func_slot138();

    virtual void func_slot13C(s32 value0);

    virtual void func_slot140(s32 value0, s32 value1);

    virtual s32 func_slot144();

    u8 unk04[0xF3];
    s8 unkf7;
    u8 unkf8[0x428];
    float unk520;
    u8 unk524[0x3B];
    s8 unk55f;
    u8 unk560[0x6];
    s8 unk566;
    u8 unk567[0x1B9];
    float unk720;
    u8 unk724[0x380];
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
    u8 unkb00[524];
    float unkd0c;
    float unkd10;
    u8 unkd14[0x4];
    Battle27F2D0Object3 unkd18[16];
    u8 unkef8[0x10];
    s32 unkf08;
    u8 unkf0c;
    u8 unkf0d[0x2];
    u8 unkf0f;
    u8 unkf10[0x1];
    s8 unkf11;
    u8 unkf12[0x6];
    s8 unkf18;
};

struct Battle27F2D0Object2
{
    u8 unk00[0x26];
    u8 unk26[2];
    u8 unk28;
    u8 unk29[0x7B];
    u16 unka4;
    u16 unka6;
};

u16 func_00457470(u16 value0, void* object1, s32 value2);

/**
 * @brief Point an actor at its destination.
 * @param self Actor.
 */
static inline void set_heading(Battle27F2D0Object5* self)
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
static inline void start_moving(Battle27F2D0Object5* self)
{
    set_heading(self);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, 1);
}

/**
 * @brief Return whether an enemy can start a spell.
 * @param self Enemy.
 * @return True if it can.
 * TODO: My guess is that the sign of the tested byte tells whether the enemy has spells.
 */
static inline bool is_available(const Battle27F2D0Object5* self)
{
    if (self->unkf7 >= 0)
    {
        return true;
    }

    return false;
}

/**
 * @brief Roll what an enemy does next from its active behavior.
 *
 * The choices are the attacks, a spell, a special attack, a walk to a random place, a wait and a skill. A special attack can come first, more often on a higher
 * difficulty.
 *
 */
void BattleEnemyActor::choose_behavior()
{
    Battle27F2D0Object5* self = (Battle27F2D0Object5*)this;
    self->unkd0c += g_battle->frame_ticks;
    s32 roll = func_0010CF80() & 0xFFFF;
    Battle27F2D0Object2* settings = (Battle27F2D0Object2*)g_battle->settings;
    u8 difficulty;
    u16 checksum = settings->unka4;

    if (checksum != (func_00457470(settings->unka6, settings->unk26, (u8*)&settings->unka4 - settings->unk26) & 0xFFFF))
    {
        difficulty = 0;
    }
    else
    {
        difficulty = settings->unk28;
    }

    if (roll < D_1B6118[difficulty] && self->unkf0c > func_0010CAA0(0xFF) && self->func_slot144() != 0)
    {
        return;
    }

    s32 index = find_active_behavior((Battle27EF40Object2*)self);

    if (index == -1)
    {
        self->unkd10 = 20.0f;
        return;
    }

    Battle27F2D0Object3* behavior = &self->unkd18[index];

    if (!(self->unkd0c < self->unkd10))
    {
        self->unkd10 = (float)(u32)behavior->unk02;
        self->unkd0c = 0.0f;
        self->unkf0f = 0xFF;
        const Battle27F2D0Object4* choice = behavior->unk06;
        bool is_hesitating = false;

        if (self->unk720 > 0.0f && func_0010CAA0(100) < 50)
        {
            is_hesitating = true;
        }

        for (s32 i = 0; i < 6; i++, choice++)
        {
            if (choice->unk00 != 0 && choice->unk00 > func_0010CAA0(0xFF))
            {
                switch (choice->unk01)
                {
                case 8:
                case 7:
                case 1:
                    if (is_hesitating)
                    {
                        return;
                    }

                    if (choice->unk01 == 7)
                    {
                        self->unkf11 = 7;
                    }
                    else if (choice->unk01 == 8)
                    {
                        self->unkf11 = 8;
                    }
                    else
                    {
                        if (choice->unk02 == 0)
                        {
                            self->unkf08 = -1;
                        }
                        else
                        {
                            self->unkf08 = choice->unk02;
                        }

                        self->unkf11 = 1;
                    }

                    self->unkf18 = 0;
                    self->func_slot138();
                    break;
                case 2:
                    if (is_hesitating)
                    {
                        return;
                    }

                    if (is_available(self))
                    {
                        self->func_slot13C(choice->unk02);
                    }

                    break;
                case 3:
                    if (is_hesitating)
                    {
                        return;
                    }

                    self->unkf18 = 1;
                    self->func_slot138();
                    break;
                case 4:
                    float max_distance = 750.0f;

                    if (choice->unk02 != 0)
                    {
                        max_distance = (float)(u32)choice->unk02;
                    }

                    if (choose_random_destination((BattleActor*)self, max_distance) != 0)
                    {
                        start_moving(self);
                        self->unk55f = 0;
                    }

                    break;
                case 5:
                    if (choice->unk02 != 0)
                    {
                        self->unkd10 = (float)(choice->unk02 + func_0010CAA0(30));
                    }
                    else
                    {
                        self->unkd10 = 40.0f + 50.0f * func_0010C8E0();
                    }

                    self->unkf0f = 0;
                    break;
                case 6:
                    if (is_hesitating)
                    {
                        return;
                    }

                    self->func_slot140(choice->unk02, 0);
                    break;
                }

                break;
            }
        }
    }
    else if (self->unkf0f == 0xFF && behavior->unk01 > func_0010CAA0(0xFF))
    {
        if (choose_random_destination((BattleActor*)self, 450.0f) != 0)
        {
            start_moving(self);
            self->unk55f = 0;
            self->unkf0f = 1;
        }
    }
    else
    {
        self->unkf0f = 0;
    }
}

class Battle27F800Object4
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

    u8 unk04[0x5C];
    u8 unk60[4];
    float unk64;
    u8 unk68[0x3C];
    float unka4;
    u8 unka8[0x478];
    float unk520;
    u8 unk524[0xD];
    u8 unk531;
    s8 unk532;
    u8 unk533;
    u8 unk534[0x10];
    union
    {
    u8 unk544;
    BattleFlagBits unk544_bits;
    };
    union
    {
    u8 unk545;
    BattleFlagBits unk545_bits;
    };
    u8 unk546[0x18];
    u8 unk55e;
    s8 unk55f;
    u8 unk560[0x6];
    s8 unk566;
    u8 unk567[0xF5];
    float unk65c;
    u8 unk660[0x8];
    float unk668;
    u8 unk66c[0x3C];
    float unk6a8;
    u8 unk6ac[0x74];
    float unk720;
    u8 unk724[0xC];
    float unk730;
    u8 unk734[0x370];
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
    u8 unkb88[0x144];
    s32 unkccc[146];
    u8 unkf14;
    u8 unkf15;
    u8 unkf16[0x204E];
    s16 unk2f64;
};

/**
 * @brief Point an actor at its destination.
 * @param self Actor.
 */
static inline void set_heading(Battle27F800Object4* self)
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
static inline void start_moving(Battle27F800Object4* self)
{
    set_heading(self);
    self->unkab4 = self->unkab8;
    self->unkac0 = 0;
    self->unkaa4 = self->unk520 - 4.0f;
    self->unk566 = 0;
    battle_actor_set_state((Battle2A0720Object4*)self, 1);
}

/**
 * @brief Update an enemy for one frame: its height, its plan, its timers, and the handler of its state.
 * @param self Enemy to update.
 */
void update_enemy_actor(Battle27F800Object4* self)
{
    float value6a8;

    if (g_battle->status->phase <= 8)
    {
        if (self->unk544_bits.is_countered != 0)
        {
            if (self->unkf15 == 0 && self->unkf14 != 0)
            {
                if (self->unk544_bits.touches_ground != 0 || self->unk531 != 0)
                {
                    u8 off = 0;
                    self->unk545_bits.ignores_invincibility = off;
                    self->unkf15 = 1;

                    if (!(self->unk6a8 <= 0.0f))
                    {
                        self->unk533 = 1;
                    }
                }
            }

            if (g_battle->status->phase >= 5)
            {
                self->unka4 = 0.0f;
            }

            if (!(self->unk545 & 1) && g_battle->status->pause_flags == 0)
            {
                self->func_slot54();

                if (g_battle->status->phase == 4)
                {
                    plan_enemy_action((Battle28DAA0Actor*)self);

                    if (self->unk720 <= 0.0f)
                    {
                        self->unk2f64 = 0;
                    }
                    else
                    {
                        self->unk2f64 = 0x37;
                    }
                }

                s32* timers = self->unkccc;
                s32 ticks = (s32)g_battle->frame_ticks;
                s32 i = 0;

                while (i < 0x10)
                {
                    *timers += ticks;
                    i++;
                    timers++;
                }

                switch (self->unk55e)
                {
                case 0:
                    if (g_battle->status->phase == 4)
                    {
                        bool state3 = 0;

                        if (self->unk533 != 0 && !(self->unk6a8 <= 0.0f))
                        {
                            BattleStageHolder* target = g_battle->app->stage_holder;

                            if (target != 0)
                            {
                                void* value78 = (void*)(s32)target->stage;

                                if (value78 != 0 && battle_sample_ground_height((BattleStage*)value78, self->unk60, (Battle265660Object3*)&value6a8))
                                {
                                    if (self->unk545_bits.slows_in_air != 0)
                                    {
                                        if (self->unk64 < value6a8)
                                        {
                                            state3 = 1;
                                            self->unka4 += 10.0f * frame_time();
                                        }
                                        else
                                        {
                                            self->unka4 = 0.0f;
                                            self->unk533 = 0;
                                            self->unk545_bits.slows_in_air = 0;
                                            self->unk532 = 1;
                                            self->unk6a8 = 0.0f;
                                            battle_actor_set_state((Battle2A0720Object4*)self, 0xFF);
                                            battle_actor_set_state((Battle2A0720Object4*)self, 0);
                                        }
                                    }
                                    else
                                    {
                                        value6a8 -= self->unk6a8;
                                        float value64 = self->unk64;

                                        if (!(value64 <= value6a8))
                                        {
                                            self->unka4 -= 8.0f * frame_time();

                                            if (self->unka4 <= -22.0f)
                                            {
                                                self->unka4 = -22.0f;
                                            }

                                            state3 = 1;
                                        }
                                        else if (value64 < value6a8 - 22.0f)
                                        {
                                            self->unka4 += 2.0f * frame_time();

                                            if (!(self->unka4 < 14.0f))
                                            {
                                                self->unka4 = 14.0f;
                                            }

                                            state3 = 1;
                                        }
                                        else
                                        {
                                            self->unka4 = 0.0f;
                                        }
                                    }
                                }
                            }
                        }

                        if (read_character_flags(self->unkb84) & 0x10)
                        {
                            if ((u32)(func_0010CF80() & 0xFFFF) <= 0xBB7 && choose_random_destination((BattleActor*)self, 50.0f) != 0)
                            {
                                start_moving(self);
                                self->unk55f = 0;
                            }
                        }
                        else if (!state3)
                        {
                            start_enemy_plan((Battle28D2C0Object10*)self);
                        }
                    }

                    break;
                case 1:
                    if (g_battle->status->phase == 4)
                    {
                        start_enemy_plan((Battle28D2C0Object10*)self);
                    }

                    self->func_slotD8();
                    break;
                case 5:
                    if (!(self->unk730 <= 0.0f))
                    {
                        battle_actor_set_state((Battle2A0720Object4*)self, 0);
                    }
                    else
                    {
                        self->func_slotDC();
                    }

                    break;
                case 6:
                    self->unk65c = self->unk668;
                    self->func_slotE0();
                    break;
                case 7:
                    self->unk65c = self->unk668;
                    self->func_slotE4();
                    break;
                case 0xB:
                    if (!(self->unk730 <= 0.0f))
                    {
                        battle_actor_set_state((Battle2A0720Object4*)self, 0);
                    }
                    else
                    {
                        self->func_slotEC();
                    }

                    break;
                case 0xC:
                    if (!(self->unk730 <= 0.0f))
                    {
                        battle_actor_set_state((Battle2A0720Object4*)self, 0);
                    }
                    else
                    {
                        self->func_slotF4();
                    }

                    break;
                case 0xD:
                    if (!(self->unk730 <= 0.0f))
                    {
                        battle_actor_set_state((Battle2A0720Object4*)self, 0);
                    }
                    else
                    {
                        self->func_slotF8();
                    }

                    break;
                case 8:
                    self->func_slotE8();
                    break;
                case 0x10:
                    self->func_slotF0();
                    break;
                }
            }
        }

        ((BattleActor*)((Battle2A7900Object8*)self))->BattleActor::update();
    }
}

s32 memset_guess(s32 value0, s32 value1, s32 value2);

/**
 * @brief Return a random number with a value added to it.
 * @param base Value to add.
 * @return Sum.
 */
static inline s32 random_after(s32 base)
{
    return func_0010CF80() + base;
}

/** @brief Construct an enemy with random encoding keys, a cleared plan and the default chances. */
BattleEnemyActor::BattleEnemyActor()
{
    effect_records.block = 0;
    effect_records.count = 0;
    is_enemy = 1;
    behavior_time = 0;
    behavior_duration = 0;
    is_plan_ready = 0;

    s32* timers = behavior_timers;

    for (s32 i = 0; i < 0x10; i++)
    {
        *timers++ = 0;
    }

    default_stand_blend_frames = 8.0f;
    stand_blend_frames = 8.0f;
    dying_process = 0;
    unkf0f = 0xFF;
    drop_chance_key = battle_random();
    behavior_kind = 0;
    dropped_item_count = 0;
    memset(&behavior_settings, 0, 480);
    encoding_key = (*(s32*)0x10000000 + 1) * func_0010CF80();
    s32 frame_count = g_battle->app->frame_count;
    s32 ticks = func_0011DF70(D_1B65F0);
    s32 random = func_0010CF80();
    random += frame_count;
    drop_item_key = ticks + random;
    enters_by_falling = 0;
    has_dropped_in = 0;
    withholds_reward = 0;
    uses_plain_defeat = 0;
    uses_special_attack = 0;
    reset_enemy_plan((Battle28F080Object2*)this);
    light_dodge_chance = 0x19;
    guard_skill_chance = 50;
    attack_chance = 10;
    forced_heavy_chance = 0;
    heavy_attack_chance = 70;
    heavy_first_chance = 50;
    heavy_dodge_chance = 50;
    approach_chance = 100;
    sight_range = 2000.0f;
    follow_up_chance = 80;
    second_follow_up_chance = 30;
    wait_chance = 30;
    is_plan_ready = 1;
}
